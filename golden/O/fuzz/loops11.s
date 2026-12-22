SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
m0	EQU	$27
m1	EQU	$28
g2	EQU	$29
g1	EQU	$2A
__local_main__0	EQU	$80
__local_main__i_0	EQU	$81
__local_main__i_1	EQU	$82
__local_mix__1	EQU	$84
__local_mix__2	EQU	$85
__local_mix__3	EQU	$86
__local_f1__t0	EQU	$87
__local_mix__v	EQU	$87
__local_h0__1	EQU	$89
__local_f0__b	EQU	$8A
__local_h0__2	EQU	$8A
__local_h0__i	EQU	$8B
__local_h0__s	EQU	$8C
__local_h0__q	EQU	$8D

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b,__zpabi_f0__c locals=__local_f0__a,__local_f0__t0,__local_f0__b indirect=false in_cycle=false param_regs=A,X,Y nz=true preserves=Y
; def f1 params= locals=__local_f1__0,__local_f1__i2,__local_f1__1,__local_f1__2,__local_f1__t0 indirect=false in_cycle=false nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h1
; call f1 -> f0
; call f1 -> h0
; call main -> f0
; call main -> f1
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f1 section=.text local=false zero=false into=f0
; item f0 section=.text local=false zero=false
; item f1@run0 section=.text local=true zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f1 count=11 weights=0:2
; branches f0 count=4 weights=0:1,2:2,3:2
; branches main count=8 weights=0:16,1:2,6:2,7:2
; zp g0 size=1 at=auto def=true init=$01 weight=44
; zp m0 size=1 at=auto def=true init=$03 weight=37 local=true
; zp m1 size=1 at=auto def=true init=$00 weight=19 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=17
; zp g1 size=1 at=auto def=true init=$07 weight=16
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

f1:
   SUBROUTINE

   LDA   #$00
   STA   __local_f1__t0
   STA   m0
   LDX   #$04
.f1@rot@0:
   LDA   #$7F
   CLC
   ADC   __local_f1__t0
   STA   __local_f1__t0
   DEX
   BNE   .f1@rot@0
   AND   #$07
   BEQ   .case@5
   CMP   #$01
   BEQ   .case@6
   CMP   #$02
   BEQ   .switch@4_break
   CMP   #$03
   BEQ   .case@8
   CMP   #$04
   BEQ   .case@9
   CMP   #$05
   BEQ   .case@10
   BNE   .default@11
.case@5:
.case@6:
   LDA   __local_f1__t0
   BNE   .switch@4_break
   LDA   #$30
   JSR   f1@run0
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
   LDY   #$00
   STA   (DPTR),Y
   JMP   .switch@4_break
.case@8:
   LDA   g0
   CMP   #$7F
   BCS   .switch@4_break
   INC   m1
   BCC   .switch@4_break
.case@9:
   INC   g0
   LDA   #$01
   JMP   h0
.case@10:
   JSR   f1@run0
   JMP   .switch@4_break
.default@11:
   DEC   m1
.switch@4_break:
   LDA   g2
   LDX   m1
   LDY   #$09

f0:
   SUBROUTINE

   STA   DPTR
   TYA
   PHA
   LDA   DPTR
   STX   __local_f0__b
   AND   #$07
   TAY
   INY
.loop@1_start:
   DEY
   TYA
   AND   #$1F
   TAX
   LDA   __local_f0__b
   STA   $5000,X
   INC   g0
   LDA   g0
   CMP   #$01
   BEQ   .if_end@0
   LDA   g1
   AND   #$07
   TAX
   LDA   #$00
   CPX   #$00
   BEQ   .shift_done@1
.shift_loop@0:
   LSR
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   PLA
   TAY
   TXA
   RTS
.if_end@0:
   TYA
   BNE   .loop@1_start
   DEC   g2
   JSR   h1
   TAX
   PLA
   TAY
   TXA
   RTS

f1@run0:
   SUBROUTINE

   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   TXA
   LDY   #$00
   STA   (DPTR),Y
   RTS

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
.loop@12_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@12_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   LDX   #$80
   JSR   f0
   JSR   mix
   LDX   #$80
   LDY   #$00
   TYA
   JSR   f0
   BEQ   .if_end@16
   LDA   #$01
   JSR   mix
.if_end@16:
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
   JSR   f1
   JSR   mix
   JSR   f1
   BEQ   .if_end@17
   LDA   #$01
   JSR   mix
.if_end@17:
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
   LDX   #$03
   LDY   #$80
   TYA
   JSR   f0
   JSR   mix
   LDX   #$03
   LDY   #$80
   TYA
   JSR   f0
   BEQ   .if_end@18
   LDA   #$01
   JSR   mix
.if_end@18:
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
   JSR   f1
   JSR   mix
   JSR   f1
   BEQ   .if_end@19
   LDA   #$01
   JSR   mix
.if_end@19:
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
.main@rot@1:
   LDX   __local_main__i_0
   LDA   $5000,X
   JSR   mix
   INC   __local_main__i_0
   LDA   __local_main__i_0
   CMP   #$28
   BCC   .main@rot@1
   LDA   #$00
   STA   __local_main__i_1
   CLC
.main@rot@2:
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
   BCC   .main@rot@2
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
