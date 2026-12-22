SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__j_1	EQU	$82
__local_main__j_0	EQU	$83
__local_main__2	EQU	$84
__local_main__3	EQU	$85
__local_main__i_0	EQU	$86
__local_main__i_1	EQU	$87
__local_main__4	EQU	$88
__local_main__auto_array	EQU	$89

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__j_1,__local_main__j_0,__local_main__2,__local_main__3,__local_main__i_0,__local_main__i_1,__local_main__4,__local_main__auto_array,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item str@0 section=.rodata local=true zero=false
; item str@1 section=.rodata local=true zero=false
; item static_array section=.data local=false zero=false
; branches main count=13 weights=0:8,1:8,3:8,4:8,5:16,6:1,7:2,8:8,9:8,10:16,11:1,12:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$6C
   STA   __local_main__auto_array
   LDA   #$6D
   STA   __local_main__auto_array+1
   LDA   #$6E
   STA   __local_main__auto_array+2
   LDA   #$6F
   STA   __local_main__auto_array+3
   LDA   #$70
   STA   __local_main__auto_array+4
   LDA   #$00
   STA   __local_main__auto_array+5
   STA   __local_main__i_0
   LDY   #$00
.main@rot@1:
   LDA   __local_main__i_0
   ASL
   ASL
   STA   __local_main__3
   LDA   #$00
   STA   __local_main__2
   STA   __local_main__j_0
   CLC
.main@rot@0:
   LDA   __local_main__2
   ADC   __local_main__3
   TAX
   LDA   static_array,X
   STA   __local_main__j_1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   PHA
   LDA   __local_main__3
   CLC
   ADC   __local_main__2
   TAX
   PLA
   BNE   .jcmp_skip@2
   LDA   __local_main__j_1
   CMP   str@0,X
   BEQ   .if_end@0
.jcmp_skip@2:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   INC   __local_main__2
   BNE   .loop@1_start
   INC   __local_main__j_0
.loop@1_start:
   LDA   __local_main__2
   CMP   #$04
   LDA   __local_main__j_0
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   INC   __local_main__i_0
   BNE   .loop@0_start
   INY
.loop@0_start:
   LDA   __local_main__i_0
   CMP   #$03
   TYA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@1
   LDA   #$00
   STA   __local_main__4
   STA   __local_main__i_1
.main@rot@3:
   LDA   __local_main__4
   ASL
   CLC
   ADC   __local_main__4
   STA   __local_main__i_0
   CLC
   ADC   #<__local_main__auto_array
   STA   __local_main__2
   LDA   #>__local_main__auto_array
   ADC   #$00
   STA   __local_main__3
   LDA   #$00
   STA   __local_main__j_0
   STA   __local_main__j_1
   CLC
.main@rot@2:
   LDY   __local_main__j_0
   TYA
   ADC   __local_main__i_0
   TAX
   LDA   (__local_main__2),Y
   CMP   str@1,X
   BEQ   .if_end@1
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   INC   __local_main__j_0
   BNE   .loop@3_start
   INC   __local_main__j_1
.loop@3_start:
   LDA   __local_main__j_0
   CMP   #$03
   LDA   __local_main__j_1
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@2
   INC   __local_main__4
   BNE   .loop@2_start
   INC   __local_main__i_1
.loop@2_start:
   LDA   __local_main__4
   CMP   #$02
   LDA   __local_main__i_1
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@3
   LDX   #$00
   TXA
   RTS

str@0:
   DC.B  $61, $62, $63, $64, $65, $66, $67, $68, $69, $6A, $6B, $00

str@1:
   DC.B  $6C, $6D, $6E, $6F, $70, $00

static_array:
   DC.B  $61, $62, $63, $64
   DC.B  $65, $66, $67, $68
   DC.B  $69, $6A, $6B, $00
