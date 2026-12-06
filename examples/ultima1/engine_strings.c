/*
    engine_strings.c -- the engine's name tables, the monsters'
    difficulty tiers, and the places' world positions.

    Translates from MI.U1: STR_RACES, STR_WEAPONS, STR_WEAPONS_S,
    STR_STATS, STR_SPELLS, STR_ARMOUR, STR_CLASSES, STR_TRANSPORT,
    STR_COMMANDS, STR_GEMS, MON_TIER, STR_MONSTERS, STR_CONTINENTS,
    PLACE_Y, PLACE_X, and STR_PLACES.

    Each name table is a run of names, the last character of each with
    bit 7 set (engine.h). The comment after each name gives its index
    and its text. Each array's size is the table's length, so that C
    adds no terminating zero.
*/
#include "engine.h"

const uint8_t STR_RACES[25] =
    "lizar\xE4" /* 0: lizard */
    "huma\xEE" /* 1: human */
    "el\xE6" /* 2: elf */
    "dwar\xE6" /* 3: dwarf */
    "bobbi\xF4" /* 4: bobbit */
    ;

const uint8_t STR_WEAPONS[112] =
    "hand\xF3" /* 0: hands */
    "dagge\xF2" /* 1: dagger */
    "mac\xE5" /* 2: mace */
    "ax\xE5" /* 3: axe */
    "rope & spike\xF3" /* 4: rope & spikes */
    "swor\xE4" /* 5: sword */
    "great swor\xE4" /* 6: great sword */
    "bow & arrow\xF3" /* 7: bow & arrows */
    "amule\xF4" /* 8: amulet */
    "wan\xE4" /* 9: wand */
    "staf\xE6" /* 10: staff */
    "triangl\xE5" /* 11: triangle */
    "pisto\xEC" /* 12: pistol */
    "light swor\xE4" /* 13: light sword */
    "phazo\xF2" /* 14: phazor */
    "blaste\xF2" /* 15: blaster */
    ;

const uint8_t STR_WEAPONS_S[86] =
    "hand\xF3" /* 0: hands */
    "dagge\xF2" /* 1: dagger */
    "mac\xE5" /* 2: mace */
    "ax\xE5" /* 3: axe */
    "rop\xE5" /* 4: rope */
    "swor\xE4" /* 5: sword */
    "g swor\xE4" /* 6: g sword */
    "bo\xF7" /* 7: bow */
    "amule\xF4" /* 8: amulet */
    "wan\xE4" /* 9: wand */
    "staf\xE6" /* 10: staff */
    "triangl\xE5" /* 11: triangle */
    "pisto\xEC" /* 12: pistol */
    "l swor\xE4" /* 13: l sword */
    "phazo\xF2" /* 14: phazor */
    "blaste\xF2" /* 15: blaster */
    ;

const uint8_t STR_STATS[70] =
    "Hit point\xF3" /* 0: Hit points */
    "Strengt\xE8" /* 1: Strength */
    "Agilit\xF9" /* 2: Agility */
    "Stamin\xE1" /* 3: Stamina */
    "Charism\xE1" /* 4: Charisma */
    "Wisdo\xED" /* 5: Wisdom */
    "Intelligenc\xE5" /* 6: Intelligence */
    "Gol\xE4" /* 7: Gold */
    "Rac\xE5" /* 8: Race */
    "Typ\xE5" /* 9: Type */
    ;

const uint8_t STR_SPELLS[76] =
    "Praye\xF2" /* 0: Prayer */
    "Ope\xEE" /* 1: Open */
    "Unloc\xEB" /* 2: Unlock */
    "Magic Missil\xE5" /* 3: Magic Missile */
    "Stea\xEC" /* 4: Steal */
    "Ladder Dow\xEE" /* 5: Ladder Down */
    "Ladder U\xF0" /* 6: Ladder Up */
    "Blin\xEB" /* 7: Blink */
    "Creat\xE5" /* 8: Create */
    "Destro\xF9" /* 9: Destroy */
    "Kil\xEC" /* 10: Kill */
    ;

const uint8_t STR_ARMOUR[61] =
    "ski\xEE" /* 0: skin */
    "leather armou\xF2" /* 1: leather armour */
    "chain mai\xEC" /* 2: chain mail */
    "plate mai\xEC" /* 3: plate mail */
    "vacuum sui\xF4" /* 4: vacuum suit */
    "reflect sui\xF4" /* 5: reflect suit */
    ;

const uint8_t STR_CLASSES[31] =
    "peasan\xF4" /* 0: peasant */
    "fighte\xF2" /* 1: fighter */
    "cleri\xE3" /* 2: cleric */
    "wizar\xE4" /* 3: wizard */
    "thie\xE6" /* 4: thief */
    ;

const uint8_t STR_TRANSPORT[79] =
    "foo\xF4" /* 0: foot */
    "hors\xE5" /* 1: horse */
    "car\xF4" /* 2: cart */
    "raf\xF4" /* 3: raft */
    "frigat\xE5" /* 4: frigate */
    "airca\xF2" /* 5: aircar */
    "shuttl\xE5" /* 6: shuttle */
    "phanto\xED" /* 7: phantom */
    "star cruise\xF2" /* 8: star cruiser */
    "battle bas\xE5" /* 9: battle base */
    "time machin\xE5" /* 10: time machine */
    ;

const uint8_t STR_COMMANDS[188] =
    "Nort\xE8" /* 0: North */
    "Sout\xE8" /* 1: South */
    "Eas\xF4" /* 2: East */
    "Wes\xF4" /* 3: West */
    "Pas\xF3" /* 4: Pass */
    "Accelerato\xF2" /* 5: Accelerator */
    "Attack\xA0" /* 6: Attack */
    "Board\xA0" /* 7: Board */
    "Cast\xA0" /* 8: Cast */
    "Dro\xF0" /* 9: Drop */
    "Ente\xF2" /* 10: Enter */
    "Fire\xA0" /* 11: Fire */
    "Ge\xF4" /* 12: Get */
    "HyperJum\xF0" /* 13: HyperJump */
    "Inform and searc\xE8" /* 14: Inform and search */
    "K-lim\xE2" /* 15: K-limb */
    "Nois\xE5" /* 16: Noise */
    "Ope\xEE" /* 17: Open */
    "Quit- saving game..\xAE" /* 18: Quit- saving game... */
    "Ready Weapon,Armour,Spell:\xA0" /* 19: Ready Weapon,Armour,Spell: */
    "Stea\xEC" /* 20: Steal */
    "Transac\xF4" /* 21: Transact */
    "Unloc\xEB" /* 22: Unlock */
    "Vie\xF7" /* 23: View */
    "X-i\xF4" /* 24: X-it */
    "Ztat\xF3" /* 25: Ztats */
    ;

const uint8_t STR_GEMS[33] =
    "Red Ge\xED" /* 0: Red Gem */
    "Green Ge\xED" /* 1: Green Gem */
    "Blue Ge\xED" /* 2: Blue Gem */
    "White Ge\xED" /* 3: White Gem */
    ;

/* Each monster's difficulty tier, 0-10, indexed as STR_MONSTERS. The
 * overlays scale a monster's hit points and experience by its tier. */
const uint8_t MON_TIER[46] = {
    0x0A, 0x05, 0x04, 0x03, 0x02, 0x01, 0x04, 0x06, 0x08, 0x0A, 0x01, 0x02, 0x04, 0x06, 0x08, 0x02,
    0x04, 0x06, 0x08, 0x09, 0x0A, 0x02, 0x02, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05,
    0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09, 0x0A, 0x0A,
};

/* Entries 0-5 are a single space. */
const uint8_t STR_MONSTERS[347] =
    "\xA0" /* 0:  */
    "\xA0" /* 1:  */
    "\xA0" /* 2:  */
    "\xA0" /* 3:  */
    "\xA0" /* 4:  */
    "\xA0" /* 5:  */
    "Ness creatur\xE5" /* 6: Ness creature */
    "giant squi\xE4" /* 7: giant squid */
    "dragon turtl\xE5" /* 8: dragon turtle */
    "pirate shi\xF0" /* 9: pirate ship */
    "hoo\xE4" /* 10: hood */
    "bea\xF2" /* 11: bear */
    "hidden arche\xF2" /* 12: hidden archer */
    "dark knigh\xF4" /* 13: dark knight */
    "evil tren\xF4" /* 14: evil trent */
    "thie\xE6" /* 15: thief */
    "or\xE3" /* 16: orc */
    "knigh\xF4" /* 17: knight */
    "necromance\xF2" /* 18: necromancer */
    "evil range\xF2" /* 19: evil ranger */
    "wandering warloc\xEB" /* 20: wandering warlock */
    "range\xF2" /* 21: ranger */
    "skeleto\xEE" /* 22: skeleton */
    "thie\xE6" /* 23: thief */
    "giant ra\xF4" /* 24: giant rat */
    "ba\xF4" /* 25: bat */
    "giant spide\xF2" /* 26: giant spider */
    "vipe\xF2" /* 27: viper */
    "or\xE3" /* 28: orc */
    "cyclop\xF3" /* 29: cyclops */
    "gelatinous cub\xE5" /* 30: gelatinous cube */
    "etti\xEE" /* 31: ettin */
    "mimi\xE3" /* 32: mimic */
    "lizard ma\xEE" /* 33: lizard man */
    "minotau\xF2" /* 34: minotaur */
    "carrion creepe\xF2" /* 35: carrion creeper */
    "tangle\xF2" /* 36: tangler */
    "gremli\xEE" /* 37: gremlin */
    "wandering eye\xF3" /* 38: wandering eyes */
    "wrait\xE8" /* 39: wraith */
    "lic\xE8" /* 40: lich */
    "invisible seeke\xF2" /* 41: invisible seeker */
    "mind whippe\xF2" /* 42: mind whipper */
    "zor\xEE" /* 43: zorn */
    "daemo\xEE" /* 44: daemon */
    "balro\xEE" /* 45: balron */
    ;

const uint8_t STR_CONTINENTS[62] =
    "Lord Britis\xE8" /* 0: Lord British */
    "the Feudal Lord\xF3" /* 1: the Feudal Lords */
    "the Dark Unknow\xEE" /* 2: the Dark Unknown */
    "Danger and Despai\xF2" /* 3: Danger and Despair */
    ;

/* The world row of each place, ORed with its continent << 6, 21 places
 * to a continent. */
const uint8_t PLACE_Y[84] = {
    0x1F, 0x14, 0x03, 0x02, 0x06, 0x24, 0x16, 0x35, 0x1E, 0x04, 0x2A, 0x0F, 0x3D, 0x20, 0x22, 0x36,
    0x15, 0x38, 0x1B, 0x38, 0x0F, 0x5E, 0x56, 0x7B, 0x5A, 0x48, 0x43, 0x5D, 0x71, 0x53, 0x66, 0x74,
    0x6B, 0x5C, 0x5D, 0x78, 0x4F, 0x64, 0x6A, 0x48, 0x7C, 0x76, 0xA1, 0xA9, 0x84, 0xA5, 0xB7, 0xBC,
    0x8E, 0xA2, 0xAC, 0x99, 0x8B, 0x94, 0xA3, 0xA2, 0x87, 0xB0, 0x9B, 0x95, 0xB7, 0x83, 0x89, 0xDF,
    0xD4, 0xC3, 0xC2, 0xC6, 0xE4, 0xD6, 0xF5, 0xDE, 0xC4, 0xEA, 0xCF, 0xFD, 0xE0, 0xE2, 0xF6, 0xD5,
    0xF8, 0xDB, 0xF8, 0xCF,
};

/* The world column of each place. */
const uint8_t PLACE_X[84] = {
    0x1E, 0x16, 0x3B, 0x1A, 0x08, 0x03, 0x31, 0x1D, 0x13, 0x26, 0x34, 0x2B, 0x1C, 0x1D, 0x38, 0x0F,
    0x24, 0x2A, 0x08, 0x3C, 0x36, 0x1F, 0x14, 0x03, 0x02, 0x06, 0x24, 0x35, 0x16, 0x1E, 0x04, 0x2A,
    0x0F, 0x3D, 0x20, 0x22, 0x36, 0x15, 0x38, 0x1B, 0x38, 0x0F, 0x1F, 0x14, 0x03, 0x02, 0x06, 0x24,
    0x16, 0x35, 0x1E, 0x04, 0x2A, 0x0F, 0x3D, 0x20, 0x22, 0x36, 0x15, 0x38, 0x1B, 0x38, 0x0F, 0x21,
    0x29, 0x04, 0x25, 0x37, 0x3C, 0x0E, 0x22, 0x2C, 0x19, 0x0B, 0x14, 0x23, 0x22, 0x07, 0x30, 0x1B,
    0x15, 0x37, 0x03, 0x09,
};

const uint8_t STR_PLACES[1205] =
    "The Castle of Lord Britis\xE8" /* 0: The Castle of Lord British */
    "The Castle of the Lost Kin\xE7" /* 1: The Castle of the Lost King */
    "The Tower of Knowledg\xE5" /* 2: The Tower of Knowledge */
    "The Pillars of Protectio\xEE" /* 3: The Pillars of Protection */
    "The Dungeon of Perini\xE1" /* 4: The Dungeon of Perinia */
    "The Lost Cavern\xF3" /* 5: The Lost Caverns */
    "The Mines of Mt. Dras\xE8" /* 6: The Mines of Mt. Drash */
    "The Mines of Mt. Drash I\xC9" /* 7: The Mines of Mt. Drash II */
    "Mondain's Gate to Hel\xEC" /* 8: Mondain's Gate to Hell */
    "The Unholy Hol\xE5" /* 9: The Unholy Hole */
    "The Dungeon of Doub\xF4" /* 10: The Dungeon of Doubt */
    "The Dungeon of Monto\xF2" /* 11: The Dungeon of Montor */
    "Death's Awakenin\xE7" /* 12: Death's Awakening */
    "Britai\xEE" /* 13: Britain */
    "Moo\xEE" /* 14: Moon */
    "Faw\xEE" /* 15: Fawn */
    "Paw\xF3" /* 16: Paws */
    "Monto\xF2" /* 17: Montor */
    "Ye\xF7" /* 18: Yew */
    "Tun\xE5" /* 19: Tune */
    "Gre\xF9" /* 20: Grey */
    "The Castle Baratari\xE1" /* 21: The Castle Barataria */
    "The Castle Rondorli\xEE" /* 22: The Castle Rondorlin */
    "The Pillar of Ozymandia\xF3" /* 23: The Pillar of Ozymandias */
    "The Pillars of the Argonaut\xF3" /* 24: The Pillars of the Argonauts */
    "Scorpion Hol\xE5" /* 25: Scorpion Hole */
    "The Savage Plac\xE5" /* 26: The Savage Place */
    "The Horror of the Harpie\xF3" /* 27: The Horror of the Harpies */
    "The Horror of the Harpies I\xC9" /* 28: The Horror of the Harpies II */
    "Advari's Hol\xE5" /* 29: Advari's Hole */
    "The Labyrint\xE8" /* 30: The Labyrinth */
    "The Gorgon's Hol\xE5" /* 31: The Gorgon's Hole */
    "Where Hercules Die\xE4" /* 32: Where Hercules Died */
    "The Dead Warrior's Figh\xF4" /* 33: The Dead Warrior's Fight */
    "Arnol\xE4" /* 34: Arnold */
    "Lind\xE1" /* 35: Linda */
    "Hele\xEE" /* 36: Helen */
    "Owe\xEE" /* 37: Owen */
    "Joh\xEE" /* 38: John */
    "Gerr\xF9" /* 39: Gerry */
    "Wol\xE6" /* 40: Wolf */
    "The Snak\xE5" /* 41: The Snake */
    "The Castle of Olympu\xF3" /* 42: The Castle of Olympus */
    "The Black Dragon's Castl\xE5" /* 43: The Black Dragon's Castle */
    "The Sign Pos\xF4" /* 44: The Sign Post */
    "The Southern Sign Pos\xF4" /* 45: The Southern Sign Post */
    "The Metal Twiste\xF2" /* 46: The Metal Twister */
    "The Troll's Hol\xE5" /* 47: The Troll's Hole */
    "The Viper's Pi\xF4" /* 48: The Viper's Pit */
    "The Viper's Pit I\xC9" /* 49: The Viper's Pit II */
    "The Guild of Deat\xE8" /* 50: The Guild of Death */
    "The End..\xAE" /* 51: The End... */
    "The Tramp of Doo\xED" /* 52: The Tramp of Doom */
    "The Long Deat\xE8" /* 53: The Long Death */
    "The Slow Deat\xE8" /* 54: The Slow Death */
    "Nassa\xF5" /* 55: Nassau */
    "Clear Lagoo\xEE" /* 56: Clear Lagoon */
    "Stou\xF4" /* 57: Stout */
    "Gauntle\xF4" /* 58: Gauntlet */
    "Imaginatio\xEE" /* 59: Imagination */
    "Ponde\xF2" /* 60: Ponder */
    "Wealt\xE8" /* 61: Wealth */
    "Poo\xF2" /* 62: Poor */
    "The White Dragon's Castl\xE5" /* 63: The White Dragon's Castle */
    "The Castle of Shamin\xEF" /* 64: The Castle of Shamino */
    "The Grave of the Lost Sou\xEC" /* 65: The Grave of the Lost Soul */
    "Eastern Sign Pos\xF4" /* 66: Eastern Sign Post */
    "Spine Breake\xF2" /* 67: Spine Breaker */
    "Free Death Hol\xE5" /* 68: Free Death Hole */
    "The Dead Cat's Lif\xE5" /* 69: The Dead Cat's Life */
    "The Dead Cat's Life I\xC9" /* 70: The Dead Cat's Life II */
    "The Morbid Adventur\xE5" /* 71: The Morbid Adventure */
    "The Skull Smashe\xF2" /* 72: The Skull Smasher */
    "Dead Man's Wal\xEB" /* 73: Dead Man's Walk */
    "The Dungeon of Doo\xED" /* 74: The Dungeon of Doom */
    "Hole to Hade\xF3" /* 75: Hole to Hades */
    "Gorla\xE2" /* 76: Gorlab */
    "Dextro\xEE" /* 77: Dextron */
    "Magi\xE3" /* 78: Magic */
    "Wheele\xF2" /* 79: Wheeler */
    "Bulldoze\xF2" /* 80: Bulldozer */
    "The Brothe\xF2" /* 81: The Brother */
    "The Turtl\xE5" /* 82: The Turtle */
    "Lost Friend\xF3" /* 83: Lost Friends */
    ;
