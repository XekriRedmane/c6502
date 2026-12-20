/*
    Links the whole game, every ProDOS file of the original's /U1
    volume from one link, so that every program calls the one copy of
    STUPH, the engine, the file library, and the runtime's helpers, and
    the linker lays out zero page for all of them at once. Each file is
    written from the link with `c6502cpp objcopy` and the output
    sections the README's "Building" lists for it.

    The files load over one another, and the OVERLAYs give which are in
    memory together.

      system     U1.SYSTEM's launcher at $2000, which runs until
                 MAKE.INDATA loads over it, and the page-one helpers at
                 $0100 that the launcher copies out of its file and that
                 only the launcher calls.
      intro      U1.INTRO at $0800, and inside it MAKE.INDATA from $1E00,
                 which U1.INTRO runs and which returns to it. MAKE.INDATA
                 is a member of an OVERLAY of its own, since U1.INTRO
                 calls it through the file library's JMP at $B700, a call
                 that the linker's call graph doesn't show.
      game       STUPH at $0800-$1FFF and MI.U1 from $7000, and inside it
                 the startup code at $8956 and the seven overlays that
                 replace it there, one at a time.

    The file library at $B700, which the launcher copies out of
    U1.SYSTEM's file, stays in memory from then on, and so do the
    runtime's helpers, __zp_init, and __spill.

    Each region is the span the original's file has there, and what
    doesn't fit in it goes in the region over, at $D000-$FFEF, where
    ProDOS sits, so that the game can't run on a real machine until over
    is empty. The members of an OVERLAY start their parts of over at
    one address, so the members share over as they share their other
    addresses. The parts in over are these.

      U1.SYSTEM    launch_intro (59 bytes, with the error message after
                   its JSR to print_inline, in .text.page1.over), since
                   the page-one helpers are 14 bytes too long for page1
                   with it.
      U1.INTRO     intro_actors.o's code, since intro is too small for
                   the program by 279 bytes.
      MAKE.INDATA  the decoder and the logo's unpacker, which belong in
                   mi_image between $4000 and $5FFF (makeindata.c), since
                   mi_image is 329 bytes too small for the art and them.
      MI.U1        engine_modes.o's data, the skull and the disk names,
                   since engine is 152 bytes too small for the engine.
      OUT          out_world.o, since out is 599 bytes too small without
                   it.

    STUPH, TWN, CAS, DNG, SPA, GEN, and TM fit their regions.

    Each member that sets zero page or has a NOLOAD section calls the
    routine that the linker writes for it, `__init_` and the member's
    name, where the member starts (docs/linker_scripts.md, "Overlays").
    The routines of game and of GEN go in engine, which has room for
    them. Game's routine and hook_reset(), which calls it, would put
    the startup code past the end of boot, and GEN's routine would put
    GEN 27 bytes past the end of gen.

    The runtime's helpers, __zp_init, and __spill go in over after every
    member's part, in .rest. __zp_init exists because .mlib has a load
    address, and nothing calls it, since the launcher copies the file
    library itself.

    Fixed addresses that the code relies on:

    - sys_entry, the JMP at $2000 that ProDOS runs, and the system file
      header at $2003, where ProDOS and program selectors read it.
    - intro_cold at $0800 and mi_build at $1E00, where the file
      library's BRUN enters U1.INTRO and MAKE.INDATA.
    - MAKE.INDATA's art at $2000, which mi_build copies to $6000 before
      page 1 is written, and the title stream and the logo after it,
      which are read after page 1 is written and before page 2 is
      cleared, so they lie between $4000 and $5FFF.
    - STUPH's font at $0800, map tiles at $0C00, scanline tables at
      $1200, plot()'s column tables at $1380, its code stubs at $1583
      in place of the original's vector table, and its interrupt handler
      at $1594, the address its INT_PARM gives ProDOS.
    - miu1_entry at $7000, which jumps to $8956, and engine_modes.c's
      QUIT_STUB at $7003, where quit_jump is declared.
    - The startup code, bootstrap(), at $8956, and each overlay's entry
      there too, where engine.h declares overlay_entry.
    - The file library's JMP mlib_jmp at $B700, where mlib.h declares
      mlib_jmp_run.

    DNG's map, DNG_MAP, is at $B099, just past dng, and SPA's sector
    grid and shape buffer lie past spa, where the original keeps them.
*/
MEMORY
{
    file (rwx) : ORIGIN = 0x2000, LENGTH = 0x0692
    page1 (rwx) : ORIGIN = 0x0100, LENGTH = 0x016F - 0x0100
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
    intro (rwx) : ORIGIN = 0x0800, LENGTH = 0x11A5 - 0x0800
    mi_low (rwx) : ORIGIN = 0x1E00, LENGTH = 0x2000 - 0x1E00
    mi_image (rwx) : ORIGIN = 0x2000, LENGTH = 0x5435 - 0x2000
    stuph (rwx) : ORIGIN = 0x1594, LENGTH = 0x2000 - 0x1594
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
    boot (rwx) : ORIGIN = 0x8956, LENGTH = 0x89BD - 0x8956
    out (rwx) : ORIGIN = 0x8956, LENGTH = 0x9DC4 - 0x8956
    twn (rwx) : ORIGIN = 0x8956, LENGTH = 0xAA63 - 0x8956
    cas (rwx) : ORIGIN = 0x8956, LENGTH = 0x9EEA - 0x8956
    dng (rwx) : ORIGIN = 0x8956, LENGTH = 0xB099 - 0x8956
    spa (rwx) : ORIGIN = 0x8956, LENGTH = 0xB020 - 0x8956
    gen (rwx) : ORIGIN = 0x8956, LENGTH = 0xAC3A - 0x8956
    tm (rwx) : ORIGIN = 0x8956, LENGTH = 0xA911 - 0x8956
    over (rwx) : ORIGIN = 0xD000, LENGTH = 0xFFF0 - 0xD000
}

SECTIONS
{
    OVERLAY
    {
        system
        {
            .sys_entry 0x2000 : { system_launcher.o(.sys_entry) } > file
            .sys_header 0x2003 : { system_launcher.o(.sys_header) } > file
            .launcher : { system_launcher.o(.text .rodata .data .bss) } > file
            .page1 0x0100 : { system_launcher.o(.text.page1) } > page1 AT> file
            .page1_over : { system_launcher.o(.text.page1.over) } > over
        }

        intro
        {
            .intro_entry 0x0800 : { intro_show.o(.entry) } > intro
            .intro : {
                intro_show.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                intro_actors.o(.rodata .rodata.* .data .data.* .bss .bss.*)
            } > intro
            .intro_over : { intro_actors.o(.text .text.*) } > over

            OVERLAY
            {
                makeindata
                {
                    .mi_entry 0x1E00 : { makeindata.o(.entry) } > mi_low
                    .mi_art : { makeindata_art.o(.rodata.art) } > mi_image
                    .mi_high : {
                        makeindata_art.o(.rodata.title)
                        makeindata_logo.o(.rodata .rodata.* .data .data.* .bss .bss.*)
                    } > mi_image
                    .mi_over : {
                        makeindata.o(.text.high)
                        makeindata_logo.o(.text .text.*)
                    } > over
                    .mi_low : {
                        makeindata*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                    } > mi_low
                }
            }
        }

        game
        {
            .font_bank 0x0800 : { stuph_banks.o(.font_bank) }
            .tile_bank 0x0C00 : { stuph_banks.o(.tile_bank) }
            .hgr_rows 0x1200 : { stuph_banks.o(.hgr_rows) }
            .plot_tables 0x1380 : { stuph_banks.o(.plot_tables) }
            .code_stubs 0x1583 : { stuph_machine.o(.code_stubs) }
            .int_handler 0x1594 : { stuph_machine.o(.int_handler) } > stuph
            .stuph : {
                stuph_banks.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                stuph_machine.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                stuph_draw.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                stuph_input.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
            } > stuph

            .miu1_entry 0x7000 : { engine_boot.o(.miu1_entry) }
            .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }
            .engine : {
                engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
                engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                engine_boot.o(.rodata .rodata.* .text.hook_reset .text.__init_game)
                gen_main.o(.text.__init_gen)
            } > engine
            .engine_over : { engine_modes.o(.rodata .rodata.*) } > over

            OVERLAY
            {
                boot
                {
                    .bootstrap 0x8956 : {
                        engine_boot.o(.bootstrap .text .text.* .data .data.* .bss .bss.*)
                    } > boot
                }

                out
                {
                    .out_entry 0x8956 : { out_main.o(.entry) } > out
                    .out_over : {
                        out_world.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
                    } > over
                    .out : { out_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > out
                }

                twn
                {
                    .twn_entry 0x8956 : { twn_main.o(.entry) } > twn
                    .twn : { twn_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > twn
                }

                cas
                {
                    .cas_entry 0x8956 : { cas_main.o(.entry) } > cas
                    .cas : { cas_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > cas
                }

                dng
                {
                    .dng_entry 0x8956 : { dng_main.o(.entry) } > dng
                    .dng : { dng_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > dng
                }

                spa
                {
                    .spa_entry 0x8956 : { spa_main.o(.entry) } > spa
                    .spa : { spa_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > spa
                }

                gen
                {
                    .gen_entry 0x8956 : { gen_main.o(.entry) } > gen
                    .gen : { gen_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > gen
                }

                tm
                {
                    .tm_entry 0x8956 : { tm_main.o(.entry) } > tm
                    .tm : { tm_*.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > tm
                }
            }
        }
    }

    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib AT> file
    .rest : { *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > over
}
