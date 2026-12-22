SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__y_1	EQU	$80
__local_main__y_0	EQU	$81
__local_main__x_1	EQU	$82
__local_main__x_0	EQU	$83

; @zp-link-meta-begin
; def main params= locals=__local_main__y_1,__local_main__y_0,__local_main__x_1,__local_main__x_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=8 weights=0:1,1:8,2:8,3:16,4:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$00
   LDX   #$00
   LDA   #$64
   STA   __local_main__x_0
   LDA   #$00
   STA   __local_main__x_1
.main@rot@1:
   LDA   __local_main__x_0
   SEC
   SBC   #$0A
   STA   __local_main__x_0
   BCS   .carry_inc@0
   DEC   __local_main__x_1
.carry_inc@0:
   LDA   #$0A
   STA   __local_main__y_0
   LDA   #$00
   STA   __local_main__y_1
.main@rot@0:
   INY
   BNE   .inc_done@0
   INX
.inc_done@0:
   LDA   __local_main__y_0
   SEC
   SBC   #$01
   STA   __local_main__y_0
   BCS   .loop@1_continue
   DEC   __local_main__y_1
.loop@1_continue:
   ORA   __local_main__y_1
   BNE   .main@rot@0
   LDA   __local_main__x_0
   ORA   __local_main__x_1
   BNE   .main@rot@1
   CPX   #$00
   BNE   .and_false@0
   CPY   #$64
   BNE   .and_false@0
   LDA   __local_main__x_0
   ORA   __local_main__x_1
   BNE   .and_false@0
   LDA   #$01
   RTS
.and_false@0:
   LDA   #$00
   TAX
   RTS
