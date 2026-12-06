SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v0	EQU	$26
v1	EQU	$27
v3	EQU	$28
__local_check__fail_1	EQU	$81
__local_check__fail_0	EQU	$82
__local_check__r	EQU	$83
__local_check__0	EQU	$84
__local_check__1	EQU	$85
__local_check__2	EQU	$86
__local_check__3	EQU	$87
__local_check__4	EQU	$88
__local_check__5	EQU	$89
__local_check__6	EQU	$8A
__local_check__7	EQU	$8B
__local_check__8	EQU	$8C
__local_check__9	EQU	$8D
__local_check__10	EQU	$8E
__local_check__11	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__15,__local_check__16 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v2 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v0 size=1 at=auto def=true init=$01 weight=5
; zp v1 size=1 at=auto def=true init=$FF weight=5
; zp v3 size=1 at=auto def=true init=$80 weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

check:
   SUBROUTINE

   LDA   v3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__0
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_check__r
   LDA   v1
   BNE   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   __local_check__fail_1
   LDA   #$00
   BPL   .sx_done@7
   LDA   #$FF
.sx_done@7:
   STA   HARGS+6
   STA   HARGS+7
   LDA   v3
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __local_check__r
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__fail_1
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   HARGS+8
   CMP   #$80
   BNE   .lb_skip@0
   JMP   .check@asm_ssa_split@0
.lb_skip@0:
.jcmp_skip@8:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@0:
   LDA   v1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_check__4
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   AND   #$1F
   STA   __local_check__r
   LDA   __local_check__4
   EOR   #$01
   ORA   v1
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r
   BEQ   .lnot_true@13
   LDA   #$00
   BEQ   .lnot_end@14
.lnot_true@13:
   LDA   #$01
.lnot_end@14:
   STA   HARGS+4
   JSR   check@run0
   JSR   asl32
   LDA   HARGS+8
   BNE   .jcmp_skip@15
   LDA   HARGS+7
   BNE   .jcmp_skip@15
   LDA   HARGS+6
   BNE   .jcmp_skip@15
   LDA   HARGS+5
   CMP   #$0C
   BEQ   .if_end@1
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@1:
   LDA   v0
   CMP   #$01
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   v0
   BMI   .sx_neg@16
.vthread@0:
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__1
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v0
   EOR   v2
   STA   HARGS+4
   LDA   __local_check__1
   EOR   v2+1
   STA   HARGS+5
   LDA   __local_check__0
   EOR   v2+2
   STA   HARGS+6
   LDA   __local_check__r
   EOR   v2+3
   STA   HARGS+7
   JSR   check@run0
   JSR   mul32
   LDA   v3
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_check__1
   LDA   v0
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__r
   LDA   v3
   AND   v0
   STA   __local_check__5
   LDA   __local_check__1
   AND   __local_check__r
   STA   __local_check__4
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   STA   __local_check__r
   LDA   #$00
   CMP   __local_check__r
   BNE   .cmp_true@26
   CMP   __local_check__0
   BNE   .cmp_true@26
   CMP   __local_check__1
   BNE   .cmp_true@26
   CMP   __local_check__2
   BNE   .cmp_true@26
   CMP   __local_check__3
   BNE   .cmp_true@26
   CMP   __local_check__4
   BNE   .cmp_true@26
   LDA   #$07
   CMP   __local_check__5
   BNE   .cmp_true@26
   LDA   #$00
   BEQ   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   STA   __local_check__1
   LDA   #$00
   BPL   .sx_done@30
   LDA   #$FF
.sx_done@30:
   STA   __local_check__0
   STA   __local_check__r
   LDA   HARGS+11
   CMP   __local_check__r
   BNE   .if_end@3
   LDA   HARGS+10
   CMP   __local_check__0
   BNE   .if_end@3
   LDA   HARGS+9
   BNE   .if_end@3
   LDA   HARGS+8
   CMP   __local_check__1
   BNE   .if_end@3
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@3:
   LDA   v0
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_check__4
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_check__3
   STA   __local_check__r
   STA   __local_check__2
   STA   __local_check__1
   AND   #$1F
   STA   __local_check__0
   LDA   __local_check__r
   CLC
   ADC   #$80
   STA   __local_check__r
   BCC   .carry_inc@0
   INC   __local_check__2
   BNE   .carry_inc@0
   INC   __local_check__1
   BNE   .carry_inc@0
   INC   __local_check__0
.carry_inc@0:
   LDA   __local_check__4
   STA   __local_check__11
   LDA   __local_check__3
   STA   __local_check__10
   LDA   __local_check__r
   STA   __local_check__9
   LDA   __local_check__2
   STA   __local_check__8
   LDA   __local_check__1
   STA   __local_check__7
   LDA   __local_check__0
   AND   #$1F
   STA   __local_check__6
   LDA   #$00
   BPL   .sx_done@36
   LDA   #$FF
.sx_done@36:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   AND   #$1F
   STA   __local_check__r
   LDA   __local_check__6
   CMP   __local_check__r
   BNE   .thread@0
   LDA   __local_check__7
   CMP   __local_check__0
   BNE   .thread@0
   LDA   __local_check__8
   CMP   __local_check__1
   BNE   .thread@0
   LDA   __local_check__9
   CMP   __local_check__2
   BNE   .thread@0
   LDA   __local_check__10
   CMP   __local_check__3
   BNE   .thread@0
   LDA   __local_check__11
   BNE   .thread@0
   LDA   v0
   CMP   v1
   BEQ   .cmp_true@37
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@38
.cmp_true@37:
   LDA   #$01
.cmp_end@38:
   EOR   #$FF
   STA   __local_check__0
   LDA   #$00
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@40
   LDA   __local_check__0
   CMP   #$FF
   BEQ   .if_end@4
.jcmp_skip@40:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@4:
   LDA   #$00
   BPL   .sx_done@42
   LDA   #$FF
.sx_done@42:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v5
   SEC
   SBC   v4
   STA   __local_check__6
   LDA   v5+1
   SBC   #$00
   STA   __local_check__5
   LDA   v5+2
   SBC   __local_check__0
   STA   __local_check__4
   LDA   v5+3
   SBC   __local_check__r
   STA   __local_check__3
   LDA   v5
   STA   HARGS
   LDA   v5+1
   STA   HARGS+1
   LDA   v5+2
   STA   HARGS+2
   LDA   v5+3
   STA   HARGS+3
   LDA   v0
   STA   HARGS+4
   JSR   lsr32
   LDA   __local_check__6
   SEC
   SBC   HARGS+5
   LDA   __local_check__5
   SBC   HARGS+6
   LDA   __local_check__4
   SBC   HARGS+7
   LDA   __local_check__3
   SBC   HARGS+8
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   v1
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   __local_check__1
   LDA   v3
   BMI   .sx_neg@47
   LDA   #$00
   BEQ   .sx_done@48
.sx_neg@47:
   LDA   #$FF
.sx_done@48:
   STA   __local_check__r
   LDA   v1
   ORA   v3
   STA   __local_check__0
   LDA   __local_check__1
   ORA   __local_check__r
   STA   __local_check__r
   LDA   __local_check__0
   SEC
   SBC   v4
   LDA   __local_check__r
   SBC   #$00
   BVC   .cmp_novf@49
   EOR   #$80
.cmp_novf@49:
   ASL
   LDA   #$00
   ROL
   AND   __local_check__4
   STA   __local_check__0
   LDA   #$00
   BNE   .jcmp_skip@50
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@6
.jcmp_skip@50:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@6:
   LDA   v1
   CMP   #$FF
   BEQ   .if_end@7
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@7:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS
.check@asm_ssa_split@0:
   LDA   #$00
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   JMP   .if_end@0

check@run0:
   SUBROUTINE

   LDA   v2
   STA   HARGS
   LDA   v2+1
   STA   HARGS+1
   LDA   v2+2
   STA   HARGS+2
   LDA   v2+3
   STA   HARGS+3
   RTS

main:
   SUBROUTINE

   JMP   check

v2:
   DC.L  $0000000C

v4:
   DS.B  1

v5:
   DC.L  $00000006

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v0
   LDA   #$FF
   STA   v1
   LDA   #$80
   STA   v3
   RTS
