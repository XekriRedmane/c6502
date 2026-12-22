SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_beam_target_tick__beam_seed_floor	EQU	$81
__local_beam_target_tick__beam_tick	EQU	$82

; @zp-link-meta-begin
; def beam_target_tick params=__zpabi_beam_target_tick__beam_tick,__zpabi_beam_target_tick__beam_seed_floor locals=__local_beam_target_tick__0,__local_beam_target_tick__beam_seed_floor,__local_beam_target_tick__beam_tick indirect=false in_cycle=false param_regs=A,X
; ext snd_delay_down params=__zpabi_snd_delay_down__pitch,__zpabi_snd_delay_down__clicks param_regs=A,X
; ext snd_delay_up params=__zpabi_snd_delay_up__pitch,__zpabi_snd_delay_up__clicks param_regs=A,X
; call beam_target_tick -> snd_delay_down
; call beam_target_tick -> snd_delay_up
; item beam_target_tick section=.text local=false zero=false
; item floor_y_table section=.rodata local=true zero=false
; item beam_jingle section=.rodata local=true zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

beam_target_tick:
   SUBROUTINE

   STA   __local_beam_target_tick__beam_tick
   STX   __local_beam_target_tick__beam_seed_floor
   LDX   beam_snd_ctr
   BMI   .if_end@0
   LDA   beam_jingle,X
   DEX
   STX   beam_snd_ctr
   LDX   #$0A
   JSR   snd_delay_up
.if_end@0:
   LDX   beam_state
   BPL   .if_end@1
   TXA
   AND   #$0F
   TAX
   LDA   beam_y
   CMP   floor_y_table,X
   BNE   .if_end@2
   LDA   #$00
   STA   beam_state
   RTS
.if_end@2:
   CLC
   ADC   #$02
   STA   beam_y
   LDX   #$0A
   LDA   #$10
   JMP   snd_delay_down
.if_end@1:
   TXA
   BEQ   .if_end@3
   LDY   floor_ceil,X
   INY
   CPY   beam_y
   BNE   .if_end@4
   ORA   #$F0
   STA   beam_state
   RTS
.if_end@4:
   LDA   beam_y
   SEC
   SBC   #$02
   STA   beam_y
   LDX   #$0A
   LDA   #$10
   JMP   snd_delay_up
.if_end@3:
   LDA   __local_beam_target_tick__beam_tick
   BNE   .if_end@5
   LDX   __local_beam_target_tick__beam_seed_floor
   LDA   floor_y_table,X
   STA   beam_y
   STX   beam_state
.if_end@5:
   RTS

floor_y_table:
   DC.B  $00, $43, $6B, $93, $BB

beam_jingle:
   DC.B  $1E, $09, $16, $18, $1B, $0A, $07, $05, $1E, $1B, $19
