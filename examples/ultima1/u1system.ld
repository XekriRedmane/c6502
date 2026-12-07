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
    and .text.page1.over, run at $0100, and the file library,
    system_mlib.o and prodos_mli.o, runs at $B700. Each is loaded in
    the file after what comes before it, and the launcher copies each
    from its load address (__page1_load, __mlib_load) to its run
    address (__page1_start, __mlib_start) with MON_MOVE. The library's
    section .mlib_jmp is at $B700, where mlib.h declares mlib_jmp_run.

    Each region is the original's span. The original's file is $0692
    bytes long, its helpers run at $0100-$016E, below the 6502's stack,
    and its library fills $B700-$BAFF, below its file buffer at $BB00.
    What doesn't fit goes in the region over, at $D000-$FFEF, where
    ProDOS sits, so that the program can't run until over is empty.
    over holds 180 bytes. launch_intro (61 bytes, with the error
    message after its JSR to print_inline, in .text.page1.over) is
    there because the helpers are 13 bytes too long for page1 with it.
    What the script doesn't name, which is the linker's __zp_init (119
    bytes), is there because the file would be 39 bytes too long with
    it. The linker writes __zp_init because .page1 and .mlib have load
    addresses, and nothing calls it, since the launcher copies them
    itself.
*/
MEMORY
{
    file (rwx) : ORIGIN = 0x2000, LENGTH = 0x0692
    page1 (rwx) : ORIGIN = 0x0100, LENGTH = 0x016F - 0x0100
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
    over (rwx) : ORIGIN = 0xD000, LENGTH = 0xFFF0 - 0xD000
}

SECTIONS
{
    .sys_entry 0x2000 : { system_launcher.o(.sys_entry) } > file
    .sys_header 0x2003 : { system_launcher.o(.sys_header) } > file
    .launcher : {
        system_launcher.o(.text .rodata .data .bss)
    } > file
    .page1 0x0100 : {
        system_launcher.o(.text.page1)
    } > page1 AT> file
    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib AT> file
    .over 0xD000 : {
        system_launcher.o(.text.page1.over)
        *(.text .rodata .data .bss)
    } > over
}
