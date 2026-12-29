#ifndef FFX_TYPES_SAVE_H
#define FFX_TYPES_SAVE_H

/* Party slot record, stride 0x94, array inside SaveData (+0x55CC == g_SavePartySlots); also returned by MsGetSavePlayerPtr(id).
   baseHp..maxMp and stats were confirmed against PAL memory card saves (Tidus/Yuna/Auron base HP 520/475/1030,
   MP 12/84/33) and their battle use (MsSetRamChr, MsSetRamChrParam). */
typedef struct PartySlot {
    u16 nameOffset;
    u16 nameMetadata; /* Copied with the Excel row. Only nameOffset is used to fetch the name. */
    s32 baseHp;
    s32 baseMp;
    u8 baseStats[8]; /* same order as stats[] */
    s32 ap; /* total AP earned */
    s32 nextAp; /* AP toward the next sphere level */
    s32 hp;
    s32 mp;
    s32 maxHp;
    s32 maxMp;
    u8 partyFlags; /* bit 0: in the party (MsGetSavePlyJoin), bit 4: has joined (MsGetSavePlyJoined) */
    u8 weapon; /* index into SaveData.equipment */
    u8 armor; /* index into SaveData.equipment */
    u8 stats[8]; /* strength, defense, magic, magicDefense, agility, luck, evasion, accuracy */
    u8 poisonPercent;
    u8 overdriveMode; /* TkMn2GetOverDriveId */
    u8 overdrive;
    u8 overdriveMax;
    u8 sphereLevels; /* unspent S.Lv, 0..99 */
    u8 sphereLevelsUsed;
    u8 recoveryBattles; /* KO countdown: HP/MP refill when it reaches 0 after a battle */
    u16 commandBits[6]; /* 0x3000..0x305F */
    u16 abilityFlags[3];
    s32 battles;
    s32 kills;
    s32 knockouts;
    s32 overdriveFills; /* times the overdrive gauge became full */
    u16 modeUsesRemaining[20];
    s32 learnedModeMask;
    u8 pad8C[0x94 - 0x8C];
} PartySlot;

/* The ATEL event state is the start of the save body at g_SaveData.
 * A memory card file prefixes this body with a separate 64-byte summary. */
typedef char SaveCharacterName[0x14];

/* The script reset clears this entire bank, including the story progress
 * halfword read by AtelGetScenarioFlag at SaveData + 0xBEC (42 at the first save point,
 * 3210 in a 175-hour save; menus unlock entries past thresholds such as 0x43 and 0x448). */
typedef union AtelSaveVars {
    u8 bytes[ATEL_SAVE_VAR_BYTES];
    struct {
        u8 pad00[0xA00];
        u16 storyProgress;
    } fields;
} AtelSaveVars;

/* ATEL copies the requested status to the active status on battle exit.
 * Clearing the low byte preserves the independent playback and fade flags. */
typedef s32 AtelBattleEndStatus;

enum {
    ATEL_END_REWARDS,
    ATEL_END_DEFAULT_MODE,
    ATEL_END_MOVIE,
    ATEL_END_EFFECT_WAIT,
    ATEL_END_EFFECT
};

enum {
    ATEL_END_MODE_MASK = 0xFF,
    ATEL_END_NO_FANFARE = 0x100,
    ATEL_END_NO_GAME_OVER = 0x200,
    ATEL_END_KEEP_MUSIC = 0x400,
    ATEL_END_NO_MUSIC_RECOVERY = 0x800,
    ATEL_END_NO_FADE_IN = 0x1000,
    ATEL_END_WHITE_FADE = 0x2000,
    ATEL_END_KEEP_CAMERA = 0x4000,
    ATEL_END_NO_WIN_FORM = 0x8000,
    ATEL_END_NO_WINDOW_FADE = 0x10000,
    ATEL_END_KEEP_FANFARE = 0x20000,
    ATEL_END_DEFAULT = ATEL_END_NO_WINDOW_FADE | ATEL_END_DEFAULT_MODE
};

typedef struct AtelEventLocation {
    u16 eventId, previousEventId;
    u16 map, previousMap;
    u16 mapParam, previousMapParam;
    u8 entry, previousEntry;
    u16 area;
} AtelEventLocation;

/* The snapshot stores each entry in a halfword. Restore reads only the low byte. */
typedef struct AtelEventSnapshot {
    u16 eventId, previousEventId;
    u16 map, previousMap;
    u16 mapParam, previousMapParam;
    u16 entry;
    union { u16 word; u8 byte; } previousEntry;
} AtelEventSnapshot;

typedef struct AtelPartySnapshot {
    u8 valid;
    u8 members[3];
    s32 joinedMask;
} AtelPartySnapshot;

/* Shared by the save inventory, battle drops and menu equipment lists. */
/* Bit numbers of SaveEquipment.flags. The shop pays nothing for bits 0, 2 and 3. */
enum EquipmentBit {
    EQUIPMENT_NO_PRICE,
    EQUIPMENT_HIDDEN, /* not listed in menus, MsChangeWeaponInvisible */
    EQUIPMENT_LOCKED, /* no customization */
    EQUIPMENT_STORY   /* no customization; MsChangeWeaponWakka replaces this one */
};

typedef struct SaveEquipment {
    u16 nameId;
    u8 occupied;
    u8 flags; /* EQUIPMENT_* are bit numbers */
    u8 owner;
    u8 kind;
    u8 equippedBy;
    u8 b7;
    u8 damageFormula;
    u8 attackPower;
    u8 critBonus;
    u8 slots;
    u16 model; /* MsGetSaveWeaponModel */
    u16 abilities[4];
} SaveEquipment;

/* New-game defaults from PAL group 13, files 3, 31 and 4 respectively.
 * The bits of options.flags are named by SaveOptionBit. */
/* Bit numbers in SaveMenu.options.flags. Most names come from the MsGetSaveConfig functions in ms_save.c, the others from the user
 * given behind them. Bit 7 has no name: TkRefreshSoundMode takes sound mode 0 for it, and the config menu only clears it. */
enum SaveOptionBit {
    SAVE_OPTION_STEREO = 0,
    SAVE_OPTION_CURSOR_SAVE = 1,
    SAVE_OPTION_CONTROLLER = 2,
    SAVE_OPTION_HIRAGANA = 3,
    SAVE_OPTION_VIBRATE = 4,
    SAVE_OPTION_CREDIT_NAME = 5,
    SAVE_OPTION_GUIDE_MAP = 6,
    SAVE_OPTION_VOICE = 8, /* TkCheckPlayVoice */
    SAVE_OPTION_SUBTITLE = 9,
    SAVE_OPTION_BATTLE_HELP = 10,       /* help window of the battle menu, TOBtlDrawHelpWin */
    SAVE_OPTION_FULL_MAGIC_EFFECT = 11, /* a command shows the effect of its first use every time (ms_command.c) */
    SAVE_OPTION_HDD = 13,               /* TkRefreshHDD */
    SAVE_OPTION_SPHERE_GRID = 14,       /* two bits: ability-map file 9, 10 or 11 (AbmapBuildInitialSave); all three occur in saves */
    SAVE_OPTION_ENGLISH = 16
};
#define SAVE_OPTION_SPHERE_GRID_MASK 3

typedef struct SaveMenu {
    union {
        s32 flags;
        u32 mask;
        u8 bytes[4];
    } options;
    u32 alBhedFlags;
    s32 battleCount;
    u8 pad0C[0x10];
} SaveMenu;

typedef struct SaveCommandPanel {
    u16 characterBits[6];
    u16 sharedBits[10];
} SaveCommandPanel;

typedef struct SaveParty {
    s32 gil;
    s32 seedOffset;
    u8 pad08[8];
    u8 members[20]; /* three active, then the reserve */
    u16 sharedCommandBits[16]; /* IDs starting at 0x3060 */
    u16 startingItems[8];
    u8 startingCounts[8];
    s32 yojimboCompatibility;
    s32 yojimboType; /* g_MsYoujinbouType, MsGetYoujinbouType/MsSetYoujinbouType (port names MsGet/SetYoujinbouType, low confidence) */
    s32 tidusOverdriveUses;
    u8 pad68[0x1C];
} SaveParty;

/* Group 13, table 8. Luck copies the summoner's value without scaling. */
typedef struct AeonGrowthRate {
    u8 divisor;
    u8 summonerTenths;
} AeonGrowthRate;

typedef struct BattlePlayerData {
    BattleText text;
    u8 flags;
    u8 apCubic;
    u8 apQuadratic;
    u8 apLinear;
    s32 apAfterLevel100;
    u8 hpMultiplier;
    u8 summonerHpPercent;
    u8 mpMultiplierTenths;
    u8 summonerMpPercent;
    AeonGrowthRate growth[7];
    u8 doomDuration;
    u8 recoveryDuration;
} BattlePlayerData;

/* Table 14 contains ten aeons per 30-battle rank. */
typedef struct AeonStatMinimum {
    u16 hp;
    u16 mp;
    u8 strength, defense, magic, magicDefense;
    u8 accuracy, evasion, agility;
    u8 pad0B;
} AeonStatMinimum;

typedef struct SaveCommandUse {
    u16 bits[22];
} SaveCommandUse;

/* The script table at g_AtelMonsterCaptureGroups contains 139 eight-byte records. */
enum { CAPTURE_GROUP_ENTRY_COUNT = 139 };
typedef struct MonsterCaptureEntry {
    u16 monsterId;
    u16 group0; /* ATEL mode 0, values 1000..1015 */
    u16 group1; /* ATEL mode 1, values 2..14 and 100..102 */
    u16 reserved;
} MonsterCaptureEntry;

/* Bitsets use the low four ID bits as the bit index in a halfword. */
typedef struct SaveBattleHistory {
    u16 itemsGained[16]; /* g_SaveItemCheck */
    u16 itemsSpent[16]; /* g_SaveItemUse */
    u8 monsterCaptures[512]; /* capture count per monster, 0..10 (AddMonsterCapture) */
    u16 monstersMet[32]; /* g_SaveMonsterMeet */
    u16 monstersDefeated[32]; /* g_SaveMonsterDefeat */
    u16 keyItems[8];
} SaveBattleHistory;

/* Sphere Grid state (MsGetSaveAbilityMap, SaveData + 0x21EC). The standard grid uses 860 nodes. */
typedef struct SaveSphereNode {
    u8 content; /* node parameter id, 0xFF for an empty node */
    u8 activatedBy; /* bit n: character n activated the node */
} SaveSphereNode;

typedef struct SaveSphereGrid {
    SaveSphereNode nodes[0x500];
    u8 linkTraversed[0x500]; /* per link, mask of characters that walked it */
    u16 position[12]; /* node each of the seven characters stands on */
    u8 tiltPreset;
    u8 zoomPreset;
    u8 pad[0x1320 - 0xF1A];
} SaveSphereGrid;

typedef struct SaveData {
    /* 0x00 */ AtelEventLocation location;
    /* 0x10 */ union {
        u32 flags;
        u8 bytes[4];
        struct {
            unsigned lo : 25;
            unsigned encounters : 1;      /* SAVE_ENCOUNTERS */
            unsigned dummyEncounters : 1; /* SAVE_DUMMY_ENCOUNTERS */
            unsigned hi : 5;
        } b;
    } control10;
    /* 0x14 */ s32 w14;
    /* 0x18 */ s32 scriptFlags[2];
    /* 0x20 */ AtelPartySnapshot partyBackup;
    /* 0x28 */ u8 effectMode;
    /* 0x29 */ u8 mapHasWater; /* bit 0 of the map file flags, kept during a battle (AtelGetMapWaterFlag) */
    /* 0x2A */ u8 restoreEvent;
    /* 0x2B */ u8 newGame; /* read by an ATEL opcode only in debug builds (Native_00f9_GetEventNewGame) */
    /* 0x2C */ s32 loveParams[8];
    /* 0x4C */ u32 loveEventBits[20];
    /* 0x9C */ u8 pad9C[0x10];
    /* 0xAC */ u8 orderAC[8];
    /* 0xB4 */ struct { u16 x, y; } itemMap;
    /* 0xB8 */ struct { u16 entry, eventId; } resume;
    /* 0xBC */ s32 playSeconds;
    /* 0xC0 */ AtelEventSnapshot snapshot;
    /* 0xD0 */ u8 lastBattleResult;
    /* 0xD1 */ u8 alternatePortrait;
    /* 0xD2 */ u8 hideShadows; /* in battle, see Ch_IsShadowHidden */
    /* 0xD3 */ u8 xD3;
    /* 0xD4 */ u16 areaOverride;
    /* 0xD6 */ u8 hasAreaOverride;
    /* 0xD7 */ u8 waterBattleEffect; /* AtelGet/SetWaterBattleEffect (port names, medium); 1 in the early Baaj-area saves */
    /* 0xD8 */ AtelMovieRequest movie;
    /* 0xE4 */ AtelBattleEndStatus battleEnd;
    /* 0xE8 */ u16 dispatchAllBattleEndSignals;
    /* 0xEA */ u16 sphereMonitor;
    /* 0xEC */ char textEC[32];
    /* 0x10C */ s32 words10C[0x38];
    /* 0x1EC */ AtelSaveVars eventVars;
    /* 0x11EC */ u8 x11EC[0x1000];
    /* 0x21EC */ SaveSphereGrid sphereGrid;
    /* 0x350C */ u8 guideExplored[4][0x200]; /* MsGetSaveWalkMap: 64x64 explored-cell bitmap for each guide map (rcbgGuide) */
    SaveMenu menu;
    SaveCommandPanel commandPanel;
    SaveParty party;
    /* 0x3DCC */ u8 eventFlags[0x80]; /* MsGetSaveEventFlag: read as bytes and as a bitset */
    /* 0x3E4C */ u8 x3E4C[0x80]; /* func_001BF420; zero in all sample saves */
    u16 itemIds[256];
    u8 itemCounts[256];
    SaveBattleHistory history;
    SaveEquipment equipment[200]; /* 0x449C, also addressed as g_SaveEquipment */
    PartySlot slot[18]; /* g_SavePartySlots..g_SaveCommandUse */
    SaveCommandUse commandUse[18]; /* g_SaveCommandUse..g_SaveChrNames */
    SaveCharacterName names[18];
    u32 checksum;
} SaveData;

/* ATEL supplies a 12-bit index. Indices above 511 access later bytes of
 * the same save image, beyond the capture counters in SaveBattleHistory. */
static inline u8 *saveCaptureCounts(SaveData *save)
{
    return (u8 *)save + offsetof(SaveData, history.monsterCaptures);
}

typedef struct SaveSummary {
    u32 sequence;
    u8 slot;
    u8 party[7];
    u8 pad0C[4];
    s32 seconds;
    s32 gil;
    u16 area;
    u16 checksum;
    u8 b1C;
    u8 version;
    u8 alternatePortrait;
    u8 language;
    char name[0x20];
} SaveSummary;

typedef struct SaveFile {
    SaveSummary summary;
    SaveData body;
} SaveFile;

typedef struct McTblGetDir {    /* 0x40-byte directory entry */
    u8 create[8];               /* 0x00 */
    u8 modify[8];               /* 0x08 */
    u32 size;                   /* 0x10 */
    u16 attr;                   /* 0x14 */
    u16 reserve1;               /* 0x16 */
    u32 reserve2;               /* 0x18 */
    u32 pda_apl_no;             /* 0x1C */
    char name[32];                /* 0x20 */
} McTblGetDir;


/* Table of {u16 start, u16 end, u32 pad[2]} ranges after an 8 byte header, stride 0xC. */
/* Binary tables read by MsGetExcelData. Offsets are relative to the file.
 * Each range has fixed-width records followed by its string pool. */
typedef struct ExcelRange {
    u16 firstId;
    u16 lastId;
    u16 stride;
    u16 recordBytes;
    u32 dataOffset;
} ExcelRange;

typedef struct ExcelTable {
    s16 rangeCount;
    u8 pad02[6];
    ExcelRange ranges[0];
} ExcelTable;

typedef union ExcelTextBase {
    sptr address;
    u8 *bytes;
} ExcelTextBase;

/* one movement limit of a camera area (0x20 bytes) */
typedef struct R2Limit {
    u32 type;   /* 0, 2: line (soft / hard), 1: floor, 3: ceiling, 4, 5: ground query */
    float d;
    float len;
    float k;
    float nx;
    float nz;
    float x;    /* also lower bound for types 1 and 3 */
    float z;    /* also upper bound for types 1 and 3 */
} R2Limit;

typedef union V2Vec4 { u_long128 q; float f[4]; Vec4 vec; } V2Vec4;

/* 0x130-byte area block, four of them in each MsCameraTrack at 0xC0 */
typedef struct MsCameraArea {
    s8 polar;
    s8 polarAfterLimits;
    u8 mode;
    u8 focusFlags;
    u8 nlim;
    u8 limitsDisabled;
    s8 captureYaw;
    s8 fadeSkipMask; /* three components, then roll and screen depth */
    ScriptSpline *obj;
    u16 actorIds[2]; /* 0xFFFF means no actor */
    s16 targetIds[2];
    s32 targetBits[2];
    u8 splineFlags;
    u8 initNearest;
    u8 nearestMode;
    u8 pad_1F;
    float splineDistanceScale;
    float nearestT;
    u8 pad_28[8];
    float point[4];              /* point, or offset from the actors */
    float polarPoint[4];         /* yaw, pitch, radius */
    struct { float yawOffset, pitchDivisor, radiusDivisor, heightScale; } aim;
    float distanceFactor, savedYaw;
    float splineT, splineStep;
    V2Vec4 smoothing;            /* divisors of the step per frame; the last one is for the roll */
    float savedPoint[4];         /* last point, for MsCameraReset */
    R2Limit lim[5];
} MsCameraArea;

/* 0x10-byte timed transition (MsCameraSetMoveFrame / MsCameraSetMoveAcc) */
typedef struct R2Fade {
    s16 mode;
    u8 pad2[2];
    s16 startDivisor; /* start speed = distance / this */
    s16 t0, t1, t2;
    s16 total;
    s16 time;
} R2Fade;

typedef struct {
    u8 mode;
    u8 rnd;
    u16 amp;
    s16 timer;
    s16 total;
    float prev;
#ifndef FFX_BTL_LEGACY
    /* Only mode 9 needs the extra simulation state. */
    float startVelocity;
    float pos;
    float vel;
    float acc;
    float startAcceleration;
    u8 steps;
    u8 decay;
    s16 variation;
#endif
} MsShakeParam;

typedef struct MsCameraTrack { /* 0x5E0 per endpoint in early and US builds, 0x620 in PAL */
    s8 endpoint;
    s8 polarFade;
    s8 smoothing;
    s8 useDirection;
    s8 yawIsAngle, pitchIsAngle; /* fade the short way round */
    u8 pad6[2];
    float maxSpeed;
    float acceleration;
    float viewPoint[4];          /* point with shake and scale, used for the matrix */
    float point[4];
    float otherPoint[3];         /* goal of the other end */
    u8 pad3C[4];
    float velocity[4];           /* only with useDirection */
    float goal[4];
    float goalPolar[3];          /* yaw, pitch, radius around the origin */
    float otherHeightOffset;     /* added to the height of the other end */
    float fadeStart[4];
    float fadeStartPolar[3];
    float *origin;               /* goal of the other end */
    float shakeOffset[3];
    u8 pad9C[4];
    float shakePhase[3];
    u8 padAC[4];
    float shakeStep[3];
    u8 padBC[4];
    MsCameraArea area[4];
    R2Fade fade[3];
    MsShakeParam shake[3];
#ifdef FFX_BTL_LEGACY
    u8 pad5D4[0x5E0 - 0x5D4];
#else
    u8 pad61C[0x620 - 0x61C];
#endif
} MsCameraTrack;

/* Each status effect table ends with an all-zero record. */
typedef struct BattleStatusEffect {
    u8 effectId; /* 0xFF skips slot assignment */
    u8 alternateId;
    u8 slot;
    u8 flags;
} BattleStatusEffect;

typedef struct SummonEffect {
    u16 magicEffect;
    u8 lowerMusic;
    u8 pad03;
} SummonEffect;

typedef struct SummonEffects {
    SummonEffect first;
    SummonEffect repeat;
    SummonEffect dismiss;
    SummonEffect death;
} SummonEffects;

/* The summon lookup uses the timed-status symbol plus actorId * 16.
 * IDs 8..17 begin at 0x31FAD0, after both terminated status tables. */
typedef struct BattleEffectTables {
    BattleStatusEffect timed[BTL_TIMED_COUNT + 1];
    BattleStatusEffect permanent[16 + 1]; /* also exported as g_StatusTable2 */
    u8 pad7C[4];
    SummonEffects summons[10];
} BattleEffectTables;

typedef struct BattleDamagePercent {
    u8 physicalBoost;
    u8 magicBoost;
    u8 physicalReduction;
    u8 magicReduction;
} BattleDamagePercent;

/* MsGetEffID packs the low 12 bits of the serial into the high halfword. */
typedef struct BattleEffectKey {
    u8 actorId;
    u8 kind;
    u16 serial;
} BattleEffectKey;

typedef union BattleEffectWord {
    BattleEffectKey key;
    u32 value;
} BattleEffectWord;

/* PAL group 13, table 11. Row zero corresponds to agility 1. */
typedef struct BattleCtbEntry {
    u8 baseCount;
    u8 initialVariance;
} BattleCtbEntry;

/* Tables 25 and 26. The kind selects gil, item, equipment or key item. */
typedef struct FieldReward {
    u8 kind;
    u8 quantity;
    u16 id;
} FieldReward;

typedef struct FieldEquipment {
    u8 flags;
    u8 owner;
    u8 kind;
    u8 pad03;
    u8 damageFormula;
    u8 attackPower;
    u8 critBonus;
    u8 slots;
    u16 abilities[4];
} FieldEquipment;

/* Table 27 stores one pair of names for each of the seven weapon owners. */
typedef struct WeaponNameEntry {
    BattleTextOffset primary[7];
    BattleTextOffset alternate[7];
    u16 nameId[7];
    u16 pad46;
} WeaponNameEntry;

/* Table 32 is indexed by the larger item ID, then the smaller one. */
typedef struct MixCommandRow {
    u16 commandIds[112];
} MixCommandRow;

typedef struct MsAtelRegistry {
    s32 count;
    void *actorWork;
    s32 actorBytes;
    void *localWork;
    s32 localBytes;
    ScrBlobQ *scripts[8];
    s32 scriptFlags[8];
} MsAtelRegistry;


typedef struct MsCameraSlot {
    int id;
    s8 disabled;
    s8 suspended; /* set by MsDebugCameraSleep */
    s8 priorityOffset;
    u8 pad7;
} MsCameraSlot;

typedef struct MsCameraState {
    V2Vec4 up;
    float scaleCenter[4];
    float scale[4];
    MsCameraTrack rec[2]; /* look-at point and eye */
    MsCameraSlot slot[4];
    u8 padC90;
    s8 pending;
    s8 scaleEnabled;
    s8 rollIsAngle;
    s8 lastSlot;
    u8 padC95[3];
    float roll;
    float goalRoll;
    float fadeStartRoll;
    float screenDepth;
    float goalScreenDepth;
    float fadeStartScreenDepth;
    int focusSet;
    int focusOn;
    int focusRange[2]; /* near, far */
    struct MsCameraSlotParams {
        float roll, f4, screenDepth;
        u8 padC[4];
        int focusOn;
        int focusRange[2];
        float savedRoll, savedScreenDepth; /* for MsCameraReset */
        u8 pad24[0xC];
    } slotParams[4];
    R2Fade viewFade[2]; /* roll, screen depth */
} MsCameraState;




typedef struct MsScreen {
    float minZ, maxZ, nearPlane, farPlane;
    float scaleX, scaleY, depthScale, screenDepth;
    float originX, originY, depthOffset;
    u8 pad2C[4];
    float shakeOffset[2];
    float width, height;
    float current[2][4];
    float offset[2][4];
    float base[2][4];
    float target[2][4];
    u8 active, camera;
    u8 moveMode[2];
    s32 drawTarget;
    u8 padC8[8];
    s32 focusOn, focusNear, focusFar;
    R2Fade fade[2][4];
    float shakePhase[2];
    float shakeStep[2];
    MsShakeParam shake[2];
    u8 shakePadding[12];
} MsScreen; /* 0x190 or 0x1C0 bytes, three entries before ms_screen_now */

#endif /* FFX_TYPES_SAVE_H */
