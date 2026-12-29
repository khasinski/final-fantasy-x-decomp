#ifndef FFX_BATTLE_MS_LOAD_H
#define FFX_BATTLE_MS_LOAD_H

/* MsBtlReadCueRegist queues files both at startup and during party switches. */
enum BattleReadType {
    READ_MODEL = 0,
    READ_UNUSED = 1,
    READ_MOTION_GROUP = 2,
    READ_WEAPON_BANK = 3
};

enum BattleReadAction {
    ATTACH_NONE = 0,
    ATTACH_PLAYER_MODEL = 1,
    ATTACH_PLAYER_MOTION = 2,
    ATTACH_MONSTER_MOTION = 3,
    ATTACH_WEAPON = 4,
    ATTACH_ARMOR = 5,
    ATTACH_SWITCHED_PLAYER = 6,
    ATTACH_MONSTER_ALT = 7,
    ATTACH_SUMMON = 8,
    ATTACH_WEAPON_BANK = 9,
    ATTACH_ESCAPED_PLAYER = 10
};

#endif
