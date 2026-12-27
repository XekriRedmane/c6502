SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
file_lit	EQU	$26
__local_labels__k_1	EQU	$80
__zpabi_param_size__b_0	EQU	$80
__zpabi_proto__b_0	EQU	$80
__local_labels__k_0	EQU	$81
__local_places_file__1	EQU	$81
__zpabi_param_size__b_1	EQU	$81
__zpabi_proto__b_1	EQU	$81
__local_main__0	EQU	$82
__local_main__1	EQU	$83
__local_nested__0	EQU	$84
__local_statements__have_2	EQU	$84
__local_nested__1	EQU	$85
__local_params__1	EQU	$85
__local_statements__k_0	EQU	$85
__local_statements__i	EQU	$86
__local_folds__k_0	EQU	$87
__local_statements__n	EQU	$87
__local_folds__des	EQU	$88
__local_params__a	EQU	$88
__local_nested__y	EQU	$89
__local_param_size__a	EQU	$8C
__local_param_size__0	EQU	$8D
__local_param_typeof__p	EQU	$8D
__local_param_typeof__2	EQU	$8E

; @zp-link-meta-begin
; def bump params= locals= indirect=false in_cycle=false
; def casts_and_literals params= locals=__local_casts_and_literals__uw,__local_casts_and_literals__compound_literal_0 indirect=false in_cycle=false
; def completes params= locals= indirect=false in_cycle=false
; def enumerators params= locals=__local_enumerators__l_3,__local_enumerators__l_2,__local_enumerators__l_1,__local_enumerators__l_0 indirect=false in_cycle=false
; def folds params=__zpabi_folds__k_0,__zpabi_folds__k_1 locals=__local_folds__0,__local_folds__1,__local_folds__k_1,__local_folds__k_0,__local_folds__des,__local_folds__3,__local_folds__4,__local_folds__5,__local_folds__6,__local_folds__7,__local_folds__8,__local_folds__9,__local_folds__10,__local_folds__11,__local_folds__12,__local_folds__13,__local_folds__14,__local_folds__15,__local_folds__16,__local_folds__17 indirect=false in_cycle=false param_regs=A,X
; def inferred params= locals=__local_inferred__g,__local_inferred__0 indirect=false in_cycle=false
; def inlined params=__zpabi_inlined__k locals=__local_inlined__k indirect=false in_cycle=false param_regs=A
; def labels params=__zpabi_labels__k_0,__zpabi_labels__k_1 locals=__local_labels__k_1,__local_labels__k_0 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def nested params= locals=__local_nested__0,__local_nested__1,__local_nested__x_2,__local_nested__x_1,__local_nested__x_0,__local_nested__y,__local_nested__3,__local_nested__4,__local_nested__5,__local_nested__6,__local_nested__7,__local_nested__8,__local_nested__9,__local_nested__10,__local_nested__11 indirect=false in_cycle=false
; def order params= locals= indirect=false in_cycle=false
; def order_in_declaration params= locals= indirect=false in_cycle=false
; def order_with_typedef params= locals=__local_order_with_typedef__t_1,__local_order_with_typedef__t_0 indirect=false in_cycle=false
; def param_size params=__zpabi_param_size__a_0,__zpabi_param_size__a_1,__zpabi_param_size__b_0,__zpabi_param_size__b_1 locals=__local_param_size__x_2,__local_param_size__a,__local_param_size__0 indirect=false in_cycle=false param_regs=A,X,,
; def param_typeof params=__zpabi_param_typeof__p_0,__zpabi_param_typeof__p_1 locals=__local_param_typeof__0,__local_param_typeof__1,__local_param_typeof__p,__local_param_typeof__2 indirect=false in_cycle=false param_regs=A,X
; def params params= locals=__local_params__0,__local_params__1,__local_params__2,__local_params__3,__local_params__a,__local_params__5,__local_params__6 indirect=false in_cycle=false
; def places_file params= locals=__local_places_file__0,__local_places_file__1 indirect=false in_cycle=false
; def statements params=__zpabi_statements__k_0,__zpabi_statements__k_1 locals=__local_statements__have_2,__local_statements__k_0,__local_statements__i,__local_statements__n indirect=false in_cycle=false param_regs=A,X
; def unevaluated params= locals= indirect=false in_cycle=false
; def untagged params= locals=__local_untagged__compound_literal_1 indirect=false in_cycle=false
; ext proto params=__zpabi_proto__a_0,__zpabi_proto__a_1,__zpabi_proto__b_0,__zpabi_proto__b_1 param_regs=A,X,,
; call main -> casts_and_literals
; call main -> completes
; call main -> enumerators
; call main -> folds
; call main -> inferred
; call main -> inlined
; call main -> labels
; call main -> nested
; call main -> order
; call main -> order_in_declaration
; call main -> order_with_typedef
; call main -> params
; call main -> places_file
; call main -> statements
; call main -> unevaluated
; call main -> untagged
; call params -> param_size
; call params -> param_typeof
; item places_file section=.text local=false zero=false into=places_file@tail1
; item places_file@tail1 section=.text local=true zero=false
; item places_file@tail2 section=.text local=true zero=false
; item order section=.text local=false zero=false
; item order_in_declaration section=.text local=false zero=false
; item order_with_typedef section=.text local=false zero=false
; item casts_and_literals section=.text local=false zero=false
; item inferred section=.text local=false zero=false
; item folds section=.text local=false zero=false
; item statements section=.text local=false zero=false
; item labels section=.text local=false zero=false
; item param_size section=.text local=false zero=false into=param_size@tail0
; item param_size@tail0 section=.text local=true zero=false
; item param_typeof section=.text local=false zero=false
; item params section=.text local=false zero=false
; item nested section=.text local=false zero=false
; item enumerators section=.text local=false zero=false
; item completes section=.text local=false zero=false
; item inlined section=.text local=true zero=false
; item untagged section=.text local=false zero=false
; item bump section=.text local=false zero=false
; item unevaluated section=.text local=false zero=false
; item main section=.text local=false zero=false
; item file_size section=.data local=false zero=false
; item file_obj section=.data local=false zero=false
; item file_two section=.bss local=false zero=true
; item file_array section=.bss local=false zero=true
; item file_typeof section=.bss local=false zero=true
; item file_ptr section=.data local=false zero=false
; item file_four section=.bss local=false zero=true
; item file_five section=.bss local=false zero=true
; item file_six section=.bss local=false zero=true
; item @0.compound_literal section=.data local=true zero=false
; item file_seven section=.bss local=false zero=true
; item @1.compound_literal section=.data local=true zero=false
; item file_eight section=.data local=false zero=false
; item file_nine section=.bss local=false zero=true
; item file_nine_size section=.bss local=false zero=true
; item file_list section=.data local=false zero=false
; item file_ten section=.bss local=false zero=true
; item file_aligned section=.data local=false zero=false
; item file_eleven section=.bss local=false zero=true
; item @56.st section=.data local=true zero=false
; item evaluated section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches folds count=7 weights=0:2
; branches statements count=17 weights=0:1,1:2,4:1,5:2,8:1,9:2,10:1,11:1,12:2
; branches labels count=5 weights=0:1,1:2
; zp file_lit size=2 at=auto def=true init=<@0.compound_literal,>@0.compound_literal weight=9
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

places_file:
   SUBROUTINE

   LDA   file_size+1
   BNE   .places_file@jthread@0
   LDA   file_size
   CMP   #$03
   BNE   .places_file@jthread@0
   LDA   file_obj+2
   CMP   #$03
   BEQ   .if_end@4
.places_file@jthread@0:
   JMP   places_file@tail2
.if_end@4:
   LDA   file_ptr+1
   CMP   #>file_typeof
   BNE   .places_file@jthread@1
   LDA   file_ptr
   CMP   #<file_typeof
   BEQ   .if_end@10
.places_file@jthread@1:
   LDX   #$00
   LDA   #$03
   RTS
.if_end@10:
   LDY   #$02
   LDA   (file_lit),Y
   STA   __local_places_file__1
   INY
   LDA   (file_lit),Y
   BNE   .places_file@jthread@2
   LDA   __local_places_file__1
   CMP   #$06
   BEQ   .if_end@19
.places_file@jthread@2:
   LDX   #$00
   LDA   #$06
   RTS
.if_end@19:
   LDA   file_list+1
   BNE   .places_file@jthread@3
   LDA   file_list
   CMP   #$04
   BNE   .places_file@jthread@3
   LDA   file_list+3
   BNE   .places_file@jthread@3
   LDA   file_list+2
   CMP   #$04
   BEQ   .if_end@25
.places_file@jthread@3:
   LDX   #$00
   LDA   #$08
   RTS
.if_end@25:
   LDA   file_aligned
   CMP   #$03
   BEQ   .if_end@28
   LDX   #$00
   LDA   #$09
   RTS
.if_end@28:

places_file@tail1:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

places_file@tail2:
   SUBROUTINE

   LDX   #$00
   LDA   #$01
   RTS

order:
   SUBROUTINE

   JMP   places_file@tail1

order_in_declaration:
   SUBROUTINE

   JMP   places_file@tail1

order_with_typedef:
   SUBROUTINE

   JMP   places_file@tail1

casts_and_literals:
   SUBROUTINE

   JMP   places_file@tail1

inferred:
   SUBROUTINE

   JMP   places_file@tail1

folds:
   SUBROUTINE

   STA   __local_folds__k_0
   LDY   #$0D
   LDA   #$00
.clear@70:
   STA   __local_folds__des,Y
   DEY
   BPL   .clear@70
   LDA   @56.st+1
   BNE   .folds@jthread@0
   LDA   @56.st
   CMP   #$05
   BEQ   .if_end@90
.folds@jthread@0:
   LDX   #$00
   LDA   #$03
   RTS
.if_end@90:
   TXA
   BNE   .switch@0_break
   LDA   __local_folds__k_0
   CMP   #$0A
   BEQ   .case@1
   CMP   #$0B
   BEQ   .case@2
   BNE   .switch@0_break
.case@1:
   TXA
   RTS
.case@2:
   LDA   #$08
   RTS
.switch@0_break:
   LDX   #$00
   LDA   #$09
   RTS

statements:
   SUBROUTINE

   STA   __local_statements__k_0
   STX   __local_statements__have_2
   LDA   #$00
   STA   __local_statements__n
   TAX
.statements@rot@0:
   INC   __local_statements__n
   BNE   .loop@3_continue
   INX
.loop@3_continue:
   LDA   __local_statements__n
   CMP   #$03
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .statements@rot@0
   CPX   #$00
   BNE   .statements@jthread@1
   LDA   __local_statements__n
   CMP   #$03
   BEQ   .if_end@118
.statements@jthread@1:
   LDX   #$00
   LDA   #$04
   RTS
.statements@asm_ssa_split@0:
.if_end@118:
   LDA   __local_statements__n
   CLC
   ADC   #$05
   STA   __local_statements__n
   BCC   .carry_inc@0
   INX
.carry_inc@0:
   CMP   #$10
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .statements@asm_ssa_split@0
   CPX   #$00
   BNE   .statements@jthread@2
   LDA   __local_statements__n
   CMP   #$12
   BEQ   .if_end@121
.statements@jthread@2:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@121:
   LDA   #$02
   STA   __local_statements__i
   LDY   #$00
.statements@rot@1:
   INC   __local_statements__i
   BNE   .inc_done@1
   INY
.inc_done@1:
   LDA   __local_statements__i
   CMP   #$04
   TYA
   EOR   #$80
   SBC   #$80
   BCC   .statements@rot@1
   LDY   #$00
   CLC
.statements@rot@2:
   LDA   __local_statements__k_0
   ADC   #$07
   STA   __local_statements__k_0
   BCC   .carry_inc@1
   INC   __local_statements__have_2
.carry_inc@1:
   TYA
   CLC
   ADC   #$04
   TAY
   BCC   .loop@6_start
   INX
.loop@6_start:
   CPY   #$05
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .statements@rot@2
   CPX   #$00
   BNE   .statements@jthread@4
   CPY   #$08
   BNE   .statements@jthread@4
   LDA   __local_statements__have_2
   BNE   .statements@jthread@4
   LDA   __local_statements__k_0
   CMP   #$0E
   BEQ   .if_end@137
.statements@jthread@4:
   LDX   #$00
   LDA   #$07
   RTS
.if_end@137:
   TXA
   RTS

labels:
   SUBROUTINE

   STA   __local_labels__k_0
   STX   __local_labels__k_1
   LDY   #$00
   LDX   #$00
.labels@again:
   TYA
   CLC
   ADC   #$03
   TAY
   BCC   .carry_inc@3
   INX
.carry_inc@3:
   CMP   #$07
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .labels@again
   CPX   #$00
   BNE   .labels@jthread@0
   CPY   #$09
   BEQ   .if_end@141
.labels@jthread@0:
   JMP   places_file@tail2
.if_end@141:
   LDA   __local_labels__k_0
   ORA   __local_labels__k_1
   BNE   .labels@out
   LDA   #$02
   RTS
.labels@out:
   TXA
   RTS

param_size:
   SUBROUTINE

   STA   __local_param_size__a
   STX   __local_param_size__0
   LDY   #$02
   LDA   #$24
   CLC
   ADC   (__local_param_size__a),Y

param_size@tail0:
   SUBROUTINE

   TAY
   LDA   #$00
   ADC   #$00
   TAX
   TYA
   RTS

param_typeof:
   SUBROUTINE

   STA   __local_param_typeof__p
   STX   __local_param_typeof__2
   LDY   #$00
   LDA   (__local_param_typeof__p),Y
   INY
   CLC
   ADC   (__local_param_typeof__p),Y
   JMP   param_size@tail0

params:
   SUBROUTINE

   LDA   #$01
   STA   __local_params__a
   LDA   #$02
   STA   __local_params__a+1
   LDA   #$03
   STA   __local_params__a+2
   LDA   #>__local_params__a
   STA   __zpabi_param_size__b_1
   LDA   #<__local_params__a
   STA   __zpabi_param_size__b_0
   LDX   #>__local_params__a
   JSR   param_size
   CPX   #$00
   BNE   .jcmp_skip@3
   CMP   #$27
   BEQ   .if_end@143
.jcmp_skip@3:
   RTS
.if_end@143:
   LDX   #>__local_params__a
   LDA   #<__local_params__a
   JSR   param_typeof
   STA   __local_params__1
   TXA
   BNE   .jcmp_skip@4
   LDA   __local_params__1
   CMP   #$03
   BEQ   .if_end@144
.jcmp_skip@4:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@144:
   TXA
   RTS

nested:
   SUBROUTINE

   LDA   #>__local_nested__y
   STA   __local_nested__1
   LDA   #<__local_nested__y
   CLC
   ADC   #$03
   STA   __local_nested__0
   BCC   .carry_inc@4
   INC   __local_nested__1
.carry_inc@4:
   LDA   #$01
   LDY   #$00
   STA   (__local_nested__0),Y
   LDA   #$02
   INY
   STA   (__local_nested__0),Y
   LDA   #$03
   INY
   STA   (__local_nested__0),Y
   LDA   __local_nested__y+5
   CMP   #$03
   BEQ   .if_end@150
   JMP   places_file@tail2
.if_end@150:
   JMP   places_file@tail1

enumerators:
   SUBROUTINE

   JMP   places_file@tail1

completes:
   SUBROUTINE

   JMP   places_file@tail1

inlined:
   SUBROUTINE

   CLC
   ADC   #$02
   JMP   param_size@tail0

untagged:
   SUBROUTINE

   JMP   places_file@tail1

bump:
   SUBROUTINE

   INC   evaluated
   BNE   .inc_done@2
   INC   evaluated+1
.inc_done@2:
   LDX   evaluated+1
   LDA   evaluated
   RTS

unevaluated:
   SUBROUTINE

   LDA   evaluated
   ORA   evaluated+1
   BEQ   .if_end@185
   JMP   places_file@tail2
.if_end@185:
   TAX
   RTS

main:
   SUBROUTINE

   JSR   places_file
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@188
   LDA   #$0A
.xjump@0:
   CLC
   ADC   __local_main__0
   BCC   .carry_inc@5
   INX
.carry_inc@5:
   RTS
.if_end@188:
   JSR   order
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@189
   LDA   #$14
   BNE   .xjump@0
.if_end@189:
   JSR   order_in_declaration
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@190
   LDA   #$1E
   BNE   .xjump@0
.if_end@190:
   JSR   order_with_typedef
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@191
   LDA   #$28
   BNE   .xjump@0
.if_end@191:
   JSR   casts_and_literals
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@192
   LDA   #$32
   BNE   .xjump@0
.if_end@192:
   JSR   inferred
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@193
   LDA   #$3C
   BNE   .xjump@0
.if_end@193:
   TAX
   LDA   #$0A
   JSR   folds
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@194
   LDA   #$46
   BNE   .xjump@0
.if_end@194:
   TAX
   JSR   statements
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@195
   LDA   #$50
   JMP   .xjump@0
.if_end@195:
   TAX
   LDA   #$01
   JSR   labels
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@196
   LDA   #$5A
   JMP   .xjump@0
.if_end@196:
   JSR   params
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@197
   LDA   #$64
   JMP   .xjump@0
.if_end@197:
   JSR   nested
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@198
   LDA   #$6E
   JMP   .xjump@0
.if_end@198:
   JSR   enumerators
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@199
   LDA   #$78
   JMP   .xjump@0
.if_end@199:
   JSR   completes
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@200
   LDA   #$82
   JMP   .xjump@0
.if_end@200:
   LDA   #$05
   JSR   inlined
   STA   __local_main__1
   TXA
   BNE   .jcmp_skip@5
   LDA   __local_main__1
   CMP   #$07
   BEQ   .if_end@201
.jcmp_skip@5:
   LDX   #$00
   LDA   #$8C
   RTS
.if_end@201:
   JSR   untagged
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@202
   LDA   #$96
   JMP   .xjump@0
.if_end@202:
   JSR   unevaluated
   STA   __local_main__0
   STX   __local_main__1
   ORA   __local_main__1
   BEQ   .if_end@203
   LDA   #$A0
   JMP   .xjump@0
.if_end@203:
   TAX
   RTS

file_size:
   DC.W  $0003

file_obj:
   DC.B  $01, $02, $03

file_two:
   DS.B  5

file_array:
   DS.B  12

file_typeof:
   DS.B  7

file_ptr:
   DC.W  file_typeof

file_four:
   DS.B  7

file_five:
   DS.B  8

file_six:
   DS.B  9

@0.compound_literal:
   DC.W  $0005
   DC.W  $0006

file_seven:
   DS.B  2

@1.compound_literal:
   DC.B  $07, $08

file_eight:
   DC.W  @1.compound_literal

file_nine:
   DS.B  2

file_nine_size:
   DS.B  3

file_list:
   DC.W  $0004
   DC.W  $0004

file_ten:
   DS.B  4

file_aligned:
   DC.B  $03

file_eleven:
   DS.B  1

@56.st:
   DC.W  $0005

evaluated:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #<@0.compound_literal
   STA   file_lit
   LDA   #>@0.compound_literal
   STA   file_lit+1
   RTS
