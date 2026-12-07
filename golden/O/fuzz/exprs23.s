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
__local_check__5	EQU	$89
__local_check__6	EQU	$8A

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$FF weight=7
; zp v4 size=1 at=auto def=true init=$FF weight=4
; zp v0 size=2 at=auto def=true init=$76,$E4 weight=7
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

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
   STA   __local_check__fail_0
   LDA   v2
   LSR
   LDA   #$00
   ROR
   STA   __local_check__fail_1
   LDA   __local_check__fail_0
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
   LDA   #$00
   SBC   #$00
   BVC   .jcmp_novf@18
   EOR   #$80
.jcmp_novf@18:
   BMI   .if_end@2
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
   BEQ   .shift_done@20
.shift_loop@19:
   ASL   __local_check__r
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@19
.shift_done@20:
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
   BEQ   .cmp_true@21
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   EOR   v0
   STA   __local_check__0
   LDA   #$00
   EOR   v0+1
   CMP   #$E4
   BNE   .jcmp_skip@24
   LDA   __local_check__0
   CMP   #$76
   BEQ   .if_end@7
.jcmp_skip@24:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@7:
   LDA   v4
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_check__1
   LDA   v1
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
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
   BVC   .cmp_novf@29
   EOR   #$80
.cmp_novf@29:
   JSR   check@run0
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   HARGS+1
   LDA   v4
   STA   HARGS
   LDA   #$DC
   STA   HARGS+2
   LDA   #$74
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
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
   SBC   #$00
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   JSR   check@run0
   STA   __local_check__r
   LDA   #$00
   BNE   .jcmp_skip@35
   LDA   __local_check__r
   CMP   #$01
   BEQ   .if_end@8
.jcmp_skip@35:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@8:
   LDA   v1
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_check__1
   BMI   .sx_neg@38
   LDA   #$00
   BEQ   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v1
   CMP   v3
   LDA   __local_check__1
   SBC   v3+1
   LDA   __local_check__0
   SBC   v3+2
   LDA   __local_check__r
   SBC   v3+3
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   #$00
   BPL   .sx_done@41
   LDA   #$FF
.sx_done@41:
   CMP   v3+3
   BNE   .cmp_true@42
   CMP   v3+2
   BNE   .cmp_true@42
   LDA   #$00
   CMP   v3+1
   BNE   .cmp_true@42
   LDA   __local_check__1
   CMP   v3
   BNE   .cmp_true@42
   LDA   #$00
   BEQ   .cmp_end@43
.cmp_true@42:
   LDA   #$01
.cmp_end@43:
   STA   __local_check__6
   LDA   v1
   SEC
   SBC   v5
   BVC   .cmp_novf@45
   EOR   #$80
.cmp_novf@45:
   JSR   check@run0
   STA   __local_check__5
   LDA   #$00
   BPL   .sx_done@47
   LDA   #$FF
.sx_done@47:
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@48
   LDA   #$00
   BEQ   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   STA   __local_check__1
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   __local_check__0
   STA   __local_check__r
   LDA   #$00
   AND   v4
   STA   __local_check__2
   LDA   #$80
   AND   __local_check__1
   STA   __local_check__1
   LDA   #$00
   AND   __local_check__0
   STA   __local_check__0
   LDA   #$00
   AND   __local_check__r
   STA   __local_check__r
   LDA   __local_check__3
   CMP   __local_check__r
   BNE   .thread@3
   CMP   __local_check__0
   BNE   .thread@3
   LDA   #$00
   CMP   __local_check__1
   BNE   .cmp_end@53
   LDA   __local_check__5
   CMP   __local_check__2
   BEQ   .cmp_true@52
.thread@3:
   LDA   #$00
   BEQ   .cmp_end@53
.cmp_true@52:
   LDA   #$01
.cmp_end@53:
   ORA   __local_check__6
   STA   __local_check__0
   LDA   #$00
   BNE   .jcmp_skip@55
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@9
.jcmp_skip@55:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@9:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

main:
   SUBROUTINE

   JMP   check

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
