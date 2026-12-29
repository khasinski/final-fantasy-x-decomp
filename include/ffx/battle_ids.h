#ifndef FFX_BATTLE_IDS_H
#define FFX_BATTLE_IDS_H

/* Both queues order automatic actions by the high nibble. A dying
 * aeon's return uses the same priority class as Auto-Life. */
enum BattleCuePriority {
    CUE_AUTO_MED = 0x10,
    CUE_AUTO_POTION = 0x20,
    CUE_AUTO_PHOENIX = 0x30,
    CUE_AUTO_LIFE = 0x40,
    BTL_CUE_DEATH_RETURN = 0x40,
    BTL_CUE_PRIORITY_MASK = 0xf0
};

enum BattleCueState {
    BTL_CUE_READY = 0,
    BTL_CUE_RUNNING = 1,
    BTL_CUE_WAIT_TARGETS = 2,
    BTL_CUE_WAIT_DEFENSE = 3,
    BTL_CUE_MIX = 4,
    BTL_CUE_WAIT_MIX = 5,
    BTL_CUE_WAIT_PAYMENT = 6
};

enum BattleActionKind {
    BTL_ACTION_SUMMON = 1,
    BTL_ACTION_AEON_DEATH = 2,
    BTL_ACTION_DISMISS = 3,
    BTL_ACTION_ESCAPE = 4,
    BTL_ACTION_FLEE = 5,
    BTL_ACTION_SWITCH = 6,
    BTL_ACTION_CHECK_POSITION = 7,
    BTL_ACTION_SCRIPT = 8
};

enum BattleActorId {
    BTL_TIDUS = 0,
    BTL_YUNA = 1,
    BTL_AURON = 2,
    BTL_KIMAHRI = 3,
    BTL_WAKKA = 4,
    BTL_LULU = 5,
    BTL_RIKKU = 6,
    BTL_SEYMOUR = 7,
    BTL_VALEFOR = 8,
    BTL_IFRIT = 9,
    BTL_IXION = 10,
    BTL_SHIVA = 11,
    BTL_BAHAMUT = 12,
    BTL_ANIMA = 13,
    BTL_YOJIMBO = 14,
    BTL_CINDY = 15, /* Camisade */
    BTL_SANDY = 16, /* Razzia */
    BTL_MINDY = 17, /* Passado */
    BTL_MAGUS_FIRST = BTL_CINDY,
    BTL_MAGUS_LAST = BTL_MINDY,
    BTL_WAKKA_WEAPON = 0x1c,
    BTL_LULU_WEAPON = 0x1d,
    BTL_YOJIMBO_WEAPON = 0x1e
};

/* MsSetDirThetaMode selects the same slot in both direction components. */
enum BattleFacing {
    BTL_FACING_NORMAL,
    BTL_FACING_SUMMON,
    BTL_FACING_THREATEN,
    BTL_FACING_GUARD
};

/* Third argument to MsActionRequest. The same event reaches different
 * scripts through the scene, monster and aeon tags. */
enum BattleActionEvent {
    BTL_EVENT_CHOOSE_ACTION = 0,
    BTL_EVENT_INPUT = 1,
    BTL_EVENT_TARGETED = 2,
    BTL_EVENT_REACT = 3,
    BTL_EVENT_DEATH = 4,
    BTL_EVENT_REMOVE_INPUT = 6,
    BTL_EVENT_START_MOTION = 7,
    BTL_EVENT_POISON = 8,
    BTL_EVENT_YOJIMBO_PAY = 9,
    BTL_EVENT_YOJIMBO_DISMISS = 10,
    BTL_EVENT_YOJIMBO_DEATH = 11,
    BTL_EVENT_AEON_INPUT = 12,
    BTL_EVENT_DO_AS_YOU_WILL = 13,
    BTL_EVENT_ONE_MORE_TIME = 14,
    BTL_EVENT_FIGHT = 15,
    BTL_EVENT_GO_GO = 16,
    BTL_EVENT_HELP_EACH_OTHER = 17,
    BTL_EVENT_COMBINE_POWERS = 18,
    BTL_EVENT_DEFENSE = 19,
    BTL_EVENT_ARE_YOU_ALL_RIGHT = 20
};

/* Motion numbers passed to MsSetMotion, distinct from the command's motion type. */
enum {
    BTL_MOTION_STEAL = 0x28,
    BTL_MOTION_MUG = 0x29
};

/* MsBtlReadMonsterProcess assigns icon numbers within a type. The help label
 * uses letters or the Boss prefix from PAL text file 10102, row 71. */
enum BattleMonsterIcon {
    BTL_ICON_LETTERED = 0x14,
    BTL_ICON_BOSS = 0x15,
    BTL_ICON_NUMBERED_BOSS = 0x16,
    BTL_ICON_FIXED = 0x17
};

/* MsActionRequest publishes the current mode while an actor script runs. */
enum BattleRequestMode {
    BTL_REQUEST_IDLE = -1,
    BTL_REQUEST_QUEUE = 0,
    BTL_REQUEST_INSERT = 1,
    BTL_REQUEST_SCRIPT_ONLY = 2
};

/* Property 92 accepts every candidate in MsActTargetSearch. */
enum { BTL_STAT_ANY = 92 };

enum BattleTargetSelector {
    BTL_SELECT_COMMAND_ACTOR = -2,
    BTL_SELECT_ACTION_TARGETS = -3,
    BTL_SELECT_REQUESTED = -4,
    BTL_SELECT_ACTIVE = -5,
    BTL_SELECT_PARTY_SLOT_0 = -6,
    BTL_SELECT_PARTY_SLOT_1 = -7,
    BTL_SELECT_PARTY_SLOT_2 = -8,
    BTL_SELECT_PARTY_SLOT_3 = -9,
    BTL_SELECT_PARTY_SLOT_4 = -10,
    BTL_SELECT_PARTY_SLOT_5 = -11,
    BTL_SELECT_PARTY_SLOT_6 = -12,
    BTL_SELECT_SELF = -13,
    BTL_SELECT_PARTY = -14,
    BTL_SELECT_MONSTERS = -15,
    BTL_SELECT_TARGETS = -16,
    BTL_SELECT_SOURCE = -17,
    BTL_SELECT_LATEST_ACTOR = -18,
    BTL_SELECT_PARTY_NO_AEONS = -19,
    BTL_SELECT_AEONS = -20,
    BTL_SELECT_ALL_SLOTS = -21,
    BTL_SELECT_OWNER = -22,
    BTL_SELECT_ALL_PARTY_SLOTS = -23,
    BTL_SELECT_ALL_NON_AEON_PARTY_SLOTS = -24,
    BTL_SELECT_PARTY_NOT_DEAD_OR_STONE = -25,
    BTL_SELECT_COMMAND_TARGETS = -26
};

/* MsGetBattleList uses the switch submenu ID to collect eligible actors. */
enum BattleListMode {
    LIST_AEONS = 5,
    LIST_PLAYERS = 8,
    LIST_PARTICIPATING_PLAYERS = 9,
    LIST_SWITCH_CANDIDATES = 10,
    LIST_PARTICIPATING_MONSTERS = 11,
    LIST_BOTH_SIDES = 16,
    LIST_MONSTERS_WITH_CURSOR = 19
};

/* High nibble selects the source of the row, low twelve bits its index. */
enum {
    BTL_TABLE_ITEM = 2,
    BTL_TABLE_COMMAND = 3,
    BTL_TABLE_DROP_EQUIPMENT = 7,
    BTL_TABLE_MESSAGE_EQUIPMENT = 11,
    BTL_ROW_MASK = 0xfff,
    BTL_EQUIPMENT_BASE = 0x5000,
    BTL_ITEM_SLOTS = 112,
    BTL_EQUIPMENT_SLOTS = 200,
    BTL_ITEM_STACK_MAX = 99,
    BTL_EMPTY_SLOT = 0xff
};

/* BattleActionData.targeting bits 2..3, also used in the Item and Ability menus. */
enum {
    BTL_TARGET_SINGLE = 0, BTL_TARGET_GROUP = 1,
    BTL_TARGET_SIDE = 2, BTL_TARGET_SELF = 3
};

/* English battle action tables. The command index includes the table ID
 * in its upper four bits. Quick Pockets is absent from early builds. */
enum BattleCommandId {
    BTL_CMD_ATTACK = 0x3000,
    BTL_CMD_ITEM = 0x3001,
    BTL_CMD_SWITCH = 0x3002,
    BTL_CMD_ESCAPE = 0x3003,
    BTL_CMD_WEAPON = 0x3004,
    BTL_CMD_ARMOR = 0x3005,
    BTL_CMD_DELAY_ATTACK = 0x3006,
    BTL_CMD_DELAY_BUSTER = 0x3007,
    BTL_CMD_SLEEP_ATTACK = 0x3008,
    BTL_CMD_SILENCE_ATTACK = 0x3009,
    BTL_CMD_DARK_ATTACK = 0x300a,
    BTL_CMD_ZOMBIE_ATTACK = 0x300b,
    BTL_CMD_USE = 0x3017,
    BTL_CMD_FLEE = 0x3018,
    BTL_CMD_LANCET = 0x3020,
    BTL_CMD_DEFEND = 0x3021,
    BTL_CMD_GUARD = 0x3022,
    BTL_CMD_SENTINEL = 0x3023,
    BTL_CMD_SPARE_CHANGE = 0x3024,
    BTL_CMD_THREATEN = 0x3025,
    BTL_CMD_PROVOKE = 0x3026,
    BTL_CMD_COPYCAT = 0x3028,
    BTL_CMD_DOUBLECAST = 0x3029,
    BTL_CMD_BRIBE = 0x302a,
    BTL_CMD_BLIZZARD = 0x3041,
    BTL_CMD_SHIELD = 0x3054,
    BTL_CMD_BOOST = 0x3055,
    BTL_CMD_DISMISS = 0x3056,
    BTL_CMD_DISMISS_ALT = 0x3057,
    BTL_CMD_QUICK_POCKETS = 0x305f,
    BTL_CMD_SPIRAL_CUT = 0x3060,
    BTL_CMD_SLICE_AND_DICE = 0x3061,
    BTL_CMD_ENERGY_RAIN = 0x3062,
    BTL_CMD_BLITZ_ACE = 0x3063,
    BTL_CMD_SHOOTING_STAR = 0x3064,
    BTL_CMD_DRAGON_FANG = 0x3065,
    BTL_CMD_BANISHING_BLADE = 0x3066,
    BTL_CMD_TORNADO = 0x3067,
    BTL_CMD_ELEMENT_REELS = 0x3074,
    BTL_CMD_ATTACK_REELS = 0x3075,
    BTL_CMD_STATUS_REELS = 0x3076,
    BTL_CMD_AUROCHS_REELS = 0x3077,
    BTL_CMD_FURY_FIRST = 0x3078, /* Lulu's spell list and the turn thresholds use this base. */
    BTL_CMD_DAIGORO = 0x30de,
    BTL_CMD_KOZUKA = 0x30df,
    BTL_CMD_WAKIZASHI = 0x30e0,
    BTL_CMD_WAKIZASHI_ALT = 0x30e1,
    BTL_CMD_ZANMATO = 0x30e2,
    BTL_CMD_DELTA_ATTACK = 0x30ea,
    BTL_CMD_SPIRAL_CUT_FAILED = 0x30eb,
    BTL_CMD_SLICE_AND_DICE_FAILED = 0x30ec,
    BTL_CMD_ENERGY_RAIN_FAILED = 0x30ed,
    BTL_CMD_MAGUS_SISTERS = 0x30ff,
    BTL_CMD_SUMMON_AEON = 0x3100,
    BTL_CMD_SHOOTING_STAR_FAILED = 0x310a,
    BTL_CMD_DRAGON_FANG_FAILED = 0x310b,
    BTL_CMD_BANISHING_BLADE_FAILED = 0x310c,
    BTL_CMD_TORNADO_FAILED = 0x310d,
    BTL_CMD_SHOOTING_STAR_ALT = 0x310e,
    BTL_CMD_DRAGON_FANG_ALT = 0x310f,
    BTL_CMD_BANISHING_BLADE_ALT = 0x3110,
    BTL_CMD_TORNADO_ALT = 0x3111,
    BTL_CMD_BLITZ_ACE_FINISH = 0x3112,
    BTL_CMD_BLACK_MAGIC = 0x3115,
    BTL_CMD_SUMMON = 0x3117,
    BTL_CMD_GRAND_SUMMON = 0x3118,
    BTL_CMD_MIX = 0x311e,
    BTL_CMD_AUTO_LIFE = 0x311f,
    BTL_CMD_DEATH = 0x3120,
    BTL_CMD_PAY = 0x3123,
    BTL_CMD_DO_AS_YOU_WILL = 0x3124,
    BTL_CMD_ONE_MORE_TIME = 0x3125,
    BTL_CMD_FIGHT = 0x3126,
    BTL_CMD_GO_GO = 0x3127,
    BTL_CMD_HELP_EACH_OTHER = 0x3128,
    BTL_CMD_COMBINE_POWERS = 0x3129,
    BTL_CMD_DEFENSE = 0x312a,
    BTL_CMD_ARE_YOU_ALL_RIGHT = 0x312b,
    BTL_CMD_TAKING_A_BREAK = 0x312c,
    BTL_CMD_ATTACK_REELS_HIT = 0x312e
};

/* PAL text file 10102, rows 51..70. The save holds 20 counters but only
 * the first 17 modes are earned through MsLimitTypeExpGet. */
enum BattleOverdriveMode {
    BTL_MODE_WARRIOR, BTL_MODE_COMRADE, BTL_MODE_STOIC, BTL_MODE_HEALER,
    BTL_MODE_TACTICIAN, BTL_MODE_VICTIM, BTL_MODE_DANCER, BTL_MODE_AVENGER,
    BTL_MODE_SLAYER, BTL_MODE_HERO, BTL_MODE_ROOK, BTL_MODE_VICTOR,
    BTL_MODE_COWARD, BTL_MODE_ALLY, BTL_MODE_SUFFERER, BTL_MODE_DAREDEVIL,
    BTL_MODE_LONER,
    BTL_LEARNABLE_MODES = 17,
    BTL_MODE_AEONS = 19,
    BTL_MODE_SLOTS = 20
};

/* The input handler is selected by BattleActionData.overdriveKind. */
enum BattleOverdriveKind {
    BTL_OD_SPIRAL_CUT = 0x20,
    BTL_OD_SLICE_AND_DICE = 0x30,
    BTL_OD_ENERGY_RAIN = 0x40,
    BTL_OD_BLITZ_ACE = 0x50,
    BTL_OD_SHOOTING_STAR = 0x22,
    BTL_OD_DRAGON_FANG = 0x32,
    BTL_OD_BANISHING_BLADE = 0x42,
    BTL_OD_TORNADO = 0x52,
    BTL_OD_ELEMENT_REELS = 0x24,
    BTL_OD_ATTACK_REELS = 0x34,
    BTL_OD_STATUS_REELS = 0x44,
    BTL_OD_AUROCHS_REELS = 0x54,
    BTL_OD_FURY = 0x25
};

enum BattleItemId {
    BTL_ITEM_POTION = 0x2000,
    BTL_ITEM_HI_POTION = 0x2001,
    BTL_ITEM_X_POTION = 0x2002,
    BTL_ITEM_PHOENIX_DOWN = 0x2006,
    BTL_ITEM_ANTIDOTE = 0x200a,
    BTL_ITEM_EYE_DROPS = 0x200c,
    BTL_ITEM_ECHO_SCREEN = 0x200d,
    BTL_ITEM_HOLY_WATER = 0x200e,
    BTL_ITEM_REMEDY = 0x200f
};

enum {
    BTL_HP_CAP = 9999,
    BTL_MP_CAP = 999,
    BTL_HP_BREAK_CAP = 99999,
    BTL_MP_BREAK_CAP = 9999,
    BTL_MAIN_PARTY = 7,
    BTL_PLAYER_SLOTS = 18
};

/* Scripted endings can override the result computed from active actors. */
enum BattleResult {
    BTL_RESULT_PENDING = 0,
    BTL_RESULT_DEFEAT = 1,
    BTL_RESULT_VICTORY = 2,
    BTL_RESULT_PARTY_GONE = 3,
    BTL_RESULT_MONSTERS_GONE = 4,
    BTL_RESULT_ABORT = 5,
    BTL_RESULT_SOFT_RESET = 6
};

/* The battle loop waits for audio and messages before releasing the
 * game-over effect. Other endings skip the second wait. */
enum BattlePhase {
    BTL_PHASE_IDLE = 0,
    BTL_PHASE_MAIN = 1,
    BTL_PHASE_CONFIRM_RESULT = 2,

    /* MsBtlReadManage advances the loader. CD callbacks own the
     * transitions out of the scene, monster, sound and weapon reads. */
    BTL_PHASE_WAIT_CALLBACKS = 4,
    BTL_PHASE_READ_SCENE = 5,
    BTL_PHASE_WAIT_SCENE = 6,
    BTL_PHASE_SET_SCENE = 7,
    BTL_PHASE_READ_MAP = 8,
    BTL_PHASE_WAIT_MAP = 9,
    BTL_PHASE_START_SCRIPTS = 10,
    BTL_PHASE_READ_PLAYERS = 11,
    BTL_PHASE_WAIT_PLAYERS = 12,
    BTL_PHASE_WAIT_MONSTER_FILES = 13,
    BTL_PHASE_READ_MONSTER_MODELS = 14,
    BTL_PHASE_WAIT_MONSTER_MODELS = 15,
    BTL_PHASE_READ_SCENE_SOUND = 16,
    BTL_PHASE_WAIT_SCENE_SOUND = 17,
    BTL_PHASE_WAIT_WEAPONS = 18,
    BTL_PHASE_READ_PLAYER_MOTIONS = 19,
    BTL_PHASE_WAIT_PLAYER_MOTIONS = 20,
    BTL_PHASE_FIRST_ATTACK = 21,
    BTL_PHASE_WAIT_START = 22,

    BTL_PHASE_WAIT_RESULT_AUDIO = 23,
    BTL_PHASE_PREPARE_END_MUSIC = 24,
    BTL_PHASE_FADE_MUSIC = 25,
    BTL_PHASE_READ_END_MUSIC = 26,
    BTL_PHASE_WAIT_ACTOR_POSITIONS = 27,
    BTL_PHASE_WAIT_END_MUSIC = 28,
    BTL_PHASE_START_RESULT = 29,
    BTL_PHASE_WAIT_RESULT = 30,
    BTL_PHASE_WAIT_END = 0x1f,
    BTL_PHASE_WAIT_GAME_OVER_EFFECT = 0x20,
    BTL_PHASE_FINISHED = 0x21
};

#endif
