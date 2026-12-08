SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__r_1	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_0	EQU	$86
__local_ckd__0	EQU	$86
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__r	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd11__r	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd8__5	EQU	$8D
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd8__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__r_1,__local_check__r_0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.bss local=false zero=true
; item v1 section=.bss local=false zero=true
; item v2 section=.bss local=false zero=true
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=1 at=auto def=true init=$FF weight=3
; runtime hargs_size=32 hargs_need=5
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v1
   CMP   #$0F
   LDA   v1+1
   SBC   #$00
   LDA   v1+2
   SBC   #$00
   LDA   v1+3
   SBC   #$00
   LDA   #$0B
   ADC   #$00
   SEC
   SBC   v1
   STA   __local_ckd8__7
   LDA   #$00
   SBC   v1+1
   TAY
   LDA   #$00
   SBC   v1+2
   STA   __local_ckd8__5
   LDA   #$00
   SBC   v1+3
   STA   __local_ckd8__4
   LDA   #$00
   SBC   #$00
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__0
   TYA
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__5
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+3
   SEC
   LDA   __local_ckd8__5
   LDA   __local_ckd8__4
   SBC   #$80
   TXA
   SBC   #$FF
   PLA
   SBC   #$FF
   LDA   __local_ckd8__1
   SBC   #$FF
   LDA   __local_ckd8__0
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__7
   CMP   #$0B
   BNE   .or_true@0
   LDA   #$00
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

   LDA   v3
   CMP   #$13
   LDA   #$12
   ADC   #$00
   CLC
   ADC   v4
   STA   __local_ckd9__7
   LDA   #$00
   ADC   v4+1
   TAY
   LDA   #$00
   ADC   v4+2
   TAX
   LDA   #$00
   ADC   v4+3
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__0
   SEC
   TYA
   SBC   #$01
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd9__3
   SBC   #$00
   LDA   __local_ckd9__2
   SBC   #$00
   LDA   __local_ckd9__1
   SBC   #$00
   LDA   __local_ckd9__0
   SBC   #$00
   BCS   .or_true@2
   LDA   __local_ckd9__7
   CMP   #$13
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__1
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__2
   LDA   v5
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd10__1),Y
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   v4
   CMP   #$09
   JSR   ckd11@run0
   LDA   #$09
   ADC   #$00
   LDY   #$BF
   STY   HARGS
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd11__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd11__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__r+7
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$06
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$B7
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run0:
   SUBROUTINE

   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   RTS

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

   LDA   #$00
   CMP   v1+3
   BNE   .cmp_end@1
   CMP   v1+2
   BNE   .cmp_end@1
   CMP   v1+1
   BNE   .cmp_end@1
   CMP   v1
   BNE   .cmp_end@1
   LDA   #$01
.cmp_end@1:
   TAY
   LDA   v5
   CMP   #$FF
   LDA   v5+1
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__r_1
   LDA   v4
   CLC
   SBC   v3
   JSR   ckd11@run0
   LDA   #$00
   ROL
   EOR   __local_check__r_1
   STA   __local_check__fail
   TYA
   CMP   __local_check__fail
   LDA   #$00
   ROL
   LDX   #$00
   CMP   #$01
   BEQ   .if_end@13
.check@ssa_block@2:
   LDX   #$02
.if_end@13:
   STX   __local_check__fail
   LDX   #$00
   LDA   #$07
   CMP   v4
   TXA
   SBC   v4+1
   TXA
   SBC   v4+2
   TXA
   SBC   v4+3
   TXA
   ROL
   CMP   v0
   BEQ   .cmp_true@3
   TXA
   JMP   .cmp_end@4
.cmp_true@3:
   LDA   #$01
.cmp_end@4:
   STA   __local_check__r_1
   CPX   __local_check__r_1
   TXA
   ROL
   CMP   #$01
   BEQ   .if_end@14
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@14:
   LDA   v4
   ORA   v4+1
   BEQ   .if_end@15
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@15:
   LDA   v3
   EOR   #$FF
   STA   __local_check__r_0
   TXA
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   __local_check__r_0
   BEQ   .if_end@16
.jcmp_skip@5:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@16:
   LDA   v0
   BEQ   .if_end@17
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@17:
   LDA   v2
   ORA   v2+1
   BEQ   .if_end@18
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@18:
   LDA   v2
   ORA   v2+1
   BEQ   .if_end@19
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@19:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v0:
   DS.B  1

v1:
   DS.B  4

v2:
   DS.B  2

v4:
   DS.B  4

v5:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$FF
   STA   v3
   RTS
