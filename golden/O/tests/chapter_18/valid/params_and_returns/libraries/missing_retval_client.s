SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_missing_return_value__i_0	EQU	$80
__zpabi_missing_return_value__i_1	EQU	$81
__local_main__1	EQU	$83
__local_main__array	EQU	$84
__local_main__addr_%7	EQU	$8C

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__array,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__addr_%7,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__21,__local_main__22,__local_main__23,__local_main__24,__local_main__25,__local_main__26,__local_main__27,__local_main__28,__local_main__29,__local_main__30,__local_main__31,__local_main__32,__local_main__33,__local_main__34 indirect=false in_cycle=false
; ext missing_return_value params=__zpabi_missing_return_value__0_0,__zpabi_missing_return_value__0_1,__zpabi_missing_return_value__i_0,__zpabi_missing_return_value__i_1 param_regs=A,X,,
; call main -> missing_return_value
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$01
   STA   __local_main__array
   LDA   #$00
   STA   __local_main__array+1
   LDY   #$02
   STY   __local_main__array+2
   STA   __local_main__array+3
   INY
   STY   __local_main__array+4
   STA   __local_main__array+5
   INY
   STY   __local_main__array+6
   STA   __local_main__array+7
   LDA   #<(__local_main__array+4)
   STA   __zpabi_missing_return_value__i_0
   LDA   #>(__local_main__array+4)
   STA   __zpabi_missing_return_value__i_1
   LDX   #>__local_main__addr_%7
   LDA   #<__local_main__addr_%7
   JSR   missing_return_value
   LDA   __local_main__array+4
   STA   __local_main__1
   LDA   __local_main__array+5
   BNE   .thread@0
   LDA   __local_main__1
   CMP   #$0A
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDX   #$00
   RTS
