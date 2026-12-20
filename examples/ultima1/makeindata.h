/*
    makeindata.h -- what the units of MAKE.INDATA share, which is the
    memory it builds the title screens and the intro's artwork in, and
    the artwork and packed castle picture it carries.

    U1.INTRO's INTRO_COLD runs MAKE.INDATA once, before the title
    sequence. The resident library (STUPH) isn't loaded yet, so
    MAKE.INDATA includes only apple2.h.
*/
#ifndef ULTIMA1_MAKEINDATA_H
#define ULTIMA1_MAKEINDATA_H

#include <stdint.h>

#include "apple2.h"

/* Hi-res page 1, which gets the castle picture, and page 2, which gets
 * the publisher's logo and is shown. */
extern uint8_t HGR1 [[c6502::address(0x2000)]][0x2000];
extern uint8_t HGR2 [[c6502::address(0x4000)]][0x2000];
/* Where mi_build copies U1.INTRO's artwork, which intro.h lays out. */
extern uint8_t ART_BASE [[c6502::address(0x6000)]][0x2600];
/* Where mi_payload unpacks the logo, as a hi-res page in the screen's
 * layout, for mi_fizzle to dissolve onto page 2. */
extern uint8_t LOGO_BUF [[c6502::address(0x9600)]][0x2000];

/* The intro's artwork, which mi_build copies to ART_BASE. */
extern const uint8_t MI_ART_IMAGE[8751];
/* The packed castle picture that mi_decomp unpacks onto page 1. Its
 * first two bytes are the markers A and B that makeindata.c describes. */
extern const uint8_t MI_TITLE_STREAM[2633];

/* Unpacks the logo into LOGO_BUF (makeindata_logo.c). */
void mi_payload(void);

/* Sets MAKE.INDATA's zero-page variables to their initial values, which
 * the original's get when its file loads. The linker writes it for the
 * OVERLAY member makeindata of ultima1.ld (docs/linker_scripts.md,
 * "Overlays"), and mi_build() calls it first. */
void __init_makeindata(void);

#endif
