/*
    Places U1.SYSTEM as ProDOS loads and runs it. ProDOS loads the file
    at $2000 and jumps there. The file holds the launcher, which runs
    where it's loaded, then the page-one helpers, which the launcher
    copies to $0100, then the file library, which it copies to $B700.

    sys_entry, in system_launcher.o's section .sys_entry, is the JMP at
    $2000, and the system file header, in .sys_header, follows it at
    $2003, where ProDOS and program selectors read it. The
    launcher's code and data follow the header.

    The page-one helpers, in system_launcher.o's sections .text.page1
    and .rodata.page1, run at $0100, and the file library,
    system_mlib.o and prodos_mli.o, runs at $B700. Each is loaded in
    the file after what comes before it, and the launcher copies each
    from its load address (__page1_load, __mlib_load) to its run
    address (__page1_start, __mlib_start) with MON_MOVE. The library's
    section .mlib_jmp is at $B700, where system.h declares mlib_jmp_run.

    .rest takes what the script doesn't name, which is the linker's
    __zp_init. The linker writes it because .page1 and .mlib have load
    addresses, and nothing calls it, since the launcher copies them
    itself.

    The original's helpers run at $0100-$016E, below the 6502's stack,
    and its library fills $B700-$BAFF, below its file buffer at $BB00.
    The original's file is $0692 bytes long. The C doesn't fit in
    either span yet. The page-one helpers run 6 bytes past $016E. The
    file is $40 bytes longer than the original's, and $77 of its bytes
    are __zp_init, so the rest of the file is $37 bytes shorter than
    the original's.
*/
MEMORY
{
    file (rwx) : ORIGIN = 0x2000, LENGTH = 0x0692 + 0x40
    page1 (rwx) : ORIGIN = 0x0100, LENGTH = 0x016F - 0x0100 + 6
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
}

SECTIONS
{
    .sys_entry 0x2000 : { system_launcher.o(.sys_entry) } > file
    .sys_header 0x2003 : { system_launcher.o(.sys_header) } > file
    .launcher : {
        system_launcher.o(.text .rodata .data .bss)
    } > file
    .page1 0x0100 : {
        system_launcher.o(.text.page1 .rodata.page1)
    } > page1 AT> file
    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib AT> file
    .rest : { *(.text .rodata .data .bss) } > file
}
