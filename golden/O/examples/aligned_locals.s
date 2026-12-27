SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_count_bits__total	EQU	$80
__zpabi_moved__s_0	EQU	$80
__zpabi_moved__s_1	EQU	$81
__local_count_bits__i	EQU	$82
__zpabi_moved__s_2	EQU	$82
__local_count_bits__1	EQU	$83
__zpabi_moved__s_3	EQU	$83
__local_count_bits__2	EQU	$84
__zpabi_moved__s_4	EQU	$84
__zpabi_moved__s_5	EQU	$85
__zpabi_moved__s_6	EQU	$86
__local_count_bits__n	EQU	$87
__zpabi_moved__s_7	EQU	$87
__local_count_bits__p	EQU	$88
__zpabi_moved__s_8	EQU	$88
__local_count_bits__5	EQU	$89
__zpabi_moved__s_9	EQU	$89
__zpabi_moved__s_10	EQU	$8A
__zpabi_moved__s_11	EQU	$8B
__zpabi_moved__s_12	EQU	$8C
__zpabi_moved__s_13	EQU	$8D
__zpabi_moved__s_14	EQU	$8E
__zpabi_moved__s_15	EQU	$8F
__local_moved__0	EQU	$90
__local_moved__1	EQU	$91
__local_moved__dx	EQU	$92
__local_moved__2	EQU	$93
__local_moved__3	EQU	$94
__local_moved__4	EQU	$95
__local_moved__5	EQU	$96
__local_moved__6	EQU	$97
__local_moved__7	EQU	$98
__local_moved__8	EQU	$99
__local_moved__9	EQU	$9A
__local_moved__10	EQU	$9B
__local_moved__11	EQU	$9C
__local_moved__15	EQU	$A0
__local_moved__16	EQU	$A1
__local_moved__19	EQU	$A4
__local_moved__20	EQU	$A5

; @zp-link-meta-begin
; def count_bits params=__zpabi_count_bits__p_0,__zpabi_count_bits__p_1,__zpabi_count_bits__n locals=__local_count_bits__total,__local_count_bits__0,__local_count_bits__i,__local_count_bits__1,__local_count_bits__2,__local_count_bits__3,__local_count_bits__4,__local_count_bits__n,__local_count_bits__p,__local_count_bits__5 indirect=false in_cycle=false param_regs=A,X,Y
; def descend params= locals= indirect=false in_cycle=true
; def main params= locals= indirect=false in_cycle=false
; def moved params=__zpabi_moved__0_0,__zpabi_moved__0_1,__zpabi_moved__s_0,__zpabi_moved__s_1,__zpabi_moved__s_2,__zpabi_moved__s_3,__zpabi_moved__s_4,__zpabi_moved__s_5,__zpabi_moved__s_6,__zpabi_moved__s_7,__zpabi_moved__s_8,__zpabi_moved__s_9,__zpabi_moved__s_10,__zpabi_moved__s_11,__zpabi_moved__s_12,__zpabi_moved__s_13,__zpabi_moved__s_14,__zpabi_moved__s_15,__zpabi_moved__dx locals=__local_moved__0,__local_moved__1,__local_moved__dx,__local_moved__2,__local_moved__3,__local_moved__4,__local_moved__5,__local_moved__6,__local_moved__7,__local_moved__8,__local_moved__9,__local_moved__10,__local_moved__11,__local_moved__12,__local_moved__13,__local_moved__14,__local_moved__15,__local_moved__16,__local_moved__17,__local_moved__18,__local_moved__19,__local_moved__20 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,,,,,,,Y
; call descend -> descend
; call descend -> moved
; call main -> count_bits
; call main -> descend
; item count_bits section=.text local=false zero=false
; item moved section=.text local=false zero=false
; item descend section=.text local=false zero=false
; item main section=.text local=false zero=false
; item @19.bytes section=.rodata local=true zero=false
; branches count_bits count=5 weights=1:2,3:1,4:2
; branches moved count=4 weights=1:2,3:2
; branches descend count=18 weights=0:2,1:2
; runtime hargs_size=32 hargs_need=0
; soft_stack
; @zp-link-meta-end

count_bits:
   SUBROUTINE

   STA   __local_count_bits__p
   STX   __local_count_bits__5
   STY   __local_count_bits__n
   LDA   SSP
   CMP   #$FF
   LDA   SSP+1
   SBC   #$00
   STA   __local_count_bits__2
   LDA   #$00
   STA   __local_count_bits__1
   LDY   #$00
   STA   (__local_count_bits__1),Y
   LDX   #$01
   BNE   .vthread@0
.count_bits@rot@0:
   LSR
.vthread@0:
   TAY
   TXA
   AND   #$01
   CLC
   ADC   (__local_count_bits__1),Y
   STX   DPTR
   LDY   DPTR
   STA   (__local_count_bits__1),Y
   INX
   TXA
   BNE   .count_bits@rot@0
   STA   __local_count_bits__total
   STA   __local_count_bits__i
   BEQ   .loop@1_start
.count_bits@rot@1:
   LDY   __local_count_bits__i
   LDA   (__local_count_bits__p),Y
   TAY
   LDA   __local_count_bits__total
   ADC   (__local_count_bits__1),Y
   STA   __local_count_bits__total
   BCC   .carry_inc@0
   INX
.carry_inc@0:
   INC   __local_count_bits__i
.loop@1_start:
   LDA   __local_count_bits__i
   CMP   __local_count_bits__n
   BCC   .count_bits@rot@1
   LDA   __local_count_bits__total
   RTS

moved:
   SUBROUTINE

   STA   __local_moved__19
   STX   __local_moved__20
   STY   __local_moved__dx
   SEC
   LDA   SSP
   SBC   #$1F
   AND   #$F0
   STA   __local_moved__15
   LDA   SSP+1
   SBC   #$00
   STA   __local_moved__16
   LDA   __zpabi_moved__s_0
   LDY   #$00
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_1
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_2
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_3
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_4
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_5
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_6
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_7
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_8
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_9
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_10
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_11
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_12
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_13
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_14
   INY
   STA   (__local_moved__15),Y
   LDA   __zpabi_moved__s_15
   INY
   STA   (__local_moved__15),Y
   LDA   __local_moved__15
   AND   #$0F
   BNE   .moved@reach@0
.if_end@2:
   DEY
   LDA   (__local_moved__15),Y
   CLC
   ADC   __local_moved__dx
   STA   (__local_moved__15),Y
   INY
.copy@4:
   LDA   (__local_moved__15),Y
   STA   (__local_moved__19),Y
   DEY
   BPL   .copy@4
   RTS
.moved@reach@0:
   LDA   __local_moved__15
   CLC
   ADC   #$10
   STA   __local_moved__15
   BCC   .carry_inc@1
   INC   __local_moved__16
.carry_inc@1:
   LDA   #$00
.clear@3:
   STA   (__local_moved__15),Y
   DEY
   BPL   .clear@3
   LDY   #$01
   LDA   (__local_moved__15),Y
   TAX
   INY
   LDA   (__local_moved__15),Y
   PHA
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__11
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__10
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__9
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__8
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__7
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__6
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__5
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__4
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__3
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__2
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__dx
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__1
   INY
   LDA   (__local_moved__15),Y
   STA   __local_moved__0
   LDY   #$00
   LDA   (__local_moved__15),Y
   STA   (__local_moved__19),Y
   TXA
   INY
   STA   (__local_moved__19),Y
   PLA
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__11
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__10
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__9
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__8
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__7
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__6
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__5
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__4
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__3
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__2
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__dx
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__1
   INY
   STA   (__local_moved__19),Y
   LDA   __local_moved__0
   INY
   STA   (__local_moved__19),Y
   RTS

descend:
   SUBROUTINE

   ; prologue: 3 arg bytes, 27 local bytes, 11 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$1D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$1C
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   $C4
   INY
   STA   (FP),Y
   LDA   $C5
   INY
   STA   (FP),Y
   LDA   $C6
   INY
   STA   (FP),Y
   LDA   $C7
   INY
   STA   (FP),Y
   LDA   $C8
   INY
   STA   (FP),Y
   LDA   $C9
   INY
   STA   (FP),Y
   LDA   $CA
   INY
   STA   (FP),Y

   LDA   SSP
   STA   $CA
   LDA   SSP+1
   STA   $C9
   SEC
   LDA   SSP
   SBC   #$5F
   AND   #$C0
   STA   $C7
   LDA   SSP+1
   SBC   #$00
   STA   $C8
   SEC
   LDA   $C7
   SBC   #$01
   STA   SSP
   LDA   $C8
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   STA   $C6
   LDA   #$02
   STA   $C5
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$00
   STA   ($C7),Y
   LDA   #$00
   INY
   STA   ($C7),Y
   LDA   #$05
   INY
   STA   ($C7),Y
   LDA   $C7
   CLC
   ADC   #$40
   STA   $90
   LDA   $C8
   ADC   #$00
   STA   $91
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$00
   STA   ($90),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$01
   STA   ($90),Y
   LDA   #$00
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   INY
   STA   ($90),Y
   LDA   $C7
   CLC
   ADC   #$50
   STA   $C3
   LDA   $C8
   ADC   #$00
   STA   $C4
   LDY   #$0D
   LDA   #$00
.clear@5:
   STA   ($C3),Y
   DEY
   BPL   .clear@5
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$0E
   STA   ($C3),Y
   LDA   #$00
   INY
   STA   ($C3),Y
   LDA   $C7
   CLC
   ADC   #$50
   STA   $C1
   LDA   $C8
   ADC   #$00
   STA   $C2
   LDX   #$00
.descend@rot@2:
   LDY   #$1E
   LDA   (FP),Y
   STX   DPTR
   LDY   DPTR
   STA   ($C1),Y
   INX
   CPX   #$0E
   BCC   .descend@rot@2
   LDY   #$1E
   LDA   (FP),Y
   BEQ   .if_end@6
.descend@ssa_block@3:
   SBC   #$01
   STA   $93
   INY
   LDA   (FP),Y
   ASL
   STA   $91
   INY
   LDA   (FP),Y
   ROL
   ASL   $91
   ROL
   STA   $92
   LDA   $91
   CLC
   DEY
   ADC   (FP),Y
   STA   $90
   LDA   $92
   INY
   ADC   (FP),Y
   STA   $91
   INC   $90
   BNE   .inc_done@0
   INC   $91
.inc_done@0:
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $93
   LDY   #$01
   STA   (SSP),Y
   LDA   $90
   INY
   STA   (SSP),Y
   LDA   $91
   INY
   STA   (SSP),Y
   JSR   descend
.if_end@6:
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0C
   STA   $90
   LDA   FP+1
   ADC   #$00
   STA   $91
   LDY   #$00
   LDA   ($C3),Y
   STA   __zpabi_moved__s_0
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_1
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_2
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_3
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_4
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_5
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_6
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_7
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_8
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_9
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_10
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_11
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_12
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_13
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_14
   INY
   LDA   ($C3),Y
   STA   __zpabi_moved__s_15
   LDA   $90
   LDX   $91
   LDY   #$01
   JSR   moved
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$00
   STA   ($C3),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$01
   STA   ($C3),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$02
   STA   ($C3),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$03
   STA   ($C3),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$04
   STA   ($C3),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$05
   STA   ($C3),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$06
   STA   ($C3),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$07
   STA   ($C3),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$08
   STA   ($C3),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$09
   STA   ($C3),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$0A
   STA   ($C3),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$0B
   STA   ($C3),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$0C
   STA   ($C3),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$0D
   STA   ($C3),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$0E
   STA   ($C3),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$0F
   STA   ($C3),Y
   LDA   $C6
   CMP   #$01
   BNE   .descend@ssa_block@18
   LDA   $C5
   CMP   #$02
   BNE   .descend@ssa_block@18
   LDY   #$00
   LDA   ($C7),Y
   LDY   #$1F
   CMP   (FP),Y
   BNE   .descend@ssa_block@18
   LDY   #$02
   LDA   ($C7),Y
   CMP   #$05
   BNE   .descend@ssa_block@18
   LDY   #$40
   LDA   ($C7),Y
   STA   $91
   INY
   LDA   ($C7),Y
   LDY   #$20
   CMP   (FP),Y
   BNE   .descend@ssa_block@18
   LDA   $91
   DEY
   CMP   (FP),Y
   BNE   .descend@ssa_block@18
   LDY   #$48
   LDA   ($C7),Y
   INY
   ORA   ($C7),Y
   BNE   .descend@ssa_block@18
   LDY   #$5D
   LDA   ($C7),Y
   LDY   #$1E
   CMP   (FP),Y
   BNE   .descend@ssa_block@18
   LDY   #$5E
   LDA   ($C7),Y
   STA   $92
   LDY   #$1E
   LDA   (FP),Y
   CLC
   ADC   #$01
   STA   $91
   LDA   #$00
   ADC   #$00
   BNE   .descend@ssa_block@18
   LDA   $92
   CMP   $91
   BEQ   .if_end@21
.descend@ssa_block@18:
   INC   $C0
.if_end@21:
   LDA   $C7
   LSR
   BCS   .descend@ssa_block@23
   LDA   $C7
   ADC   #$40
   BCC   .carry_inc@2
   INC   $C8
.carry_inc@2:
   AND   #$3F
   BNE   .descend@ssa_block@23
   LDA   $C1
   AND   #$0F
   BEQ   .if_end@26
.descend@ssa_block@23:
   INC   $C0
.if_end@26:
   LDA   $CA
   STA   SSP
   LDA   $C9
   STA   SSP+1
   LDA   $C0

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
   INY
   LDA   (FP),Y
   STA   $C5
   INY
   LDA   (FP),Y
   STA   $C6
   INY
   LDA   (FP),Y
   STA   $C7
   INY
   LDA   (FP),Y
   STA   $C8
   INY
   LDA   (FP),Y
   STA   $C9
   INY
   LDA   (FP),Y
   STA   $CA
   CLC
   LDA   FP
   ADC   #$20
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$1C
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

main:
   SUBROUTINE

   LDA   #<@19.bytes
   LDX   #>@19.bytes
   LDY   #$05
   JSR   count_bits
   STA   $81
   STX   $80
   TXA
   BNE   .jcmp_skip@0
   LDA   $81
   CMP   #$0E
   BEQ   .if_end@27
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@27:
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$14
   LDY   #$01
   STA   (SSP),Y
   LDA   #$07
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   descend
   LDX   #$00
   RTS

@19.bytes:
   DC.B  $00, $01, $80, $FF, $5A
