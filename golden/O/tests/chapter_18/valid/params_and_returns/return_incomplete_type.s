SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_increment_struct__param_0	EQU	$80
__zpabi_increment_struct__param_1	EQU	$81
__zpabi_increment_struct__param_2	EQU	$82
__zpabi_increment_struct__param_3	EQU	$83
__local_main__val_3	EQU	$84
__local_main__val_2	EQU	$85
__local_main__val_0	EQU	$87
__local_main__addr_%2	EQU	$88
__local_increment_struct__3	EQU	$8F
__local_increment_struct__4	EQU	$90
__local_increment_struct__5	EQU	$91

; @zp-link-meta-begin
; def increment_struct params=__zpabi_increment_struct__0_0,__zpabi_increment_struct__0_1,__zpabi_increment_struct__param_0,__zpabi_increment_struct__param_1,__zpabi_increment_struct__param_2,__zpabi_increment_struct__param_3 locals=__local_increment_struct__0,__local_increment_struct__1,__local_increment_struct__2,__local_increment_struct__3,__local_increment_struct__4,__local_increment_struct__5 indirect=false in_cycle=false param_regs=A,X,,,, changes=__zpabi_increment_struct__param_0,__zpabi_increment_struct__param_1,__zpabi_increment_struct__param_2,__zpabi_increment_struct__param_3
; def main params= locals=__local_main__val_3,__local_main__val_2,__local_main__val_1,__local_main__val_0,__local_main__addr_%2,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call main -> increment_struct
; item main section=.text local=false zero=false
; item increment_struct section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_increment_struct__param_0
   LDA   #$00
   STA   __zpabi_increment_struct__param_1
   LDY   #$02
   STY   __zpabi_increment_struct__param_2
   STA   __zpabi_increment_struct__param_3
   LDX   #>__local_main__addr_%2
   LDA   #<__local_main__addr_%2
   JSR   increment_struct
   LDA   __local_main__addr_%2
   STA   __local_main__val_0
   LDA   __local_main__addr_%2+2
   STA   __local_main__val_2
   LDA   __local_main__addr_%2+3
   STA   __local_main__val_3
   LDA   __local_main__addr_%2+1
   BNE   .main@jthread@0
   LDA   __local_main__val_0
   CMP   #$02
   BNE   .main@jthread@0
   LDA   __local_main__val_3
   BNE   .main@jthread@0
   LDA   __local_main__val_2
   CMP   #$03
   BEQ   .if_end@2
.main@jthread@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@2:
   LDX   #$00
   TXA
   RTS

increment_struct:
   SUBROUTINE

   STA   __local_increment_struct__4
   STX   __local_increment_struct__5
   LDA   __zpabi_increment_struct__param_0+1
   STA   __local_increment_struct__3
   LDA   __zpabi_increment_struct__param_0
   CLC
   ADC   #$01
   BCC   .carry_inc@0
   INC   __local_increment_struct__3
.carry_inc@0:
   STA   __zpabi_increment_struct__param_0
   LDA   __local_increment_struct__3
   STA   __zpabi_increment_struct__param_0+1
   LDA   __zpabi_increment_struct__param_0+3
   STA   __local_increment_struct__3
   LDA   __zpabi_increment_struct__param_0+2
   CLC
   ADC   #$01
   BCC   .carry_inc@1
   INC   __local_increment_struct__3
.carry_inc@1:
   STA   __zpabi_increment_struct__param_0+2
   LDA   __local_increment_struct__3
   STA   __zpabi_increment_struct__param_0+3
   LDA   __zpabi_increment_struct__param_0
   LDY   #$00
   STA   (__local_increment_struct__4),Y
   LDA   __zpabi_increment_struct__param_1
   INY
   STA   (__local_increment_struct__4),Y
   LDA   __zpabi_increment_struct__param_2
   INY
   STA   (__local_increment_struct__4),Y
   LDA   __zpabi_increment_struct__param_3
   INY
   STA   (__local_increment_struct__4),Y
   RTS
