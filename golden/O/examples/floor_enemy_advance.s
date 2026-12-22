SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
jump_flag	EQU	$26
__local_floor_enemy_advance__step	EQU	$81
__local_floor_enemy_advance__slot	EQU	$82
__local_floor_enemy_advance__player_col	EQU	$83
__local_floor_enemy_advance__move_dir	EQU	$84

; @zp-link-meta-begin
; def floor_enemy_advance params=__zpabi_floor_enemy_advance__move_dir,__zpabi_floor_enemy_advance__player_col locals=__local_floor_enemy_advance__0,__local_floor_enemy_advance__step,__local_floor_enemy_advance__slot,__local_floor_enemy_advance__player_col,__local_floor_enemy_advance__move_dir indirect=false in_cycle=false param_regs=A,X
; ext snd_delay_down params=__zpabi_snd_delay_down__pitch,__zpabi_snd_delay_down__clicks param_regs=A,X
; call floor_enemy_advance -> snd_delay_down
; item floor_enemy_advance section=.text local=false zero=false
; item enemy_flag section=.bss local=false zero=true
; item enemy_col section=.bss local=false zero=true
; item enemy_y section=.bss local=false zero=true
; item floor_enemy_spawn_sched section=.rodata local=true zero=false
; item __zp_init section=.text local=false zero=false
; branches floor_enemy_advance count=19 weights=1:1,2:1,3:1,4:1,5:1,6:1,7:1,8:1,9:2,10:1,11:1,12:1,13:1,14:1,15:2,16:2,17:2,18:2
; zp jump_flag size=1 at=auto def=true init=$00 weight=17
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

floor_enemy_advance:
   SUBROUTINE

   STA   __local_floor_enemy_advance__move_dir
   STX   __local_floor_enemy_advance__player_col
   LDA   #$03
   STA   __local_floor_enemy_advance__slot
.loop@0_start:
   BMI   .loop@0_break
.floor_enemy_advance@test@0:
   LDX   __local_floor_enemy_advance__slot
   LDA   enemy_flag,X
   BNE   .if_else@1
   LDA   jump_flag
   BPL   .sink@0
   LDA   #$00
   STA   jump_flag
   LDX   __local_floor_enemy_advance__player_col
   LDA   floor_enemy_spawn_sched,X
   BMI   .sink@0
   LDX   #$0A
   LDA   #$20
   JSR   snd_delay_down
   LDA   smc_move_left_op
   STA   DPTR
   LDA   smc_move_left_op+1
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   CMP   #$20
   BNE   .if_else@5
   LDX   __local_floor_enemy_advance__slot
   LDA   #$FF
   STA   enemy_flag,X
   LDA   #$3E
   BNE   .if_end@4
.if_else@14:
   BPL   .if_else@16
   LDA   #$09
   BNE   .if_end@15
.if_else@16:
   LDA   #$05
.if_end@15:
.if_end@13:
   CLC
   ADC   enemy_col,X
   STA   enemy_col,X
   CMP   #$8F
   BCC   .sink@0
.if_end@17:
.if_end@6:
.if_end@0:
   LDA   #$00
   STA   enemy_flag,X
.sink@0:
   DEC   __local_floor_enemy_advance__slot
   BPL   .floor_enemy_advance@test@0
.loop@0_break:
   LDA   #$00
   STA   jump_flag
   RTS
.if_else@5:
   LDX   __local_floor_enemy_advance__slot
   LDA   #$01
   STA   enemy_flag,X
   LDA   #$4A
.if_end@4:
   STA   enemy_col,X
   LDA   __local_floor_enemy_advance__player_col
   CLC
   ADC   #$09
   STA   enemy_y,X
   JMP   .sink@0
.if_else@1:
   BPL   .if_else@7
   LDA   __local_floor_enemy_advance__move_dir
   BNE   .if_else@9
   LDA   #$07
   BNE   .if_end@8
.if_else@9:
   BPL   .if_else@11
   LDA   #$05
   BNE   .if_end@10
.if_else@11:
   LDA   #$09
.if_end@10:
.if_end@8:
   STA   __local_floor_enemy_advance__step
   LDA   enemy_col,X
   SEC
   SBC   __local_floor_enemy_advance__step
   STA   enemy_col,X
   SEC
   SBC   #$02
   CMP   #$8D
   BCC   .sink@0
   BCS   .if_end@6
.if_else@7:
   LDA   __local_floor_enemy_advance__move_dir
   BNE   .if_else@14
   LDA   #$07
   BNE   .if_end@13

enemy_flag:
   DS.B  4

enemy_col:
   DS.B  4

enemy_y:
   DS.B  4

floor_enemy_spawn_sched:
   DC.B  $25, $26, $26, $26, $26, $27, $27, $27, $28, $28, $28, $28, $29, $29, $29, $2A
   DC.B  $2A, $2A, $2A, $2B, $2B, $2B, $2C, $2C, $2C, $2C, $2D, $2D, $2D, $2E, $2E, $2E
   DC.B  $2E, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   jump_flag
   RTS
