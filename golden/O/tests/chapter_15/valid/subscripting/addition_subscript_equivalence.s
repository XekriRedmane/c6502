SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80
__local_main__1	EQU	$81
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_main__j_0	EQU	$84
__local_main__4	EQU	$85
__local_main__5	EQU	$86
__local_main__6	EQU	$87
__local_main__7	EQU	$88
__local_main__i	EQU	$89
__local_main__j_1	EQU	$8A
__local_main__8	EQU	$8B
__local_main__9	EQU	$8C
__local_main__10	EQU	$8D
__local_main__11	EQU	$8E
__local_main__12	EQU	$8F
__local_main__13	EQU	$90

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__j_0,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__i,__local_main__j_1,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item x section=.bss local=false zero=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   __local_main__i
.loop@0_start:
   ASL
   STA   __local_main__j_0
   LDA   #$00
   ROL
   ASL   __local_main__j_0
   ROL
   STA   __local_main__4
   LDA   __local_main__j_0
   CLC
   ADC   __local_main__i
   STA   __local_main__7
   LDA   __local_main__4
   ADC   #$00
   STA   __local_main__6
   LDA   __local_main__j_0
   ASL
   STA   __local_main__2
   LDA   __local_main__4
   ROL
   ASL   __local_main__2
   ROL
   STA   __local_main__3
   LDA   __local_main__2
   CLC
   ADC   __local_main__j_0
   STA   __local_main__1
   LDA   __local_main__3
   ADC   __local_main__4
   STA   __local_main__0
   LDA   #<x
   CLC
   ADC   __local_main__1
   STA   __local_main__5
   LDA   #>x
   ADC   __local_main__0
   STA   __local_main__4
   LDA   #$00
   STA   __local_main__j_0
.loop@1_start:
   LDA   __local_main__7
   CLC
   ADC   __local_main__j_0
   STA   __local_main__3
   LDA   __local_main__6
   ADC   #$00
   STA   __local_main__2
   LDA   __local_main__j_0
   ASL
   ASL
   CLC
   ADC   __local_main__5
   STA   __local_main__0
   LDA   __local_main__4
   ADC   #$00
   STA   __local_main__1
   LDA   __local_main__3
   LDY   #$00
   STA   (__local_main__0),Y
   LDA   __local_main__2
   INY
   STA   (__local_main__0),Y
   LDA   #$00
   INY
   STA   (__local_main__0),Y
   INY
   STA   (__local_main__0),Y
   INC   __local_main__j_0
   LDA   __local_main__j_0
   CMP   #$05
   BNE   .loop@1_start
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$64
   BEQ   .lb_skip@0
   JMP   .loop@0_start
.lb_skip@0:
   LDA   x+412
   STA   __local_main__3
   LDA   x+413
   STA   __local_main__2
   LDA   x+414
   STA   __local_main__1
   LDA   x+415
   STA   __local_main__0
   CMP   __local_main__0
   BNE   .jcmp_skip@0
   LDA   __local_main__1
   CMP   __local_main__1
   BNE   .jcmp_skip@0
   LDA   __local_main__2
   CMP   __local_main__2
   BNE   .jcmp_skip@0
   LDA   __local_main__3
   CMP   __local_main__3
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDA   #>(x+1812)
   CMP   #>(x+1812)
   BNE   .jcmp_skip@1
   LDA   #<(x+1812)
   CMP   #<(x+1812)
   BEQ   .if_end@1
.jcmp_skip@1:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   LDA   #$00
   STA   __local_main__13
   LDX   #$00
.loop@2_start:
   LDA   __local_main__13
   CMP   #$64
   TXA
   SBC   #$00
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BPL   .loop@2_break
   LDA   __local_main__13
   ASL
   STA   __local_main__j_0
   STX   __local_main__4
   ROL   __local_main__4
   ASL   __local_main__j_0
   ROL   __local_main__4
   LDA   __local_main__j_0
   ASL
   STA   __local_main__2
   LDA   __local_main__4
   ROL
   ASL   __local_main__2
   ROL
   STA   __local_main__3
   LDA   __local_main__2
   CLC
   ADC   __local_main__j_0
   STA   __local_main__1
   LDA   __local_main__3
   ADC   __local_main__4
   STA   __local_main__0
   LDA   #<x
   CLC
   ADC   __local_main__1
   STA   __local_main__12
   LDA   #>x
   ADC   __local_main__0
   STA   __local_main__11
   STA   __local_main__10
   LDA   __local_main__12
   STA   __local_main__9
   LDA   #$00
   STA   __local_main__8
   LDY   #$00
   STY   __local_main__j_1
.loop@3_start:
   LDA   __local_main__8
   CMP   #$05
   LDA   __local_main__j_1
   SBC   #$00
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BMI   .main@reach@0
.loop@3_break:
   INC   __local_main__13
   BNE   .loop@2_start
   INX
   JMP   .loop@2_start
.loop@2_break:
   LDA   #$F0
   STA   x+1516
   LDA   #$55
   STA   x+1517
   LDA   #$00
   STA   x+1518
   STA   x+1519
   BNE   .jcmp_skip@5
   LDA   #$55
   CMP   #$55
   BNE   .jcmp_skip@5
   LDA   #$F0
   CMP   #$F0
   BEQ   .if_end@3
.jcmp_skip@5:
   LDX   #$00
   LDA   #$04
   RTS
.if_end@3:
   LDX   #$00
   TXA
   RTS
.if_end@2:
   INC   __local_main__8
   BNE   .inc_done@0
   INC   __local_main__j_1
.inc_done@0:
   LDA   __local_main__9
   CLC
   ADC   #$04
   STA   __local_main__9
   BCC   .loop@3_start
   INC   __local_main__10
   BCS   .loop@3_start
.main@reach@0:
   LDY   #$00
   LDA   (__local_main__9),Y
   STA   __local_main__i
   INY
   LDA   (__local_main__9),Y
   STA   __local_main__7
   INY
   LDA   (__local_main__9),Y
   STA   __local_main__6
   LDA   __local_main__8
   ASL
   ASL
   CLC
   ADC   __local_main__12
   STA   __local_main__j_0
   LDA   __local_main__11
   ADC   #$00
   STA   __local_main__4
   LDY   #$00
   LDA   (__local_main__j_0),Y
   STA   __local_main__3
   INY
   LDA   (__local_main__j_0),Y
   STA   __local_main__2
   INY
   LDA   (__local_main__j_0),Y
   STA   __local_main__1
   INY
   LDA   (__local_main__j_0),Y
   STA   __local_main__0
   LDA   (__local_main__9),Y
   CMP   __local_main__0
   BNE   .jcmp_skip@4
   LDA   __local_main__6
   CMP   __local_main__1
   BNE   .jcmp_skip@4
   LDA   __local_main__7
   CMP   __local_main__2
   BNE   .jcmp_skip@4
   LDA   __local_main__i
   CMP   __local_main__3
   BEQ   .if_end@2
.jcmp_skip@4:
   LDX   #$00
   LDA   #$03
   RTS

x:
   DS.B  2000
