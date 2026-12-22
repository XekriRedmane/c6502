SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m0	EQU	$26
g1	EQU	$27
m1	EQU	$28
g2	EQU	$29
g0	EQU	$2A
__local_main__0	EQU	$80
__local_main__i_0	EQU	$81
__local_main__i_1	EQU	$82
__local_f0__a	EQU	$83
__local_f2__0	EQU	$83
__local_f0__c	EQU	$84
__local_f2__i7	EQU	$84
__local_mix__1	EQU	$84
__local_f2__t0	EQU	$85
__local_h0__1	EQU	$85
__local_mix__2	EQU	$85
__local_f2__1	EQU	$86
__local_h0__2	EQU	$86
__local_mix__3	EQU	$86
__local_f2__2	EQU	$87
__local_h0__i	EQU	$87
__local_mix__v	EQU	$87
__local_f2__r_0	EQU	$88
__local_h0__s	EQU	$88
__local_f2__r_1	EQU	$89
__local_h0__q	EQU	$89

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b,__zpabi_f0__c locals=__local_f0__a,__local_f0__c,__local_f0__0 indirect=false in_cycle=false param_regs=A,X,Y nz=true
; def f1 params=__zpabi_f1__a locals=__local_f1__a indirect=false in_cycle=false param_regs=A nz=true preserves=X,Y
; def f2 params= locals=__local_f2__0,__local_f2__i7,__local_f2__t0,__local_f2__1,__local_f2__2,__local_f2__r_0,__local_f2__r_1 indirect=false in_cycle=false nz=true preserves=X,Y
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h1
; call f1 -> h0
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false into=f1@tail0
; item f1@tail0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=3 weights=0:2,1:1,2:1
; branches f2 count=7 weights=2:1,4:2,5:1,6:1
; branches main count=10 weights=0:16,1:2,8:2,9:2
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=349
; zp m1 size=1 at=auto def=true init=$00 weight=202 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=135
; zp g0 size=1 at=auto def=true init=$01 weight=32
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   STA   __local_h0__q
   LDA   #$00
   STA   __local_h0__s
   LDA   #$04
   STA   __local_h0__i
   LDY   #$00
.loop@0_start:
   LDA   __local_h0__s
   CLC
   ADC   g0
   EOR   m0
   STA   __local_h0__s
   LDA   __local_h0__q
   CLC
   ADC   __local_h0__i
   AND   #$1F
   STA   __local_h0__1
   LDA   #$50
   STA   __local_h0__2
   LDA   (__local_h0__1),Y
   CLC
   ADC   __local_h0__s
   STA   (__local_h0__1),Y
   DEC   __local_h0__i
   BNE   .loop@0_start
   LDA   __local_h0__s
   CLC
   ADC   g1
   RTS

h1:
   SUBROUTINE

   LDA   g0
   EOR   g2
   EOR   m1
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__a
   STY   __local_f0__c
   LDA   #$05
   STA   g0
   LDX   #$02
   LDY   #$00
.f0@rot@0:
   LDA   #$30
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   TYA
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
   STA   (DPTR),Y
   DEX
   BNE   .f0@rot@0
   LDA   __local_f0__c
   AND   #$07
   TAX
   INX
.loop@3_start:
   CPX   #$01
   BNE   .if_end@2
   JMP   h1
.if_end@2:
   LDA   #$30
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   TYA
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
   STA   (DPTR),Y
   INC   __local_f0__c
   LDA   g1
   CMP   #$05
   BNE   .if_else@4
   LDA   #$04
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   __local_f0__a
   STA   (DPTR),Y
   STA   g1
   JMP   .if_end@3
.if_else@4:
   STX   g2
.if_end@3:
   DEX
   JMP   .loop@3_start

f1:
   SUBROUTINE

   STA   DPTR
   TXA
   PHA
   TYA
   PHA
   LDA   DPTR
   AND   #$1F
   TAX
   LDY   #$01
   TYA
   JSR   h0

f1@tail0:
   SUBROUTINE

   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS

f2:
   SUBROUTINE

   TXA
   PHA
   TYA
   PHA
   LDA   g1
   STA   __local_f2__t0
   AND   #$1F
   TAX
   LDA   $5000,X
   STA   __local_f2__0
   BNE   .if_else@14
   DEC   m1
.xjump@1:
   LDA   #$30
   STA   __local_f2__r_0
   LDA   #$50
   BNE   .if_end@13
.if_else@14:
   LDA   m0
   BNE   .if_else@16
   LDA   #$30
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   __local_f2__t0
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
.xjump@0:
   LDY   #$00
   STA   (DPTR),Y
   JMP   .xjump@1
.if_else@16:
   LDA   g1
   CMP   #$05
   BEQ   .if_else@18
   LDA   #$05
   AND   __local_f2__0
   LDX   #$05
   STX   DPTR
   LDX   #$50
   STX   DPTR+1
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$07
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   #$00
   BEQ   .xjump@0
.if_else@18:
   AND   #$07
   TAX
   LDA   #$00
   STA   $5000,X
   LDA   #$30
   STA   __local_f2__r_0
   LDA   #$51
.if_end@13:
   STA   __local_f2__r_1
   LDY   #$30
   STY   __local_f2__1
   EOR   #$02
   STA   __local_f2__2
   LDY   #$05
   LDA   #$09
   STA   __local_f2__i7
.loop@15_start:
   DEC   __local_f2__i7
   LDA   __local_f2__i7
   AND   #$07
   TAX
   LDA   $5002,X
   STA   __local_f2__0
   STY   g0
   BNE   .if_end@20
   LDA   __local_f2__t0
   LDY   #$00
   STA   (__local_f2__r_0),Y
   LDA   g1
   STA   (__local_f2__1),Y
.if_end@20:
   LDA   __local_f2__t0
   LDY   #$00
   STA   (__local_f2__r_0),Y
   LDA   g1
   STA   (__local_f2__1),Y
   LDA   __local_f2__i7
   BNE   .f2@asm_ssa_split@0
   JMP   f1@tail0
.f2@asm_ssa_split@0:
   LDY   __local_f2__0
   JMP   .loop@15_start

mix:
   SUBROUTINE

   STA   __local_mix__v
   LDA   acc
   ASL
   STA   __local_mix__1
   LDA   acc+1
   ROL
   ASL   __local_mix__1
   ROL
   TAY
   LDA   __local_mix__1
   CLC
   ADC   acc
   TAX
   TYA
   ADC   acc+1
   STA   __local_mix__3
   TXA
   CLC
   ADC   __local_mix__v
   STA   __local_mix__2
   BCC   .carry_inc@0
   INC   __local_mix__3
.carry_inc@0:
   LDA   acc+1
   LSR
   CLC
   ADC   __local_mix__2
   STA   acc
   LDA   __local_mix__3
   ADC   #$00
   STA   acc+1
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __local_main__0
   LDA   #$50
   STA   __local_main__i_0
   LDY   #$00
   LDX   #$0A
   TYA
.main@pageloop@1:
.loop@16_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@16_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   LDX   #$02
   LDY   #$7F
   LDA   #$01
   JSR   f0
   JSR   mix
   LDX   #$02
   LDY   #$7F
   LDA   #$01
   JSR   f0
   BEQ   .if_end@21
   LDA   #$01
   JSR   mix
.if_end@21:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   #$00
   JSR   f1
   JSR   mix
   LDA   #$00
   JSR   f1
   BEQ   .if_end@22
   LDA   #$01
   JSR   mix
.if_end@22:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   JSR   f2
   JSR   mix
   JSR   f2
   BEQ   .if_end@23
   LDA   #$01
   JSR   mix
.if_end@23:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDX   #$00
   LDY   #$05
   LDA   #$02
   JSR   f0
   JSR   mix
   LDX   #$00
   LDY   #$05
   LDA   #$02
   JSR   f0
   BEQ   .if_end@24
   LDA   #$01
   JSR   mix
.if_end@24:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   #$00
   JSR   f1
   JSR   mix
   LDA   #$00
   JSR   f1
   BEQ   .if_end@25
   LDA   #$01
   JSR   mix
.if_end@25:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   JSR   f2
   JSR   mix
   JSR   f2
   BEQ   .if_end@26
   LDA   #$01
   JSR   mix
.if_end@26:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   #$00
   STA   __local_main__i_0
.main@rot@3:
   LDX   __local_main__i_0
   LDA   $5000,X
   JSR   mix
   INC   __local_main__i_0
   LDA   __local_main__i_0
   CMP   #$28
   BCC   .main@rot@3
   LDA   #$00
   STA   __local_main__i_1
   CLC
.main@rot@4:
   LDA   #$30
   STA   __local_main__0
   LDA   __local_main__i_1
   ADC   #$50
   STA   __local_main__i_0
   LDY   #$00
   LDA   (__local_main__0),Y
   JSR   mix
   INC   __local_main__i_1
   SEC
   LDA   __local_main__i_1
   SBC   #$0A
   BCC   .main@rot@4
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2
   STA   m1
   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$03
   STA   m0
   RTS
