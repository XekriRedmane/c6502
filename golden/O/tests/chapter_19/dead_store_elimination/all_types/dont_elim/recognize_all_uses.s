SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_test_add_ptr__ptr_0	EQU	$80
__zpabi_test_copyfromoffset__arg_0	EQU	$80
__zpabi_test_copytooffset__flag_0	EQU	$80
__zpabi_test_double_to_int__arg_0	EQU	$80
__zpabi_test_double_to_uint__arg_0	EQU	$80
__zpabi_test_int_to_double__arg_0	EQU	$80
__zpabi_test_load__ptr1_0	EQU	$80
__zpabi_test_sign_extend__arg_0	EQU	$80
__zpabi_test_store__ptr1_0	EQU	$80
__zpabi_test_truncate__arg_0	EQU	$80
__zpabi_test_uint_to_double__arg_0	EQU	$80
__zpabi_test_zero_extend__arg_0	EQU	$80
__zpabi_test_add_ptr__ptr_1	EQU	$81
__zpabi_test_copyfromoffset__arg_1	EQU	$81
__zpabi_test_copytooffset__flag_1	EQU	$81
__zpabi_test_double_to_int__arg_1	EQU	$81
__zpabi_test_double_to_uint__arg_1	EQU	$81
__zpabi_test_int_to_double__arg_1	EQU	$81
__zpabi_test_load__ptr1_1	EQU	$81
__zpabi_test_sign_extend__arg_1	EQU	$81
__zpabi_test_store__ptr1_1	EQU	$81
__zpabi_test_truncate__arg_1	EQU	$81
__zpabi_test_uint_to_double__arg_1	EQU	$81
__zpabi_test_zero_extend__arg_1	EQU	$81
__local_test_sign_extend__arg_1	EQU	$82
__local_test_uint_to_double__arg_1	EQU	$82
__local_test_zero_extend__arg_1	EQU	$82
__zpabi_test_add_ptr__index_0	EQU	$82
__zpabi_test_copyfromoffset__arg_2	EQU	$82
__zpabi_test_copytooffset__arg_0	EQU	$82
__zpabi_test_double_to_int__arg_2	EQU	$82
__zpabi_test_double_to_uint__arg_2	EQU	$82
__zpabi_test_int_to_double__arg_2	EQU	$82
__zpabi_test_load__ptr2_0	EQU	$82
__zpabi_test_store__ptr2_0	EQU	$82
__zpabi_test_truncate__arg_2	EQU	$82
__zpabi_test_add_ptr__index_1	EQU	$83
__zpabi_test_copyfromoffset__arg_3	EQU	$83
__zpabi_test_copytooffset__arg_1	EQU	$83
__zpabi_test_double_to_int__arg_3	EQU	$83
__zpabi_test_double_to_uint__arg_3	EQU	$83
__zpabi_test_int_to_double__arg_3	EQU	$83
__zpabi_test_load__ptr2_1	EQU	$83
__zpabi_test_store__ptr2_1	EQU	$83
__zpabi_test_truncate__arg_3	EQU	$83
__local_test_int_to_double__arg_3	EQU	$84
__local_test_truncate__arg	EQU	$84
__zpabi_test_add_ptr__index_2	EQU	$84
__zpabi_test_copyfromoffset__arg_4	EQU	$84
__zpabi_test_double_to_int__arg_4	EQU	$84
__zpabi_test_double_to_uint__arg_4	EQU	$84
__zpabi_test_store__val_0	EQU	$84
__local_test_load__ptr1	EQU	$85
__zpabi_test_add_ptr__index_3	EQU	$85
__zpabi_test_copyfromoffset__arg_5	EQU	$85
__zpabi_test_double_to_int__arg_5	EQU	$85
__zpabi_test_double_to_uint__arg_5	EQU	$85
__zpabi_test_store__val_1	EQU	$85
__local_test_add_ptr__ptr_0	EQU	$86
__local_test_copytooffset__my_struct_5	EQU	$86
__local_test_load__0	EQU	$86
__zpabi_test_double_to_int__arg_6	EQU	$86
__zpabi_test_double_to_uint__arg_6	EQU	$86
__zpabi_test_store__val_2	EQU	$86
__local_test_add_ptr__flag_0	EQU	$87
__local_test_copytooffset__my_struct_4	EQU	$87
__local_test_load__flag_0	EQU	$87
__zpabi_test_double_to_int__arg_7	EQU	$87
__zpabi_test_double_to_uint__arg_7	EQU	$87
__zpabi_test_store__val_3	EQU	$87
__local_test_copytooffset__my_struct_1	EQU	$88
__local_main__1	EQU	$89
__local_test_store__val_2	EQU	$89
__local_test_copytooffset__0	EQU	$8A
__local_test_copytooffset__1	EQU	$8B
__local_test_store__ptr1	EQU	$8C
__local_test_copyfromoffset__flag_0	EQU	$8D
__local_test_store__0	EQU	$8D
__local_test_double_to_int__arg_7	EQU	$90
__local_test_double_to_uint__arg_7	EQU	$90

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; def test_add_ptr params=__zpabi_test_add_ptr__flag_0,__zpabi_test_add_ptr__flag_1,__zpabi_test_add_ptr__ptr_0,__zpabi_test_add_ptr__ptr_1,__zpabi_test_add_ptr__index_0,__zpabi_test_add_ptr__index_1,__zpabi_test_add_ptr__index_2,__zpabi_test_add_ptr__index_3 locals=__local_test_add_ptr__ptr_0,__local_test_add_ptr__flag_0,__local_test_add_ptr__index_1,__local_test_add_ptr__ptr_1 indirect=false in_cycle=false param_regs=A,X,,,,,, changes=__zpabi_test_add_ptr__ptr_1,__zpabi_test_add_ptr__index_1
; def test_copyfromoffset params=__zpabi_test_copyfromoffset__flag_0,__zpabi_test_copyfromoffset__flag_1,__zpabi_test_copyfromoffset__arg_0,__zpabi_test_copyfromoffset__arg_1,__zpabi_test_copyfromoffset__arg_2,__zpabi_test_copyfromoffset__arg_3,__zpabi_test_copyfromoffset__arg_4,__zpabi_test_copyfromoffset__arg_5 locals=__local_test_copyfromoffset__other_struct_5,__local_test_copyfromoffset__other_struct_4,__local_test_copyfromoffset__other_struct_3,__local_test_copyfromoffset__other_struct_2,__local_test_copyfromoffset__other_struct_1,__local_test_copyfromoffset__other_struct_0,__local_test_copyfromoffset__flag_1,__local_test_copyfromoffset__flag_0 indirect=false in_cycle=false param_regs=A,X,,,,,, changes=__zpabi_test_copyfromoffset__arg_0,__zpabi_test_copyfromoffset__arg_1,__zpabi_test_copyfromoffset__arg_2,__zpabi_test_copyfromoffset__arg_3,__zpabi_test_copyfromoffset__arg_4,__zpabi_test_copyfromoffset__arg_5
; def test_copytooffset params=__zpabi_test_copytooffset__0_0,__zpabi_test_copytooffset__0_1,__zpabi_test_copytooffset__flag_0,__zpabi_test_copytooffset__flag_1,__zpabi_test_copytooffset__arg_0,__zpabi_test_copytooffset__arg_1 locals=__local_test_copytooffset__arg_1,__local_test_copytooffset__arg_0,__local_test_copytooffset__my_struct_5,__local_test_copytooffset__my_struct_4,__local_test_copytooffset__my_struct_1,__local_test_copytooffset__my_struct_0,__local_test_copytooffset__0,__local_test_copytooffset__1 indirect=false in_cycle=false param_regs=A,X,,,, changes=__zpabi_test_copytooffset__arg_0,__zpabi_test_copytooffset__arg_1
; def test_double_to_int params=__zpabi_test_double_to_int__flag_0,__zpabi_test_double_to_int__flag_1,__zpabi_test_double_to_int__arg_0,__zpabi_test_double_to_int__arg_1,__zpabi_test_double_to_int__arg_2,__zpabi_test_double_to_int__arg_3,__zpabi_test_double_to_int__arg_4,__zpabi_test_double_to_int__arg_5,__zpabi_test_double_to_int__arg_6,__zpabi_test_double_to_int__arg_7 locals=__local_test_double_to_int__arg_7,__local_test_double_to_int__arg_6,__local_test_double_to_int__arg_5,__local_test_double_to_int__arg_4,__local_test_double_to_int__arg_3,__local_test_double_to_int__arg_2,__local_test_double_to_int__arg_1,__local_test_double_to_int__arg_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,
; def test_double_to_uint params=__zpabi_test_double_to_uint__flag_0,__zpabi_test_double_to_uint__flag_1,__zpabi_test_double_to_uint__arg_0,__zpabi_test_double_to_uint__arg_1,__zpabi_test_double_to_uint__arg_2,__zpabi_test_double_to_uint__arg_3,__zpabi_test_double_to_uint__arg_4,__zpabi_test_double_to_uint__arg_5,__zpabi_test_double_to_uint__arg_6,__zpabi_test_double_to_uint__arg_7 locals=__local_test_double_to_uint__arg_7,__local_test_double_to_uint__arg_6,__local_test_double_to_uint__arg_5,__local_test_double_to_uint__arg_4,__local_test_double_to_uint__arg_3,__local_test_double_to_uint__arg_2,__local_test_double_to_uint__arg_1,__local_test_double_to_uint__arg_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,
; def test_int_to_double params=__zpabi_test_int_to_double__flag_0,__zpabi_test_int_to_double__flag_1,__zpabi_test_int_to_double__arg_0,__zpabi_test_int_to_double__arg_1,__zpabi_test_int_to_double__arg_2,__zpabi_test_int_to_double__arg_3 locals=__local_test_int_to_double__arg_3,__local_test_int_to_double__arg_2,__local_test_int_to_double__arg_1,__local_test_int_to_double__arg_0 indirect=false in_cycle=false param_regs=A,X,,,,
; def test_load params=__zpabi_test_load__flag_0,__zpabi_test_load__flag_1,__zpabi_test_load__ptr1_0,__zpabi_test_load__ptr1_1,__zpabi_test_load__ptr2_0,__zpabi_test_load__ptr2_1 locals=__local_test_load__flag_1,__local_test_load__ptr1,__local_test_load__0,__local_test_load__flag_0 indirect=false in_cycle=false param_regs=A,X,,,,
; def test_sign_extend params=__zpabi_test_sign_extend__flag_0,__zpabi_test_sign_extend__flag_1,__zpabi_test_sign_extend__arg_0,__zpabi_test_sign_extend__arg_1 locals=__local_test_sign_extend__arg_1,__local_test_sign_extend__arg_0 indirect=false in_cycle=false param_regs=A,X,, changes=__zpabi_test_sign_extend__arg_0
; def test_store params=__zpabi_test_store__flag_0,__zpabi_test_store__flag_1,__zpabi_test_store__ptr1_0,__zpabi_test_store__ptr1_1,__zpabi_test_store__ptr2_0,__zpabi_test_store__ptr2_1,__zpabi_test_store__val_0,__zpabi_test_store__val_1,__zpabi_test_store__val_2,__zpabi_test_store__val_3 locals=__local_test_store__val_3,__local_test_store__val_2,__local_test_store__val_1,__local_test_store__val_0,__local_test_store__ptr1,__local_test_store__0 indirect=false in_cycle=false param_regs=A,X,,,,,,,, changes=__zpabi_test_store__val_0,__zpabi_test_store__val_1,__zpabi_test_store__val_3
; def test_truncate params=__zpabi_test_truncate__flag_0,__zpabi_test_truncate__flag_1,__zpabi_test_truncate__arg_0,__zpabi_test_truncate__arg_1,__zpabi_test_truncate__arg_2,__zpabi_test_truncate__arg_3 locals=__local_test_truncate__arg,__local_test_truncate__flag_0 indirect=false in_cycle=false param_regs=A,X,,,, nz=true
; def test_uint_to_double params=__zpabi_test_uint_to_double__flag_0,__zpabi_test_uint_to_double__flag_1,__zpabi_test_uint_to_double__arg_0,__zpabi_test_uint_to_double__arg_1 locals=__local_test_uint_to_double__arg_1,__local_test_uint_to_double__arg_0 indirect=false in_cycle=false param_regs=A,X,,
; def test_zero_extend params=__zpabi_test_zero_extend__flag_0,__zpabi_test_zero_extend__flag_1,__zpabi_test_zero_extend__arg_0,__zpabi_test_zero_extend__arg_1 locals=__local_test_zero_extend__arg_1,__local_test_zero_extend__arg_0 indirect=false in_cycle=false param_regs=A,X,,
; call main -> test_double_to_int
; call main -> test_double_to_uint
; call main -> test_int_to_double
; call main -> test_sign_extend
; call main -> test_zero_extend
; item test_sign_extend section=.text local=false zero=false
; item test_zero_extend section=.text local=false zero=false
; item test_double_to_int section=.text local=false zero=false
; item test_int_to_double section=.text local=false zero=false
; item test_double_to_uint section=.text local=false zero=false
; item test_uint_to_double section=.text local=false zero=false
; item test_truncate section=.text local=false zero=false
; item test_add_ptr section=.text local=false zero=false
; item test_copyfromoffset section=.text local=false zero=false
; item test_copytooffset section=.text local=false zero=false
; item test_store section=.text local=false zero=false
; item test_load section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run4 section=.text local=true zero=false
; item main@run3 section=.text local=true zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; item @17.arr section=.data local=true zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

test_sign_extend:
   SUBROUTINE

   STX   __local_test_sign_extend__arg_1
   ORA   __local_test_sign_extend__arg_1
   BNE   .test_sign_extend@ssa_block@1
   LDA   __zpabi_test_sign_extend__arg_1
   JMP   .if_end@0
.test_sign_extend@ssa_block@1:
   LDA   #$FF
   STA   __zpabi_test_sign_extend__arg_0
.if_end@0:
   STA   __local_test_sign_extend__arg_1
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __zpabi_test_sign_extend__arg_0
   STA   HARGS+8
   LDA   __local_test_sign_extend__arg_1
   STA   HARGS+9
   RTS

test_zero_extend:
   SUBROUTINE

   STX   __local_test_zero_extend__arg_1
   ORA   __local_test_zero_extend__arg_1
   BNE   .test_zero_extend@ssa_block@1
   LDA   __zpabi_test_zero_extend__arg_0
   STA   HARGS+8
   LDA   __zpabi_test_zero_extend__arg_1
   STA   HARGS+9
   JMP   .if_end@1
.test_zero_extend@ssa_block@1:
   LDA   #$FF
   STA   HARGS+8
   LDY   #$FF
   STY   HARGS+9
.if_end@1:
   LDA   #$00
   STA   HARGS+10
   STA   HARGS+11
   RTS

test_double_to_int:
   SUBROUTINE

   STX   __local_test_double_to_int__arg_7
   ORA   __local_test_double_to_int__arg_7
   BEQ   .test_double_to_int@asm_ssa_split@0
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   LDA   #$30
   STA   HARGS+5
   LDA   #$6C
   STA   HARGS+6
   LDA   #$40
.if_end@2:
   STA   HARGS+7
   JSR   d2i
   LDA   HARGS+8
   LDX   HARGS+9
   RTS
.test_double_to_int@asm_ssa_split@0:
   LDA   __zpabi_test_double_to_int__arg_0
   STA   HARGS
   LDA   __zpabi_test_double_to_int__arg_1
   STA   HARGS+1
   LDA   __zpabi_test_double_to_int__arg_2
   STA   HARGS+2
   LDA   __zpabi_test_double_to_int__arg_3
   STA   HARGS+3
   LDA   __zpabi_test_double_to_int__arg_4
   STA   HARGS+4
   LDA   __zpabi_test_double_to_int__arg_5
   STA   HARGS+5
   LDA   __zpabi_test_double_to_int__arg_6
   STA   HARGS+6
   LDA   __zpabi_test_double_to_int__arg_7
   JMP   .if_end@2

test_int_to_double:
   SUBROUTINE

   STX   __local_test_int_to_double__arg_3
   ORA   __local_test_int_to_double__arg_3
   BEQ   .test_int_to_double@asm_ssa_split@0
   LDA   #$20
   STA   HARGS
   LDA   #$A1
   STA   HARGS+1
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
.if_end@3:
   STA   HARGS+3
   JSR   l2d
   LDX   #$07
.test_int_to_double@reroll@0:
   LDA   HARGS+4,X
   STA   HARGS+16,X
   DEX
   BPL   .test_int_to_double@reroll@0
   RTS
.test_int_to_double@asm_ssa_split@0:
   LDA   __zpabi_test_int_to_double__arg_0
   STA   HARGS
   LDA   __zpabi_test_int_to_double__arg_1
   STA   HARGS+1
   LDA   __zpabi_test_int_to_double__arg_2
   STA   HARGS+2
   LDA   __zpabi_test_int_to_double__arg_3
   JMP   .if_end@3

test_double_to_uint:
   SUBROUTINE

   STX   __local_test_double_to_uint__arg_7
   ORA   __local_test_double_to_uint__arg_7
   BEQ   .test_double_to_uint@asm_ssa_split@0
   LDA   #$9A
   STA   HARGS
   LDA   #$99
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   LDA   #$B9
   STA   HARGS+6
   LDA   #$43
.if_end@4:
   STA   HARGS+7
   JMP   d2ul
.test_double_to_uint@asm_ssa_split@0:
   LDA   __zpabi_test_double_to_uint__arg_0
   STA   HARGS
   LDA   __zpabi_test_double_to_uint__arg_1
   STA   HARGS+1
   LDA   __zpabi_test_double_to_uint__arg_2
   STA   HARGS+2
   LDA   __zpabi_test_double_to_uint__arg_3
   STA   HARGS+3
   LDA   __zpabi_test_double_to_uint__arg_4
   STA   HARGS+4
   LDA   __zpabi_test_double_to_uint__arg_5
   STA   HARGS+5
   LDA   __zpabi_test_double_to_uint__arg_6
   STA   HARGS+6
   LDA   __zpabi_test_double_to_uint__arg_7
   JMP   .if_end@4

test_uint_to_double:
   SUBROUTINE

   STX   __local_test_uint_to_double__arg_1
   ORA   __local_test_uint_to_double__arg_1
   BNE   .test_uint_to_double@ssa_block@1
   LDA   __zpabi_test_uint_to_double__arg_0
   STA   HARGS
   LDA   __zpabi_test_uint_to_double__arg_1
   STA   HARGS+1
   JMP   .if_end@5
.test_uint_to_double@ssa_block@1:
   LDA   #$02
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
.if_end@5:
   JSR   u2d
   LDX   #$07
.test_uint_to_double@reroll@0:
   LDA   HARGS+2,X
   STA   HARGS+16,X
   DEX
   BPL   .test_uint_to_double@reroll@0
   RTS

test_truncate:
   SUBROUTINE

   STX   __local_test_truncate__arg
   ORA   __local_test_truncate__arg
   BNE   .test_truncate@ssa_block@1
   LDA   __zpabi_test_truncate__arg_0
   RTS
.test_truncate@ssa_block@1:
   LDA   #$2C
   RTS

test_add_ptr:
   SUBROUTINE

   STA   __local_test_add_ptr__flag_0
   STX   __local_test_add_ptr__ptr_0
   ORA   __local_test_add_ptr__ptr_0
   BNE   .if_else@8
   LDA   #<@17.arr
   STA   __local_test_add_ptr__ptr_0
   LDA   #>@17.arr
   STA   __zpabi_test_add_ptr__ptr_1
   LDA   __zpabi_test_add_ptr__index_0
   STA   __local_test_add_ptr__flag_0
   JMP   .if_end@7
.if_else@8:
   TXA
   BEQ   .test_add_ptr@asm_ssa_block@1
.xjump@0:
   LDA   __zpabi_test_add_ptr__index_0
   STA   __local_test_add_ptr__flag_0
   JMP   .if_end@9
.test_add_ptr@asm_ssa_block@1:
   LDA   __local_test_add_ptr__flag_0
   CMP   #$01
   BNE   .xjump@0
   LDA   #$02
   STA   __local_test_add_ptr__flag_0
   LDA   #$00
   STA   __zpabi_test_add_ptr__index_1
.if_end@9:
   LDA   __zpabi_test_add_ptr__ptr_0
   STA   __local_test_add_ptr__ptr_0
.if_end@7:
   ASL   __local_test_add_ptr__flag_0
   ROL   __zpabi_test_add_ptr__index_1
   ASL   __local_test_add_ptr__flag_0
   ROL   __zpabi_test_add_ptr__index_1
   ASL   __local_test_add_ptr__flag_0
   ROL   __zpabi_test_add_ptr__index_1
   LDA   __local_test_add_ptr__ptr_0
   CLC
   ADC   __local_test_add_ptr__flag_0
   STA   __local_test_add_ptr__ptr_0
   LDA   __zpabi_test_add_ptr__ptr_1
   ADC   __zpabi_test_add_ptr__index_1
   TAX
   LDA   __local_test_add_ptr__ptr_0
   RTS

test_copyfromoffset:
   SUBROUTINE

   STA   __local_test_copyfromoffset__flag_0
   TXA
   ORA   __local_test_copyfromoffset__flag_0
   BEQ   .if_end@10
   LDA   #$00
   LDY   #$09
   STY   __zpabi_test_copyfromoffset__arg_2
   STA   __zpabi_test_copyfromoffset__arg_3
.if_end@10:
   LDX   __zpabi_test_copyfromoffset__arg_0+3
   LDA   __zpabi_test_copyfromoffset__arg_0+2
   RTS

test_copytooffset:
   SUBROUTINE

   STA   __local_test_copytooffset__0
   STX   __local_test_copytooffset__1
   LDA   #$00
   STA   __local_test_copytooffset__my_struct_1
   STA   __local_test_copytooffset__my_struct_5
   LDA   #$67
   STA   __local_test_copytooffset__my_struct_4
   LDA   __zpabi_test_copytooffset__flag_0
   ORA   __zpabi_test_copytooffset__flag_1
   BEQ   .if_end@11
   LDA   #$FF
   STA   __zpabi_test_copytooffset__arg_0
   LDY   #$FF
   STY   __zpabi_test_copytooffset__arg_1
.if_end@11:
   LDA   #$65
   LDY   #$00
   STA   (__local_test_copytooffset__0),Y
   LDA   __local_test_copytooffset__my_struct_1
   INY
   STA   (__local_test_copytooffset__0),Y
   LDA   __zpabi_test_copytooffset__arg_0
   INY
   STA   (__local_test_copytooffset__0),Y
   LDA   __zpabi_test_copytooffset__arg_1
   INY
   STA   (__local_test_copytooffset__0),Y
   LDA   __local_test_copytooffset__my_struct_4
   INY
   STA   (__local_test_copytooffset__0),Y
   LDA   __local_test_copytooffset__my_struct_5
   INY
   STA   (__local_test_copytooffset__0),Y
   RTS

test_store:
   SUBROUTINE

   STA   __local_test_store__val_2
   LDA   __zpabi_test_store__ptr1_0
   STA   __local_test_store__ptr1
   LDA   __zpabi_test_store__ptr1_1
   STA   __local_test_store__0
   TXA
   BNE   .if_end@12
   LDA   __local_test_store__val_2
   CMP   #$01
   BNE   .if_end@12
   LDA   __zpabi_test_store__ptr2_0
   STA   __local_test_store__ptr1
   LDA   __zpabi_test_store__ptr2_1
   STA   __local_test_store__0
.if_end@12:
   TXA
   BNE   .test_store@asm_ssa_split@0
   LDA   __local_test_store__val_2
   CMP   #$02
   BNE   .test_store@asm_ssa_split@0
   LDA   #$4D
   STA   __zpabi_test_store__val_0
   LDA   #$00
   STA   __zpabi_test_store__val_1
   STA   __local_test_store__val_2
   STA   __zpabi_test_store__val_3
.if_end@13:
   LDA   __zpabi_test_store__val_0
   LDY   #$00
   STA   (__local_test_store__ptr1),Y
   LDA   __zpabi_test_store__val_1
   INY
   STA   (__local_test_store__ptr1),Y
   LDA   __local_test_store__val_2
   INY
   STA   (__local_test_store__ptr1),Y
   LDA   __zpabi_test_store__val_3
   INY
   STA   (__local_test_store__ptr1),Y
   RTS
.test_store@asm_ssa_split@0:
   LDA   __zpabi_test_store__val_2
   STA   __local_test_store__val_2
   JMP   .if_end@13

test_load:
   SUBROUTINE

   STA   __local_test_load__flag_0
   LDA   __zpabi_test_load__ptr1_0
   STA   __local_test_load__ptr1
   LDA   __zpabi_test_load__ptr1_1
   STA   __local_test_load__0
   TXA
   ORA   __local_test_load__flag_0
   BEQ   .if_end@14
   LDA   __zpabi_test_load__ptr2_0
   STA   __local_test_load__ptr1
   LDA   __zpabi_test_load__ptr2_1
   STA   __local_test_load__0
.if_end@14:
   LDY   #$01
   LDA   (__local_test_load__ptr1),Y
   TAX
   DEY
   LDA   (__local_test_load__ptr1),Y
   RTS

main:
   SUBROUTINE

   JSR   main@run3
   TXA
   JSR   test_sign_extend
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@2
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@2
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@2
   LDA   HARGS+8
   CMP   #$FB
   BEQ   .if_end@15
.jcmp_skip@2:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@15:
   JSR   main@run3
   LDA   #$01
   JSR   test_sign_extend
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@3
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@3
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@3
   LDA   HARGS+8
   CMP   #$FF
   BEQ   .if_end@16
.jcmp_skip@3:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@16:
   JSR   main@run4
   TXA
   JSR   test_zero_extend
   LDA   HARGS+11
   BNE   .jcmp_skip@4
   LDA   HARGS+10
   CMP   #$01
   BNE   .jcmp_skip@4
   LDA   HARGS+9
   CMP   #$86
   BNE   .jcmp_skip@4
   LDA   HARGS+8
   CMP   #$A0
   BEQ   .if_end@17
.jcmp_skip@4:
   LDX   #$00
   LDA   #$03
   RTS
.if_end@17:
   JSR   main@run4
   LDA   #$01
   JSR   test_zero_extend
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   HARGS+8
   CMP   #$FF
   BEQ   .if_end@18
.jcmp_skip@5:
   LDX   #$00
   LDA   #$04
   RTS
.if_end@18:
   JSR   main@run1
   TXA
   JSR   test_double_to_int
   CPX   #$03
   BNE   .jcmp_skip@6
   CMP   #$E8
   BEQ   .if_end@19
.jcmp_skip@6:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@19:
   JSR   main@run1
   LDA   #$01
   JSR   test_double_to_int
   STA   __local_main__1
   TXA
   BNE   .jcmp_skip@7
   LDA   __local_main__1
   CMP   #$E1
   BEQ   .if_end@20
.jcmp_skip@7:
   LDX   #$00
   LDA   #$06
   RTS
.if_end@20:
   JSR   main@run2
   JSR   test_int_to_double
   LDA   HARGS+23
   CMP   #$40
   BNE   .jcmp_skip@8
   LDA   HARGS+22
   CMP   #$59
   BNE   .jcmp_skip@8
   LDA   HARGS+21
   BNE   .jcmp_skip@8
   LDA   HARGS+20
   BNE   .jcmp_skip@8
   LDA   HARGS+19
   BNE   .jcmp_skip@8
   LDA   HARGS+18
   BNE   .jcmp_skip@8
   LDA   HARGS+17
   BNE   .jcmp_skip@8
   LDA   HARGS+16
   BEQ   .if_end@21
.jcmp_skip@8:
   LDX   #$00
   LDA   #$07
   RTS
.if_end@21:
   JSR   main@run2
   LDA   #$01
   JSR   test_int_to_double
   LDA   HARGS+23
   CMP   #$41
   BNE   .jcmp_skip@9
   LDA   HARGS+22
   CMP   #$1E
   BNE   .jcmp_skip@9
   LDA   HARGS+21
   CMP   #$84
   BNE   .jcmp_skip@9
   LDA   HARGS+20
   CMP   #$80
   BNE   .jcmp_skip@9
   LDA   HARGS+19
   BNE   .jcmp_skip@9
   LDA   HARGS+18
   BNE   .jcmp_skip@9
   LDA   HARGS+17
   BNE   .jcmp_skip@9
   LDA   HARGS+16
   BEQ   .if_end@22
.jcmp_skip@9:
   LDX   #$00
   LDA   #$08
   RTS
.if_end@22:
   JSR   main@run0
   TXA
   JSR   test_double_to_uint
   LDA   HARGS+11
   BNE   .jcmp_skip@10
   LDA   HARGS+10
   CMP   #$12
   BNE   .jcmp_skip@10
   LDA   HARGS+9
   CMP   #$D6
   BNE   .jcmp_skip@10
   LDA   HARGS+8
   CMP   #$87
   BEQ   .if_end@23
.jcmp_skip@10:
   LDX   #$00
   LDA   #$09
   RTS
.if_end@23:
   JSR   main@run0
   LDA   #$01
   JSR   test_double_to_uint
   LDX   #$00
   LDA   #$0A
   RTS

main@run4:
   SUBROUTINE

   LDA   #$A0
   STA   __zpabi_test_zero_extend__arg_0
   LDA   #$86
   STA   __zpabi_test_zero_extend__arg_1
   LDX   #$00
   RTS

main@run3:
   SUBROUTINE

   LDA   #$FB
   STA   __zpabi_test_sign_extend__arg_0
   LDA   #$FF
   STA   __zpabi_test_sign_extend__arg_1
   LDX   #$00
   RTS

main@run2:
   SUBROUTINE

   LDA   #$64
   STA   __zpabi_test_int_to_double__arg_0
   LDA   #$00
   STA   __zpabi_test_int_to_double__arg_1
   STA   __zpabi_test_int_to_double__arg_2
   STA   __zpabi_test_int_to_double__arg_3
   LDX   #$00
   RTS

main@run1:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_test_double_to_int__arg_0
   STA   __zpabi_test_double_to_int__arg_1
   STA   __zpabi_test_double_to_int__arg_2
   STA   __zpabi_test_double_to_int__arg_3
   STA   __zpabi_test_double_to_int__arg_4
   LDA   #$44
   STA   __zpabi_test_double_to_int__arg_5
   LDA   #$8F
   STA   __zpabi_test_double_to_int__arg_6
   LDA   #$40
   STA   __zpabi_test_double_to_int__arg_7
   LDX   #$00
   RTS

main@run0:
   SUBROUTINE

   LDA   #$CD
   STA   __zpabi_test_double_to_uint__arg_0
   LDA   #$CC
   STA   __zpabi_test_double_to_uint__arg_1
   STA   __zpabi_test_double_to_uint__arg_2
   STA   __zpabi_test_double_to_uint__arg_3
   LDA   #$87
   STA   __zpabi_test_double_to_uint__arg_4
   LDA   #$D6
   STA   __zpabi_test_double_to_uint__arg_5
   LDA   #$32
   STA   __zpabi_test_double_to_uint__arg_6
   LDA   #$41
   STA   __zpabi_test_double_to_uint__arg_7
   LDX   #$00
   RTS

@17.arr:
   DC.L  $00000000
   DC.L  $3FF00000
   DC.L  $00000000
   DC.L  $40000000
   DC.L  $00000000
   DC.L  $40080000
