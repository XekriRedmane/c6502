SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_double_members__p_0	EQU	$80
__zpabi_double_members__p_1	EQU	$81
__zpabi_double_members__p_2	EQU	$82
__local_main__1	EQU	$84
__local_main__2	EQU	$85
__local_main__3	EQU	$86
__local_main__4	EQU	$87
__local_main__5	EQU	$88
__local_main__6	EQU	$89
__local_main__7	EQU	$8A
__local_main__result	EQU	$8B
__local_double_members__retval_11	EQU	$97
__local_double_members__retval_10	EQU	$98
__local_double_members__retval_9	EQU	$99
__local_double_members__retval_8	EQU	$9A
__local_double_members__retval_7	EQU	$9B
__local_double_members__retval_6	EQU	$9C
__local_double_members__retval_5	EQU	$9D
__local_double_members__retval_4	EQU	$9E
__local_double_members__retval_3	EQU	$9F
__local_double_members__retval_2	EQU	$A0
__local_double_members__retval_1	EQU	$A1
__local_double_members__0	EQU	$A3
__local_double_members__1	EQU	$A4

; @zp-link-meta-begin
; def double_members params=__zpabi_double_members__0_0,__zpabi_double_members__0_1,__zpabi_double_members__p_0,__zpabi_double_members__p_1,__zpabi_double_members__p_2 locals=__local_double_members__retval_11,__local_double_members__retval_10,__local_double_members__retval_9,__local_double_members__retval_8,__local_double_members__retval_7,__local_double_members__retval_6,__local_double_members__retval_5,__local_double_members__retval_4,__local_double_members__retval_3,__local_double_members__retval_2,__local_double_members__retval_1,__local_double_members__retval_0,__local_double_members__0,__local_double_members__1 indirect=false in_cycle=false param_regs=A,X,,, changes=__zpabi_double_members__p_0,__zpabi_double_members__p_1,__zpabi_double_members__p_2
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__result,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__18,__local_main__19 indirect=false in_cycle=false
; call main -> double_members
; item double_members section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=10
; @zp-link-meta-end

double_members:
   SUBROUTINE

   STA   __local_double_members__0
   STX   __local_double_members__1
   LDA   __zpabi_double_members__p_0
   STA   __local_double_members__retval_11
   LDA   __zpabi_double_members__p_0+1
   ASL   __local_double_members__retval_11
   ROL
   STA   HARGS+1
   LDA   __local_double_members__retval_11
   STA   HARGS
   JSR   i2d
   LDA   HARGS+3
   STA   __local_double_members__retval_1
   LDA   HARGS+4
   STA   __local_double_members__retval_2
   LDA   HARGS+5
   STA   __local_double_members__retval_3
   LDA   HARGS+6
   STA   __local_double_members__retval_4
   LDA   HARGS+7
   STA   __local_double_members__retval_5
   LDA   HARGS+8
   STA   __local_double_members__retval_6
   LDA   HARGS+9
   STA   __local_double_members__retval_7
   LDY   #$02
   LDA   __zpabi_double_members__p_0,Y
   ASL
   STA   __local_double_members__retval_8
   LDA   #$00
   ROL
   STA   __local_double_members__retval_9
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_double_members__retval_10
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_1
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_2
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_3
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_4
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_5
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_6
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_7
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_8
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_9
   INY
   STA   (__local_double_members__0),Y
   LDA   __local_double_members__retval_10
   INY
   STA   (__local_double_members__0),Y
   INY
   STA   (__local_double_members__0),Y
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_double_members__p_0
   LDA   #$00
   STA   __zpabi_double_members__p_1
   LDA   #$04
   STA   __zpabi_double_members__p_2
   LDX   #>__local_main__result
   LDA   #<__local_main__result
   JSR   double_members
   LDA   __local_main__result
   STA   __local_main__7
   LDA   __local_main__result+1
   STA   __local_main__6
   LDA   __local_main__result+2
   STA   __local_main__5
   LDA   __local_main__result+3
   STA   __local_main__4
   LDA   __local_main__result+4
   STA   __local_main__3
   LDA   __local_main__result+5
   STA   __local_main__2
   LDA   __local_main__result+6
   STA   __local_main__1
   LDA   __local_main__result+7
   CMP   #$40
   BNE   .main@jthread@0
   LDA   __local_main__1
   BNE   .main@jthread@0
   LDA   __local_main__2
   BNE   .main@jthread@0
   LDA   __local_main__3
   BNE   .main@jthread@0
   LDA   __local_main__4
   BNE   .main@jthread@0
   LDA   __local_main__5
   BNE   .main@jthread@0
   LDA   __local_main__6
   BNE   .main@jthread@0
   LDA   __local_main__7
   BNE   .main@jthread@0
   LDA   __local_main__result+8
   STA   __local_main__3
   LDA   __local_main__result+9
   STA   __local_main__2
   LDA   __local_main__result+10
   STA   __local_main__1
   LDA   __local_main__result+11
   BNE   .main@jthread@0
   LDA   __local_main__1
   BNE   .main@jthread@0
   LDA   __local_main__2
   BNE   .main@jthread@0
   LDA   __local_main__3
   CMP   #$08
   BEQ   .if_end@2
.main@jthread@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@2:
   LDX   #$00
   TXA
   RTS
