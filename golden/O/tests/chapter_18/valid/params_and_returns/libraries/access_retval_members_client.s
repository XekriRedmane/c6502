SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_calloc__nmemb_0	EQU	$80
__zpabi_calloc__nmemb_1	EQU	$81
__zpabi_calloc__nmemb_2	EQU	$82
__zpabi_calloc__nmemb_3	EQU	$83
__zpabi_calloc__size_0	EQU	$84
__zpabi_calloc__size_1	EQU	$85
__zpabi_calloc__size_2	EQU	$86
__zpabi_calloc__size_3	EQU	$87
__local_main__0	EQU	$0200
__local_main__1	EQU	$0201
__local_main__2	EQU	$0202
__local_main__3	EQU	$0203
__local_main__4	EQU	$0204
__local_main__5	EQU	$0205
__local_main__6	EQU	$0206
__local_main__7	EQU	$0207
__local_main__addr_%0	EQU	$0208
__local_main__addr_%9	EQU	$020D
__local_main__addr_%14	EQU	$021C
__local_main__addr_%21	EQU	$022B
__local_main__addr_%30	EQU	$023A
__local_main__addr_%38	EQU	$0249
__local_main__addr_%48	EQU	$0258
__local_main__addr_%54	EQU	$0267
__local_main__addr_%61	EQU	$0276
__local_main__addr_%69	EQU	$0285

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__addr_%0,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__addr_%9,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__21,__local_main__22,__local_main__23,__local_main__24,__local_main__25,__local_main__26,__local_main__27,__local_main__addr_%14,__local_main__29,__local_main__30,__local_main__31,__local_main__32,__local_main__33,__local_main__34,__local_main__35,__local_main__36,__local_main__37,__local_main__38,__local_main__39,__local_main__40,__local_main__41,__local_main__42,__local_main__addr_%21,__local_main__44,__local_main__45,__local_main__46,__local_main__47,__local_main__48,__local_main__49,__local_main__50,__local_main__51,__local_main__52,__local_main__53,__local_main__54,__local_main__55,__local_main__56,__local_main__57,__local_main__addr_%30,__local_main__59,__local_main__60,__local_main__61,__local_main__62,__local_main__63,__local_main__64,__local_main__65,__local_main__66,__local_main__67,__local_main__68,__local_main__69,__local_main__70,__local_main__71,__local_main__72,__local_main__addr_%38,__local_main__74,__local_main__75,__local_main__76,__local_main__77,__local_main__78,__local_main__79,__local_main__80,__local_main__81,__local_main__82,__local_main__83,__local_main__84,__local_main__85,__local_main__86,__local_main__87,__local_main__addr_%48,__local_main__89,__local_main__90,__local_main__91,__local_main__92,__local_main__93,__local_main__94,__local_main__95,__local_main__96,__local_main__97,__local_main__98,__local_main__99,__local_main__100,__local_main__101,__local_main__102,__local_main__addr_%54,__local_main__104,__local_main__105,__local_main__106,__local_main__107,__local_main__108,__local_main__109,__local_main__110,__local_main__111,__local_main__112,__local_main__113,__local_main__114,__local_main__115,__local_main__116,__local_main__117,__local_main__addr_%61,__local_main__119,__local_main__120,__local_main__121,__local_main__122,__local_main__123,__local_main__124,__local_main__125,__local_main__126,__local_main__127,__local_main__128,__local_main__129,__local_main__130,__local_main__131,__local_main__132,__local_main__addr_%69,__local_main__134,__local_main__135,__local_main__136,__local_main__137,__local_main__138,__local_main__139,__local_main__140,__local_main__141,__local_main__142,__local_main__143,__local_main__144,__local_main__145,__local_main__146,__local_main__147 indirect=false in_cycle=false
; ext calloc params=__zpabi_calloc__nmemb_0,__zpabi_calloc__nmemb_1,__zpabi_calloc__nmemb_2,__zpabi_calloc__nmemb_3,__zpabi_calloc__size_0,__zpabi_calloc__size_1,__zpabi_calloc__size_2,__zpabi_calloc__size_3
; ext return_nested_struct params=__zpabi_return_nested_struct__0_0,__zpabi_return_nested_struct__0_1 param_regs=A,X
; ext return_small_struct params=__zpabi_return_small_struct__0_0,__zpabi_return_small_struct__0_1 param_regs=A,X
; call main -> return_nested_struct
; call main -> return_small_struct
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDX   #>__local_main__addr_%0
   LDA   #<__local_main__addr_%0
   JSR   return_small_struct
   LDA   __local_main__addr_%0+1
   STA   __local_main__3
   LDA   __local_main__addr_%0+2
   STA   __local_main__2
   LDA   __local_main__addr_%0+3
   STA   __local_main__1
   LDA   __local_main__addr_%0+4
   BNE   .jcmp_skip@0
   LDA   __local_main__1
   BNE   .jcmp_skip@0
   LDA   __local_main__2
   BNE   .jcmp_skip@0
   LDA   __local_main__3
   CMP   #$66
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDX   #>__local_main__addr_%9
   LDA   #<__local_main__addr_%9
   JSR   return_nested_struct
   LDA   __local_main__addr_%9
   STA   __local_main__7
   LDA   __local_main__addr_%9+1
   STA   __local_main__6
   LDA   __local_main__addr_%9+2
   STA   __local_main__5
   LDA   __local_main__addr_%9+3
   STA   __local_main__4
   LDA   __local_main__addr_%9+4
   STA   __local_main__3
   LDA   __local_main__addr_%9+5
   STA   __local_main__2
   LDA   __local_main__addr_%9+6
   STA   __local_main__1
   LDA   __local_main__addr_%9+7
   CMP   #$40
   BNE   .main@jthread@1
   LDA   __local_main__1
   BNE   .main@jthread@1
   LDA   __local_main__2
   BNE   .main@jthread@1
   LDA   __local_main__3
   BNE   .main@jthread@1
   LDA   __local_main__4
   BNE   .main@jthread@1
   LDA   __local_main__5
   BNE   .main@jthread@1
   LDA   __local_main__6
   BNE   .main@jthread@1
   LDA   __local_main__7
   BNE   .main@jthread@1
   LDX   #>__local_main__addr_%14
   LDA   #<__local_main__addr_%14
   JSR   return_nested_struct
   LDA   __local_main__addr_%14+10
   CMP   #$0A
   BNE   .main@jthread@1
   LDX   #>__local_main__addr_%21
   LDA   #<__local_main__addr_%21
   JSR   return_nested_struct
   LDA   __local_main__addr_%21+11
   STA   __local_main__3
   LDA   __local_main__addr_%21+12
   STA   __local_main__2
   LDA   __local_main__addr_%21+13
   STA   __local_main__1
   LDA   __local_main__addr_%21+14
   BNE   .main@jthread@1
   LDA   __local_main__1
   BNE   .main@jthread@1
   LDA   __local_main__2
   BNE   .main@jthread@1
   LDA   __local_main__3
   CMP   #$0B
   BEQ   .if_end@5
.main@jthread@1:
   LDX   #$00
   LDA   #$03
   RTS
.if_end@5:
   LDX   #>__local_main__addr_%30
   LDA   #<__local_main__addr_%30
   JSR   return_nested_struct
   LDA   __local_main__addr_%30+8
   STA   DPTR
   LDA   __local_main__addr_%30+9
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   CMP   #$0C
   BNE   .main@jthread@2
   LDX   #>__local_main__addr_%38
   LDA   #<__local_main__addr_%38
   JSR   return_nested_struct
   LDA   __local_main__addr_%38+8
   STA   DPTR
   LDA   __local_main__addr_%38+9
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_main__3
   INY
   LDA   (DPTR),Y
   STA   __local_main__2
   INY
   LDA   (DPTR),Y
   STA   __local_main__1
   INY
   LDA   (DPTR),Y
   BNE   .main@jthread@2
   LDA   __local_main__1
   BNE   .main@jthread@2
   LDA   __local_main__2
   BNE   .main@jthread@2
   LDA   __local_main__3
   CMP   #$0D
   BEQ   .if_end@8
.main@jthread@2:
   LDX   #$00
   LDA   #$04
   RTS
.if_end@8:
   LDX   #>__local_main__addr_%48
   LDA   #<__local_main__addr_%48
   JSR   return_nested_struct
   LDA   __local_main__addr_%48+8
   STA   DPTR
   LDA   __local_main__addr_%48+9
   STA   DPTR+1
   LDA   #$46
   LDY   #$00
   STA   (DPTR),Y
   LDX   #>__local_main__addr_%54
   LDA   #<__local_main__addr_%54
   JSR   return_nested_struct
   LDA   __local_main__addr_%54+8
   STA   __local_main__0
   STA   DPTR
   LDA   __local_main__addr_%54+9
   STA   __local_main__1
   STA   DPTR+1
   LDA   #$47
   LDY   #$01
   STA   (DPTR),Y
   LDA   __local_main__0
   STA   DPTR
   LDA   __local_main__1
   STA   DPTR+1
   LDA   #$00
   INY
   STA   (DPTR),Y
   LDA   __local_main__0
   STA   DPTR
   LDA   __local_main__1
   STA   DPTR+1
   LDA   #$00
   INY
   STA   (DPTR),Y
   LDA   __local_main__0
   STA   DPTR
   LDA   __local_main__1
   STA   DPTR+1
   LDA   #$00
   INY
   STA   (DPTR),Y
   LDX   #>__local_main__addr_%61
   LDA   #<__local_main__addr_%61
   JSR   return_nested_struct
   LDA   __local_main__addr_%61+8
   STA   DPTR
   LDA   __local_main__addr_%61+9
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   CMP   #$46
   BNE   .main@jthread@3
   LDX   #>__local_main__addr_%69
   LDA   #<__local_main__addr_%69
   JSR   return_nested_struct
   LDA   __local_main__addr_%69+8
   STA   DPTR
   LDA   __local_main__addr_%69+9
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_main__3
   INY
   LDA   (DPTR),Y
   STA   __local_main__2
   INY
   LDA   (DPTR),Y
   STA   __local_main__1
   INY
   LDA   (DPTR),Y
   BNE   .main@jthread@3
   LDA   __local_main__1
   BNE   .main@jthread@3
   LDA   __local_main__2
   BNE   .main@jthread@3
   LDA   __local_main__3
   CMP   #$47
   BEQ   .if_end@11
.main@jthread@3:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@11:
   LDX   #$00
   TXA
   RTS
