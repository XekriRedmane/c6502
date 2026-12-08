SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v4	EQU	$27
v0	EQU	$28
__local_check__fail_1	EQU	$81
__local_check__fail_0	EQU	$82
__local_check__r	EQU	$83
__local_check__0	EQU	$84
__local_check__1	EQU	$85
__local_check__2	EQU	$86
__local_check__3	EQU	$87
__local_check__4	EQU	$88

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$FF weight=7
; zp v4 size=1 at=auto def=true init=$FF weight=4
; zp v0 size=2 at=auto def=true init=$76,$E4 weight=7
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

main:
   SUBROUTINE

check:
   SUBROUTINE

   LDA   v4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__fail_1
   LDA   v2
   ORA   v4
   STA   __local_check__r
   LDA   v2+1
   ORA   __local_check__fail_1
   TAY
   LDA   v2
   LSR
   LDA   #$00
   ROR
   STA   __local_check__fail_1
   TYA
   CMP   __local_check__fail_1
   BNE   .vthread@0
   LDA   __local_check__r
   BEQ   .check@ssa_block@1
.vthread@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@0
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@0:
   STA   __local_check__fail_1
   LDA   v0
   STA   HARGS+2
   LDA   #$07
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   v0+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   #$01
   AND   v3
   STA   __local_check__r
   LDA   HARGS+4
   EOR   __local_check__r
   CMP   #$01
   BEQ   .if_end@1
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@1:
   LDA   v1
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_check__r
   LDA   #$FF
   SEC
   SBC   v1
   STA   __local_check__2
   LDA   #$FF
   SBC   __local_check__r
   STA   __local_check__1
   LDA   v1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__r
   LDA   __local_check__1
   CMP   __local_check__r
   BNE   .thread@0
   LDA   __local_check__2
   CMP   v1
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __local_check__2
   LDA   v1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__0
   LDA   v0+1
   CMP   v0+1
   BNE   .thread@1
   LDA   v0
   CMP   v0
   BEQ   .cmp_true@14
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@15
.cmp_true@14:
   LDA   #$01
.cmp_end@15:
   STA   __local_check__r
   LDA   v1
   CMP   __local_check__r
   LDA   __local_check__0
   SBC   #$00
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__r
   LDA   __local_check__2
   CMP   __local_check__r
   BCC   .if_end@2
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@2:
   LDA   v1
   CMP   #$FF
   BEQ   .if_end@3
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@3:
   LDA   v0
   CLC
   ADC   #$FF
   STA   __local_check__2
   LDA   v0+1
   ADC   #$FF
   STA   __local_check__1
   LDA   v2
   STA   __local_check__r
   LDA   v2+1
   STA   __local_check__0
   LDX   v2
   BEQ   .shift_done@19
.shift_loop@18:
   ASL   __local_check__r
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@18
.shift_done@19:
   LDA   __local_check__r
   CLC
   SBC   __local_check__2
   LDA   __local_check__0
   SBC   __local_check__1
   BCC   .if_end@6
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@6:
   LDA   v0
   STA   HARGS
   LDA   v0+1
   STA   HARGS+1
   LDA   v2
   STA   HARGS+2
   LDA   v2+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+7
   CMP   v0+1
   BNE   .thread@2
   LDA   HARGS+6
   CMP   v0
   BEQ   .cmp_true@20
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   EOR   v0
   STA   __local_check__0
   LDA   #$00
   EOR   v0+1
   CMP   #$E4
   BNE   .jcmp_skip@23
   LDA   __local_check__0
   CMP   #$76
   BEQ   .if_end@7
.jcmp_skip@23:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@7:
   LDA   v4
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__1
   LDA   v1
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_check__r
   SEC
   LDA   #$00
   SBC   v1
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__r
   STA   __local_check__r
   LDA   v4
   CMP   __local_check__0
   LDA   __local_check__1
   SBC   __local_check__r
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   HARGS+1
   LDA   v4
   STA   HARGS
   LDA   #$DC
   STA   HARGS+2
   LDA   #$74
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v3
   CLC
   SBC   HARGS+6
   LDA   v3+1
   SBC   HARGS+7
   LDA   v3+2
   SBC   __local_check__0
   LDA   v3+3
   SBC   __local_check__r
   LDA   #$00
   ROL
   CMP   __local_check__3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@8
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@8:
   LDA   v1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_check__1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   TAY
   TAX
   LDA   v1
   CMP   v3
   LDA   __local_check__1
   SBC   v3+1
   TYA
   SBC   v3+2
   TXA
   SBC   v3+3
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   v1
   SEC
   SBC   v5
   BVC   .cmp_novf@37
   EOR   #$80
.cmp_novf@37:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@38
   LDA   #$00
   BEQ   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   STA   __local_check__r
   LDA   #$00
   AND   v4
   STA   __local_check__1
   LDA   #$80
   AND   __local_check__r
   STA   __local_check__r
   LDA   #$00
   CMP   v3+3
   BNE   .cmp_true@42
   CMP   v3+2
   BNE   .cmp_true@42
   CMP   v3+1
   BNE   .cmp_true@42
   LDA   __local_check__4
   CMP   v3
   BNE   .cmp_true@42
   LDA   #$00
   BEQ   .cmp_end@43
.cmp_true@42:
   LDA   #$01
.cmp_end@43:
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__r
   BNE   .cmp_end@46
   LDA   __local_check__3
   CMP   __local_check__1
   BEQ   .cmp_true@45
   LDA   #$00
   BEQ   .cmp_end@46
.cmp_true@45:
   LDA   #$01
.cmp_end@46:
   ORA   __local_check__0
   CMP   #$01
   BEQ   .if_end@9
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@9:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

v2:
   DC.W  $0005

v3:
   DC.L  $FFFFFFFF

v5:
   DS.B  1

__zp_init:
   SUBROUTINE

   LDA   #$76
   STA   v0
   LDA   #$E4
   STA   v0+1
   LDA   #$FF
   STA   v1
   STA   v4
   RTS
