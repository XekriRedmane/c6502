SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_f3__0	EQU	$80
__local_f4__0	EQU	$80
__zpabi_f0__p1_0	EQU	$80
__local_f3__1	EQU	$81
__local_f4__l0_3	EQU	$81
__zpabi_f0__p1_1	EQU	$81
__local_f3__2	EQU	$82
__local_f4__1	EQU	$82
__zpabi_f0__p1_2	EQU	$82
__local_f3__py	EQU	$83
__local_f4__l0_1	EQU	$83
__zpabi_f0__p1_3	EQU	$83
__local_f3__3	EQU	$84
__local_f4__l0_0	EQU	$84
__zpabi_f0__p2_0	EQU	$84
__local_f4__l0_4	EQU	$85
__zpabi_f0__p2_1	EQU	$85
__local_f3__5	EQU	$86
__local_f4__q	EQU	$86
__zpabi_f0__p2_2	EQU	$86
__local_f3__6	EQU	$87
__local_f4__ps_1	EQU	$87
__zpabi_f0__p2_3	EQU	$87
__local_f3__7	EQU	$88
__zpabi_f0__p2_4	EQU	$88
__local_f3__8	EQU	$89
__zpabi_f0__p2_5	EQU	$89
__local_f3__9	EQU	$8A
__local_main__0	EQU	$8A
__local_f3__10	EQU	$8B
__local_f3__11	EQU	$8C
__local_f4__6	EQU	$8C
__local_main__2	EQU	$8C
__local_f4__7	EQU	$8D
__local_main__3	EQU	$8D
__local_f4__8	EQU	$8E
__local_main__4	EQU	$8E
__local_f4__9	EQU	$8F
__local_main__5	EQU	$8F
__local_f4__10	EQU	$90
__local_f4__py	EQU	$91
__local_main__7	EQU	$91
__local_f0__0	EQU	$94
__local_f0__1	EQU	$95
__local_f0__2	EQU	$96
__local_f0__3	EQU	$97
__local_f0__p0_1	EQU	$98
__local_f0__p0_0	EQU	$99

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p2_4,__zpabi_f0__p2_5 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__p0_1,__local_f0__p0_0,__local_f0__4 indirect=false in_cycle=false param_regs=S,S,A,X,,,,,,,,,,
; def f3 params=__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__py,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__6,__local_f3__7,__local_f3__8,__local_f3__9,__local_f3__10,__local_f3__11 indirect=false in_cycle=false param_regs=A
; def f4 params=__zpabi_f4__ps_0,__zpabi_f4__ps_1,__zpabi_f4__py locals=__local_f4__0,__local_f4__l0_3,__local_f4__1,__local_f4__l0_1,__local_f4__l0_0,__local_f4__l0_4,__local_f4__q,__local_f4__ps_1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__8,__local_f4__9,__local_f4__10,__local_f4__py indirect=false in_cycle=false param_regs=S,S,A carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9 indirect=false in_cycle=false
; call main -> f0
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=21
; @zp-link-meta-end

f4:
   SUBROUTINE

   STA   __local_f4__py
   JSR   inline_str_arg
   STA   __local_f4__q
   STX   __local_f4__ps_1
   LDA   g0
   AND   #$07
   STA   HARGS+8
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   LDA   g0+4
   STA   HARGS+4
   LDA   g0+5
   STA   HARGS+5
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+6
   STA   HARGS+7
   JSR   asr64
   LDA   g0
   ORA   HARGS+9
   STA   __local_f4__l0_0
   LDA   g0+1
   ORA   HARGS+10
   STA   __local_f4__l0_1
   LDA   g0+2
   ORA   HARGS+11
   STA   __local_f4__1
   LDA   g0+3
   ORA   HARGS+12
   STA   __local_f4__l0_3
   LDA   g0+4
   ORA   HARGS+13
   AND   #$01
   LDX   __local_f4__l0_0
   STX   __local_f4__10
   LDX   __local_f4__l0_1
   STX   __local_f4__9
   LDX   __local_f4__1
   STX   __local_f4__8
   LDX   __local_f4__l0_3
   STX   __local_f4__7
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f4__6
   LDA   g0+4
   AND   #$01
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f4__l0_4
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   ORA   __local_f4__l0_4
   BEQ   .and_false@0
   LDA   #$01
   STA   __local_f4__l0_3
   JMP   .and_end@1
.and_false@0:
   LDA   #$00
   STA   __local_f4__l0_3
.and_end@1:
   LDA   g0
   ORA   __local_f4__l0_3
   ORA   g0+1
   BNE   .or_true@2
   LDA   #$00
   STA   __local_f4__l0_3
   JMP   .or_end@3
.or_true@2:
   LDA   #$01
   STA   __local_f4__l0_3
.or_end@3:
   LDA   __local_f4__py
   CLC
   ADC   __local_f4__l0_3
   STA   __local_f4__l0_0
   LDA   #$00
   ADC   #$00
   STA   __local_f4__l0_1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f4__1
   STA   __local_f4__l0_3
   STA   __local_f4__0
   LDA   __local_f4__10
   CLC
   ADC   __local_f4__l0_0
   STA   __local_f4__l0_0
   LDA   __local_f4__9
   ADC   __local_f4__l0_1
   STA   __local_f4__l0_1
   LDA   __local_f4__8
   ADC   __local_f4__1
   STA   __local_f4__1
   LDA   __local_f4__7
   ADC   __local_f4__l0_3
   STA   __local_f4__l0_3
   LDA   __local_f4__6
   ADC   __local_f4__0
   AND   #$01
   LDX   __local_f4__1
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f4__l0_4
   JMP   .loop@0_start
.f4@rot@0:
   LDA   __local_f4__l0_0
   CLC
   ADC   __local_f4__0
   BCC   .carry_inc@0
   INC   __local_f4__l0_1
   BNE   .carry_inc@0
   INX
   BNE   .carry_inc@0
   INC   __local_f4__l0_3
   BNE   .carry_inc@0
   INC   __local_f4__l0_4
.carry_inc@0:
   AND   #$FF
   STA   __local_f4__l0_0
   LDA   __local_f4__l0_4
   AND   #$01
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f4__l0_4
   INC   __local_f4__q
   BNE   .loop@0_start
   INC   __local_f4__ps_1
.loop@0_start:
   LDY   #$00
   LDA   (__local_f4__q),Y
   STA   __local_f4__0
   BNE   .f4@rot@0
   SEC
   LDA   #$00
   SBC   __local_f4__l0_0
   STA   __local_f4__l0_3
   LDA   #$00
   SBC   __local_f4__l0_1
   ORA   __local_f4__l0_3
   BEQ   .cmp_end@4
   LDA   #$01
.cmp_end@4:
   STA   __local_f4__0
   JSR   inline_str_ret
   LDA   __local_f4__0
   CMP   #$01
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__py
   LDA   g0
   EOR   g0
   STA   __local_f3__11
   LDA   g0+1
   EOR   g0+1
   STA   __local_f3__10
   LDA   g0+2
   EOR   g0+2
   STA   __local_f3__9
   LDA   g0+3
   EOR   g0+3
   STA   __local_f3__8
   LDA   __local_f3__11
   SEC
   SBC   g0
   LDA   __local_f3__10
   SBC   g0+1
   LDA   __local_f3__9
   SBC   g0+2
   LDA   __local_f3__8
   SBC   g0+3
   LDA   #$00
   SBC   g0+4
   LDA   #$00
   SBC   g0+5
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__7
   LDA   #$00
   BPL   .sx_done@7
   LDA   #$FF
.sx_done@7:
   STA   __local_f3__6
   STA   __local_f3__5
   LDA   #$00
   BPL   .sx_done@9
   LDA   #$FF
.sx_done@9:
   STA   __local_f3__2
   STA   __local_f3__1
   LDA   __local_f3__py
   CLC
   ADC   g0
   STA   __local_f3__3
   LDA   #$00
   ADC   g0+1
   STA   __local_f3__py
   LDA   __local_f3__2
   ADC   g0+2
   STA   __local_f3__2
   LDA   __local_f3__1
   ADC   g0+3
   STA   __local_f3__1
   LDA   __local_f3__11
   CLC
   ADC   __local_f3__3
   STA   __local_f3__3
   LDA   __local_f3__10
   ADC   __local_f3__py
   STA   __local_f3__py
   LDA   __local_f3__9
   ADC   __local_f3__2
   STA   __local_f3__2
   LDA   __local_f3__8
   ADC   __local_f3__1
   CMP   __local_f3__5
   BNE   .cmp_true@10
   LDA   __local_f3__2
   CMP   __local_f3__6
   BNE   .cmp_true@10
   LDA   __local_f3__py
   BNE   .cmp_true@10
   LDA   __local_f3__3
   CMP   __local_f3__7
   BNE   .cmp_true@10
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   __local_f3__2
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   STA   __local_f3__1
   STA   __local_f3__0
   LDA   __local_f3__2
   SEC
   SBC   __local_f3__7
   STA   HARGS+16
   LDA   #$00
   SBC   #$00
   STA   HARGS+17
   LDA   __local_f3__1
   SBC   __local_f3__6
   STA   HARGS+18
   LDA   __local_f3__0
   SBC   __local_f3__5
   STA   HARGS+19
   LDA   #$00
   STA   HARGS+20
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   TXA
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__3
   STA   __local_f0__2
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__p0_0
   ORA   g0
   STA   __local_f0__p0_0
   TXA
   ORA   g0+1
   STA   __local_f0__p0_1
   LDA   __local_f0__3
   ORA   g0+2
   STA   __local_f0__3
   LDA   __local_f0__2
   ORA   g0+3
   STA   __local_f0__2
   LDA   __local_f0__1
   ORA   g0+4
   STA   __local_f0__1
   LDA   __local_f0__0
   ORA   g0+5
   STA   __local_f0__0
   LDA   __local_f0__p0_0
   ORA   __local_f0__p0_1
   ORA   __local_f0__3
   ORA   __local_f0__2
   ORA   __local_f0__1
   ORA   __local_f0__0
   BEQ   .lnot_true@17
   LDA   #$00
   BEQ   .lnot_end@18
.lnot_true@17:
   LDA   #$01
.lnot_end@18:
   STA   __local_f0__0
   JSR   inline_str_ret
   LDX   #$00
   LDA   __local_f0__0
   RTS

main:
   SUBROUTINE

   LDA   #$A8
   STA   __zpabi_f0__p1_0
   LDA   #$69
   STA   __zpabi_f0__p2_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p2_4
   STA   __zpabi_f0__p2_5
   LDX   #$00
   LDA   #$12
   JSR   f0
   DC.B  $41, $00
   STA   __local_main__7
   TXA
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_main__5
   STA   __local_main__4
   LDA   __local_main__7
   EOR   g0
   STA   __local_main__3
   TXA
   EOR   g0+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   g0+2
   STA   HARGS+2
   LDA   __local_main__4
   EOR   g0+3
   STA   HARGS+3
   LDA   __local_main__3
   STA   HARGS
   LDA   __local_main__2
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__3
   EOR   HARGS+5
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
   RTS

g0:
   DC.B  $5E
   DS.B  5
