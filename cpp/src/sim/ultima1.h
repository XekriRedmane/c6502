// A stand-in Apple II for Origin Systems' Ultima I, for running the
// original game and examples/ultima1 on the same machine and comparing
// what each does.
//
// The machine is a 64K Apple II Plus with a keyboard, a speaker, the
// display switches, the Monitor routines the game calls, and ProDOS's
// MLI. ROM_MACHID ($FBB3) reads $EA, so STUPH's LIB_INIT finds a machine
// older than the IIe: no RDVBL to poll, no IIgs speed register, and no
// mouse card in any slot (every slot's ROM reads zeros). FRAME_SYNC
// then returns at once, nothing interrupts the program, and its time is
// all its own code. ProDOS's MACHID ($BF98) reads $60, a II Plus with
// 64K, so STUPH's FILE_LOAD finds no /RAM volume to keep copies on.
//
// ProDOS isn't in memory. A JSR to the MLI at $BF00 runs the stand-in
// MLI of sim/prodos.h on the call number and parameter block in the
// three bytes after the JSR, and returns past them with the error in A,
// the carry set when there was one, and N and Z set from A, in an RTS's
// 6 cycles. The volumes are /U1, the game's disk, in slot 6 drive 1,
// and /U1.PLAYER, the player disk, in drive 2. $D000-$FFFF is RAM, apart
// from the bytes of the Monitor routines below, so a program can put
// code where ProDOS would be.
//
// The Monitor routines are hooks at their ROM addresses: COUT (through
// CSW, which has to point at COUT1), CROUT, PRBYTE, HOME, TABV, SETTXT,
// INIT, SETKBD, SETVID, MOVE, and WAIT. They keep text page 1 at
// $0400-$07FF, inside the window that WNDLFT, WNDWDTH, WNDTOP, and
// WNDBTM set, as the ROM does. WAIT takes the ROM's time, and every
// other hook an RTS's 6 cycles. A JSR to any other ROM address runs into
// a BRK, which ends the run.
//
// Every access to $C000-$C0FF is an event, and so is every call of a
// Monitor routine and of the MLI. An event records the address (or the
// routine's, or the MLI call's number), whether it read or wrote, a CRC
// of hi-res pages 1 and 2 ($2000-$5FFF), which the game draws on both,
// and an argument: A for COUT and TABV, and the error for an MLI call.
// Until the program first touches a display switch, the events record 0
// for the CRC, since the pages hold the programs that U1.SYSTEM and
// MAKE.INDATA load there. An MLI call's event has a record of what it
// did (`prodos::Call`) and a CRC of the bytes a READ or WRITE moved.
// Each event also records the program counter and the cycle count,
// which differ between the two programs and only help find where a
// difference comes from.
//
// The keyboard follows a script of keys, each with a gap: the key goes
// into KBD's latch, with bit 7 set, just before the program's read of
// KBD that is `gap` reads after it took the key before (the first key's
// gap counts from the start). The program takes a key by reading or
// writing KBDSTRB, which clears bit 7. STUPH's RNG moves on with each
// cursor flash, one for each KEY_GET, so the same reads give the same
// random numbers. The Disk II's Q6 and Q7 switches in slot 6
// ($C0EC-$C0EF) end the run with an error, since only GEN's formatter,
// which writes the disk's nibbles itself, touches them. The other
// switches of the drive read 0 and do nothing, which is all STUPH
// needs of DRIVE_OFF ($C0E8), the switch it reads to slow an
// accelerator card.
//
// The machine starts as ProDOS 1.1.1 leaves it when it runs U1.SYSTEM:
// the file at $2000, its pathname at $0280, the prefix /U1/, the global
// page's device list, bitmap, and MACHID, the Monitor's zero page after
// RESET, and the registers A=X=Y=0, SP=$FF, and P=$30, at $2000.
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "sim/cpu.h"
#include "sim/game_machine.h"
#include "sim/prodos.h"

namespace c6502::sim::ultima1 {

inline constexpr std::uint16_t kMli = 0xBF00;
inline constexpr std::uint16_t kInit = 0xFB2F;
inline constexpr std::uint16_t kSettxt = 0xFB39;
inline constexpr std::uint16_t kTabv = 0xFB5B;
inline constexpr std::uint16_t kHome = 0xFC58;
inline constexpr std::uint16_t kWait = 0xFCA8;
inline constexpr std::uint16_t kCrout = 0xFD8E;
inline constexpr std::uint16_t kPrbyte = 0xFDDA;
inline constexpr std::uint16_t kCout = 0xFDED;
inline constexpr std::uint16_t kCout1 = 0xFDF0;
inline constexpr std::uint16_t kKeyin = 0xFD1B;
inline constexpr std::uint16_t kMove = 0xFE2C;
inline constexpr std::uint16_t kSetkbd = 0xFE89;
inline constexpr std::uint16_t kSetvid = 0xFE93;

inline constexpr std::uint16_t kSysPath = 0x0280;
inline constexpr std::uint16_t kEntry = 0x2000;
inline constexpr std::uint8_t kGameUnit = 0x60;
inline constexpr std::uint8_t kPlayerUnit = 0xE0;

// Event codes, in place of a soft switch's address: a Monitor routine
// is kRomEvent + its address, and an MLI call kMliEvent + its number.
inline constexpr std::uint32_t kRomEvent = 0x10000;
inline constexpr std::uint32_t kMliEvent = 0x20000;

// The name of each Monitor routine the machine has a stand-in for.
const std::map<std::uint16_t, std::string>& rom_names();

struct Event {
  std::uint32_t code;
  std::uint32_t pages;
  std::uint16_t arg;
  std::uint16_t pc;
  std::uint64_t cycles;
};

// What an MLI call did, and the CRC of the bytes a READ or WRITE moved.
struct MliRecord {
  prodos::Call call;
  std::uint32_t data = 0;
};

struct Events {
  std::vector<Event> events;
  // The record of each MLI call's event, by the event's index.
  std::map<std::size_t, MliRecord> mli;

  std::size_t size() const { return events.size(); }
  // Returns event `i` as text.
  std::string describe(std::size_t i) const;
  // Returns the number of events of each kind, by soft switch ("$C030
  // read"), Monitor routine ("COUT"), or MLI call ("MLI $CA").
  std::map<std::string, std::size_t> counts() const;
};

// Returns the index of the first event at which the two streams differ,
// in the access, the pages, the argument, or an MLI call's record other
// than its parameter block's address, or none when one is a prefix of
// the other.
std::optional<std::size_t> first_difference(const Events& a, const Events& b);

struct KeyPress {
  int gap;
  std::uint8_t key;
};

// A file the MLI read into memory: the event of the READ, where the
// bytes went, and how many.
struct Load {
  std::size_t event;
  std::string path;
  std::uint16_t address;
  std::uint16_t size;
};

enum class End { kCycles, kStop, kBrk };
std::string end_name(End end);

class Machine {
 public:
  // A hook runs in place of the code at its address, and returns with
  // PC moved past it.
  using Hook = std::function<void()>;

  Machine(Cpu cpu, prodos::Mli mli, std::vector<KeyPress> keys);
  Machine(const Machine&) = delete;
  Machine& operator=(const Machine&) = delete;
  Machine(Machine&&) = delete;
  Machine& operator=(Machine&&) = delete;

  Cpu cpu;
  prodos::Mli mli;
  Events events;
  std::vector<Load> loads;
  std::map<std::uint16_t, Hook> hooks;
  // The reads of KBD so far, and the keys of the script the program has
  // taken.
  int kbd_reads = 0;
  std::size_t keys_taken = 0;
  // The reads of KBD since the program took its last key, or since the
  // start.
  int reads_since_key = 0;
  std::uint8_t kbd_latch = 0;
  // The display switches as they were last set.
  bool text = true;
  bool mixed = false;
  bool page2 = false;
  bool hires = false;
  bool display_set = false;
  // Marks every address an instruction was fetched from.
  std::vector<std::uint8_t> seen = std::vector<std::uint8_t>(0x10000);
  // Called after each event is recorded.
  std::function<void(const Cpu&)> on_event;
  // The instructions `run` has executed.
  std::uint64_t instructions = 0;
  // Called after each instruction `run` executes, with the opcode it
  // executed.
  std::function<void(const Cpu&, std::uint8_t)> after_step;

  const std::vector<KeyPress>& keys() const { return keys_; }

  // Steps the CPU until `max_cycles` have run, until `stop`, called
  // after each instruction or hook that adds an event, returns true, or
  // until the program reaches a `BRK`.
  End run(std::uint64_t max_cycles, const std::function<bool(const Machine&)>& stop = {});

 private:
  void record(std::uint32_t code, std::uint16_t pc, std::uint16_t arg = 0);
  void access(const game::SwitchAccess& sw, std::uint16_t pc);
  std::uint16_t caller() const;
  void rts();
  void rom(std::uint16_t addr, void (Machine::*routine)());
  void mli_call();

  void vtab();
  void put(std::uint8_t c);
  void cout1(std::uint8_t c);
  void scroll();
  void clear_window();

  void cout();
  void crout();
  void prbyte();
  void home();
  void tabv();
  void settxt();
  void init();
  void setkbd();
  void setvid();
  void move();
  void wait();

  std::vector<KeyPress> keys_;
  game::PageCrc pages_crc_{0x2000, 0x6000};
};

// Returns the memory and CPU as ProDOS leaves them when it runs the
// system file `system` from the volume /U1, with the MLI's volumes
// `game` and `player` (none for an empty drive 2).
Cpu entry_cpu(const prodos::Bytes& system);
prodos::Mli entry_mli(prodos::Volume game, std::optional<prodos::Volume> player);

// Returns an empty player disk, as GEN's formatter makes it.
prodos::Volume blank_player_disk();

}  // namespace c6502::sim::ultima1
