#ifndef FFX_TYPES_BATTLE_H
#define FFX_TYPES_BATTLE_H

#include "ffx/effect_overlay.h"

/* Field offsets in comments refer to PAL. The US builds keep a converted
 * name alongside the shorter script name. Earlier builds only use the latter. */
#if defined(FFX_BTL_EARLY) || defined(FFX_BTL_US)
#define FFX_BTL_LEGACY
#define BTL_NAME_SIZE 20
#else
#define BTL_NAME_SIZE 40
#endif

/* ======== types from the 0x1A8850-0x1D0D48 battle/party/system code (w4) ======== */

/* Worker 4 header: 0x1A8850-0x1D0D48. This range looks like the battle character / party / system
   config code: 31 BtlChr records (stride 0xC50, array pointer g_MsBtlMonTable, id validated by
   MsBtlChrNumCheck), 18 party slots (stride 0x94) and a big system block at btl.
   No source file name string for this range was found in the ELF (neighbours: "BtlResident",
   "INIT BATTLE"). The names describe the use; the comment of a member gives its original property name.
   DEBT(NAME): the meaning of the members named by letter and offset is unknown. */

/* The battle loops test pairs of state bytes with a single word load. */
typedef union BattleParticipation {
    struct {
        s8 active;
        s8 savedActive;
        u8 scriptFlag295;
        s8 awayForSummon; /* an aeon has taken the place of the character */
    } bytes;
    u32 packed;
} BattleParticipation;

typedef union BattleCondition {
    struct {
        s8 death;
        s8 escaped;
        s8 stone;
        s8 shattered; /* died while stone */
    } bytes;
    u32 packed;
} BattleCondition;

#define BATTLE_ACTIVE_OR_SCRIPT_MASK 0x00FF00FFu
#define BATTLE_DEATH_OR_STONE_MASK 0x00FF00FFu

/* Battle/party character record, stride 0xC50, array at g_MsBtlMonTable (see MsGetMon).
   Only members touched by decompiled code are named. */
typedef struct BattlePositionRef {
    s8 formation, kind, index;
} BattlePositionRef;

enum {
    BTL_POS_PARTY = 3, BTL_POS_SUMMON, BTL_POS_MONSTER,
    BTL_POS_ESCAPE_DELTA = 3
};

/* Only the first record supplies the format and formation count.
 * Every vector offset is relative to the beginning of the table. */
typedef struct BattleFormation {
    s8 compact, formationCount;
    s8 result9, result10;
    s8 partyCount, summonCount, monsterCount;
    u8 pad07[2];
    s8 scalarCount;
    u8 pad0A[6];
    s32 partyOffset;
    s32 partyEscapeOffset;
    s32 summonOffset;
    s32 summonEscapeOffset;
} BattleFormation;

typedef struct BattleFormationFull {
    BattleFormation header;
    s32 monsterOffset;
    s32 monsterEscapeOffset;
    u8 pad28[4];
    s32 scalarOffset;
    float origin[4];
    float vector9[4], vector10[4];
} BattleFormationFull;


/* ======== types from the 0x1D1DF8-0x1F9938 battle actor helpers and event-script opcodes (w5) ======== */

/* Up to four actions are queued together. MsGetCommand resolves either ID. */
typedef struct BattleAction {
    u16 commandIds[2];
    u8 pad4[4];
    s32 targets;
    s32 result;
} BattleAction;

typedef struct BattleCommand {
    u8 id;
    u8 sub;
    u8 actionIndex;
    u8 actionCount;
    u8 cueState;
    u8 reflectStep;
    u8 actionKind;
    u8 priority;
    BattleAction actions[4];
} BattleCommand;

/* g_BtlCommandCue is also the tail of the input and command queues in GameState. */
typedef struct BattleCommandQueue {
    BattleCommand entries[62];
    s8 inputCount;
    s8 count;
    u8 ctbTicks;
    u8 ctbInterval;
} BattleCommandQueue;

/* Wakka's four reel results. Hit lists are concatenated in BtlChr.hitTargets. */
typedef struct BattleReelEntry {
    u8 result;
    u8 hitCount;
    u16 commandId;
} BattleReelEntry;

/* ======== types from the 0x1A8850-0x1D0D48 battle/party/system code (w4) ======== */

/* Battle/party character record, stride 0xC50, array at g_MsBtlMonTable (see MsGetMon), returned by MsGetChr(id).
   Weapons use the same record (MsGetWeapon). The members named by letter and offset are covered by the note above:
   they are written and never read, or their readers do not show what they mean. */
/* Each map byte selects a four-byte record after the even-padded map.
 * A record points to a counted list of signal entries relative to the header. */
typedef struct MsAtelRequestTable {
    u8 actorCount;
    u8 count;
    u8 map[1];
} MsAtelRequestTable;

typedef struct MsAtelTarget {
    u8 actor;
    u8 b1;
    s16 listOffset;
} MsAtelTarget;

typedef struct MsAtelEntryList {
    u16 count;
    u16 entries[1];
} MsAtelEntryList;

enum BattleTimedStatus {
    BTL_SLEEP, BTL_SILENCE, BTL_DARKNESS, BTL_SHELL, BTL_PROTECT, BTL_REFLECT,
    BTL_NUL_TIDE, BTL_NUL_BLAZE, BTL_NUL_SHOCK, BTL_NUL_FROST,
    BTL_REGEN, BTL_HASTE, BTL_SLOW, BTL_TIMED_COUNT
};

/* Bit numbers of statusFlags and the other "flags" status masks. */
enum BattleStatusBit {
    BTL_ST_DEATH, BTL_ST_ZOMBIE, BTL_ST_STONE, BTL_ST_POISON, BTL_ST_POWER_BREAK,
    BTL_ST_MAGIC_BREAK, BTL_ST_ARMOR_BREAK, BTL_ST_MENTAL_BREAK, BTL_ST_CONFUSE, BTL_ST_BERSERK,
    BTL_ST_PROVOKE, BTL_ST_THREATEN
};

/* Attack and resistance tables put timed effects immediately after the flag bits. */
enum {
    BTL_TIMED_FIRST = BTL_ST_THREATEN + 1,
    BTL_STATUS_RATE_COUNT = BTL_TIMED_FIRST + BTL_TIMED_COUNT,
    BTL_STATUS_TURNS_FIXED = 0xFE, /* Neither 0xFE nor 0xFF ticks down. */
    BTL_STATUS_TURNS_MAX = BTL_STATUS_TURNS_FIXED - 1,
    BTL_STATUS_TURNS_PERMANENT = 0xFF
};

/* Bit numbers of statusFlags2, "flags2" and extraStatusResist. */
enum BattleStatus2Bit {
    BTL_ST2_SCAN, BTL_ST2_DISTILL_POWER, BTL_ST2_DISTILL_MANA, BTL_ST2_DISTILL_SPEED,
    BTL_ST2_DISTILL_MOVE, BTL_ST2_DISTILL_ABILITY, BTL_ST2_SHIELD, BTL_ST2_BOOST, BTL_ST2_EJECT,
    BTL_ST2_AUTO_LIFE, BTL_ST2_CURSE, BTL_ST2_DEFEND, BTL_ST2_GUARD, BTL_ST2_SENTINEL, BTL_ST2_DOOM
};

/* Bit numbers of abilityFlags[0]; DARK is only read by the property switch. */
enum BattleAbilityBit0 {
    BTL_AB0_SENSOR, BTL_AB0_FIRST_STRIKE, BTL_AB0_INITIATIVE, BTL_AB0_COUNTER,
    BTL_AB0_EVADE_COUNTER, BTL_AB0_MAGIC_COUNTER, BTL_AB0_MAGIC_BOOSTER, BTL_AB0_DARK,
    BTL_AB0_ALCHEMY = 9, BTL_AB0_AUTO_POTION, BTL_AB0_AUTO_MED, BTL_AB0_AUTO_PHOENIX,
    BTL_AB0_PIERCING, BTL_AB0_HALF_MP, BTL_AB0_ONE_MP
};

/* Bit numbers of abilityFlags[1]. */
enum BattleAbilityBit1 {
    BTL_AB1_DOUBLE_OVERDRIVE, BTL_AB1_TRIPLE_OVERDRIVE, BTL_AB1_SOS_OVERDRIVE,
    BTL_AB1_OVERDRIVE_TO_AP, BTL_AB1_DOUBLE_AP, BTL_AB1_TRIPLE_AP, BTL_AB1_NO_AP,
    BTL_AB1_PICKPOCKET, BTL_AB1_MASTER_THIEF, BTL_AB1_BREAK_HP_LIMIT, BTL_AB1_BREAK_MP_LIMIT,
    BTL_AB1_BREAK_DAMAGE_LIMIT, BTL_AB1_GILLIONAIRE = 14, BTL_AB1_HP_STROLL
};

/* Bit numbers of abilityFlags[2]. */
enum BattleAbilityBit2 {
    BTL_AB2_MP_STROLL, BTL_AB2_NO_ENCOUNTERS, BTL_AB2_CAPTURE
};

/* Element masks. */
enum BattleElement {
    BTL_ELEM_FIRE = 1, BTL_ELEM_ICE = 2, BTL_ELEM_THUNDER = 4, BTL_ELEM_WATER = 8, BTL_ELEM_HOLY = 0x10
};

enum BattleStatusEffectFlags {
    BTL_TICK_ROUND = 1,
    BTL_UPDATE_ROUND_EFFECT = 2,
    BTL_TICK_TURN = 4,
    BTL_UPDATE_TURN_EFFECT = 8,
    BTL_SKIP_EFFECT = 0x10,
    BTL_STATUS_GROUP_20 = 0x20,
    BTL_STATUS_GROUP_40 = 0x40,
    BTL_STATUS_GROUP_80 = 0x80
};

/* Weapon and command damageFormula values handled by MsCalcDamageCommand. */
enum BattleDamageFormula {
    BTL_FORMULA_PHYSICAL = 1,
    BTL_FORMULA_IGNORE_DEFENSE = 2,
    BTL_FORMULA_MAGIC = 3,
    BTL_FORMULA_IGNORE_MAGIC_DEFENSE = 4,
    BTL_FORMULA_CURRENT_RATIO = 5,
    BTL_FORMULA_FIXED = 6,
    BTL_FORMULA_MAGIC_RECOVERY = 7,
    BTL_FORMULA_MAX_RATIO = 8,
    BTL_FORMULA_FIXED_RANDOM = 9,
    BTL_FORMULA_MAX_MP_RATIO = 10,
    BTL_FORMULA_BASE_CTB_RATIO = 11,
    BTL_FORMULA_CURRENT_MP_RATIO = 12,
    BTL_FORMULA_CURRENT_CTB_RATIO = 13,
    BTL_FORMULA_STRENGTH_LIMIT = 14,
    BTL_FORMULA_MAGIC_CUBED = 15,
    BTL_FORMULA_CASTER_MAX_HP = 16,
    BTL_FORMULA_SCALE_WITH_HP = 17,
    BTL_FORMULA_SCALE_WITH_MP = 18,
    BTL_FORMULA_SCALE_WITH_LOST_HP = 19,
    BTL_FORMULA_MAGIC_LIMIT = 20,
    BTL_FORMULA_GIL = 21,
    BTL_FORMULA_TARGET_KILLS = 22,
    BTL_FORMULA_MULTIPLE_OF_9999 = 23
};

/* Rate indices 0..11 select status bits. Indices 12..24 have turn counters. */
typedef struct BattleStatusRates {
    u8 rate[BTL_STATUS_RATE_COUNT];
    u8 turns[BTL_TIMED_COUNT];
} BattleStatusRates;

typedef struct BattleStatusMask {
    u16 flags;
    u16 timed;
    u16 flags2;
} BattleStatusMask;

/* Shared by the customization and aeon growth tables (group 0x2F). */
typedef struct BattleUpgrade {
    u8 targetMask;
    u8 pad1;
    u16 resultId;
    u16 materialId;
    u8 amount; /* material cost for abilities, stat increment for growth */
    u8 isStat;
} BattleUpgrade;

typedef struct BattleTextOffset {
    u16 offset;
    u16 metadata;
} BattleTextOffset;

typedef union BattleTextPair {
    BattleTextOffset parts[2];
    u32 packed[2];
} BattleTextPair;

typedef struct BattleText {
    BattleTextPair name;
    BattleTextPair help;
} BattleText;

/* Auto-ability record read through GameState.autoAbilityTable (group 0x0D, file 9). */
typedef struct BattleAutoAbility {
    BattleTextPair name;
    BattleTextPair help;
    u8 flags;
    u8 attackElements;
    u8 elements[4];
    BattleStatusRates attackStatus;
    u8 statusResist[25];
    u8 statPercent;
    u16 statMask;
    BattleStatusMask autoStatus;
    u16 attackStatusFlags;
    u16 resistFlags;
    u16 abilityFlags[3];
    u8 icon;
    u8 group;
    u8 rank;
    u8 variant;
} BattleAutoAbility;

/* Bit indices in BattleActionData.flags and .attackFlags. */
enum BattleActionBit {
    BTL_ACTION_DARKNESS_PENALTY = 6,
    BTL_ACTION_REFLECTABLE = 7,
    BTL_ACTION_DRAIN = 8,
    BTL_ACTION_STEAL = 9,
    BTL_ACTION_HALF_DELAY = 13,
    BTL_ACTION_FULL_DELAY = 14,
    BTL_ACTION_RANDOM_TARGETS = 15,
    BTL_ACTION_IGNORE_ARMOR = 16,
    BTL_ACTION_BLOCKED_BY_SILENCE = 17,
    BTL_ACTION_USE_WEAPON = 18,
    BTL_ACTION_REQUIRE_DEAD_OR_ZOMBIE = 23,
    BTL_ACTION_RAISES_OVERDRIVE = 24,
    BTL_ACTION_TRANSFER_OVERDRIVE = 25,
    BTL_ACTION_CAST_EFFECT = 26
};

/* The two low bits of attackFlags. Protect halves physical damage, Shell magical damage. */
enum BattleAttackType {
    BTL_TYPE_PHYSICAL = 1,
    BTL_TYPE_MAGICAL = 2,
    BTL_TYPE_MASK = 3
};

/* Bit numbers of specialFlags, the stat_sp_* values of a monster. */
enum BattleSpecialBit {
    BTL_SPECIAL_ARMORED,
    BTL_SPECIAL_NO_FRACTIONAL_DAMAGE,
    BTL_SPECIAL_NO_LIFE,
    BTL_SPECIAL_NO_SENSOR,
    BTL_SPECIAL_NO_SCAN,
    BTL_SPECIAL_NO_PHYSICAL,
    BTL_SPECIAL_NO_MAGIC,
    BTL_SPECIAL_NO_DAMAGE,
    BTL_SPECIAL_NO_DELAY,
    BTL_SPECIAL_NO_ZANMATO,
    BTL_SPECIAL_NO_BRIBE
};

enum BattleAttackBit {
    BTL_ATTACK_CAN_CRIT = 2,
    BTL_ATTACK_WEAPON_CRIT = 3,
    BTL_ATTACK_HEALS = 4,
    BTL_ATTACK_CURES = 5,
    BTL_ATTACK_CAP_9999 = 6,
    BTL_ATTACK_CAP_99999 = 7,
    BTL_ATTACK_STEAL_GIL = 8
};

/* Low bits shared by command damageFlags and the hit and effect masks. */
enum {
    BTL_DAMAGE_HP = 1,
    BTL_DAMAGE_MP = 2,
    BTL_DAMAGE_CTB = 4
};

/* DmgCalc records the reaction and any status immunities for MsSetHitFlagEffect. */
enum BattleHitFlags {
    BTL_HIT_DEFEND = 0x08,
    BTL_HIT_SENTINEL = 0x10,
    BTL_HIT_SHELL = 0x20,
    BTL_HIT_PROTECT = 0x40,
    BTL_HIT_OVERKILL_THRESHOLD = 0x80,
    BTL_HIT_CRITICAL = 0x100,
    BTL_HIT_IMMUNE_SLEEP = 0x200,
    BTL_HIT_IMMUNE_SILENCE = 0x400,
    BTL_HIT_IMMUNE_DARKNESS = 0x800,
    BTL_HIT_IMMUNE_ZOMBIE = 0x2000,
    BTL_HIT_IMMUNE_STONE = 0x4000,
    BTL_HIT_SHIELD = 0x8000
};

/* DmgCalc_ResultType supplies the motion selector consumed by MsDamageSetMotion. */
enum BattleHitReaction {
    BTL_REACT_NONE,
    BTL_REACT_EVADE,
    BTL_REACT_RECOVER,
    BTL_REACT_MAGIC_GUARD,
    BTL_REACT_PHYSICAL_GUARD,
    BTL_REACT_DAMAGE,
    BTL_REACT_CRITICAL,
    BTL_REACT_STATUS_RECOVERY,
    BTL_REACT_STATUS_DAMAGE,
    BTL_REACT_STATUS_APPLIED,
    BTL_REACT_STATUS_REMOVED,
    BTL_REACT_GROUP20_APPLIED,
    BTL_REACT_GROUP20_REMOVED,
    BTL_REACT_DAMAGE_POSITIVE,
    BTL_REACT_DAMAGE_NEGATIVE,
    BTL_REACT_CRITICAL_POSITIVE,
    BTL_REACT_CRITICAL_NEGATIVE
};

/* One hit. MsMergeDamage sums HP, MP and CTB changes across a slot. */
typedef struct BtlDamageEntry {
    s8 result;
    s8 hitKind;
    u8 effectFlags;
    u8 mode;
    u8 appliedFlag80;
    u8 pad5;
    u8 specialBuffs;
    u8 statusTurns[BTL_TIMED_COUNT];
    u16 statusFlags;
    u16 statusFlags2;
    u16 hitFlags;
    u16 originalHitFlags;
    s32 baseDamage;
    s32 value[3];
} BtlDamageEntry;

typedef struct BtlDamageSlot {
    u8 first;
    u8 count;
    u8 id; /* 0xFF when free */
    u8 sub;
    u8 flags;
    u8 processingFlags;
    u8 raisesOverdrive;
    u8 itemPending;
    s16 stolenQuantity;
    u16 stolenItem;
#ifndef FFX_BTL_EARLY
    u8 gilPending;
    u8 padD[3];
    s32 stolenGil;
#endif
    u8 overdriveKind;
    u8 limitMode;
    u8 statusChanges;
    u8 lastTarget;
    BtlDamageEntry ent[16];
} BtlDamageSlot;

/* Each battle character owns a command window and two equipment lists. */
typedef struct BtlPlyWin {
    u16 commands[20];
    u16 left[8];
    u16 right[8];
    u16 group2[24];
    u16 group1[24];
    u16 group3[32];
    u16 group14[32];
    u16 group4[24];
    u16 weapons[200];
    u16 armor[200];
} BtlPlyWin;

typedef struct BattleDropTable {
    u16 itemIds[4];
    u8 quantities[4];
} BattleDropTable;

typedef struct BtlItemSlot {
    u16 gil;
    u16 ap[2];
    u16 learnCommand;
    u8 dropRates[2];
    u8 stealRate;
    u8 equipmentRate;
    BattleDropTable drops[2]; /* normal, overkill */
    u16 stealItems[2];
    u8 stealQuantities[2];
    u16 bribeItem;
    u8 bribeQuantity;
    u8 slotRollBase;
    u8 equipmentDamageFormula;
    u8 equipmentCritBonus;
    u8 equipmentAttackPower;
    u8 abilityRollBase;
    u16 equipmentAbilities[7][2][8]; /* owner, weapon/armor, ability */
    u8 zanmatoLevel; /* stat_monster_value_max */
    u8 gilStealBase;
    u8 pad114[4];
} BtlItemSlot;

typedef struct MonsterData {
    /* One text entry like those below, only its low half (the offset) is used. Read as a word: in MsSetRamChr retail loads
       it after the store of the s32 motionGroupId (u16 members: 9 off); a bit field or a mask would give the same bytes. */
    u32 name;
    BattleTextPair info;
    BattleTextPair detail;
    s32 hp;
    s32 mp;
    s32 overkill;
    u8 stats[8];
    u16 specialFlags; /* BTL_SPECIAL_* are bit numbers */
    u8 poisonPercent;
    u8 elements[4];
    u8 statusResist[25];
    u16 autoStatusFlags;
    u16 autoStatusTimed;
    u16 autoStatusFlags2;
    u16 extraStatusResist;
    u16 commands[16];
    u16 forcedCommand;
    u8 pad72[2];
    u16 motionGroupId; /* copied to BtlChr.motionGroupId */
    u8 iconType;
    u8 doomDuration;
    u16 captureId;
    u8 pad7A[6];
    u8 text[1];
} MonsterData;

/* Record of a monster in the help menu, 0x1D8 bytes; g_KernelMonsterRecords points at the array read from disc.
 * 0x00 is laid out as MonsterData, 0x80 as BtlItemSlot; the member names are taken over from there. */
typedef struct KernelMonsterRecord {
    u8  pad_00[0x14];
    s32 maxHp;            /* MonsterData.hp */
    u8  pad_18[8];
    u8  stats[8];         /* 0x20, strength .. accuracy */
    u8  pad_28[3];
    u8  elements[4];      /* 0x2B, absorb, null, resist, weak */
    u8  statusResist[25]; /* 0x2F */
    u8  pad_48[6];
    u16 extraStatusResist; /* 0x4E */
    u8  pad_50[0x30];
    u16 gil;              /* 0x80 */
    u16 ap[2];
    u8  pad_86[2];
    u8  dropRates[2];     /* 0x88 */
    u8  stealRate;
    u8  equipmentRate;
    BattleDropTable drops[2]; /* 0x8C, normal, overkill */
    u16 stealItems[2];    /* 0xA4 */
    u8  stealQuantities[2];
    u16 bribeItem;        /* 0xAA; its text comes from Kernel_GetAbilityName here */
    u8  pad_AC;           /* bribeQuantity */
    u8  slotRollBase;
    u8  pad_AE[3];
    u8  abilityRollBase;  /* 0xB1 */
    u16 equipmentAbilities[7][2][8]; /* 0xB2, owner, weapon/armor, ability */
    u8  pad_192[2];
    s32 gilCost;          /* 0x194, padding in BtlItemSlot */
    u8  name[0x40];       /* 0x198 */
} KernelMonsterRecord;

/* The same character slot owns a monster bundle or a sound bank. */
typedef struct BattleSoundBank {
    s32 sectionCount;
    s32 soundOffset;
    s32 extraOffset;
} BattleSoundBank;

typedef struct BattleMonsterFile {
    s32 sectionCount;
    s32 scriptOffset;
    s32 requestsOffset;
    s32 dataOffset;
    s32 offset10;
    s32 itemsOffset;
    s32 soundOffset;
    s32 alternateDataOffset;
} BattleMonsterFile;

/* The block cleared by MsSetRamChr at BtlChr + 0x200. */
typedef struct BattleChrParams {
    u8 name[BTL_NAME_SIZE];
#ifndef FFX_BTL_EARLY
    u8 displayName[0x28];
#endif
    u8 flags250;
    u8 partyFlags;
    u8 equipmentIds[2]; /* weapon, armor */
    s32 maxHp;
    s32 maxMp;
    s32 baseMaxHp, baseMaxMp, overkillThreshold;
    u8 strength;
    u8 defense;
    u8 magic;
    u8 magicDefense;
    u8 agility;
    u8 luck;
    u8 evasion, accuracy;
    u8 statBonuses[8];
    u16 specialFlags; /* BTL_SPECIAL_* are bit numbers */
    u8 poisonPercent; /* stat_poison_per */
    u8 overdriveMode; /* stat_limit_type */
    u8 overdrive;
    u8 maxOverdrive;
    u8 savedOverdrive;
    u8 summonOverdriveSaved;
    u8 usingOverdrive; /* the action has an overdrive cost */
    u8 damageFormula;
    u8 iconType; /* CTB list icon */
    u8 iconNumber; /* stat_icon_number */
    u8 provokerId; /* stat_prov_chr */
    u8 threatenedBy; /* 0xFF: nobody */
    u8 threatTargetId; /* 0xFF: nobody */
    u8 attackPower;
    u8 doomCount;
    u8 doomDuration;
    u8 autoLifeBoosted; /* cast with Magic Booster */
    u8 provokeCommandFlag; /* stat_prov_command_flag */
    s32 ap;
    s32 currentHp;
    s32 currentMp;
    u8 critBonus;
    u8 attackElements;
    u8 elementAbsorb; /* stat_abs_* */
    u8 elementNull; /* stat_inv_* */
    u8 elementResist; /* stat_half_* */
    u8 elementWeak; /* stat_weak_* */
    BattleStatusRates attackStatus;
    u16 attackStatusFlags;
    u16 statusFlags;
    u8 statusTurns[BTL_TIMED_COUNT];
    u8 pad2D5[0x1];
    u16 statusFlags2;
    u16 savedStatusFlags;
    u8 savedStatusTurns[BTL_TIMED_COUNT];
    u8 pad2E7[0x1];
    u16 savedStatusFlags2;
    BattleStatusMask autoStatus;
    BattleStatusMask baseAutoStatus;
    BattleStatusMask extraAutoStatus;
    u8 hasConditionalAuto; /* SOS auto-abilities equipped */
    u8 weakState; /* stat_weak */
    u8 weakLevel; /* MsCalcWeakLevel: 0 ok .. 3 dead */
    u8 appliedWeakLevel; /* weakLevel the auto statuses were set for */
    u8 specialBuffs; /* bits set by BattleActionData.specialBuffs */
    u8 statusResist[25];
    u16 extraStatusResist; /* stat_def_live .. stat_def_death_sentence */
    u8 ctb; /* stat_ctb */
    u8 baseCtb; /* from agility (MsGetRomCTBcount) */
    u8 statLevels[6];
    u16 knownCommands[22];
    u16 commandUseFlags[22];
    u16 abilityFlags[3];
    u8 pad382[4];
    u16 forcedCommand; /* used when provoked, confused or berserk */
    u16 skipCommand; /* MsMenuGetChrSkipCommand */
    u8 dieAfterAction;
    u8 extraCommandCount;
    u8 useMp; /* stat_use_mp */
    u8 useOverdrive; /* stat_use_limit */
    u8 useMp0; /* stat_use_mp0 */
    u8 useOverdriveAll; /* stat_use_limit_all */
    u8 doublecast;
    u8 summonerId; /* stat_summoner */
    u8 regenCounter; /* CTB ticks since the last Regen heal */
    u8 guardAttackerId; /* set on the guarding character */
    u8 guardedId;
    u8 pad395;
    u16 captureId;
    u8 recoveryBattles;
    u8 recoveryDuration;
    u8 blockedHit; /* Defend, Sentinel or Shield cut the damage */
    u8 attackCount; /* stat_attack_num */
    u8 counterPending;
    u8 useCurrentPos; /* being countered: aim at the current place, not the battle position */
    u8 mimicPending; /* the next command is replaced by 0x3028 */
    u8 actionsTaken;
    u8 consent; /* stat_consent, Yojimbo */
    u8 energy; /* stat_energy, Magus sisters */
    u8 pad3A2[2];
    s32 hpBeforeDamage, mpBeforeDamage, ctbBeforeDamage;
    s32 creditedModeMask;
    s32 expectedDamage; /* larger of the physical and magic estimates (MsSetChrImageDamageAttack) */
    s32 statusColor; /* MsGetColorStatus */
    s32 shownStatusColor;
    u8 deathStatus; /* stat_death_status */
    u8 deathCause; /* 2 bribe, 3 command 0x30E2, 4 command 0x3120 */
    u8 deathMode;
    u8 pad3C3;
#if defined(FFX_BTL_EARLY)
#ifndef FFX_TARGET_JP
    s32 bribeGil;
#endif
    s8 regenDamageFlag;
#ifdef FFX_TARGET_JP
    u8 pad389[7];
#else
    u8 pad38D[3];
#endif
#else
    s32 bribeGil;
    s32 bribeThreshold;
    float apMultiplier;
#ifdef FFX_BTL_US
    s8 regenDamageFlag;
    u8 pad3BD;
    s16 gilStealRate;
    u8 pad3C0[12];
#else
    u8 pad3D0[2];
    s16 gilStealRate;
#endif
#endif
    u8 gainPending; /* btlSetUpLimit */
    u8 gainHit; /* the action did something: use entry 1 of the gains */
    u8 commandInputActive;
    u8 mixResolved;
    u8 limitBarFlag; /* stat_limit_bar_flag */
    u8 limitBarFlagCam; /* stat_limit_bar_flag_cam */
    u16 extraCommands[4];
    u8 extraCommandPositions[4];
    s8 energyGain[2]; /* miss, hit */
    s8 overdriveGain[2]; /* miss, hit */
    u8 pad3EA[0x2];
} BattleChrParams;

/* MsParseCommand clears both arrays in a single four-step loop. The
 * first two camera slots hold request IDs, the last two their arguments. */
enum BattleCameraSlot {
    BTL_CAMERA_FIRST, BTL_CAMERA_SECOND, BTL_CAMERA_FIRST_ARG, BTL_CAMERA_SECOND_ARG
};
typedef struct BattleActionPresentation {
    u8 motion[4]; /* two phases followed by two padding bytes, reset together */
    u16 camera[4];
} BattleActionPresentation;

typedef struct BattleScreenPoint {
    s32 x;
    s32 y;
} BattleScreenPoint;

/* BtlChr.flags. Scripts set them and use more bits than these. */
enum BtlChrFlag {
    BTL_CHR_NO_ACTION_MOTION = 0x10,  /* the command only records its motion and camera */
    BTL_CHR_KEEP_NEXT_HOKAN = 0x80,   /* a new motion keeps the pending interpolation */
    BTL_CHR_ATTACK_NEAR = 0x1000,     /* another motion time if the target stands close */
    BTL_CHR_EVADE_IN_PLACE = 0x4000,
    BTL_CHR_NO_GROUND_CHECK = 0x8000,
    BTL_CHR_FIXED_IN_ACTION = 0x10000 /* others cannot push it while its command runs */
};

typedef struct BtlChr {
    Chr *chr; /* 3D model character (Ch_GetWaitMotion/Ch_EffectGetEffectLevel take it) */
    s32 modelId; /* loaded with Ch_DataRead */
    s32 motionGroupId; /* loaded with ChN_ReadSystemMGRP, 0: none */
    u8 id;
    u8 bindElement;
    u16 chrNum;
    s8 inUse;
    s8 ownsResources;
    s8 isSpecialWeapon;
    u8 specialWeaponId;
    u8 ownerId;
    s8 shown;
    s8 visible[4]; /* stat_visible, stat_hide (inverted), stat_visible_eff, stat_visible_cam */
    s8 f1A;
    u8 visibleOut; /* stat_visible_out */
    s8 visibleOutOn; /* stat_visible_out_on */
    s8 weaponVisible;
    s8 bindEffectPending; /* MsBtlChrRegist */
    u8 bindEffectActive;
    s8 systemMotionType;
    s8 motionDisposeFlag; /* stat_motion_dispose_flag */
    s8 modelDisposeFlag; /* stat_model_dispose_flag */
    u8 fastModelFlag; /* stat_fast_model_flag */
    s8 modelOn; /* stat_model */
    s8 shadowEntry;         /* first request that is set (msSetChrShadowReq) */
    s8 shadowRequests[3];
    s8 shadowMode;
    s8 shadowModes[3];
    s8 bodyHitFlag; /* stat_bodyhit_flag; every bodyHitRequests entry is set (msSetChrBodyHit) */
    s8 bodyHitRequests[4];
    s8 enMapId;
    s8 calcNorm;
    s8 gravityMode;
    s8 weaponEffectOn;
    u8 bindEffectRequested;
    s8 hideCalc;
    s8 motionReady;
#ifndef FFX_TARGET_JP
    s8 motionRequestOn;
#endif
    s8 packetPending;
    u8 eternalRelife; /* stat_eternal_relife */
#ifdef FFX_TARGET_JP
    struct {
        struct { s8 base; s8 temporary; } bytes;
    } normalCalc;
    u8 pad3D;
#else
    union {
        u16 flags;
        struct { u8 base; s8 temporary; } bytes;
    } normalCalc;
#endif
    u8 noDispose;
    u8 pad3F[0x1];
    float opacity;
    float specular;
    union {
        void *buffer;
        BattleMonsterFile *monsterFile;
        BattleSoundBank *soundBank;
    } file;
    struct Oef2Hdr *effectResource;
    float moveStartPos[3]; /* set by MsSetMove and MsInitBallSpline */
    s32 motionSignals;
    float scaleX;
    float scaleY;
    float scaleZ;
    float bindScale;
    float positionOverride[4];
    float savedMovePos[4];
    float moveTargetPos[4];
    float directionTarget[4];
    u8 currentMotion;
    u8 waitMotion;
    u8 nextMotion;
    s8 motionDisabled;
    u8 deathLevel;
    u8 deathPattern; /* stat_death_pattern */
    u8 defaultDeathPattern;
    u8 deathEffectActive;
    u8 centerChrFlag; /* stat_center_chr_flag */
    u8 deathReturn; /* stat_death_return */
    u8 nextDoubleAttackDistance;
    u8 doubleAttackDistance;
    u16 motionSpeed;
    u8 padBE[0x2];
    u16 motionSpeedNormal; /* stat_motion_speed_normal */
    s16 effectMotionSpeed;
    u8 effectMotionSpeedOn;
    u8 motionSpeedNormalStart; /* stat_motion_speed_normal_start */
    u8 scaleMultiplier;
    s8 appearSet;
    u8 attackMotionType; /* stat_attack_motion_type */
    u8 returnMotionType; /* stat_return_motion_type */
    u8 attackReturnFlag; /* stat_attack_return_flag */
    u8 waitForReturn; /* the command cue waits while this character returns; nothing sets it by name */
    u8 attackNormalFrame; /* stat_attack_normal_frame */
    u8 attackNearFrame; /* stat_attack_near_frame */
    u8 attackMotionFrame; /* stat_attack_motion_frame */
    s8 footSoundOn;
    s8 footSoundVariant;
    u8 defensePosOn;
    u8 moveFlag; /* stat_move_flag */
    u8 moveActors; /* the effect lets characters move */
    u8 clearMotionSignals;
    u8 moveMode;
    u8 moveTargetId;
    u8 moveTargetPosSet;
    u8 moveAttack;
    s8 moveArc;
    u8 skipHitMotion; /* the last hit found the character in stone */
    u8 directionFixFlag; /* stat_direction_fix_flag */
    u8 directionChangeFlag; /* stat_direction_change_flag */
    u8 directionChangeEffect; /* stat_direction_change_effect */
    u8 disableMoveFlag; /* stat_disable_move_flag */
    u8 disableJumpFlag; /* stat_disable_jump_flag */
    s8 motionLevel; /* stat_motionlv */
    u8 padE1[0x1];
    s8 damageChr; /* stat_damage_chr */
    u8 appearInvisibleFlag; /* stat_appear_invisible_flag */
    u8 appearCount; /* stat_appear_count */
    u8 avoidFlag; /* stat_avoid_flag */
    u8 adjustPosFlag; /* stat_adjust_pos_flag */
    u8 blockedIdleFrames;
    u8 idleFrames;
    u8 motionSignalCount;
    u8 turnSign;
    u8 directionMode;
    u8 keepTurnSide;
    u8 directionCached;
    u8 directionFramesLeft;
    u8 directionRampFrames;
    u8 directionHoldFrames;
    u8 directionTargetId;
    s8 motionPlaying;
    s8 hitTerminateFlag; /* stat_hit_terminate_flag */
    s8 motionNotStarted; /* the last motion had no frames */
    s8 mixMotion; /* until the script ends the effect */
    s8 dying;
    u8 neckTargetFlag; /* stat_neck_target_flag */
    u8 headTargetId;
    u8 headTargetDelay;
    s8 victoryMotionStarted;
    s8 winPose; /* stat_win_pose */
    u8 winSe; /* stat_win_se */
    s8 appearMotionFlag; /* stat_appear_motion_flag; display flags read by MsBtlChrRegist */
    u8 liveMotion; /* stat_live_motion */
    u8 linkParent;
    u8 linkCount;
    u8 linkElement;
    u8 numberPrintElement; /* stat_num_print_element */
    u8 pad103[3];
    u8 commandType; /* stat_command_type */
    s8 hitReactionFlags;
    s8 waitMotionFlag; /* stat_wait_motion_flag */
    u8 effectEndMode; /* picks the death motion */
    s8 nearMotion; /* stat_near_motion */
    s8 nearMotionSet; /* stat_near_motion_set */
    s8 thicknessSet;
    s8 damageNumberPosSet;
    s8 damageDirection; /* stat_dmg_dir */
    u8 weakMotion; /* stat_weak_motion */
    u8 weakMotionOff;
    u8 magicLevel; /* stat_magiclv */
    u16 moveFrame;
    u16 accelFrames;          /* also the spline index in spline mode */
    u16 cruiseFrames;
    u16 brakeFrames;
    u16 moveFrames;
    float initialSpeed;
    float moveSpeed;
    float maxSpeed;
    float moveAccel;
    float homingRate;
    float moveYaw;
    float yawSpeed;
    float yawAccel;
    float movePitch;
    float pitchSpeed;
    float pitchAccel;
    float targetOffset;
    float f14C;
    float direction;
    float turnDelta;          /* of the last turn, keeps the way round (MsDirTurn) */
    float moveHeightScale;    /* part of the target's height */
    float targetDirection;
    float distanceMoved;
    float moveDistance;
    float verticalAccel;
    u32 flags; /* enum BtlChrFlag */
    u16 turnFrames, returnTurnFrames; /* stat_round_return; stat_round, scaled by motionSpeedNormal */
    u8 ownAttackNear; /* stat_own_attack_near */
    u8 weaponAttachable;
    u8 weaponDetached[2];
    s8 idle2Probability; /* stat_idle2_prob */
    u8 attackIncSpeed, attackDecSpeed; /* stat_attack_dec_speed; stat_attack_inc_speed */
    u8 motionNumber; /* stat_motion_num; motion bin index (MsSetMotBinAddress) */
    float attackDistance;
    float motionInfo1; /* values 1, 8, 2 and 4 of MsGetChrMotionInfo, only for scripts */
    float motionInfo8;
    float motionInfo2;
    float cueMoveInitialSpeed;
    float cueMoveAccel;
    float cueMoveSpeed;
    float motionInfo4;
    float weight;
    u8 pad1A0[0x4];
    float thickness;
    float damageNumberPos; /* stat_damage_num_pos */
    float limitBarPos; /* stat_limit_bar_pos */
    float battlePosTolerance;
    float fixedDirection;
    void *motionBinEntry;
    BattlePositionRef battlePosition;
    s8 distance; /* stat_far */
    BattlePositionRef returnPosition;
    u8 pad1C3[0x1];
    u8 group; /* stat_group */
    s8 flying; /* stat_fly */
    s8 placeOnRead; /* stat 343: put at the battle position when the model is read */
    u8 pad1C7[0x1];
    s8 adjustPos; /* stat_adjust_pos */
    BattlePositionRef movePosition; /* stat_move_area, stat_move_pos */
    s8 heightMode;
    s8 heightOn; /* stat_height_on */
    u8 sleepRecoverFlag; /* stat_sleep_recover_flag */
    u8 sleepRecoverNext;
    s8 targetDirectionForced;
    s8 battleDirectionIndex;
    s8 battleDirectionFixed;
    u8 pad1D3;
    float battleDirections[4];
    float battleDirectionsY[4]; /* second component returned by MsGetChrInfoOne */
    float battleHeight;
    float battleHeightOffset;
    float forcedTargetDirection;
    BattleChrParams params;
    BattleCommand command;
    BtlDamageSlot damage[2];
    u8 limitSetPending;
    u8 f9E5;
    u8 limitBonusOn;
    u8 pad9E7[0x1];
    s32 limitInputResult;
    float limitBonusValue;
    float limitBonusBase;
    s32 damageHp, damageMp, damageCtb; /* stat_damage_ctb; stat_damage_mp; stat_damage_hp */
    u8 targetList[0x20]; /* returned by MsGetTargetList and MsGetTargetListWakka */
    u8 linkedTargets[0x20];
    u8 hitTargets[0x40]; /* one target ID per hit, including repeats */
    s32 targets;
    s32 commandTargets;
    BattleParticipation participation;
    BattleCondition condition;
    s8 captureOnDeath;
#ifndef FFX_BTL_LEGACY
    s8 captureResult;
#endif
    s8 existFlag; /* stat_exist_flag */
    s8 blowExistFlag; /* stat_blow_exist_flag */
    s8 commandUseOn;
#ifdef FFX_BTL_LEGACY
    u8 padAfterCommand[2];
#else
    s8 nameConvertOn;
#endif
    s8 actionOn; /* stat_action */
    s8 ctbListOn; /* stat_ctb_list */
    s8 hpListOn; /* stat_hp_list */
    s8 cursorOn; /* stat_cursor */
#ifdef FFX_BTL_LEGACY
    s8 eventChr; /* stat_event_chr */
    s8 effectTargetFlag;
#else
    s8 effectTargetFlag; /* stat_effect_target_flag */
    s8 regenDamageFlag; /* stat_regen_damage_flag */
    u8 padA9C[0x1];
    s8 eventChr; /* stat_event_chr */
    u16 eventFlag;
    u8 padAA0[0x4];
#endif
    u8 inputCueIndex;
    u8 commandCueIndex;
    u8 inputCueCount;
    u8 commandCueCount;
    u8 commandCtbCost;
    u8 commandRunning; /* until the last damage is done */
    s8 actionKind;
    u8 stealCount; /* stat_steal_count */
    u8 willDie; /* stat_will_die */
    s8 actionSourceId;
    s8 deathSourceId;
    u8 evadedSourceId; /* never read */
    s8 actionState;
    s8 activeCommandSub;
    u8 actionPending;
    s8 autoInput;
    u8 scriptedCommand; /* a battle script carries it out */
    s8 scriptBin;
    s8 scriptActorCount;
    s8 inputActionRequested; /* suppress duplicate requests while the input cue waits */
    u8 switchedOut; /* lbu in MsDeleteInputCue */
    s8 cursorElement; /* stat_cursor_element */
    u8 padABA;
    s8 effectState;
    s8 specialWeaponMotionPending;
    s8 readPending;
    s8 magicCameraState;
    s8 effectMotionOut;
    BattleActionPresentation presentation;
    u8 effectVar; /* stat_effvar */
    s8 reflectDone;
    u8 effectHitCount; /* stat_effect_hit_num */
    u8 castEffectOn; /* effect and sound before the action (MsMagicEffectStart) */
    u8 magicEffectGround; /* stat_magic_effect_ground */
    u8 magicEffectWater; /* stat_magic_effect_water */
    u8 normalEffectCount;
    u8 hitEffectCount;
    u8 deferEffectCamera;
    s8 afterimageAllowed;
    s8 hitEffectOn;
    u8 stoneEffectDone;
    u8 padAD8[0x1];
    s8 hitSoundOn;
    s16 soundHitCount; /* stat_sound_hit_num */
    u16 magicEffectSerial;
    u16 sharedEffectSerial;
    u16 statusEffectSerial;
    u16 chrEffectSerial;
    u16 magicStartEffectSerial;
    u16 reflectEffectSerial;
    u16 weaponEffectSerial;
    u16 nextEffectSerial;
    s32 effectLevel; /* Ch_EffectSetEffectLevel */
    s32 statusEffects[24];
    s32 weaponEffects[4];
    int prayerEffectId;
    s32 reflectEffectKey;
    int afterimageId;
    s32 sepIds[32];
    u8 soundReady;
    u8 pendingSoundTransfers; /* pending sound transfers of this character (MsSEPtransProcess) */
    u8 soundTransferCount;
    u8 padBEF[5];
    BattleScreenPoint projectedCursor;
    BattleScreenPoint cursor;
    BattleScreenPoint numberPos;
    BattleScreenPoint clampedNumberPos;
    BattleScreenPoint groundPosition;
    u16 currentCommandId;
    u8 damageFlags;
    u8 overkillAchieved;
    s32 overkillRemaining;
    u8 weaponReadSlot;
    u8 weaponFadeFrames;
    s16 weaponReadItem;
    float selectionScore;
    float countdownPhase;
    float deathPositionY;
    u8 infoIndex, detailIndex;
    u16 magicSound;
    ScrBlobQ *battleScript;
    MsAtelRequestTable *requests;
#ifdef FFX_BTL_EARLY
    MonsterData *monsterData[1];
#else
    MonsterData *monsterData[2];
#endif
    BtlItemSlot *items;
    /* Address of the BattleEffectOverlay. An integer in the original: in MsEffectRead retail stores effectOverlay before
       readPending, which gcc does only when the store of the address may alias the following int store of req.key. With any
       pointer type the two stores change places (distance 2, every order of the statements measured). */
    sptr effectOverlay;
} BtlChr;

/* The older stat 337 lives among the character parameters. */
#ifdef FFX_BTL_LEGACY
#define BTL_REGEN_DAMAGE_FLAG(c) ((c)->params.regenDamageFlag)
#else
#define BTL_REGEN_DAMAGE_FLAG(c) ((c)->regenDamageFlag)
#endif

/* Record of a held weapon. Laid out like the first 0x50 bytes of BtlChr: MsGetChr and MsGetWeapon return it as a BtlChr, and
   functions like msSetChrShadowReq take both. */
typedef struct BtlWeapon {
    Chr *chr;
    s32 modelId;
    s32 motionGroupId;
    u8 pad0C[0x50 - 0x0C];
} BtlWeapon;

enum {
    BTL_CHR_MAX = 31,
    BTL_NO_ACTOR = 0xFF,
    BTL_MON_TOP = 20, /* first monster among the characters */
    BTL_MON_COUNT = 8,
    BTL_CTB_DEFAULT_RANK = 3,
    BTL_CTB_LIST_SIZE = 32,
    BTL_WEAPON_MAX = 2 * BTL_CHR_MAX /* all first weapons, then all second weapons */
};

#endif /* FFX_TYPES_BATTLE_H */
