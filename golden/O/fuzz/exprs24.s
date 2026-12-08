SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v3	EQU	$27
v2	EQU	$28
__local_check__fail_1	EQU	$81
__local_check__fail_0	EQU	$82
__local_check__r	EQU	$83
__local_check__0	EQU	$84
__local_check__1	EQU	$85
__local_check__2	EQU	$86
__local_check__3	EQU	$87
__local_check__4	EQU	$88

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$0F weight=6
; zp v3 size=1 at=auto def=true init=$0C weight=5
; zp v2 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

main:
   SUBROUTINE

check:
   SUBROUTINE

   LDA   v0
   AND   v2
   STA   __local_check__4
   LDA   v5
   ORA   v0
   TAY
   LDA   v5+1
   ORA   v0+1
   TAX
   TYA
   CLC
   SBC   __local_check__4
   TXA
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@0
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@0:
   STA   __local_check__fail_1
   LDA   v1
   CMP   #$0F
   BEQ   .if_end@1
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@1:
   LDA   v3
   CMP   #$0C
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   v3
   BMI   .sx_neg@0
.vthread@0:
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__2
   LDA   v3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   TAY
   LDA   v3
   CMP   v2
   TYA
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   v3
   ADC   #$00
   BCC   .carry_inc@0
   INC   __local_check__2
.carry_inc@0:
   CMP   v2
   LDA   __local_check__2
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@4
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@4:
   LDA   v5
   ORA   v5+1
   BEQ   .lnot_true@6
   LDA   #$00
   BEQ   .lnot_end@7
.lnot_true@6:
   LDA   #$01
.lnot_end@7:
   SEC
   SBC   v1
   STA   __local_check__0
   LDA   #$00
   SBC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   __local_check__0
   CMP   #$F2
   BEQ   .if_end@5
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@5:
   LDA   v1
   CMP   #$0F
   BEQ   .vthread@1
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
   LDA   v1
.vthread@1:
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   mul32
   LDA   HARGS+8
   STA   __local_check__3
   LDA   HARGS+9
   STA   __local_check__2
   LDA   HARGS+10
   STA   __local_check__1
   LDA   HARGS+11
   STA   __local_check__0
   LDA   #$01
   AND   v1
   STA   __local_check__r
   LDA   v3
   SEC
   SBC   v3
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   HARGS
   LDA   __local_check__r
   STA   HARGS+1
   JSR   udivmod8
   LDA   __local_check__0
   BNE   .if_end@7
   LDA   __local_check__1
   BNE   .if_end@7
   LDA   __local_check__2
   BNE   .if_end@7
   LDA   __local_check__3
   CMP   HARGS+3
   BNE   .if_end@7
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@7:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

v0:
   DC.L  $00000001

v4:
   DC.L  $488B09AC

v5:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v2
   LDA   #$0F
   STA   v1
   LDA   #$0C
   STA   v3
   RTS
