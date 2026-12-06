SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_overlap_with_pointer__ptr_0	EQU	$80
__zpabi_overlap_with_pointer__ptr_1	EQU	$81
__local_main__1	EQU	$83
__local_main__2	EQU	$84
__local_main__3	EQU	$85
__local_main__addr_%0	EQU	$86
__local_main__my_struct	EQU	$92
__local_main__addr_%19	EQU	$9E

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__addr_%0,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__my_struct,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__21,__local_main__22,__local_main__23,__local_main__24,__local_main__25,__local_main__26,__local_main__27,__local_main__addr_%19,__local_main__29,__local_main__30,__local_main__31,__local_main__32,__local_main__33,__local_main__34,__local_main__35,__local_main__36,__local_main__37,__local_main__38,__local_main__39 indirect=false in_cycle=false
; ext overlap_with_globvar params=__zpabi_overlap_with_globvar__0_0,__zpabi_overlap_with_globvar__0_1 param_regs=A,X
; ext overlap_with_pointer params=__zpabi_overlap_with_pointer__0_0,__zpabi_overlap_with_pointer__0_1,__zpabi_overlap_with_pointer__ptr_0,__zpabi_overlap_with_pointer__ptr_1 param_regs=A,X,,
; call main -> overlap_with_globvar
; call main -> overlap_with_pointer
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDX   #>__local_main__addr_%0
   LDA   #<__local_main__addr_%0
   JSR   overlap_with_globvar
   LDA   __local_main__addr_%0
   STA   globvar
   STA   __local_main__3
   LDA   __local_main__addr_%0+1
   STA   globvar+1
   STA   __local_main__2
   LDA   __local_main__addr_%0+2
   STA   globvar+2
   STA   __local_main__1
   LDA   __local_main__addr_%0+4
   STA   globvar+4
   LDA   __local_main__addr_%0+5
   STA   globvar+5
   LDA   __local_main__addr_%0+6
   STA   globvar+6
   LDA   __local_main__addr_%0+7
   STA   globvar+7
   LDA   __local_main__addr_%0+8
   STA   globvar+8
   LDA   __local_main__addr_%0+9
   STA   globvar+9
   LDA   __local_main__addr_%0+10
   STA   globvar+10
   LDA   __local_main__addr_%0+11
   STA   globvar+11
   LDA   __local_main__addr_%0+3
   STA   globvar+3
   BNE   .main@jthread@1
   LDA   __local_main__1
   BNE   .main@jthread@1
   LDA   __local_main__2
   CMP   #$01
   BNE   .main@jthread@1
   LDA   __local_main__3
   CMP   #$90
   BNE   .main@jthread@1
   LDA   globvar+4
   STA   __local_main__3
   LDA   globvar+5
   STA   __local_main__2
   LDA   globvar+6
   STA   __local_main__1
   LDA   globvar+7
   BNE   .main@jthread@1
   LDA   __local_main__1
   BNE   .main@jthread@1
   LDA   __local_main__2
   CMP   #$01
   BNE   .main@jthread@1
   LDA   __local_main__3
   CMP   #$F4
   BNE   .main@jthread@1
   LDA   globvar+8
   STA   __local_main__3
   LDA   globvar+9
   STA   __local_main__2
   LDA   globvar+10
   STA   __local_main__1
   LDA   globvar+11
   BNE   .main@jthread@1
   LDA   __local_main__1
   BNE   .main@jthread@1
   LDA   __local_main__2
   CMP   #$02
   BNE   .main@jthread@1
   LDA   __local_main__3
   CMP   #$58
   BEQ   .if_end@4
.main@jthread@1:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@4:
   LDA   #$0A
   STA   __local_main__my_struct
   LDA   #$00
   STA   __local_main__my_struct+1
   LDY   #$00
   STY   __local_main__my_struct+2
   STA   __local_main__my_struct+3
   LDY   #$09
   STY   __local_main__my_struct+4
   LDY   #$00
   STY   __local_main__my_struct+5
   STY   __local_main__my_struct+6
   STA   __local_main__my_struct+7
   LDY   #$08
   STY   __local_main__my_struct+8
   LDY   #$00
   STY   __local_main__my_struct+9
   STY   __local_main__my_struct+10
   STA   __local_main__my_struct+11
   LDA   #<__local_main__my_struct
   STA   __zpabi_overlap_with_pointer__ptr_0
   LDA   #>__local_main__my_struct
   STA   __zpabi_overlap_with_pointer__ptr_1
   LDX   #>__local_main__addr_%19
   LDA   #<__local_main__addr_%19
   JSR   overlap_with_pointer
   LDA   __local_main__addr_%19
   STA   __local_main__3
   LDA   __local_main__addr_%19+1
   STA   __local_main__2
   LDA   __local_main__addr_%19+2
   STA   __local_main__1
   LDA   __local_main__addr_%19+4
   STA   __local_main__my_struct+4
   LDA   __local_main__addr_%19+5
   STA   __local_main__my_struct+5
   LDA   __local_main__addr_%19+6
   STA   __local_main__my_struct+6
   LDA   __local_main__addr_%19+7
   STA   __local_main__my_struct+7
   LDA   __local_main__addr_%19+8
   STA   __local_main__my_struct+8
   LDA   __local_main__addr_%19+9
   STA   __local_main__my_struct+9
   LDA   __local_main__addr_%19+10
   STA   __local_main__my_struct+10
   LDA   __local_main__addr_%19+11
   STA   __local_main__my_struct+11
   LDA   __local_main__addr_%19+3
   BNE   .main@jthread@3
   LDA   __local_main__1
   BNE   .main@jthread@3
   LDA   __local_main__2
   BNE   .main@jthread@3
   LDA   __local_main__3
   CMP   #$14
   BNE   .main@jthread@3
   LDA   __local_main__my_struct+4
   STA   __local_main__3
   LDA   __local_main__my_struct+5
   STA   __local_main__2
   LDA   __local_main__my_struct+6
   STA   __local_main__1
   LDA   __local_main__my_struct+7
   BNE   .main@jthread@3
   LDA   __local_main__1
   BNE   .main@jthread@3
   LDA   __local_main__2
   BNE   .main@jthread@3
   LDA   __local_main__3
   CMP   #$12
   BNE   .main@jthread@3
   LDA   __local_main__my_struct+8
   STA   __local_main__3
   LDA   __local_main__my_struct+9
   STA   __local_main__2
   LDA   __local_main__my_struct+10
   STA   __local_main__1
   LDA   __local_main__my_struct+11
   BNE   .main@jthread@3
   LDA   __local_main__1
   BNE   .main@jthread@3
   LDA   __local_main__2
   BNE   .main@jthread@3
   LDA   __local_main__3
   CMP   #$10
   BEQ   .if_end@9
.main@jthread@3:
   LDX   #$00
   LDA   #$04
   RTS
.if_end@9:
   LDX   #$00
   TXA
   RTS
