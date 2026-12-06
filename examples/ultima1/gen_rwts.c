/*
    gen_rwts.c -- the low-level Disk II formatter, which writes the 35
    tracks of 16 sectors of an empty disk through the controller's soft
    switches, and reads each track back to check it.

    Translates from GEN: RWTS_FORMAT, RW_SEEK_PHASE, RW_FORMAT_DISK,
    RW_FMT_TRACK, RW_FMT_DONE, RW_READ_ADDR, RW_FIND_ADDR, RW_SEEK,
    RW_PHASE_ON, RW_PHASE_OFF, RW_WRITE_SECTOR, RW_WRITE_NIB,
    RW_READ_DATA, RW_WR_NIB1, RW_WR_NIB2, RW_WRITE_DELAY, SEEK_DELAY_A,
    SEEK_DELAY_B, RW_VERIFY_TRACK, RW_VERIFY_LOOP, RW_RTS,
    RW_LONG_DELAY, FMT_GEOM, RW_DRVSEL, RW_HALFTRK, RW_RETRY,
    RW_SECMAP, RW_SWIDX, and RW_SEEKDLT.

    The timing differs from the original's, and the formatter WON'T
    work on a real drive as compiled. The Disk II shifts a nibble out
    every 32 cycles, and the original writes each nibble, and polls the
    latch as it reads, on a schedule counted to the cycle, padding with
    NOPs, PHA/PLA pairs, and JSRs to an RTS. Compiled C keeps no such
    schedule. The C keeps the original's sequence of soft-switch
    accesses, the order of the reads and writes of $C080-$C08F + slot *
    16 and the values written, and its delay loops, whose lengths in
    cycles differ.

    Terminology. A nibble is a disk byte, $96-$FF with bit 7 set. Each
    sector has an address field, the prologue D5 AA 96, then the
    volume, track, sector, and their XOR in 4-and-4 encoding, two
    nibbles a byte, and the epilogue DE AA EB. A data field follows it,
    the prologue D5 AA AD, 343 nibbles of 6-and-2 encoded data, and the
    epilogue DE AA EB. The formatter's data fields are all $96, the
    encoding of a sector of zeros. Self-sync nibbles, $FF, fill the gaps
    between the fields, and the number of them in the gap before each
    address field, rw_count, sets how long a track is.

    Some of the original's labels name a job other than the one their
    routines do. RW_READ_DATA writes an address field, RW_READ_ADDR
    reads a data field, and RW_VERIFY_TRACK writes a whole track before
    it checks it. The C keeps the original's names, and the comment on
    each function says what it does.

    Departures from the original:

    - RWTS_FORMAT masks interrupts (PHP; SEI) around the format and
      restores them, which C can't do.
    - The scratch bytes in zero page $D0-$DD become variables. RW_SECTOR
      ($D1) holds the track, and it's rw_track here. RW_T2 holds the
      sector, rw_sector here, and RW_T3 the volume, which is always 1.
      RW_T0 holds $AA, the mask of the 4-and-4 encoding, and it's a
      constant here. RW_FIND_ADDR stores the four bytes of an address
      field in $D7-$DA, of which only the sector, in $D8 (RW_ERR), is
      read again. Here the sector is found_sector, and the others aren't
      kept. RW_TA ($DA), the high byte of the counter that
      RW_WRITE_DELAY counts up, is also where RW_FIND_ADDR stores the
      volume, which nothing reads after the motor's first wait.
    - FMT_GEOM's four bytes are the constants SYNC_MIN, SYNC_MAX,
      FORMAT_PASSES, and RETRIES. RW_RETRY, RW_SECMAP, RW_SWIDX, and
      RW_SEEKDLT hold state that lasts only through one call, and they
      are locals of the routines that use them.
    - RW_FIND_ADDR counts its tries in a 16-bit counter from $FCFC up to
      $10000, and RW_READ_ADDR in Y from $20 down to 0. Here
      find_prologue() takes the number of nibbles each reads, 771 and
      31.
    - The delay loops are spin().
*/
#include "gen.h"

/* The Disk II controller's soft switches. Slot s's are DISK_IO[s * 16 +
 * n], for the n below. DISK_IO is a pointer, since an array at $C080
 * would overlap apple2.h's ROMIN and DRIVE_OFF. */
static volatile uint8_t *const DISK_IO = (volatile uint8_t *)0xC080;
enum : uint8_t {
    DISK_PHASE0_OFF = 0x0,  /* + 2 * phase, + 1 to turn the phase on */
    DISK_MOTOR_OFF = 0x8,
    DISK_MOTOR_ON = 0x9,
    DISK_DRIVE1 = 0xA,
    DISK_DRIVE2 = 0xB,
    DISK_Q6L = 0xC,         /* the data latch; a write mode access shifts */
    DISK_Q6H = 0xD,         /* load the latch; with Q7L, sense write-protect */
    DISK_Q7L = 0xE,         /* read mode */
    DISK_Q7H = 0xF,         /* write mode */
};

/* The bounds on the self-sync nibbles before each address field
 * (FMT_GEOM, FMT_GEOM+1). When the gaps that let 16 sectors fit on a
 * track are shorter than SYNC_MIN, the drive spins too fast, and when
 * they're SYNC_MAX or longer, it spins too slowly. */
constexpr uint8_t SYNC_MIN = 0x0E;
constexpr uint8_t SYNC_MAX = 0x1B;
/* How many times rw_verify_track() writes a track that doesn't read
 * back before it gives up (FMT_GEOM+2). */
constexpr uint8_t FORMAT_PASSES = 0x03;
/* The tries at reading a field before the formatter gives up
 * (FMT_GEOM+3). */
constexpr uint8_t RETRIES = 0x10;

/* The volume number written in every address field (RW_T3). */
constexpr uint8_t RW_VOLUME = 1;
/* ORed into each nibble of the 4-and-4 encoding (RW_T0). */
constexpr uint8_t RW_ODD_EVEN = 0xAA;

/* The delays after turning a stepper phase on (SEEK_DELAY_A) and after
 * turning the last one off (SEEK_DELAY_B), in units of
 * rw_write_delay(), indexed by how far the arm is from the start or the
 * end of its move, whichever is nearer, up to 11, so that the arm
 * speeds up at the start of a move and slows down at the end. */
static const uint8_t SEEK_DELAY_A[12] = {
    0x01, 0x30, 0x28, 0x24, 0x20, 0x1E, 0x1D, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C,
};
static const uint8_t SEEK_DELAY_B[12] = {
    0x70, 0x2C, 0x26, 0x22, 0x1F, 0x1E, 0x1D, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C,
};

/* The slot's soft switches' offset in DISK_IO, slot * 16. */
static uint8_t rw_drvsel;
/* The arm's position, in tracks between seeks and in half-tracks
 * during one. */
static uint8_t rw_halftrk;
/* The track and the sector that rw_read_data() writes. */
static uint8_t rw_track;
static uint8_t rw_sector;
/* The self-sync nibbles before each address field after the first. */
static uint8_t rw_count;
/* The sector of the address field that rw_find_addr() read last. */
static uint8_t found_sector;
/* The counter that rw_write_delay() counts up, low byte RW_T9 and high
 * byte RW_TA, which times the motor's first wait. */
static uint8_t rw_t9;
static uint8_t rw_ta;

/* Busy-waits count passes of an empty loop, count = 0 counting as 256.
 * RW_RTS is the RTS that the original's delays JSR to. */
static void spin(uint8_t count)
{
    volatile uint8_t n = count;
    do {
    } while (--n != 0);
}

/* Waits units passes of a delay of about 100 microseconds in the
 * original, units = 0 counting as 256, and counts each pass in rw_t9
 * and rw_ta. */
static void rw_write_delay(uint8_t units)
{
    do {
        spin(0x11);
        if (++rw_t9 == 0) {
            rw_ta++;
        }
    } while (--units != 0);
}

/* Turns stepper phase halftrk & 3 on or off (RW_PHASE_ON reads the phase
 * from rw_halftrk, and RW_PHASE_OFF takes it in A, and the carry turns
 * it on or off). */
static void rw_phase(uint8_t halftrk, bool on)
{
    (void)DISK_IO[rw_drvsel + DISK_PHASE0_OFF + ((halftrk & 3) << 1 | on)];
}

/* Steps the arm from rw_halftrk to the half-track target, a half-track
 * at a time, then waits and turns the phase off. */
static void rw_seek(uint8_t target)
{
    if (target == rw_halftrk) {
        return;
    }
    uint8_t steps = 0;
    do {
        uint8_t prev = rw_halftrk;
        if (prev == target) {
            break;
        }
        uint8_t left;
        if (prev > target) {
            left = prev - target - 1;
            rw_halftrk--;
        } else {
            left = target - prev - 1;
            rw_halftrk++;
        }
        uint8_t near = left < steps ? left : steps;
        uint8_t idx = near < 12 ? near : 11;
        rw_phase(rw_halftrk, true);
        rw_write_delay(SEEK_DELAY_A[idx]);
        rw_phase(prev, false);
        rw_write_delay(SEEK_DELAY_B[idx]);
    } while (++steps != 0);
    rw_write_delay(0);
    rw_phase(rw_halftrk, false);
}

/* Moves the arm to track track. */
static void rw_seek_phase(uint8_t track)
{
    rw_halftrk <<= 1;
    rw_seek(track << 1);
    rw_halftrk >>= 1;
}

/* Returns the next nibble from the data latch, waiting for bit 7. */
static uint8_t read_nib(void)
{
    uint8_t nib;
    do {
        nib = DISK_IO[rw_drvsel + DISK_Q6L];
    } while (!(nib & 0x80));
    return nib;
}

/* Writes nib in write mode: loads the latch and shifts (RW_WRITE_NIB,
 * RW_WR_NIB2, and the routines that pad before them). */
static void write_nib(uint8_t nib)
{
    DISK_IO[rw_drvsel + DISK_Q6H] = nib;
    (void)DISK_IO[rw_drvsel + DISK_Q6L];
}

/* Writes value in 4-and-4 encoding, its odd bits and then its even
 * bits, each ORed with RW_ODD_EVEN. */
static void write_44(uint8_t value)
{
    write_nib(value >> 1 | RW_ODD_EVEN);
    write_nib(value | RW_ODD_EVEN);
}

/* Reads nibbles until it has read the prologue D5 AA third, and returns
 * true, or until it has read tries nibbles in looking for a D5, and
 * returns false. The nibbles read after a D5 aren't counted. */
static bool find_prologue(uint16_t tries, uint8_t third)
{
    while (tries-- != 0) {
        uint8_t nib = read_nib();
        while (nib == 0xD5) {
            nib = read_nib();
            if (nib != 0xAA) {
                continue;
            }
            nib = read_nib();
            if (nib == third) {
                return true;
            }
        }
    }
    return false;
}

/* Reads a data field, and returns true when it's one that
 * rw_write_sector() wrote. */
static bool rw_read_addr(void)
{
    if (!find_prologue(31, 0xAD)) {
        return false;
    }
    for (uint16_t i = 0; i < 343; i++) {
        if (read_nib() != 0x96) {
            return false;
        }
    }
    return read_nib() == 0xDE && read_nib() == 0xAA;
}

/* Reads an address field, keeping its sector number in found_sector,
 * and returns true when its checksum and its epilogue are right. */
static bool rw_find_addr(void)
{
    if (!find_prologue(771, 0x96)) {
        return false;
    }
    uint8_t sum = 0;
    for (uint8_t i = 4; i-- != 0;) {
        uint8_t odd = read_nib();
        uint8_t value = (uint8_t)(odd << 1 | 1) & read_nib();
        if (i == 1) {
            found_sector = value;
        }
        sum ^= value;
    }
    if (sum != 0) {
        return false;
    }
    return read_nib() == 0xDE && read_nib() == 0xAA;
}

/* Writes sync self-sync nibbles, sync = 0 counting as 256, and an
 * address field for rw_track and rw_sector. Returns false, writing
 * nothing, when the disk is write-protected. */
static bool rw_read_data(uint8_t sync)
{
    bool written = false;
    (void)DISK_IO[rw_drvsel + DISK_Q6H];
    if (!(DISK_IO[rw_drvsel + DISK_Q7L] & 0x80)) {
        DISK_IO[rw_drvsel + DISK_Q7H] = 0xFF;
        (void)DISK_IO[rw_drvsel + DISK_Q6L];
        do {
            write_nib(0xFF);
        } while (--sync != 0);
        write_nib(0xD5);
        write_nib(0xAA);
        write_nib(0x96);
        write_44(RW_VOLUME);
        write_44(rw_track);
        write_44(rw_sector);
        write_44(RW_VOLUME ^ rw_track ^ rw_sector);
        write_nib(0xDE);
        write_nib(0xAA);
        write_nib(0xEB);
        written = true;
    }
    (void)DISK_IO[rw_drvsel + DISK_Q7L];
    (void)DISK_IO[rw_drvsel + DISK_Q6L];
    return written;
}

/* Writes four self-sync nibbles and a data field of zeros, then a
 * self-sync nibble. */
static void rw_write_sector(void)
{
    (void)DISK_IO[rw_drvsel + DISK_Q6H];
    (void)DISK_IO[rw_drvsel + DISK_Q7L];
    DISK_IO[rw_drvsel + DISK_Q7H] = 0xFF;
    (void)DISK_IO[rw_drvsel + DISK_Q6L];
    for (uint8_t i = 0; i < 4; i++) {
        write_nib(0xFF);
    }
    write_nib(0xD5);
    write_nib(0xAA);
    write_nib(0xAD);
    for (uint16_t i = 0; i < 343; i++) {
        write_nib(0x96);
    }
    write_nib(0xDE);
    write_nib(0xAA);
    write_nib(0xEB);
    write_nib(0xFF);
    (void)DISK_IO[rw_drvsel + DISK_Q7L];
    (void)DISK_IO[rw_drvsel + DISK_Q6L];
}

/*
    Writes the 16 sectors of the track under the arm, and reads them
    back. Returns true when every sector's address and data fields read
    back. Returns false when the disk is write-protected, when the gaps
    would have to be shorter than SYNC_MIN, or when the track doesn't
    read back in FORMAT_PASSES writes.

    The sectors take 16 times the length of a sector and its gap, and
    the room on a track depends on the drive's speed. When the track is
    too long, the last sector overwrites the start of the first, and the
    first address field read after the track is written isn't sector
    0's. The routine then shortens the gaps by one nibble and writes the
    track again, starting just after sector 15 so that the new track
    starts where the old one did.
*/
static bool rw_verify_track(void)
{
    uint8_t passes = FORMAT_PASSES;
    uint8_t retry;
    uint8_t left;
    /* For each sector, $FF once it has read back. */
    uint8_t secmap[16];
rewrite:                        /* RW_VERIFY_LOOP */
    {
        /* The first sector's gap is long, so that it covers whatever
         * was on the track. */
        uint8_t sync = 0x80;
        for (rw_sector = 0; rw_sector < 16; rw_sector++) {
            if (!rw_read_data(sync)) {
                return false;
            }
            rw_write_sector();
            sync = rw_count;
        }
    }
    left = 15;
    retry = RETRIES;
    for (uint8_t s = 0; s < 16; s++) {
        secmap[s] = RETRIES;
    }
    spin(rw_count - 5);
    if (!rw_find_addr()) {
        goto resync;
    }
    if (found_sector != 0) {
        rw_count--;
        if (rw_count < SYNC_MIN) {
            return false;
        }
        goto resync;
    }
    goto check;
check_next:                     /* .LABC6 */
    if (!rw_find_addr()) {
        goto miss;
    }
check:                          /* .LABCE */
    /* The original indexes its 16-byte map with whatever sector number
     * the address field gives, so a sector number above 15 from a bad
     * read writes past the map. Here such a read is a miss. */
    if (!rw_read_addr() || found_sector > 15 || (secmap[found_sector] & 0x80)) {
        goto miss;
    }
    secmap[found_sector] = 0xFF;
    if (left-- != 0) {
        goto check_next;
    }
    return true;
miss:                           /* .LABE8 */
    if (--retry != 0) {
        goto check_next;
    }
    if (--passes == 0) {
        return false;
    }
resync:                         /* .LABF3 */
    retry = 2 * RETRIES;
    while (!rw_find_addr() || found_sector != 15) {
        if (--retry == 0) {
            return false;
        }
    }
    spin(0xD6);                 /* RW_LONG_DELAY */
    goto rewrite;
}

/* Turns the motor off and moves the arm to track 0, and returns
 * status. */
static uint8_t rw_fmt_done(uint8_t status)
{
    (void)DISK_IO[rw_drvsel + DISK_MOTOR_OFF];
    rw_seek_phase(0);
    return status;
}

/*
    Selects the drive of unit unit and starts its motor, moves the arm
    to track 0, waits for the motor's speed, and formats each track with
    rw_verify_track(). After each track it reads back sector 0's fields.
    Returns 0 on success, 1 when a track won't read back, 2 when the
    disk is write-protected, 3 when the gaps that fit are too long,
    which means the drive spins too slowly, and 4 when they're too
    short, which means it spins too fast.
*/
static uint8_t rw_format_disk(uint8_t unit)
{
    rw_drvsel = unit & 0x70;
    if (unit & 0x80) {
        (void)DISK_IO[rw_drvsel + DISK_DRIVE2];
    } else {
        (void)DISK_IO[rw_drvsel + DISK_DRIVE1];
    }
    (void)DISK_IO[rw_drvsel + DISK_MOTOR_ON];
    /* The arm can be anywhere, so the first seek starts from track 80,
     * past the last track, and runs the arm against its stop at track
     * 0. */
    rw_ta = 0xD7;
    rw_halftrk = 0x50;
    rw_seek_phase(0);
    /* The motor's wait ends when rw_ta wraps to 0, and the seek's
     * passes of rw_write_delay() count toward it. */
    while (rw_ta != 0) {
        rw_write_delay(rw_ta);
    }
    rw_count = SYNC_MAX + 2;
    for (rw_track = 0; rw_track < 35; rw_track++) {
        rw_seek_phase(rw_track);
        (void)DISK_IO[rw_drvsel + DISK_Q6H];
        uint8_t protect = DISK_IO[rw_drvsel + DISK_Q7L];
        (void)DISK_IO[rw_drvsel + DISK_Q7L];
        (void)DISK_IO[rw_drvsel + DISK_Q6L];
        if (protect & 0x80) {
            return rw_fmt_done(2);
        }
        if (!rw_verify_track()) {
            return rw_fmt_done(rw_count < SYNC_MIN ? 4 : 1);
        }
        if (rw_count < SYNC_MIN) {
            return rw_fmt_done(4);
        }
        if (rw_count >= SYNC_MAX) {
            return rw_fmt_done(3);
        }
        uint8_t retry = RETRIES;
        for (;;) {
            if (--retry == 0) {
                return rw_fmt_done(1);
            }
            if (rw_find_addr() && found_sector == 0 && rw_read_addr()) {
                break;
            }
        }
    }
    return rw_fmt_done(0);
}

uint8_t rwts_format(uint8_t unit)
{
    uint8_t status = rw_format_disk(unit);
    switch (status) {
    case 0:
        return 0;
    case 1:
        return PRODOS_ERR_IO;
    case 2:
        return PRODOS_ERR_WRITE_PROTECTED;
    default:
        return status + 0x30;
    }
}
