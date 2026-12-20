/*
    engine_state.c -- the game's state that the engine keeps for the
    overlays: the overlays' names, the save file's path, the command
    keys, and the player block.

    Translates from MI.U1: LOC_NAME, PATH_PLAYER, PATH_VARS, DMG_AMT,
    DIR_STR_PTR, CMD_KEYS, and the player block from PLR_SAVE through
    OBJ_UNDER (PLR_CONT, PLR_CONT_BITS, PLR_SOUND, PLR_SFX, PLR_OUT_X,
    PLR_OUT_Y, OWNED_GEMS, READY_SPELL, READY_WEAPON, READY_ARMOUR,
    READY_TRANSPORT, OWNED_ARMOUR, OWNED_WEAPONS, OWNED_SPELLS,
    OWNED_TRANSPORT, QUEST_FLAGS, COURT_CELLS, TM_REVEAL, PLR_VESSELS,
    PLR_SEX, PLR_NAME, PLR_HITS, PLR_COIN, PLR_RACE, PLR_CLASS,
    MOVE_CNT, FOOD_FRAC, PLR_FOOD, PLR_EXP, PLR_PLACE, PLR_LASTMARK,
    CUR_MON, TGT_REC, OBJ_COUNT, OBJ_X, OBJ_YC, OBJ_TILE, and
    OBJ_UNDER).

    engine.h lays out the player block. The engine ships with a
    character in it, Glinda, which GEN replaces with a new character or
    a saved one.

    Departures from the original:

    - PATH_VARS, the second half of PATH_PLAYER's bytes (engine.h), has
      no name of its own, since nothing reads it on its own.
    - The player block lies where the linker places it, and the
      original's is at $7E6D. The save file U1.VARS is written from
      the block, so its aux type, the address that a BLOAD with no
      address loads it at, is the block's address. Both programs load
      the save at GEN's GAME_VARS, so nothing reads the aux type.
*/
#include "engine.h"

char loc_name[27] =
    "GEN\x00" "OUT\x00" "DNG\x00" "TWN\x00" "CAS\x00" "SPA\x00" "TM"
    ;

const char PATH_PLAYER[19] =
    "/U1.PLAYER/U1.VARS"
    ;

uint16_t dmg_amt;

const uint8_t *dir_str_ptr;

const uint8_t CMD_KEYS[26] = {
    0x0B, 0x0A, 0x15, 0x08, 0x20, 0x01, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4B,
    0x4E, 0x4F, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x58, 0x5A,
};

struct player_block player = {
    .length = 0x01CA,
    .cont = 0x00,
    .cont_bits = 0x00,
    .sound = 0xFF,
    .sfx = 0xFF,
    .out_x = 0x20,
    .out_y = 0x20,
    .owned_gems = {0x00, 0x00, 0x00, 0x00},
    .ready_spell = 0x00,
    .ready_weapon = 0x00,
    .ready_armour = 0x00,
    .ready_transport = 0x00,
    .owned_armour = {0x01, 0x01, 0x01, 0x01, 0x01, 0x01},
    .owned_weapons = {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01},
    .owned_spells = {0x01, 0x03, 0x03, 0x03, 0x00, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03},
    .owned_transport = {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00},
    .quest_flags = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    .court_cells = {0xFF, 0xFF, 0xFF, 0xFF},
    .tm_reveal = 0x00,
    .vessels = 0x00,
    .sex = 0x01,
    .name = "Glinda",
    .stats = {900, 90, 90, 15, 15, 50, 15},
    .coin = 2104,
    .race = 2,
    .class = 2,
    .move_cnt = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    .food_frac = 0x95,
    .food = 89,
    .exp = 567,
    .fuel = 1000,
    .shield = 1000,
    .place = 0x00,
    .lastmark = 0xFF,
    .space_x = 0xEF,
    .space_y = 0xBE,
    .unknown_7ef1 = 0x00,
    .cur_mon = 0x00,
    .tgt_rec = 0x00,
    .gem_hp = 0,
};
