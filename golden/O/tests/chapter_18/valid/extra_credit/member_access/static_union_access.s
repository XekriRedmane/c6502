SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
union_ptr	EQU	$26
__local_main__0	EQU	$80
__local_main__3	EQU	$83
__local_main__4	EQU	$84
__local_main__5	EQU	$85

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item my_union section=.data local=true zero=false
; item __zp_init section=.text local=false zero=false
; zp union_ptr size=2 at=auto def=true init=$00,$00 weight=37 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #<my_union
   STA   union_ptr
   LDA   #>my_union
   STA   union_ptr+1
   LDA   my_union+7
   BNE   .jcmp_skip@0
   LDA   my_union+6
   BNE   .jcmp_skip@0
   LDA   my_union+5
   BNE   .jcmp_skip@0
   LDA   my_union+4
   BNE   .jcmp_skip@0
   LDA   my_union+3
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union+2
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union+1
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union
   CMP   #$FF
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDX   #$00
   LDY   #$00
.loop@0_start:
   CPX   #$04
   TYA
   SBC   #$00
   BVC   .jcmp_novf@1
   EOR   #$80
.jcmp_novf@1:
   BPL   .loop@0_break
   LDA   my_union,X
   STA   __local_main__0
   LDA   #$00
   CMP   #$FF
   BNE   .jcmp_skip@2
   LDA   __local_main__0
   CMP   #$FF
   BEQ   .if_end@1
.jcmp_skip@2:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   INX
   BNE   .loop@0_start
   INY
   JMP   .loop@0_start
.loop@0_break:
   LDX   #$04
   LDY   #$00
.loop@1_start:
   CPX   #$08
   TYA
   SBC   #$00
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BPL   .loop@1_break
   LDA   my_union,X
   BEQ   .if_end@2
   LDX   #$00
   LDA   #$07
   RTS
.if_end@2:
   INX
   BNE   .loop@1_start
   INY
   JMP   .loop@1_start
.loop@1_break:
   LDA   #$00
   STA   my_union
   LDY   #$00
   STY   my_union+1
   STY   my_union+2
   STY   my_union+3
   STY   my_union+4
   STA   my_union+5
   LDA   #$F0
   STA   my_union+6
   LDA   #$BF
   STA   my_union+7
   STY   __local_main__5
   STY   __local_main__4
   STY   __local_main__3
   TYA
   ORA   __local_main__5
   ORA   __local_main__4
   ORA   __local_main__3
   ORA   #$F0
   ORA   #$BF
   BEQ   .if_end@3
   LDX   #$00
   LDA   #$03
   RTS
.if_end@3:
   LDX   #$00
.loop@2_start:
   CPX   #$06
   TYA
   SBC   #$00
   BVC   .jcmp_novf@4
   EOR   #$80
.jcmp_novf@4:
   BPL   .loop@2_break
   LDA   my_union,X
   BEQ   .if_end@4
   LDX   #$00
   LDA   #$04
   RTS
.if_end@4:
   INX
   BNE   .loop@2_start
   INY
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$06
   LDA   my_union,Y
   STA   __local_main__0
   LDA   #$00
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   __local_main__0
   CMP   #$F0
   BEQ   .if_end@5
.jcmp_skip@5:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@5:
   LDY   #$07
   LDA   my_union,Y
   STA   __local_main__0
   LDA   #$00
   CMP   #$FF
   BNE   .jcmp_skip@6
   LDA   __local_main__0
   CMP   #$BF
   BEQ   .if_end@6
.jcmp_skip@6:
   LDX   #$00
   LDA   #$06
   RTS
.if_end@6:
   LDX   #$00
   TXA
   RTS

my_union:
   DC.L  $FFFFFFFF
   DC.L  $00000000

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   union_ptr
   STA   union_ptr+1
   RTS
