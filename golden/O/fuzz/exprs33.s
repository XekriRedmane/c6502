SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v0_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v0_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v0_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v0_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v1_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v1_1	EQU	$85
__zpabi_check__v2_0	EQU	$86
__zpabi_ckd11__v2_0	EQU	$86
__zpabi_ckd__v2_0	EQU	$86
__zpabi_check__v2_1	EQU	$87
__zpabi_ckd11__v2_1	EQU	$87
__zpabi_ckd__v2_1	EQU	$87
__zpabi_check__v2_2	EQU	$88
__zpabi_ckd11__v2_2	EQU	$88
__zpabi_ckd__v2_2	EQU	$88
__zpabi_check__v2_3	EQU	$89
__zpabi_ckd11__v2_3	EQU	$89
__zpabi_ckd__v2_3	EQU	$89
__zpabi_check__v3_0	EQU	$8A
__zpabi_ckd11__v3_0	EQU	$8A
__zpabi_ckd8__v3_0	EQU	$8A
__zpabi_ckd__v3_0	EQU	$8A
__zpabi_check__v3_1	EQU	$8B
__zpabi_ckd11__v3_1	EQU	$8B
__zpabi_ckd8__v3_1	EQU	$8B
__zpabi_ckd__v3_1	EQU	$8B
__zpabi_check__v3_2	EQU	$8C
__zpabi_ckd11__v3_2	EQU	$8C
__zpabi_ckd8__v3_2	EQU	$8C
__zpabi_ckd__v3_2	EQU	$8C
__zpabi_check__v3_3	EQU	$8D
__zpabi_ckd11__v3_3	EQU	$8D
__zpabi_ckd8__v3_3	EQU	$8D
__zpabi_ckd__v3_3	EQU	$8D
__zpabi_check__v4_0	EQU	$8E
__zpabi_ckd8__v5_0	EQU	$8E
__zpabi_ckd__v5_0	EQU	$8E
__zpabi_check__v4_1	EQU	$8F
__zpabi_ckd8__v5_1	EQU	$8F
__zpabi_ckd__v5_1	EQU	$8F
__zpabi_check__v4_2	EQU	$90
__zpabi_ckd10__v4_0	EQU	$90
__zpabi_ckd9__v4_0	EQU	$90
__zpabi_ckd__v4_0	EQU	$90
__zpabi_check__v4_3	EQU	$91
__zpabi_ckd10__v4_1	EQU	$91
__zpabi_ckd9__v4_1	EQU	$91
__zpabi_ckd__v4_1	EQU	$91
__zpabi_check__v5_0	EQU	$92
__zpabi_ckd10__v4_2	EQU	$92
__zpabi_ckd9__v4_2	EQU	$92
__zpabi_ckd__v4_2	EQU	$92
__zpabi_check__v5_1	EQU	$93
__zpabi_ckd10__v4_3	EQU	$93
__zpabi_ckd9__v4_3	EQU	$93
__zpabi_ckd__v4_3	EQU	$93
__local_main__2	EQU	$96
__local_main__3	EQU	$97
__local_check__fail_1	EQU	$98
__local_ckd__fail_1	EQU	$98
__local_check__fail_0	EQU	$99
__local_ckd__fail_0	EQU	$99
__local_check__0	EQU	$9A
__local_ckd__0	EQU	$9A
__local_check__1	EQU	$9B
__local_check__2	EQU	$9C
__local_ckd10__0	EQU	$9C
__local_check__3	EQU	$9D
__local_ckd10__1	EQU	$9D
__local_ckd11__1	EQU	$9D
__local_ckd8__1	EQU	$9D
__local_check__4	EQU	$9E
__local_ckd10__2	EQU	$9E
__local_ckd11__2	EQU	$9E
__local_ckd8__2	EQU	$9E
__local_ckd9__2	EQU	$9E
__local_check__5	EQU	$9F
__local_ckd11__3	EQU	$9F
__local_ckd8__3	EQU	$9F
__local_ckd9__3	EQU	$9F
__local_ckd10__4	EQU	$A0
__local_ckd11__4	EQU	$A0
__local_ckd8__4	EQU	$A0
__local_ckd9__r	EQU	$A0
__local_ckd10__5	EQU	$A1
__local_ckd8__r	EQU	$A1
__local_ckd10__r	EQU	$A2
__local_ckd11__r	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3,__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1,__zpabi_ckd8__v3_2,__zpabi_ckd8__v3_3,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd11:__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 member=ckd8:__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1,__zpabi_ckd8__v3_2,__zpabi_ckd8__v3_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__3
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__4
   LDA   __zpabi_ckd8__v3_0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+3
   LDA   __zpabi_ckd8__v5_0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __zpabi_ckd8__v3_0
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+4
   STA   __local_ckd8__2
   LDY   #$00
   STA   (__local_ckd8__3),Y
   LDA   HARGS+5
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__2
   LDA   #$00
   SBC   HARGS+5
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   BNE   .or_true@0
   TAX
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   LDA   __zpabi_ckd9__v4_0
   STA   HARGS+2
   LDA   __zpabi_ckd9__v4_1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+4
   DEY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__4
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__5
   LDA   #$5D
   STA   HARGS
   LDA   #$4B
   STA   HARGS+1
   LDA   __zpabi_ckd10__v4_0
   STA   HARGS+4
   LDA   __zpabi_ckd10__v4_1
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd10__2
   LDA   HARGS+10
   STA   __local_ckd10__1
   LDA   HARGS+11
   STA   __local_ckd10__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__2
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__1
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__0
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__r+3
   CMP   #$4B
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$5C
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$B4
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$A3
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v2_0
   SEC
   SBC   __zpabi_ckd11__v3_0
   STA   __local_ckd11__4
   LDA   __zpabi_ckd11__v2_1
   SBC   __zpabi_ckd11__v3_1
   STA   __local_ckd11__3
   LDA   __zpabi_ckd11__v2_2
   SBC   __zpabi_ckd11__v3_2
   STA   __local_ckd11__2
   LDA   __zpabi_ckd11__v2_3
   SBC   __zpabi_ckd11__v3_3
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@3
   LDA   #$01
.ckd_novf@3:
   LDX   __local_ckd11__3
   STX   __local_ckd11__r+1
   LDX   __local_ckd11__2
   STX   __local_ckd11__r+2
   LDX   __local_ckd11__1
   STX   __local_ckd11__r+3
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$80
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__4
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BNE   .ckd@ssa_block@1
   STA   __local_ckd__fail_0
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$00
   STA   __local_ckd__fail_0
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@11
   LDA   __local_ckd__fail_1
   ORA   #$08
   STA   __local_ckd__fail_1
.if_end@11:
   LDX   __local_ckd__fail_1
   LDA   __local_ckd__fail_0
   RTS

check:
   SUBROUTINE

   LDA   __zpabi_check__v4_3
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __zpabi_check__v4_2
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __zpabi_check__v4_1
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __zpabi_check__v4_0
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@4:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$FF
   CMP   __zpabi_check__v0_0
   SBC   __zpabi_check__v0_1
   LDA   #$00
   SBC   __zpabi_check__v0_2
   LDA   #$00
   SBC   __zpabi_check__v0_3
   BVC   .jcmp_novf@5
   EOR   #$80
.jcmp_novf@5:
   BPL   .if_end@15
   LDA   __zpabi_check__v0_0
   EOR   #$80
   TAY
   LDA   __zpabi_check__v0_1
   EOR   #$FF
   STA   __local_check__2
   LDA   __zpabi_check__v0_2
   EOR   #$FF
   STA   __local_check__1
   LDA   __zpabi_check__v0_3
   EOR   #$FF
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDA   #$FF
   CLC
   ADC   __zpabi_check__v2_0
   STA   __local_check__3
   LDA   #$FF
   ADC   __zpabi_check__v2_1
   STA   __local_check__2
   LDA   #$FF
   ADC   __zpabi_check__v2_2
   STA   __local_check__5
   LDA   #$FF
   ADC   __zpabi_check__v2_3
   STA   __local_check__4
   LDA   __zpabi_check__v1_1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __local_check__3
   ORA   __zpabi_check__v1_0
   STA   __local_check__3
   LDA   __local_check__2
   ORA   __zpabi_check__v1_1
   STA   __local_check__2
   LDA   __local_check__5
   ORA   __local_check__1
   STA   __local_check__1
   LDA   __local_check__4
   ORA   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   __local_check__3
   CMP   #$FF
   BEQ   .if_end@16
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   #$00
   STA   HARGS
   LDY   #$01
   STY   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v0_0
   STA   HARGS+4
   JSR   lsr32
   LDA   __zpabi_check__v2_3
   CMP   __zpabi_check__v4_3
   BNE   .cmp_true@9
   LDA   __zpabi_check__v2_2
   CMP   __zpabi_check__v4_2
   BNE   .cmp_true@9
   LDA   __zpabi_check__v2_1
   CMP   __zpabi_check__v4_1
   BNE   .cmp_true@9
   LDA   __zpabi_check__v2_0
   CMP   __zpabi_check__v4_0
   BNE   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   CMP   HARGS+5
   LDA   #$00
   SBC   HARGS+6
   LDA   #$00
   SBC   HARGS+7
   LDA   #$00
   SBC   HARGS+8
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v4_3
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_2
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_1
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_0
   CMP   #$FF
   BEQ   .if_end@18
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   ORA   __zpabi_check__v3_2
   ORA   __zpabi_check__v3_3
   BEQ   .and_false@21
   LDA   __zpabi_check__v1_0
   CMP   __zpabi_check__v1_0
   LDA   __zpabi_check__v1_1
   SBC   __zpabi_check__v1_1
   BVC   .jcmp_novf@13
   EOR   #$80
.jcmp_novf@13:
   BMI   .and_false@21
   LDA   #$01
   BNE   .and_end@22
.and_false@21:
   LDA   #$00
.and_end@22:
   LDY   #$00
   STY   HARGS
   STA   HARGS+1
   JSR   udivmod8
   LDA   HARGS+3
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$0A
   STA   __zpabi_check__v0_0
   LDA   #$01
   STA   __zpabi_check__v1_0
   LDA   #$80
   STA   __zpabi_check__v3_3
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0A
   STA   __zpabi_ckd__v0_0
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   LDA   #$80
   STA   __zpabi_ckd__v3_3
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
