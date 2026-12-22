SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m1	EQU	$26
g0	EQU	$27
m0	EQU	$28
w1	EQU	$29
w0	EQU	$2B
g2	EQU	$2D
g1	EQU	$2E
__local_h0__i	EQU	$81
__local_main__i	EQU	$81
__local_f1__i4	EQU	$82
__local_f2__i8	EQU	$82
__local_h0__s	EQU	$82
__local_f1__b	EQU	$83
__local_mix__1	EQU	$83
__local_f1__i3	EQU	$84
__local_mix__2	EQU	$84
__local_f1__0	EQU	$85
__local_mix__3	EQU	$85
__local_mix__v	EQU	$86

; @zp-link-meta-begin
; def f1 params=__zpabi_f1__a,__zpabi_f1__b locals=__local_f1__i4,__local_f1__b,__local_f1__i3,__local_f1__0,__local_f1__t0 indirect=false in_cycle=false param_regs=A,X nz=true preserves=X,Y
; def f2 params=__zpabi_f2__a,__zpabi_f2__b locals=__local_f2__i8,__local_f2__b indirect=false in_cycle=false param_regs=A,X nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call main -> f1
; call main -> f2
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item buf section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f1 count=22 weights=0:1,1:8,2:16,3:1,4:1,5:1,6:2,7:1,9:2,10:1,11:1,12:1,13:1,14:1,16:1,17:1,18:1,19:1,20:2
; branches f2 count=9 weights=0:16,1:2,4:1,5:1,6:2,8:2
; branches main count=5 weights=4:2
; zp m1 size=1 at=auto def=true init=$00 weight=225 local=true
; zp g0 size=1 at=auto def=true init=$01 weight=115
; zp m0 size=1 at=auto def=true init=$03 weight=102 local=true
; zp w1 size=2 at=auto def=true init=$34,$12 weight=150
; zp w0 size=2 at=auto def=true init=$00,$00 weight=140
; zp g2 size=1 at=auto def=true init=$00 weight=33
; zp g1 size=1 at=auto def=true init=$07 weight=20
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   CLC
   ADC   #$04
   TAY
   LDA   #$00
   STA   __local_h0__s
   LDA   #$04
   STA   __local_h0__i
.loop@0_start:
   LDA   __local_h0__s
   CLC
   ADC   g0
   EOR   m0
   STA   __local_h0__s
   TYA
   AND   #$1F
   TAX
   LDA   buf,X
   CLC
   ADC   __local_h0__s
   STA   buf,X
   DEY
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

   STA   DPTR
   TXA
   PHA
   TYA
   PHA
   LDA   DPTR
   TAY
   STX   __local_f1__b
   AND   #$1F
   TAX
   LDA   g1
   ORA   __local_f1__b
   STA   __local_f1__0
   LDA   #$00
   STA   __local_f1__i3
.loop@3_start:
   INC   w1
   BNE   .inc_done@0
   INC   w1+1
.inc_done@0:
   LDA   #$00
   STA   __local_f1__i4
.loop@4_start:
   LDA   m0
   BEQ   .if_else@1
   LDA   #$00
   STA   buf,X
.if_else@1:
   LDA   w1
   STA   w0
   LDA   w1+1
   ORA   #$02
   STA   w0+1
   INC   __local_f1__i4
   LDA   __local_f1__i4
   CMP   #$05
   BCC   .loop@4_start
   LDA   __local_f1__i3
   CMP   __local_f1__0
   BCS   .loop@3_continue
   LDA   __local_f1__i4
   BEQ   .if_end@3
   LDA   g2
   CMP   #$20
   BCS   .if_end@4
   LDA   __local_f1__i4
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS
.if_end@4:
.if_end@3:
.loop@3_continue:
   INC   __local_f1__i3
   LDA   __local_f1__i3
   CMP   #$08
   BCC   .loop@3_start
   LDX   #$09
.f1@rot@0:
   DEX
   TYA
   BEQ   .if_end@5
   TXA
   EOR   g1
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
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS
.if_end@5:
   LDA   __local_f1__b
   AND   #$07
   BEQ   .case@7
   CMP   #$01
   BEQ   .case@8
   CMP   #$02
   BEQ   .switch@6_break
   CMP   #$03
   BEQ   .switch@6_break
   CMP   #$04
   BEQ   .case@11
   CMP   #$05
   BEQ   .case@12
   CMP   #$06
   BEQ   .switch@6_break
   BNE   .default@14
.case@7:
   LDA   m1
   STA   buf,X
   JMP   .switch@6_break
.case@8:
   STX   g2
   BEQ   .switch@6_break
.case@11:
   LDA   #$20
   STA   __local_f1__b
   BNE   .switch@6_break
.case@12:
   STX   g0
   TYA
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS
.default@14:
   LDY   #$7F
.switch@6_break:
   LDA   __local_f1__b
   STA   g0
   TXA
   BNE   .f1@rot@0
   LDA   __local_f1__b
   BEQ   .if_else@10
   LDY   #$00
   STY   g2
   STA   m1
.if_else@10:
   TXA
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
   STA   g2
   LDY   #$08
.f2@rot@2:
   LDX   #$00
.f2@rot@1:
   STA   m1
   STX   g0
   INX
   CPX   #$05
   BCC   .f2@rot@1
   DEY
   CPY   #$01
   BNE   .f2@rot@2
   CMP   #$09
   BNE   .if_end@13
   STA   __local_f2__i8
   BEQ   .f2@mid8
.if_end@13:
   LDY   #$09
   STY   __local_f2__i8
.loop@17_start:
   CMP   g2
   BCS   .if_end@14
   LDA   m0
   CMP   #$7F
   BEQ   .if_end@15
   LDA   g2
   AND   #$1F
   TAX
   LDA   buf,X
   RTS
.if_end@15:
   LDA   __local_f2__i8
   AND   #$1F
   TAX
   LDA   #$00
   STA   buf,X
.if_end@14:
.f2@mid8:
   LDA   #$07
   STA   m1
   DEC   __local_f2__i8
   BNE   .loop@17_start
   LDA   g2
   AND   #$07
   TAX
   LDA   #$07
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   LSR
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   TAX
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

   JSR   main@run0
   JSR   mix
   LDA   #$02
   STA   g0
   LDA   #$01
   JSR   mix
   LDA   #$02
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$00
   LDA   #$FF
   JSR   f1
   JSR   mix
   LDX   #$00
   LDA   #$FF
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$09
   LDA   #$FF
   JSR   f2
   JSR   mix
   LDX   #$09
   LDA   #$FF
   JSR   f2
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   JSR   main@run0
   JSR   mix
   LDA   #$02
   STA   g0
   LDA   #$01
   JSR   mix
   LDA   #$02
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$00
   LDA   #$09
   JSR   f1
   JSR   mix
   LDX   #$00
   LDA   #$09
   JSR   f1
   BEQ   .if_end@20
   LDA   #$01
   JSR   mix
.if_end@20:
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$00
   LDA   #$B4
   JSR   f2
   JSR   mix
   LDX   #$00
   LDA   #$B4
   JSR   f2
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@3:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$28
   BCC   .main@rot@3
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run0:
   SUBROUTINE

   LDA   #$02
   STA   g0
   STA   buf+2
   LDA   #$01
   RTS

buf:
   DS.B  40

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2
   STA   m1
   STA   w0
   STA   w0+1
   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$03
   STA   m0
   LDA   #$34
   STA   w1
   LDA   #$12
   STA   w1+1
   RTS
