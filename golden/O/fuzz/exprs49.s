SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v2	EQU	$28
v5	EQU	$29
__local_check__fail	EQU	$81
__local_check__0	EQU	$82
__local_check__1	EQU	$83
__local_check__2	EQU	$84
__local_check__3	EQU	$85
__local_check__6	EQU	$88
__local_check__7	EQU	$89

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=2 at=auto def=true init=$00,$00 weight=7
; zp v2 size=1 at=auto def=true init=$00 weight=3
; zp v5 size=1 at=auto def=true init=$01 weight=3
; runtime hargs_size=32 hargs_need=2
; @zp-link-meta-end

check:
   SUBROUTINE

   LDA   v3
   ORA   v3+1
   BNE   .or_true@0
   LDA   v5
   BNE   .or_true@0
   LDA   #$00
   BEQ   .or_end@1
.or_true@0:
   LDA   #$01
.or_end@1:
   LDY   #$33
   STY   HARGS
   JSR   umul8x8
   STA   __local_check__2
   LDA   v3
   AND   v3
   TAX
   LDA   #$00
   STA   __local_check__fail
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@1
.shift_loop@0:
   ASL   __local_check__fail
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   LDA   __local_check__2
   CMP   __local_check__0
   BEQ   .check@asm_ssa_block@2
.xjump@0:
   LDA   #$00
   BEQ   .if_end@2
.check@asm_ssa_block@2:
   LDA   HARGS+1
   CMP   __local_check__fail
   BNE   .xjump@0
   LDA   #$01
.if_end@2:
   STA   __local_check__fail
   LDY   #$00
   LDA   v2
   STA   __local_check__0
   BMI   .sx_neg@2
   TYA
   JMP   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_check__1
   LDA   v1+1
   BMI   .sx_neg@4
   TYA
   JMP   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_check__7
   CLC
   ADC   #$80
   STA   __local_check__6
   LDA   v3+1
   BMI   .sx_neg@6
   TYA
   JMP   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__3
   STA   __local_check__2
   LDA   __local_check__6
   CMP   __local_check__2
   BNE   .thread@0
   LDA   __local_check__7
   CMP   __local_check__3
   BNE   .thread@0
   LDA   v1+1
   CMP   v3+1
   BNE   .thread@0
   LDA   v1
   CMP   v3
   BEQ   .cmp_true@8
.thread@0:
   TYA
   JMP   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   TAX
   BEQ   .shift_done@12
.shift_loop@11:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@11
.shift_done@12:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@3
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@3:
   LDA   v0
   CMP   v0
   BNE   .cmp_true@13
   TYA
   JMP   .cmp_end@14
.cmp_true@13:
   LDA   #$01
.cmp_end@14:
   STA   __local_check__1
   LDA   v2
   BEQ   .lnot_true@15
   TYA
   JMP   .lnot_end@16
.lnot_true@15:
   LDA   #$01
.lnot_end@16:
   STA   __local_check__0
   LDA   __local_check__1
   EOR   __local_check__0
   STA   __local_check__0
   STY   __local_check__1
   LDA   v1
   SEC
   SBC   v3
   STA   __local_check__3
   LDA   v1+1
   SBC   v3+1
   ORA   __local_check__3
   BEQ   .and_false@4
   LDA   v3
   BEQ   .and_false@4
   LDX   #$01
   BNE   .and_end@5
.and_false@4:
   LDX   #$00
.and_end@5:
   BEQ   .shift_done@18
.shift_loop@17:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@17
.shift_done@18:
   LDA   __local_check__1
   BNE   .jcmp_skip@19
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@6
.jcmp_skip@19:
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@6:
   LDA   v5
   CMP   v1
   TYA
   SBC   v1+1
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   ASL
   TYA
   ROL
   CMP   v5
   TYA
   SBC   #$00
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   ASL
   TYA
   ROL
   STA   __local_check__0
   SEC
   TYA
   SBC   __local_check__0
   STA   __local_check__1
   TYA
   SBC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@22
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@7
.jcmp_skip@22:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@7:
   LDA   v3
   AND   v1
   STA   __local_check__1
   LDA   v3+1
   AND   v1+1
   STA   __local_check__0
   LDA   #$44
   CMP   __local_check__1
   TYA
   SBC   __local_check__0
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   TYA
   ROL
   STA   __local_check__2
   LDA   v2
   BMI   .sx_neg@24
   TYA
   JMP   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__0
   CPY   __local_check__0
   BNE   .jcmp_skip@26
   LDA   __local_check__2
   CMP   v2
   BEQ   .if_end@8
.jcmp_skip@26:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@8:
   TYA
   TAX
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   JMP   check

v0:
   DC.B  $58

v1:
   DC.W  $0001

v4:
   DC.B  $01

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v2
   STA   v3
   STA   v3+1
   LDA   #$01
   STA   v5
   RTS
