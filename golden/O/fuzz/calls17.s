SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$28
__local_main__0	EQU	$80
__zpabi_f2__pp_0	EQU	$80
__local_main__1	EQU	$81
__zpabi_f2__pp_1	EQU	$81
__local_main__2	EQU	$82
__zpabi_f5__pp_0	EQU	$82
__local_main__3	EQU	$83
__zpabi_f5__pp_1	EQU	$83
__zpabi_f5__p0_0	EQU	$84
__zpabi_f5__p0_1	EQU	$85
__zpabi_f5__p0_2	EQU	$86
__zpabi_f5__p0_3	EQU	$87
__zpabi_f5__p2_0	EQU	$88
__zpabi_f5__p2_1	EQU	$89
__zpabi_f5__p2_2	EQU	$8A
__zpabi_f5__p2_3	EQU	$8B
__zpabi_f5__p2_4	EQU	$8C
__zpabi_f5__p2_5	EQU	$8D
__local_f0__0	EQU	$8E
__zpabi_f5__p2_6	EQU	$8E
__local_f0__1	EQU	$8F
__zpabi_f5__p2_7	EQU	$8F
__local_f0__2	EQU	$90
__zpabi_f5__p3_0	EQU	$90
__local_f0__3	EQU	$91
__zpabi_f5__p3_1	EQU	$91
__local_f0__4	EQU	$92
__zpabi_f5__p3_2	EQU	$92
__local_f0__5	EQU	$93
__zpabi_f5__p3_3	EQU	$93
__local_f2__1	EQU	$95
__local_f0__8	EQU	$96
__local_f2__2	EQU	$96
__local_f0__9	EQU	$97
__local_f2__t1_1	EQU	$97
__local_f0__10	EQU	$98
__local_f2__t1_0	EQU	$98
__local_f0__11	EQU	$99
__local_f0__py	EQU	$9A
__local_f2__4	EQU	$9A
__local_f2__6	EQU	$9C
__local_f2__l0_3	EQU	$9F
__local_f2__l0_2	EQU	$A0
__local_f2__l0_1	EQU	$A1
__local_f2__l0_0	EQU	$A2
__local_f2__ps	EQU	$A3
__local_f2__9	EQU	$A4
__local_f2__p0	EQU	$A5
__local_f2__box5	EQU	$A6
__local_f4__0	EQU	$A8
__local_f4__q	EQU	$A9
__local_f4__ps_1	EQU	$AA
__local_f4__1	EQU	$AB
__local_f4__2	EQU	$AC
__local_f4__3	EQU	$AD
__local_f4__4	EQU	$AE
__local_f4__5	EQU	$AF
__local_f4__8	EQU	$B2
__local_f4__9	EQU	$B3
__local_f4__l0_3	EQU	$BA
__local_f4__l0_2	EQU	$BB
__local_f4__l0_1	EQU	$BC
__local_f4__l0_0	EQU	$BD
__local_f4__16	EQU	$BE
__local_f4__box5	EQU	$BF
__local_f5__r_1	EQU	$C1
__local_f5__0	EQU	$C2
__local_f5__1	EQU	$C3
__local_f5__2	EQU	$C4
__local_f5__r_0	EQU	$C5

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11,__local_f0__py indirect=false in_cycle=false param_regs=A
; def f2 params=__zpabi_f2__p0,__zpabi_f2__pp_0,__zpabi_f2__pp_1,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__t1_1,__local_f2__t1_0,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__l0_3,__local_f2__l0_2,__local_f2__l0_1,__local_f2__l0_0,__local_f2__ps,__local_f2__9,__local_f2__p0,__local_f2__box5,__local_f2__11 indirect=false in_cycle=false param_regs=A,,,S,S
; def f4 params=__zpabi_f4__ps_0,__zpabi_f4__ps_1 locals=__local_f4__0,__local_f4__q,__local_f4__ps_1,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__8,__local_f4__9,__local_f4__10,__local_f4__11,__local_f4__12,__local_f4__13,__local_f4__14,__local_f4__15,__local_f4__l0_3,__local_f4__l0_2,__local_f4__l0_1,__local_f4__l0_0,__local_f4__16,__local_f4__box5,__local_f4__18 indirect=false in_cycle=false param_regs=S,S carry=true
; def f5 params=__zpabi_f5__pp_0,__zpabi_f5__pp_1,__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p0_2,__zpabi_f5__p0_3,__zpabi_f5__p1_0,__zpabi_f5__p1_1,__zpabi_f5__p2_0,__zpabi_f5__p2_1,__zpabi_f5__p2_2,__zpabi_f5__p2_3,__zpabi_f5__p2_4,__zpabi_f5__p2_5,__zpabi_f5__p2_6,__zpabi_f5__p2_7,__zpabi_f5__p3_0,__zpabi_f5__p3_1,__zpabi_f5__p3_2,__zpabi_f5__p3_3,__zpabi_f5__ps_0,__zpabi_f5__ps_1 locals=__local_f5__r_1,__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__r_0,__local_f5__3 indirect=false in_cycle=false param_regs=,,,,,,A,X,,,,,,,,,,,,,S,S
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; call f2 -> f4
; call f2 -> f5
; call f4 -> f5
; call main -> f0
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f4@run0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=2 at=auto def=true init=$C4,$00 weight=14
; zp g0 size=4 at=auto def=true init=$4A,$00,$00,$00 weight=13
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

f5:
   SUBROUTINE

   LDY   #$00
   LDA   (__zpabi_f5__pp_0),Y
   STA   __local_f5__2
   INY
   LDA   (__zpabi_f5__pp_0),Y
   STA   __local_f5__1
   LDA   __zpabi_f5__p2_0
   ORA   #$01
   STA   HARGS+8
   LDA   __zpabi_f5__p2_1
   STA   HARGS+9
   STA   HARGS+1
   LDA   __zpabi_f5__p2_2
   STA   HARGS+10
   STA   HARGS+2
   LDA   __zpabi_f5__p2_3
   STA   HARGS+11
   STA   HARGS+3
   LDA   __zpabi_f5__p2_4
   STA   HARGS+12
   STA   HARGS+4
   LDA   __zpabi_f5__p2_5
   STA   HARGS+13
   STA   HARGS+5
   LDA   __zpabi_f5__p2_6
   STA   HARGS+14
   STA   HARGS+6
   LDA   __zpabi_f5__p2_0
   STA   HARGS
   LDA   __zpabi_f5__p2_7
   STA   HARGS+15
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_f5__2
   CLC
   ADC   HARGS+16
   STA   __local_f5__0
   LDA   __local_f5__1
   ADC   HARGS+17
   LDY   #$01
   STA   (__zpabi_f5__pp_0),Y
   LDA   __local_f5__0
   DEY
   STA   (__zpabi_f5__pp_0),Y
   LDA   (__zpabi_f5__pp_0),Y
   STA   __local_f5__0
   LDA   g1
   SEC
   SBC   __local_f5__0
   STA   __local_f5__r_0
   LDA   (__zpabi_f5__pp_0),Y
   STA   __local_f5__r_1
   INY
   LDA   (__zpabi_f5__pp_0),Y
   STA   __local_f5__0
   LDA   __zpabi_f5__p3_0
   AND   #$07
   TAX
   BEQ   .shift_done@1
.shift_loop@0:
   ASL   __local_f5__r_1
   ROL   __local_f5__0
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   LDA   __local_f5__r_1
   ORA   __local_f5__0
   BEQ   .and_false@0
   LDA   g1+1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f5__p3_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f5__p3_1
   STA   HARGS+5
   LDA   __zpabi_f5__p3_2
   STA   HARGS+6
   LDA   __zpabi_f5__p3_3
   STA   HARGS+7
   LDA   g1
   STA   HARGS
   LDA   g1+1
   STA   HARGS+1
   JSR   udivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   STA   __local_f5__r_1
   JSR   inline_str_ret
   LDX   __local_f5__r_1
   LDA   __local_f5__r_0
   RTS

f4:
   SUBROUTINE

   JSR   inline_str_arg
   STA   __local_f4__q
   STX   __local_f4__ps_1
   LDA   g1
   STA   __local_f4__l0_0
   LDA   g1+1
   STA   __local_f4__l0_1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f4__l0_2
   STA   __local_f4__l0_3
   LDA   __local_f4__l0_0
   ORA   __local_f4__l0_1
   ORA   __local_f4__l0_2
   ORA   __local_f4__l0_3
   BNE   .or_true@2
   LDA   #$02
   SEC
   SBC   g0
   STA   __local_f4__3
   LDA   #$00
   SBC   g0+1
   STA   __local_f4__2
   LDA   #$00
   SBC   g0+2
   STA   __local_f4__1
   LDA   #$00
   SBC   g0+3
   STA   __local_f4__0
   LDA   __local_f4__3
   ORA   __local_f4__2
   ORA   __local_f4__1
   ORA   __local_f4__0
   BNE   .or_true@2
   LDA   #$00
   STA   __local_f4__16
   BEQ   .loop@1_start
.or_true@2:
   LDA   #$01
   STA   __local_f4__16
   BNE   .loop@1_start
.f4@rot@0:
   LDA   __local_f4__l0_0
   CLC
   ADC   __local_f4__0
   STA   __local_f4__l0_0
   BCC   .carry_inc@0
   INC   __local_f4__l0_1
   BNE   .carry_inc@0
   INC   __local_f4__l0_2
   BNE   .carry_inc@0
   INC   __local_f4__l0_3
.carry_inc@0:
   INC   __local_f4__q
   BNE   .loop@1_start
   INC   __local_f4__ps_1
.loop@1_start:
   LDY   #$00
   LDA   (__local_f4__q),Y
   STA   __local_f4__0
   BNE   .f4@rot@0
   LDA   __local_f4__l0_0
   STA   __local_f4__box5
   LDA   __local_f4__l0_1
   STA   __local_f4__box5+1
   LDA   g1+1
   STA   __local_f4__1
   ASL
   ROR   __local_f4__1
   LDA   g1
   ROR
   STA   __local_f4__ps_1
   LDA   __local_f4__1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   LDX   __local_f4__ps_1
   STX   __zpabi_f5__p0_0
   LDX   __local_f4__1
   STX   __zpabi_f5__p0_1
   STA   __zpabi_f5__p0_2
   AND   #$01
   STA   __zpabi_f5__p0_3
   LDA   g0
   EOR   g1
   STA   __local_f4__9
   LDA   g0+1
   EOR   g1+1
   TAX
   LDA   __local_f4__16
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f4__8
   LDA   __local_f4__16
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_f4__ps_1
   STA   __local_f4__q
   STA   __local_f4__0
   LDA   __local_f4__16
   CMP   __local_f4__l0_0
   LDA   __local_f4__ps_1
   SBC   __local_f4__l0_1
   LDA   __local_f4__q
   SBC   __local_f4__l0_2
   LDA   __local_f4__0
   SBC   __local_f4__l0_3
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f4__4
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   LDY   __local_f4__4
   STY   __zpabi_f5__p2_0
   STA   __local_f4__5
   AND   #$07
   STA   __local_f4__ps_1
   LDA   __local_f4__16
   ORA   __local_f4__16
   STA   __local_f4__q
   LDA   __local_f4__8
   ORA   __local_f4__8
   STA   __local_f4__0
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __zpabi_f5__p3_2
   STA   __zpabi_f5__p3_3
   LDA   #<__local_f4__box5
   STA   __zpabi_f5__pp_0
   LDA   #>__local_f4__box5
   STA   __zpabi_f5__pp_1
   LDA   #$00
   STA   __zpabi_f5__p2_1
   LDA   __local_f4__5
   STA   __zpabi_f5__p2_2
   JSR   f4@run0
   LDA   __local_f4__ps_1
   STA   __zpabi_f5__p2_7
   LDA   __local_f4__q
   STA   __zpabi_f5__p3_0
   LDA   __local_f4__0
   STA   __zpabi_f5__p3_1
   LDA   __local_f4__9
   JSR   f5
   DC.B  $48, $45, $4C, $4C, $4F, $00
   STA   __local_f4__0
   LDA   __local_f4__l0_0
   EOR   __local_f4__0
   STA   __local_f4__5
   LDA   __local_f4__l0_1
   STA   __local_f4__4
   LDA   __local_f4__l0_2
   STA   __local_f4__3
   LDA   __local_f4__l0_3
   STA   __local_f4__2
   LDA   __local_f4__box5
   STA   __local_f4__1
   LDA   __local_f4__box5+1
   STA   __local_f4__ps_1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_f4__q
   STA   __local_f4__0
   LDA   __local_f4__5
   CLC
   ADC   __local_f4__1
   STA   HARGS
   LDA   __local_f4__4
   ADC   __local_f4__ps_1
   STA   HARGS+1
   LDA   __local_f4__3
   ADC   __local_f4__q
   STA   HARGS+2
   LDA   __local_f4__2
   ADC   __local_f4__0
   STA   HARGS+3
   LDA   g0
   AND   #$64
   STA   __local_f4__5
   LDA   #$00
   STA   __local_f4__4
   LDY   #$00
   STY   __local_f4__3
   STA   __local_f4__2
   LDA   g1
   AND   #$07
   STA   HARGS+4
   JSR   asr32
   LDA   __local_f4__5
   CMP   HARGS+5
   LDA   __local_f4__4
   SBC   HARGS+6
   LDA   __local_f4__3
   SBC   HARGS+7
   LDA   __local_f4__2
   SBC   HARGS+8
   LDA   #$00
   ROL
   STA   __local_f4__0
   JSR   inline_str_ret
   LDA   __local_f4__0
   CMP   #$01
   RTS

f4@run0:
   SUBROUTINE

   STA   __zpabi_f5__p2_3
   STA   __zpabi_f5__p2_4
   STA   __zpabi_f5__p2_5
   STA   __zpabi_f5__p2_6
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p0
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__9
   INC   __local_f2__ps
   BNE   .pull@19
   INC   __local_f2__9
.pull@19:
   LDA   g0
   AND   g0
   STA   __local_f2__1
   LDA   g0+1
   AND   g0+1
   STA   __zpabi_f5__p2_7
   LDY   #$00
   LDA   (__zpabi_f2__pp_0),Y
   CLC
   ADC   __local_f2__1
   STA   __local_f2__1
   INY
   LDA   (__zpabi_f2__pp_0),Y
   ADC   __zpabi_f5__p2_7
   STA   (__zpabi_f2__pp_0),Y
   LDA   __local_f2__1
   DEY
   STA   (__zpabi_f2__pp_0),Y
   LDA   #$00
   STA   __local_f2__l0_0
   STA   __local_f2__l0_1
   STA   __local_f2__l0_2
   STA   __local_f2__l0_3
   BEQ   .loop@2_start
.f2@rot@1:
   LDA   __local_f2__l0_0
   CLC
   ADC   __zpabi_f5__p2_7
   STA   __local_f2__l0_0
   BCC   .carry_inc@1
   INC   __local_f2__l0_1
   BNE   .carry_inc@1
   INC   __local_f2__l0_2
   BNE   .carry_inc@1
   INC   __local_f2__l0_3
.carry_inc@1:
   INC   __local_f2__ps
   BNE   .loop@2_start
   INC   __local_f2__9
.loop@2_start:
   LDA   (__local_f2__ps),Y
   STA   __zpabi_f5__p2_7
   BNE   .f2@rot@1
   JSR   f4
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   __local_f2__l0_0
   STA   __local_f2__box5
   LDA   __local_f2__l0_1
   STA   __local_f2__box5+1
   LDA   __local_f2__l0_0
   EOR   #$FF
   STA   __local_f2__6
   LDA   __local_f2__l0_1
   EOR   #$FF
   TAX
   LDA   g1+1
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   CMP   __local_f2__l0_3
   BNE   .cmp_true@22
   CMP   __local_f2__l0_2
   BNE   .cmp_true@22
   LDA   g1+1
   CMP   __local_f2__l0_1
   BNE   .cmp_true@22
   LDA   g1
   CMP   __local_f2__l0_0
   BNE   .cmp_true@22
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   STA   __local_f2__4
   LDA   #$00
   BPL   .sx_done@26
   LDA   #$FF
.sx_done@26:
   STA   __zpabi_f5__p2_2
   LDA   __local_f2__4
   STA   __zpabi_f5__p2_0
   LDA   __zpabi_f5__p2_2
   AND   #$07
   STA   __zpabi_f5__p2_7
   LDA   __local_f2__p0
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   __zpabi_f5__p3_1
   STA   __zpabi_f5__p3_2
   STA   __zpabi_f5__p3_3
   LDA   #<__local_f2__box5
   STA   __zpabi_f5__pp_0
   LDA   #>__local_f2__box5
   STA   __zpabi_f5__pp_1
   LDA   #$01
   STA   __zpabi_f5__p0_0
   LDA   #$00
   STA   __zpabi_f5__p0_1
   STA   __zpabi_f5__p0_2
   STA   __zpabi_f5__p0_3
   STA   __zpabi_f5__p2_1
   LDA   __zpabi_f5__p2_2
   JSR   f4@run0
   LDA   __local_f2__p0
   STA   __zpabi_f5__p3_0
   LDA   __local_f2__6
   JSR   f5
   DC.B  $00
   STA   __local_f2__t1_0
   STX   __local_f2__t1_1
   TXA
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_f2__2
   STA   __local_f2__1
   STA   __zpabi_f5__p2_7
   LDA   __local_f2__t1_0
   CLC
   ADC   __local_f2__t1_1
   STA   __local_f2__t1_1
   LDA   #$00
   ADC   __local_f2__2
   STA   __local_f2__2
   LDA   #$00
   ADC   __local_f2__1
   STA   __local_f2__1
   LDA   #$00
   ADC   __zpabi_f5__p2_7
   STA   __zpabi_f5__p2_7
   LDA   __local_f2__l0_0
   EOR   __local_f2__t1_1
   STA   __zpabi_f5__p2_0
   LDA   __local_f2__l0_1
   EOR   __local_f2__2
   STA   __local_f2__4
   LDA   __local_f2__l0_2
   EOR   __local_f2__1
   STA   __zpabi_f5__p2_2
   LDA   __local_f2__l0_3
   EOR   __zpabi_f5__p2_7
   STA   __local_f2__t1_0
   LDA   __local_f2__box5
   STA   __local_f2__t1_1
   LDA   __local_f2__box5+1
   STA   __local_f2__2
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_f2__1
   STA   __zpabi_f5__p2_7
   LDA   __zpabi_f5__p2_0
   CLC
   ADC   __local_f2__t1_1
   STA   __local_f2__t1_1
   LDA   __local_f2__4
   ADC   __local_f2__2
   STA   __local_f2__2
   LDA   __zpabi_f5__p2_2
   ADC   __local_f2__1
   STA   __local_f2__1
   LDA   __local_f2__t1_0
   ADC   __zpabi_f5__p2_7
   STA   __zpabi_f5__p2_7
   LDA   g0
   CLC
   ADC   __local_f2__t1_1
   STA   g0
   LDA   g0+1
   ADC   __local_f2__2
   STA   g0+1
   LDA   g0+2
   ADC   __local_f2__1
   STA   g0+2
   LDA   g0+3
   ADC   __zpabi_f5__p2_7
   STA   g0+3
   LDA   __local_f2__9
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   #$01
   STA   HARGS+16
   LDA   #$00
   STA   HARGS+17
   LDY   #$00
   STY   HARGS+18
   STY   HARGS+19
   STY   HARGS+20
   STY   HARGS+21
   STY   HARGS+22
   STA   HARGS+23
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__py
   LDA   g0
   ORA   g0
   STA   __local_f0__3
   LDA   g0+1
   ORA   g0+1
   STA   __local_f0__2
   LDA   g0+2
   ORA   g0+2
   STA   __local_f0__1
   LDA   g0+3
   ORA   g0+3
   STA   __local_f0__0
   LDA   __local_f0__3
   EOR   g0
   STA   __local_f0__3
   LDA   __local_f0__2
   EOR   g0+1
   STA   __local_f0__2
   LDA   __local_f0__1
   EOR   g0+2
   STA   __local_f0__1
   LDA   __local_f0__0
   EOR   g0+3
   LDX   __local_f0__3
   STX   __local_f0__11
   LDX   __local_f0__2
   STX   __local_f0__10
   LDX   __local_f0__1
   STX   __local_f0__9
   AND   #$01
   STA   __local_f0__8
   LDA   g1+1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_f0__5
   STA   __local_f0__4
   STA   __local_f0__3
   STA   __local_f0__2
   STA   __local_f0__1
   AND   #$07
   STA   __local_f0__0
   LDA   g1
   CMP   __local_f0__11
   LDA   g1+1
   SBC   __local_f0__10
   LDA   __local_f0__5
   SBC   __local_f0__9
   LDA   __local_f0__4
   SBC   __local_f0__8
   LDA   __local_f0__3
   SBC   #$00
   LDA   __local_f0__2
   SBC   #$00
   LDA   __local_f0__1
   SBC   #$00
   LDA   __local_f0__0
   SBC   #$00
   LDA   __local_f0__py
   ADC   #$00
   STA   __local_f0__3
   LDA   #$00
   ADC   #$00
   STA   __local_f0__2
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_f0__1
   AND   #$01
   STA   __local_f0__0
   LDA   __local_f0__11
   CLC
   ADC   __local_f0__3
   STA   __local_f0__3
   LDA   __local_f0__10
   ADC   __local_f0__2
   STA   __local_f0__2
   LDA   __local_f0__9
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__8
   ADC   __local_f0__0
   AND   #$01
   STA   __local_f0__0
   LDA   #$00
   CMP   __local_f0__0
   BNE   .cmp_true@37
   CMP   __local_f0__1
   BNE   .cmp_true@37
   CMP   __local_f0__2
   BNE   .cmp_true@37
   LDA   #$02
   CMP   __local_f0__3
   BNE   .cmp_true@37
   LDA   #$00
   BEQ   .cmp_end@38
.cmp_true@37:
   LDA   #$01
.cmp_end@38:
   SEC
   SBC   g1
   STA   __local_f0__1
   LDA   #$00
   SBC   g1+1
   STA   __local_f0__0
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f0__1
   STA   HARGS+8
   LDA   __local_f0__0
   STA   HARGS+9
   RTS

main:
   SUBROUTINE

   LDA   #$FC
   JSR   f0
   LDA   g1+1
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   LDA   g0+2
   EOR   __local_main__1
   STA   __local_main__1
   LDA   g0+3
   EOR   __local_main__0
   STA   __local_main__0
   LDA   HARGS+8
   EOR   __local_main__3
   STA   __local_main__3
   LDA   HARGS+9
   EOR   __local_main__2
   STA   __local_main__2
   LDA   HARGS+10
   EOR   __local_main__1
   STA   HARGS+2
   LDA   HARGS+11
   EOR   __local_main__0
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   STA   g1+1
   LDA   #$4A
   STA   g0
   LDA   #$C4
   STA   g1
   RTS
