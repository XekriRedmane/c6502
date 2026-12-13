SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__autom_2,__local_main__autom_0,__local_main__0,__local_main__1,__local_main__autom_3,__local_main__autom_1 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item @2.stat section=.data local=true zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$00
   LDX   #$00
   BEQ   .loop@0_start
.main@rot@0:
   INC   @2.stat
   BNE   .inc_done@0
   INC   @2.stat+1
.inc_done@0:
   INC   @2.stat+2
   BNE   .inc_done@1
   INC   @2.stat+3
.inc_done@1:
   CPX   #$00
   BNE   .if_end@0
   CPY   #$09
   BNE   .if_end@0
   LDA   @2.stat+1
   BNE   .main@jthread@0
   LDA   @2.stat
   CMP   #$0B
   BNE   .main@jthread@0
   LDA   @2.stat+3
   BNE   .main@jthread@0
   LDA   @2.stat+2
   CMP   #$0C
   BEQ   .if_end@0
.main@jthread@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   INY
   BNE   .loop@0_start
   INX
.loop@0_start:
   CPY   #$0A
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   LDX   #$00
   TXA
   RTS

@2.stat:
   DC.W  $0001
   DC.W  $0002
