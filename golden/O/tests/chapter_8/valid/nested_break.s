SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80
__local_main__1	EQU	$81
__local_main__i_1	EQU	$82
__local_main__i_0	EQU	$83
__local_main__ans_1	EQU	$84
__local_main__ans_0	EQU	$85

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__i_1,__local_main__i_0,__local_main__ans_1,__local_main__ans_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=6 weights=0:8,1:1,2:8,3:16,4:1,5:2
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   __local_main__ans_0
   STA   __local_main__ans_1
   STA   __local_main__i_0
   STA   __local_main__i_1
.main@rot@1:
   LDA   __local_main__i_0
   STA   HARGS
   LDA   __local_main__i_1
   STA   HARGS+1
   LDA   #$02
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   STA   __local_main__0
   LDA   HARGS+5
   ASL   __local_main__0
   ROL
   STA   __local_main__1
   LDY   #$00
   LDX   #$00
.main@rot@0:
   LDA   __local_main__1
   CMP   __local_main__i_1
   BNE   .if_else@1
   LDA   __local_main__0
   CMP   __local_main__i_0
   BEQ   .loop@1_break
.if_else@1:
   LDA   __local_main__ans_0
   CLC
   ADC   __local_main__i_0
   STA   __local_main__ans_0
   LDA   __local_main__ans_1
   ADC   __local_main__i_1
   STA   __local_main__ans_1
   INY
   BNE   .loop@1_start
   INX
.loop@1_start:
   CPY   #$0A
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
.loop@1_break:
   INC   __local_main__i_0
   BNE   .loop@0_start
   INC   __local_main__i_1
.loop@0_start:
   LDA   __local_main__i_0
   CMP   #$0A
   LDA   __local_main__i_1
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@1
   LDX   __local_main__ans_1
   LDA   __local_main__ans_0
   RTS
