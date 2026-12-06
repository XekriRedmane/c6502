SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
g2	EQU	$28
__zpabi_f0__p0_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_f2__p0_0	EQU	$84
__zpabi_f2__p0_1	EQU	$85
__zpabi_f2__p0_2	EQU	$86
__zpabi_f2__p0_3	EQU	$87
__zpabi_f2__p1_0	EQU	$88
__zpabi_f2__p1_1	EQU	$89
__zpabi_f2__p2_0	EQU	$8A
__zpabi_f2__p2_1	EQU	$8B
__zpabi_f2__p2_2	EQU	$8C
__zpabi_f2__p2_3	EQU	$8D
__zpabi_f3__p0_0	EQU	$8E
__zpabi_f3__p0_1	EQU	$8F
__zpabi_f3__p0_2	EQU	$90
__zpabi_f3__p0_3	EQU	$91
__zpabi_f3__p1	EQU	$92
__zpabi_f3__py	EQU	$93
__local_main__0	EQU	$94
__local_main__1	EQU	$95
__local_f0__0	EQU	$96
__local_f0__q	EQU	$97
__local_f0__ps_1	EQU	$98
__local_f0__l0	EQU	$99
__local_f0__p1	EQU	$9A
__local_f0__1	EQU	$9B
__local_f0__3	EQU	$9D
__local_f0__4	EQU	$9E
__local_f0__t0	EQU	$9F
__local_f2__r_2	EQU	$A3
__local_f2__r_1	EQU	$A4
__local_f2__r_0	EQU	$A5
__local_f2__0	EQU	$A6
__local_f2__1	EQU	$A7
__local_f2__2	EQU	$A8
__local_f2__3	EQU	$A9
__local_f2__4	EQU	$AA
__local_f2__5	EQU	$AB
__local_f3__0	EQU	$AC
__local_f3__l0	EQU	$AD
__local_f3__q	EQU	$AE
__local_f3__ps_1	EQU	$AF

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1 locals=__local_f0__0,__local_f0__q,__local_f0__ps_1,__local_f0__l0,__local_f0__p1,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__t0,__local_f0__6,__local_f0__7,__local_f0__8 indirect=false in_cycle=false param_regs=S,S,,,,,Y nz=true
; def f2 params=__zpabi_f2__0_0,__zpabi_f2__0_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3,__zpabi_f2__py locals=__local_f2__r_2,__local_f2__r_1,__local_f2__r_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1,__zpabi_f3__py,__zpabi_f3__ps_0,__zpabi_f3__ps_1 locals=__local_f3__0,__local_f3__l0,__local_f3__q,__local_f3__ps_1,__local_f3__1,__local_f3__2 indirect=false in_cycle=false param_regs=,,,,,,S,S
; def f4 params=__zpabi_f4__py,__zpabi_f4__ps_0,__zpabi_f4__ps_1 locals= indirect=false in_cycle=false param_regs=A,S,S
; def f5 params= locals=__local_f5__0 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; call f0 -> f2
; call f2 -> f3
; call f2 -> f5
; call main -> f0
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$37 weight=13
; zp g1 size=1 at=auto def=true init=$31 weight=9
; zp g2 size=1 at=auto def=true init=$AB weight=5
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f5:
   SUBROUTINE

   LDA   g0
   LDX   #$00
   RTS

f4:
   SUBROUTINE

   JSR   inline_str_ret
   LDX   #$03
   LDA   #$E8
   RTS

f3:
   SUBROUTINE

   JSR   inline_str_arg
   STA   __local_f3__q
   STX   __local_f3__ps_1
   LDA   #$00
   BPL   .sx_done@1
   LDA   #$FF
.sx_done@1:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f3__p0_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f3__p0_1
   STA   HARGS+5
   LDA   __zpabi_f3__p0_2
   STA   HARGS+6
   LDA   __zpabi_f3__p0_3
   STA   HARGS+7
   LDA   g1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod32
   LDA   HARGS+11
   BNE   .cmp_true@2
   LDA   HARGS+10
   BNE   .cmp_true@2
   LDA   HARGS+9
   CMP   #$7F
   BNE   .cmp_true@2
   LDA   HARGS+8
   CMP   #$FF
   BNE   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   STA   __local_f3__l0
   LDA   #$02
   SEC
   SBC   __local_f3__l0
   LDA   #$00
   ROL
   CLC
   ADC   __zpabi_f3__py
   CLC
   ADC   __local_f3__l0
   STA   __local_f3__l0
   JMP   .loop@1_start
.f3@rot@0:
   LDA   __local_f3__l0
   CLC
   ADC   __local_f3__0
   STA   __local_f3__l0
   INC   __local_f3__q
   BNE   .loop@1_start
   INC   __local_f3__ps_1
.loop@1_start:
   LDY   #$00
   LDA   (__local_f3__q),Y
   STA   __local_f3__0
   BNE   .f3@rot@0
   LDA   __local_f3__l0
   AND   #$07
   TAX
   LDA   g2
   CPX   #$00
   BEQ   .shift_done@6
.shift_loop@5:
   LSR
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   AND   #$07
   TAX
   LDA   __zpabi_f3__p1
   STA   __local_f3__0
   LDA   #$00
   STA   __local_f3__l0
   CPX   #$00
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_f3__0
   ROL   __local_f3__l0
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_f3__l0
   ORA   __local_f3__0
   BEQ   .cmp_end@9
   LDA   #$01
.cmp_end@9:
   STA   __local_f3__0
   JSR   inline_str_ret
   LDA   __local_f3__0
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__4
   STX   __local_f2__5
   SEC
   LDA   #$00
   SBC   __zpabi_f2__p2_0
   STA   __local_f2__1
   LDA   #$00
   SBC   __zpabi_f2__p2_1
   STA   __local_f2__0
   LDA   #$00
   SBC   __zpabi_f2__p2_2
   STA   __local_f2__r_0
   LDA   #$00
   SBC   __zpabi_f2__p2_3
   STA   __local_f2__r_1
   LDA   g0
   EOR   #$FC
   CLC
   SBC   __local_f2__1
   LDA   #$00
   SBC   __local_f2__0
   LDA   #$00
   SBC   __local_f2__r_0
   LDA   #$00
   SBC   __local_f2__r_1
   LDA   #$00
   ROL
   STA   __local_f2__3
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
   STA   __local_f2__2
   STA   __local_f2__1
   LDA   #$00
   BPL   .sx_done@13
   LDA   #$FF
.sx_done@13:
   STA   __local_f2__r_1
   STA   __local_f2__r_2
   LDA   g0
   SEC
   SBC   __local_f2__3
   LDA   #$00
   SBC   #$00
   LDA   __local_f2__r_1
   SBC   __local_f2__2
   LDA   __local_f2__r_2
   SBC   __local_f2__1
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   STA   __zpabi_f3__p1
   LDA   #$FC
   AND   g1
   STA   __zpabi_f3__py
   LDA   g1
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   STA   __zpabi_f3__p0_2
   STA   __zpabi_f3__p0_3
   JSR   f3
   DC.B  $00
   JSR   f5
   STA   __local_f2__r_2
   LDA   __local_f2__3
   EOR   __local_f2__r_2
   CLC
   ADC   g1
   STA   g1
   LDA   __zpabi_f2__p0_0
   CLC
   ADC   #$FC
   ORA   #$FC
   STA   __local_f2__r_0
   LDA   __zpabi_f2__p1_0
   ORA   __zpabi_f2__p1_1
   BEQ   .and_false@0
   LDA   __zpabi_f2__p0_0
   ORA   __zpabi_f2__p0_1
   ORA   __zpabi_f2__p0_2
   ORA   __zpabi_f2__p0_3
   BEQ   .and_false@0
   LDA   #$01
   STA   __local_f2__r_1
   LDA   #$00
   BEQ   .and_end@1
.and_false@0:
   LDA   #$00
   STA   __local_f2__r_1
.and_end@1:
   STA   __local_f2__r_2
   LDA   __local_f2__r_0
   LDY   #$00
   STA   (__local_f2__4),Y
   LDA   __local_f2__r_1
   INY
   STA   (__local_f2__4),Y
   LDA   __local_f2__r_2
   INY
   STA   (__local_f2__4),Y
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__p1
   JSR   inline_str_arg
   STA   __local_f0__q
   STX   __local_f0__ps_1
   LDA   __local_f0__p1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__1
   LDA   __local_f0__p1
   AND   #$07
   TAX
   BEQ   .shift_done@18
.shift_loop@17:
   ASL   __local_f0__p1
   ROL   __local_f0__1
   DEX
   BNE   .shift_loop@17
.shift_done@18:
   LDA   __local_f0__p1
   EOR   #$FF
   STA   __local_f0__l0
   LDA   #$00
   BPL   .sx_done@20
   LDA   #$FF
.sx_done@20:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f0__p0_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f0__p0_1
   STA   HARGS+5
   LDA   __zpabi_f0__p0_2
   STA   HARGS+6
   LDA   __zpabi_f0__p0_3
   STA   HARGS+7
   LDA   g0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod32
   LDA   g2
   AND   __local_f0__l0
   STA   __local_f0__0
   LDA   HARGS+12
   SEC
   SBC   __local_f0__0
   LDA   HARGS+13
   SBC   #$00
   LDA   HARGS+14
   SBC   #$00
   LDA   HARGS+15
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f0__4
   AND   #$07
   STA   HARGS+4
   LDA   __zpabi_f0__p0_0
   STA   HARGS
   LDA   __zpabi_f0__p0_1
   STA   HARGS+1
   LDA   __zpabi_f0__p0_2
   STA   HARGS+2
   LDA   __zpabi_f0__p0_3
   STA   HARGS+3
   JSR   lsr32
   LDA   HARGS+5
   EOR   __zpabi_f0__p0_0
   STA   __local_f0__3
   LDA   HARGS+6
   EOR   __zpabi_f0__p0_1
   STA   __zpabi_f2__p1_1
   LDA   #$00
   BPL   .sx_done@22
   LDA   #$FF
.sx_done@22:
   STA   __local_f0__p1
   STA   __local_f0__0
   LDA   __zpabi_f0__p0_0
   SEC
   SBC   g2
   LDA   __zpabi_f0__p0_1
   SBC   #$00
   LDA   __zpabi_f0__p0_2
   SBC   __local_f0__p1
   LDA   __zpabi_f0__p0_3
   SBC   __local_f0__0
   LDA   #$00
   ROL
   STA   __local_f0__p1
   LDA   __local_f0__4
   SEC
   SBC   __local_f0__l0
   LDA   #$00
   ROL
   SEC
   SBC   __local_f0__p1
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f0__p1
   JMP   .loop@3_start
.f0@rot@1:
   LDA   __local_f0__l0
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l0
   INC   __local_f0__q
   BNE   .loop@3_start
   INC   __local_f0__ps_1
.loop@3_start:
   LDY   #$00
   LDA   (__local_f0__q),Y
   STA   __local_f0__0
   BNE   .f0@rot@1
   LDA   #$00
   STA   __zpabi_f2__p0_0
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   LDA   __local_f0__3
   STA   __zpabi_f2__p1_0
   LDA   g0
   STA   __zpabi_f2__p2_0
   LDA   #$00
   STA   __zpabi_f2__p2_1
   STA   __zpabi_f2__p2_2
   STA   __zpabi_f2__p2_3
   LDA   #<__local_f0__t0
   LDX   #>__local_f0__t0
   LDY   __local_f0__3
   JSR   f2
   LDA   __local_f0__t0
   CLC
   ADC   __local_f0__t0+1
   STA   __local_f0__0
   LDA   __local_f0__3
   EOR   __local_f0__0
   CLC
   ADC   g0
   STA   g0
   LDA   __local_f0__p1
   BNE   .or_true@8
   LDA   __local_f0__l0
   ORA   #$01
   STA   HARGS+2
   LDA   #$FF
   STA   HARGS
   LDA   #$7F
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   ORA   HARGS+7
   BNE   .or_true@8
   LDA   #$00
   STA   __local_f0__0
   BEQ   .or_end@9
.or_true@8:
   LDA   #$01
   STA   __local_f0__0
.or_end@9:
   JSR   inline_str_ret
   LDA   __local_f0__0
   RTS

main:
   SUBROUTINE

   LDA   #$79
   STA   __zpabi_f0__p0_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDY   #$43
   JSR   f0
   DC.B  $48, $45, $4C, $4C, $4F, $00
   STA   __local_main__1
   LDA   g0
   EOR   g1
   EOR   g2
   STA   __local_main__0
   LDA   __local_main__1
   EOR   __local_main__0
   LDX   #$00
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$37
   STA   g0
   LDA   #$31
   STA   g1
   LDA   #$AB
   STA   g2
   RTS
