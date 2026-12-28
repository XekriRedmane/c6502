SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80
__zpabi_strcmp__s2_0	EQU	$80
__zpabi_strcmp__s2_1	EQU	$81
__local_test_partial_initialization__0	EQU	$82
__local_test_mixed_initialization__inner1_5	EQU	$83
__local_test_partial_initialization__1	EQU	$83
__local_test_full_initialization__full	EQU	$84
__local_test_mixed_initialization__inner1_2	EQU	$86
__local_test_partial_initialization__4	EQU	$86
__local_test_partial_initialization__partial	EQU	$87
__local_test_mixed_initialization__inner1_0	EQU	$88
__local_test_mixed_initialization__0	EQU	$89
__local_test_mixed_initialization__1	EQU	$8A
__local_test_mixed_initialization__mixed	EQU	$92
__local_test_array_of_structs__3	EQU	$0203
__local_test_array_of_structs__4	EQU	$0204
__local_test_array_of_structs__s0_12	EQU	$0220
__local_test_array_of_structs__s0_11	EQU	$0221
__local_test_array_of_structs__s3	EQU	$022D
__local_test_array_of_structs__struct_array	EQU	$0246

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def test_array_of_structs params= locals=__local_test_array_of_structs__0,__local_test_array_of_structs__1,__local_test_array_of_structs__2,__local_test_array_of_structs__3,__local_test_array_of_structs__4,__local_test_array_of_structs__pair2_3,__local_test_array_of_structs__pair2_2,__local_test_array_of_structs__pair2_1,__local_test_array_of_structs__pair2_0,__local_test_array_of_structs__pair1_3,__local_test_array_of_structs__pair1_2,__local_test_array_of_structs__pair1_1,__local_test_array_of_structs__pair1_0,__local_test_array_of_structs__in1_6,__local_test_array_of_structs__in1_5,__local_test_array_of_structs__in1_4,__local_test_array_of_structs__in1_3,__local_test_array_of_structs__in1_2,__local_test_array_of_structs__in1_1,__local_test_array_of_structs__in1_0,__local_test_array_of_structs__s0_24,__local_test_array_of_structs__s0_23,__local_test_array_of_structs__s0_22,__local_test_array_of_structs__s0_21,__local_test_array_of_structs__s0_20,__local_test_array_of_structs__s0_19,__local_test_array_of_structs__s0_18,__local_test_array_of_structs__s0_17,__local_test_array_of_structs__s0_16,__local_test_array_of_structs__s0_15,__local_test_array_of_structs__s0_14,__local_test_array_of_structs__s0_13,__local_test_array_of_structs__s0_12,__local_test_array_of_structs__s0_11,__local_test_array_of_structs__s0_10,__local_test_array_of_structs__s0_9,__local_test_array_of_structs__s0_8,__local_test_array_of_structs__s0_7,__local_test_array_of_structs__s0_6,__local_test_array_of_structs__s0_5,__local_test_array_of_structs__s0_4,__local_test_array_of_structs__s0_3,__local_test_array_of_structs__s0_2,__local_test_array_of_structs__s0_1,__local_test_array_of_structs__s0_0,__local_test_array_of_structs__s3,__local_test_array_of_structs__6,__local_test_array_of_structs__7,__local_test_array_of_structs__8,__local_test_array_of_structs__9,__local_test_array_of_structs__10,__local_test_array_of_structs__11,__local_test_array_of_structs__12,__local_test_array_of_structs__13,__local_test_array_of_structs__14,__local_test_array_of_structs__15,__local_test_array_of_structs__16,__local_test_array_of_structs__17,__local_test_array_of_structs__18,__local_test_array_of_structs__19,__local_test_array_of_structs__20,__local_test_array_of_structs__21,__local_test_array_of_structs__22,__local_test_array_of_structs__23,__local_test_array_of_structs__24,__local_test_array_of_structs__25,__local_test_array_of_structs__26,__local_test_array_of_structs__27,__local_test_array_of_structs__28,__local_test_array_of_structs__29,__local_test_array_of_structs__struct_array,__local_test_array_of_structs__31,__local_test_array_of_structs__32,__local_test_array_of_structs__33,__local_test_array_of_structs__34,__local_test_array_of_structs__35,__local_test_array_of_structs__36,__local_test_array_of_structs__37,__local_test_array_of_structs__38,__local_test_array_of_structs__39,__local_test_array_of_structs__40,__local_test_array_of_structs__41,__local_test_array_of_structs__42,__local_test_array_of_structs__43,__local_test_array_of_structs__44,__local_test_array_of_structs__45,__local_test_array_of_structs__46,__local_test_array_of_structs__47,__local_test_array_of_structs__48,__local_test_array_of_structs__49,__local_test_array_of_structs__50,__local_test_array_of_structs__51,__local_test_array_of_structs__52,__local_test_array_of_structs__53,__local_test_array_of_structs__54,__local_test_array_of_structs__55,__local_test_array_of_structs__56,__local_test_array_of_structs__57,__local_test_array_of_structs__58,__local_test_array_of_structs__59,__local_test_array_of_structs__60,__local_test_array_of_structs__61,__local_test_array_of_structs__62,__local_test_array_of_structs__63,__local_test_array_of_structs__64,__local_test_array_of_structs__65,__local_test_array_of_structs__66,__local_test_array_of_structs__67,__local_test_array_of_structs__68,__local_test_array_of_structs__69,__local_test_array_of_structs__70,__local_test_array_of_structs__71,__local_test_array_of_structs__72,__local_test_array_of_structs__73,__local_test_array_of_structs__74,__local_test_array_of_structs__75,__local_test_array_of_structs__76,__local_test_array_of_structs__77,__local_test_array_of_structs__78,__local_test_array_of_structs__79,__local_test_array_of_structs__80,__local_test_array_of_structs__81,__local_test_array_of_structs__82,__local_test_array_of_structs__83,__local_test_array_of_structs__84,__local_test_array_of_structs__85,__local_test_array_of_structs__86,__local_test_array_of_structs__87,__local_test_array_of_structs__88,__local_test_array_of_structs__89,__local_test_array_of_structs__90,__local_test_array_of_structs__91,__local_test_array_of_structs__92,__local_test_array_of_structs__93,__local_test_array_of_structs__94,__local_test_array_of_structs__95,__local_test_array_of_structs__96,__local_test_array_of_structs__97,__local_test_array_of_structs__98,__local_test_array_of_structs__99,__local_test_array_of_structs__100,__local_test_array_of_structs__101,__local_test_array_of_structs__102,__local_test_array_of_structs__103,__local_test_array_of_structs__104,__local_test_array_of_structs__105,__local_test_array_of_structs__106,__local_test_array_of_structs__107,__local_test_array_of_structs__108,__local_test_array_of_structs__109,__local_test_array_of_structs__110,__local_test_array_of_structs__111,__local_test_array_of_structs__112,__local_test_array_of_structs__113,__local_test_array_of_structs__114,__local_test_array_of_structs__115,__local_test_array_of_structs__116,__local_test_array_of_structs__117,__local_test_array_of_structs__118,__local_test_array_of_structs__119,__local_test_array_of_structs__120,__local_test_array_of_structs__121,__local_test_array_of_structs__122,__local_test_array_of_structs__123,__local_test_array_of_structs__124,__local_test_array_of_structs__125,__local_test_array_of_structs__126,__local_test_array_of_structs__127,__local_test_array_of_structs__128,__local_test_array_of_structs__129 indirect=false in_cycle=false
; def test_full_initialization params= locals=__local_test_full_initialization__0,__local_test_full_initialization__1,__local_test_full_initialization__full,__local_test_full_initialization__3,__local_test_full_initialization__4,__local_test_full_initialization__5,__local_test_full_initialization__6,__local_test_full_initialization__7,__local_test_full_initialization__8,__local_test_full_initialization__9,__local_test_full_initialization__10,__local_test_full_initialization__11,__local_test_full_initialization__12,__local_test_full_initialization__13,__local_test_full_initialization__14,__local_test_full_initialization__15,__local_test_full_initialization__16,__local_test_full_initialization__17,__local_test_full_initialization__18,__local_test_full_initialization__19,__local_test_full_initialization__20,__local_test_full_initialization__21,__local_test_full_initialization__22,__local_test_full_initialization__23,__local_test_full_initialization__24,__local_test_full_initialization__25,__local_test_full_initialization__26 indirect=false in_cycle=false
; def test_mixed_initialization params= locals=__local_test_mixed_initialization__inner1_6,__local_test_mixed_initialization__inner1_5,__local_test_mixed_initialization__inner1_4,__local_test_mixed_initialization__inner1_3,__local_test_mixed_initialization__inner1_2,__local_test_mixed_initialization__inner1_1,__local_test_mixed_initialization__inner1_0,__local_test_mixed_initialization__0,__local_test_mixed_initialization__1,__local_test_mixed_initialization__inner2_6,__local_test_mixed_initialization__inner2_5,__local_test_mixed_initialization__inner2_4,__local_test_mixed_initialization__inner2_3,__local_test_mixed_initialization__inner2_2,__local_test_mixed_initialization__inner2_1,__local_test_mixed_initialization__inner2_0,__local_test_mixed_initialization__mixed,__local_test_mixed_initialization__3,__local_test_mixed_initialization__4,__local_test_mixed_initialization__5,__local_test_mixed_initialization__6,__local_test_mixed_initialization__7,__local_test_mixed_initialization__8,__local_test_mixed_initialization__9,__local_test_mixed_initialization__10,__local_test_mixed_initialization__11,__local_test_mixed_initialization__12,__local_test_mixed_initialization__13,__local_test_mixed_initialization__14,__local_test_mixed_initialization__15,__local_test_mixed_initialization__16,__local_test_mixed_initialization__17,__local_test_mixed_initialization__18,__local_test_mixed_initialization__19,__local_test_mixed_initialization__20,__local_test_mixed_initialization__21,__local_test_mixed_initialization__22,__local_test_mixed_initialization__23,__local_test_mixed_initialization__24,__local_test_mixed_initialization__25,__local_test_mixed_initialization__26 indirect=false in_cycle=false
; def test_partial_initialization params= locals=__local_test_partial_initialization__0,__local_test_partial_initialization__1,__local_test_partial_initialization__2,__local_test_partial_initialization__3,__local_test_partial_initialization__4,__local_test_partial_initialization__partial,__local_test_partial_initialization__6,__local_test_partial_initialization__7,__local_test_partial_initialization__8,__local_test_partial_initialization__9,__local_test_partial_initialization__10,__local_test_partial_initialization__11,__local_test_partial_initialization__12,__local_test_partial_initialization__13,__local_test_partial_initialization__14,__local_test_partial_initialization__15,__local_test_partial_initialization__16,__local_test_partial_initialization__17,__local_test_partial_initialization__18,__local_test_partial_initialization__19,__local_test_partial_initialization__20,__local_test_partial_initialization__21,__local_test_partial_initialization__22,__local_test_partial_initialization__23,__local_test_partial_initialization__24,__local_test_partial_initialization__25,__local_test_partial_initialization__26,__local_test_partial_initialization__27,__local_test_partial_initialization__28,__local_test_partial_initialization__29 indirect=false in_cycle=false
; ext strcmp params=__zpabi_strcmp__s1_0,__zpabi_strcmp__s1_1,__zpabi_strcmp__s2_0,__zpabi_strcmp__s2_1 param_regs=A,X,,
; ext validate_array_of_structs params=__zpabi_validate_array_of_structs__struct_array_0,__zpabi_validate_array_of_structs__struct_array_1 param_regs=A,X
; ext validate_full_initialization params=__zpabi_validate_full_initialization__ptr_0,__zpabi_validate_full_initialization__ptr_1 param_regs=A,X
; ext validate_mixed_initialization params=__zpabi_validate_mixed_initialization__ptr_0,__zpabi_validate_mixed_initialization__ptr_1 param_regs=A,X
; ext validate_partial_initialization params=__zpabi_validate_partial_initialization__ptr_0,__zpabi_validate_partial_initialization__ptr_1 param_regs=A,X
; call main -> test_array_of_structs
; call main -> test_full_initialization
; call main -> test_mixed_initialization
; call main -> test_partial_initialization
; call test_array_of_structs -> validate_array_of_structs
; call test_full_initialization -> validate_full_initialization
; call test_mixed_initialization -> validate_mixed_initialization
; call test_partial_initialization -> validate_partial_initialization
; item test_full_initialization section=.text local=false zero=false
; item test_partial_initialization section=.text local=false zero=false
; item test_mixed_initialization section=.text local=false zero=false
; item test_array_of_structs section=.text local=false zero=false
; item main section=.text local=false zero=false
; item str@0 section=.rodata local=true zero=false
; item str@1 section=.rodata local=true zero=false
; item str@2 section=.rodata local=true zero=false
; item str@3 section=.rodata local=true zero=false
; item str@4 section=.rodata local=true zero=false
; item str@5 section=.rodata local=true zero=false
; item @10.flag section=.bss local=true zero=true
; branches test_partial_initialization count=1 weights=0:2
; branches test_array_of_structs count=2 weights=0:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

test_full_initialization:
   SUBROUTINE

   LDA   #$38
   STA   __local_test_full_initialization__full
   LDA   #$FF
   STA   __local_test_full_initialization__full+1
   STA   __local_test_full_initialization__full+2
   STA   __local_test_full_initialization__full+3
   STA   __local_test_full_initialization__full+5
   LDA   #$55
   STA   __local_test_full_initialization__full+4
   LDA   #$C8
   STA   __local_test_full_initialization__full+6
   LDA   #$CA
   STA   __local_test_full_initialization__full+7
   LDA   #$CB
   STA   __local_test_full_initialization__full+8
   LDA   #$28
   STA   __local_test_full_initialization__full+9
   LDA   #$00
   STA   __local_test_full_initialization__full+10
   STA   __local_test_full_initialization__full+13
   STA   __local_test_full_initialization__full+14
   STA   __local_test_full_initialization__full+15
   STA   __local_test_full_initialization__full+16
   STA   __local_test_full_initialization__full+17
   STA   __local_test_full_initialization__full+18
   STA   __local_test_full_initialization__full+22
   STA   __local_test_full_initialization__full+24
   LDA   #<str@0
   STA   __local_test_full_initialization__full+11
   LDA   #>str@0
   STA   __local_test_full_initialization__full+12
   LDA   #$36
   STA   __local_test_full_initialization__full+19
   LDA   #$C0
   STA   __local_test_full_initialization__full+20
   LDA   #$01
   STA   __local_test_full_initialization__full+21
   LDA   #$02
   STA   __local_test_full_initialization__full+23
   LDX   #>__local_test_full_initialization__full
   LDA   #<__local_test_full_initialization__full
   JMP   validate_full_initialization

test_partial_initialization:
   SUBROUTINE

   LDA   #$E8
   STA   __local_test_partial_initialization__partial
   LDA   #$03
   STA   __local_test_partial_initialization__partial+1
   LDA   #$00
   STA   __local_test_partial_initialization__partial+2
   STA   __local_test_partial_initialization__partial+3
   STA   __local_test_partial_initialization__partial+5
   STA   __local_test_partial_initialization__partial+6
   STA   __local_test_partial_initialization__partial+7
   STA   __local_test_partial_initialization__partial+8
   STA   __local_test_partial_initialization__partial+9
   STA   __local_test_partial_initialization__partial+10
   LDA   #$01
   STA   __local_test_partial_initialization__partial+4
   LDA   #<str@1
   STA   __local_test_partial_initialization__partial+11
   LDA   #>str@1
   STA   __local_test_partial_initialization__partial+12
   LDA   #$0B
   STA   __local_test_partial_initialization__4
.clear@0:
   LDA   __local_test_partial_initialization__4
   CLC
   ADC   #<__local_test_partial_initialization__partial
   STA   __local_test_partial_initialization__0
   LDA   #$00
   ADC   #>__local_test_partial_initialization__partial
   STA   __local_test_partial_initialization__1
   LDA   #$00
   LDY   #$0D
   STA   (__local_test_partial_initialization__0),Y
   DEC   __local_test_partial_initialization__4
   BPL   .clear@0
   LDX   #>__local_test_partial_initialization__partial
   LDA   #<__local_test_partial_initialization__partial
   JMP   validate_partial_initialization

test_mixed_initialization:
   SUBROUTINE

   LDA   #$0A
   STA   __local_test_mixed_initialization__inner1_0
   LDA   #>__local_test_mixed_initialization__mixed
   STA   __local_test_mixed_initialization__1
   LDA   #$C8
   STA   __local_test_mixed_initialization__mixed
   LDA   #$00
   STA   __local_test_mixed_initialization__inner1_2
   STA   __local_test_mixed_initialization__inner1_5
   STA   __local_test_mixed_initialization__mixed+1
   STA   __local_test_mixed_initialization__mixed+2
   STA   __local_test_mixed_initialization__mixed+3
   LDA   @10.flag
   ORA   @10.flag+1
   BNE   .cond_end@2
   LDA   #$14
   STA   __local_test_mixed_initialization__inner1_0
   LDA   #$15
   STA   __local_test_mixed_initialization__inner1_2
   LDA   #$16
   STA   __local_test_mixed_initialization__inner1_5
.cond_end@2:
   LDA   #<__local_test_mixed_initialization__mixed
   CLC
   ADC   #$04
   STA   __local_test_mixed_initialization__0
   BCC   .carry_inc@0
   INC   __local_test_mixed_initialization__1
.carry_inc@0:
   LDA   __local_test_mixed_initialization__inner1_0
   LDY   #$00
   STA   (__local_test_mixed_initialization__0),Y
   LDA   #$00
   INY
   STA   (__local_test_mixed_initialization__0),Y
   LDY   #$03
   STA   (__local_test_mixed_initialization__0),Y
   INY
   STA   (__local_test_mixed_initialization__0),Y
   LDY   #$06
   STA   (__local_test_mixed_initialization__0),Y
   LDA   __local_test_mixed_initialization__inner1_2
   LDY   #$02
   STA   (__local_test_mixed_initialization__0),Y
   LDA   __local_test_mixed_initialization__inner1_5
   LDY   #$05
   STA   (__local_test_mixed_initialization__0),Y
   LDA   #<str@2
   STA   __local_test_mixed_initialization__mixed+11
   LDA   #>str@2
   STA   __local_test_mixed_initialization__mixed+12
   LDA   #$00
   STA   __local_test_mixed_initialization__mixed+13
   STA   __local_test_mixed_initialization__mixed+14
   STA   __local_test_mixed_initialization__mixed+15
   STA   __local_test_mixed_initialization__mixed+16
   STA   __local_test_mixed_initialization__mixed+17
   STA   __local_test_mixed_initialization__mixed+18
   STA   __local_test_mixed_initialization__mixed+22
   STA   __local_test_mixed_initialization__mixed+24
   LDA   #$24
   STA   __local_test_mixed_initialization__mixed+19
   LDA   #$40
   STA   __local_test_mixed_initialization__mixed+20
   LDA   #$63
   STA   __local_test_mixed_initialization__mixed+21
   LDA   #$64
   STA   __local_test_mixed_initialization__mixed+23
   LDX   #>__local_test_mixed_initialization__mixed
   LDA   #<__local_test_mixed_initialization__mixed
   JMP   validate_mixed_initialization

test_array_of_structs:
   SUBROUTINE

   LDA   #$01
   STA   __local_test_array_of_structs__s3+1
   LDA   #$00
   STA   __local_test_array_of_structs__s3+2
   STA   __local_test_array_of_structs__s3+3
   LDA   #<str@3
   STA   __local_test_array_of_structs__s0_11
   LDA   #>str@3
   STA   __local_test_array_of_structs__s0_12
   LDA   #$2D
   STA   __local_test_array_of_structs__s3
   LDA   #$14
   STA   __local_test_array_of_structs__4
.clear@3:
   LDA   __local_test_array_of_structs__4
   CLC
   ADC   #<__local_test_array_of_structs__s3
   TAY
   LDA   #$00
   ADC   #>__local_test_array_of_structs__s3
   STA   DPTR+1
   TYA
   STA   DPTR
   LDA   #$00
   LDY   #$04
   STA   (DPTR),Y
   DEC   __local_test_array_of_structs__4
   BPL   .clear@3
   LDA   #>__local_test_array_of_structs__struct_array
   STA   __local_test_array_of_structs__3
   LDA   #$01
   STA   __local_test_array_of_structs__struct_array
   LDA   #$00
   STA   __local_test_array_of_structs__struct_array+1
   STA   __local_test_array_of_structs__struct_array+2
   STA   __local_test_array_of_structs__struct_array+3
   STA   __local_test_array_of_structs__struct_array+5
   LDA   #$02
   STA   __local_test_array_of_structs__struct_array+4
   LDA   #$03
   STA   __local_test_array_of_structs__struct_array+6
   STY   __local_test_array_of_structs__struct_array+7
   LDA   #$05
   STA   __local_test_array_of_structs__struct_array+8
   LDA   #$06
   STA   __local_test_array_of_structs__struct_array+9
   LDA   __local_test_array_of_structs__s0_11
   STA   __local_test_array_of_structs__struct_array+11
   LDA   __local_test_array_of_structs__s0_12
   STA   __local_test_array_of_structs__struct_array+12
   LDA   #$20
   STA   __local_test_array_of_structs__struct_array+19
   LDA   #$40
   STA   __local_test_array_of_structs__struct_array+20
   STA   __local_test_array_of_structs__struct_array+45
   STA   __local_test_array_of_structs__struct_array+70
   LDA   #$09
   STA   __local_test_array_of_structs__struct_array+21
   LDA   #$0A
   STA   __local_test_array_of_structs__struct_array+23
   LDA   #$65
   STA   __local_test_array_of_structs__struct_array+25
   LDA   #$66
   STA   __local_test_array_of_structs__struct_array+29
   LDA   #$67
   STA   __local_test_array_of_structs__struct_array+31
   LDA   #$68
   STA   __local_test_array_of_structs__struct_array+32
   LDA   #$69
   STA   __local_test_array_of_structs__struct_array+33
   LDA   #$6A
   STA   __local_test_array_of_structs__struct_array+34
   STA   __local_test_array_of_structs__struct_array+69
   LDA   #<str@4
   STA   __local_test_array_of_structs__struct_array+36
   LDA   #>str@4
   STA   __local_test_array_of_structs__struct_array+37
   LDA   #$5B
   STA   __local_test_array_of_structs__struct_array+44
   LDA   #$6D
   STA   __local_test_array_of_structs__struct_array+46
   LDA   #$6E
   STA   __local_test_array_of_structs__struct_array+48
   LDA   #$C9
   STA   __local_test_array_of_structs__struct_array+50
   LDA   #$CA
   STA   __local_test_array_of_structs__struct_array+54
   LDA   #$CB
   STA   __local_test_array_of_structs__struct_array+56
   LDA   #<str@5
   STA   __local_test_array_of_structs__struct_array+61
   LDA   #>str@5
   STA   __local_test_array_of_structs__struct_array+62
   LDA   #$D1
   STA   __local_test_array_of_structs__struct_array+71
   LDA   #$00
   STA   __local_test_array_of_structs__struct_array+10
   STA   __local_test_array_of_structs__struct_array+13
   STA   __local_test_array_of_structs__struct_array+14
   STA   __local_test_array_of_structs__struct_array+15
   STA   __local_test_array_of_structs__struct_array+16
   STA   __local_test_array_of_structs__struct_array+17
   STA   __local_test_array_of_structs__struct_array+18
   STA   __local_test_array_of_structs__struct_array+22
   STA   __local_test_array_of_structs__struct_array+24
   STA   __local_test_array_of_structs__struct_array+26
   STA   __local_test_array_of_structs__struct_array+27
   STA   __local_test_array_of_structs__struct_array+28
   STA   __local_test_array_of_structs__struct_array+30
   STA   __local_test_array_of_structs__struct_array+35
   STA   __local_test_array_of_structs__struct_array+38
   STA   __local_test_array_of_structs__struct_array+39
   STA   __local_test_array_of_structs__struct_array+40
   STA   __local_test_array_of_structs__struct_array+41
   STA   __local_test_array_of_structs__struct_array+42
   STA   __local_test_array_of_structs__struct_array+43
   STA   __local_test_array_of_structs__struct_array+47
   STA   __local_test_array_of_structs__struct_array+49
   STA   __local_test_array_of_structs__struct_array+51
   STA   __local_test_array_of_structs__struct_array+52
   STA   __local_test_array_of_structs__struct_array+53
   STA   __local_test_array_of_structs__struct_array+55
   STA   __local_test_array_of_structs__struct_array+57
   STA   __local_test_array_of_structs__struct_array+58
   STA   __local_test_array_of_structs__struct_array+59
   STA   __local_test_array_of_structs__struct_array+60
   STA   __local_test_array_of_structs__struct_array+63
   STA   __local_test_array_of_structs__struct_array+64
   STA   __local_test_array_of_structs__struct_array+65
   STA   __local_test_array_of_structs__struct_array+66
   STA   __local_test_array_of_structs__struct_array+67
   STA   __local_test_array_of_structs__struct_array+68
   STA   __local_test_array_of_structs__struct_array+72
   STA   __local_test_array_of_structs__struct_array+73
   STA   __local_test_array_of_structs__struct_array+74
   LDA   #<__local_test_array_of_structs__struct_array
   CLC
   ADC   #$4B
   BCC   .carry_inc@1
   INC   __local_test_array_of_structs__3
.carry_inc@1:
   STA   DPTR
   LDA   __local_test_array_of_structs__3
   STA   DPTR+1
   LDA   __local_test_array_of_structs__s3
   LDY   #$00
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+1
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+2
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+3
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+4
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+5
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+6
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+7
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+8
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+9
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+10
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+11
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+12
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+13
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+14
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+15
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+16
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+17
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+18
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+19
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+20
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+21
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+22
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+23
   INY
   STA   (DPTR),Y
   LDA   __local_test_array_of_structs__s3+24
   INY
   STA   (DPTR),Y
   LDX   #>__local_test_array_of_structs__struct_array
   LDA   #<__local_test_array_of_structs__struct_array
   JMP   validate_array_of_structs

main:
   SUBROUTINE

   JSR   test_full_initialization
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@4
   TAX
   LDA   #$01
   RTS
.if_end@4:
   JSR   test_partial_initialization
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@5
   TAX
   LDA   #$02
   RTS
.if_end@5:
   JSR   test_mixed_initialization
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@6
   TAX
   LDA   #$03
   RTS
.if_end@6:
   JSR   test_array_of_structs
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@7
   TAX
   LDA   #$04
   RTS
.if_end@7:
   LDX   #$00
   TXA
   RTS

str@0:
   DC.B  $49, $6D, $70, $6F, $72, $74, $61, $6E, $74, $20, $6D, $65, $73, $73, $61, $67
   DC.B  $65, $21, $00

str@1:
   DC.B  $50, $61, $72, $74, $69, $61, $6C, $00

str@2:
   DC.B  $6D, $69, $78, $65, $64, $00

str@3:
   DC.B  $37, $00

str@4:
   DC.B  $31, $30, $37, $00

str@5:
   DC.B  $32, $30, $37, $00

@10.flag:
   DS.B  2
