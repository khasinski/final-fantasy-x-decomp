#ifndef FFX_TYPES_BATTLE_SCENE_H
#define FFX_TYPES_BATTLE_SCENE_H

/* ======== types from the 0x1D1DF8-0x1F9938 battle actor helpers and event-script opcodes (w5) ======== */

/* Chunks c_1D1DF8..c_1F9938 (0x1D1DF8-0x1F9938): battle/field actor helpers (BtlChr accessors)
   and the event-script opcode handlers (they fetch their argument via AtelPopStackInteger). */

typedef struct GsEnt8 { /* 8-byte entry: id/sub pair */
    u8 id;
    u8 sub;
    u8 turnInput;
    u8 cueState;
    u8 priority;
    u8 pad5[3];
} GsEnt8;

typedef struct MsSceneHeader {
    int w0;
    int scriptOffset;
    int requestOffset;
    int flagsOffset;
    int dataOffset;
    int messageOffset;
    int transferOffset;
    int alternateMessageOffset;
} MsSceneHeader;

typedef struct BattleSceneConfig {
    s8 flags;
    s8 b1;
    s8 soundBank;
    s8 mode;
    u8 pad4[8];
    u16 monsterIds[8];
} BattleSceneConfig;

typedef struct BattleSceneBank { /* 32-byte record, copied as a whole by MsBtlScriptRecordShift */
    s8 actorCount;
    u8 pad1;
    u16 bufferSize;
    void *handle;
    ScrBlobQ *script;
    u8 *data;
    MsAtelRequestTable *requests;
    BattleTextOffset *messages;
    u8 *transferData;
    BattleSceneConfig *scene;
} BattleSceneBank;

typedef struct GsTbl { s32 w0; s32 off4; s32 off8; } GsTbl;

typedef struct BattleFieldEntry {
    s16 id;
    s16 encounterOffset;
    s16 memberBase;
    u8 name[8];
} BattleFieldEntry;

enum {
    BTL_MSG_COMMAND = 1,
    BTL_MSG_PREEMPTIVE = 2,
    BTL_MSG_AMBUSH = 3,
    BTL_MSG_STOLEN_ITEM = 4,
    BTL_MSG_CAPTURE = 5,
    BTL_MSG_LEARN_COMMAND = 6,
    BTL_MSG_LEARN_MODE = 7,
    BTL_MSG_STOLEN_GIL = 8,
    BTL_MESSAGE_CAPACITY = 4
};

/* Command, theft and capture messages accept a button press once fewer
 * than BTL_MSG_SKIP_BELOW frames remain of their standard duration. */
enum {
    BTL_MSG_SKIP_BELOW = 27,
    BTL_MSG_DURATION = 35
};

typedef struct BattleMessage {
    u8 op;
    u8 skipBelow;
    u8 duration;
    u8 pad3;
#ifdef FFX_BTL_LEGACY
    u16 subject;
    s16 detail;
#else
    s32 subject;
    s32 detail;
#endif
} BattleMessage;

typedef struct BattleMessageQueue {
    s32 drawResult;
    BattleMessage entries[BTL_MESSAGE_CAPACITY];
    u8 count;
    u8 head;
    s8 remaining;
    s8 skipBelow; /* Accept a new button press when remaining drops below this value. */
} BattleMessageQueue;

typedef struct CtbListEntry {
    s8 id; /* -1 for an empty slot */
    u8 pad1;
    u16 value;
} CtbListEntry;

/* Each field stores variable-length groups back to back with no alignment. */
typedef struct BattleEncounterMember {
    u8 sceneId;
    u8 weights; /* default in the low nibble, current in the high nibble */
} BattleEncounterMember;

typedef struct BattleEncounterGroup {
    u8 memberCount;
    u8 idLow, idHigh;
    u8 rate;
    u8 totalWeight;
    BattleEncounterMember members[0];
} BattleEncounterGroup;

typedef struct BattleEncounterTable {
    u8 pad0;
    u8 groupCount;
    BattleEncounterGroup groups[0]; /* Only the first group has a fixed offset. */
} BattleEncounterTable;

/* Queue insertion rejects duplicates and stops at 31 character IDs. */
enum { BATTLE_STONE_CAPACITY = 31, BATTLE_STONE_CONCURRENT = 3 };

/* JP places both eight-byte flag groups on four-byte boundaries. The
   surrounding battle state still needs eight-byte alignment for wide loads. */
typedef union BattleEffectState {
    struct {
        s8 actorId;
        u8 effectId;
        s8 stoneEnabled;
        s8 stoneCount;
        s8 stoneActive;
        s8 stoneMoves;
        u8 randomTargetCount;
        s8 cursorActive;
    } bytes;
#ifdef FFX_TARGET_JP
    u64 packed __attribute__((packed, aligned(4)));
#else
    u64 packed;
#endif
} BattleEffectState;

/* Command dispatch waits for both queued stone effects and stone motions. */
#define BATTLE_STONE_BUSY_MASK ((0xFFULL << 24) | (0xFFULL << 40))

typedef union BattleEndState {
    struct {
        u8 fadeFrames;
        u8 result;
        u8 fanfare;
        u8 waitForEffects;
        u8 gameOver;
        u8 checkPartyPosition;
        s8 partyMoving;
        u8 f2127;
    } bytes;
#ifdef FFX_TARGET_JP
    u64 packed __attribute__((packed, aligned(4)));
#else
    u64 packed;
#endif
} BattleEndState;

/* Either end music path requires an extra transition. */
#define BATTLE_END_MUSIC_MASK ((0xFFULL << 16) | (0xFFULL << 32))

/* The summon window reports ten entries but fills 31 slots, overlapping
 * the start of the character list. Only one window is built at a time. */
typedef struct BattleSelectionLists {
    union {
        u16 summons[31];
        struct { u16 pad[10]; u16 characters[31]; } party;
    } shared;
    u16 active[31];
    u16 selectable[31];
    u16 inactive[31];
    u16 command;
    u16 monsters[8];
} BattleSelectionLists;

/* MsGetSaveWeaponList filters the equipment table. MsSetItemWindow
 * splits battle items between the Item and Use commands (windows 6 and 17). */
typedef struct BattleInventoryLists {
    u16 equipment[200];
    u16 items[112];
    u16 useItems[112];
} BattleInventoryLists;

/* File read request of a battle character (MsBtlReadCueRegist, MsBtlReadCueManage) */
typedef struct BattleReadCue {
    u8 type;    /* 0 model, 2 motion group, 3 weapon */
    u8 chrId;
    u8 state;   /* 0 waiting, 1 reading, 2 done */
    u8 action;  /* what MsBtlReadCueManage does when it is done */
    u8 ownerId; /* gets the weapon of actions 4 and 5 */
    u8 pad5;
    u16 fileId;
    s32 w8;
} BattleReadCue;

/* Game/system work area at btl (0x2148 bytes).
   About a hundred named globals between 0x3172F0 and 0x319438 (g_BtlCameraState, g_BtlDebugCameraSleepOn, ...) are
   members of it, and those members have their names.
   DEBT(NAME): the meaning of the members named by letter and offset is unknown: f37 is never written, f58, f5B, f151C
   and f151D are only cleared, p6C is only freed, and f2109 is the unexplained first argument of MsBattleExe. The other
   names follow the use; nothing writes keepEncountRequest and forceMiss by name. */
typedef struct GameState {
    /* Set by a script (Native_70a5), used instead of yiGetBattleCenter while mapCenterOn is set. */
#ifdef FFX_TARGET_JP
    float mapCenter[4] __attribute__((aligned(8)));
#else
    float mapCenter[4];
#endif
    s8 battlePhase;
    u8 pad11[0x1];
    s8 encountRequest;
    s8 battleResult;
    s8 cameraState;
    s8 systemRequestIsVoice;
    s8 specialKind;
    u8 specialCameraPaused;
    s8 specialCameraPauseSaved;
    u8 savedSpecialCameraPaused;
    u8 pad1A[2];
    s32 battleSceneFile;
    s32 effectCameraKey;
    u8 pad24[0x1];
    s8 keepEncountRequest; /* MsBattleExeClear leaves the request, so the battle starts again */
    u8 debugPcFileTableSelect;
    s8 encountFade;
    s8 debugNoDamageMonster;
    s8 debugNoDamageParty;
    s8 autoOff;
    s8 forceCtbOne;
    u8 debugCameraSleepOn;
    u8 savedCameraSleepOn;
    s8 cameraRequestsOff;
    u8 pad2F;
    s8 noEffectLoad;
    u8 debugFreeMp;
    s8 forceEffectZero;
    s8 forceEventEffectZero;
    s8 noSummonEffect; /* tested with noEffectLoad in MsInsertChrCommand; nothing sets it by name */
    s8 debugFull;
    s8 noStatusChange, f37, debugNoVariance, debugNoCrit;
    s8 forceHit;
    s8 debugTrace; /* debug print switch (Native_706c_btlSoundEffectNormal) */
    s8 debugNoCost;
    u8 debugAlwaysCrit;
    s8 forceDamage1, forceDamage10000, forceDamage100000;
    s8 forceRareDrop, multiplyAP100, multiplyGil100;
    s8 noOverkill;
    u8 debugLookAll, limitFrozen, noChrEffectResource;
    s8 readDelayOn;
    u8 readDelay;
    s8 noSaveUpdate;
    u8 mapCircleOn;
    s8 holdEffectStart;
    s8 forcePartyHpOne, forceMonsterHpOne;
    s8 forceMiss; /* attacks, status changes and escapes all fail */
    s8 loadExtraEquipment;
    u8 pad51;
    s8 menuSkipAll;
    u8 firstAttackSet;
    s8 cameraPriorityMask;
    s8 debugEffectScript;
    u8 noHeadTarget;
    s8 keepScreenFocus;
    s8 f58;
    u8 weaponReadIndex;
    u8 monsterReadIndex;
    s8 f5B;
    void *commandTable; /* memory handles of the resident tables loaded by Kernel_LoadTables */
    void *monsterCommand1Table;
    void *monsterCommand2Table;
    ExcelTable *playerTable;
    void *p6C;
    void *itemTable;
    ExcelTable *autoAbilityTable;
    ExcelTable *aeonMinimumTable;
    void *ctbBaseTable;
    void *effectFiles;
    void *motionBin;
    void *statusTable;
    struct Oef2Hdr *battleEffect;
    ExcelTable *summonGrowTable;
    ExcelTable *kaizouTable;
    u16 commandTableSize;
    u16 playerTableSize;
    u8 pad9C[0x2];
    u16 itemTableSize;
    u16 autoAbilityTableSize;
    u16 aeonMinimumTableSize; /* sizes of the resident tables (MsBattleInit) */
    u16 ctbBaseTableSize;
    u16 effectFilesSize;
    u16 statusTableSize;
    u16 motionBinSize;
    u8 padAC[0x2];
    u16 summonGrowTableSize;
    u16 kaizouTableSize;
    u8 padB2[0xB4 - 0xB2];
    BattleSceneBank sceneBanks[2]; /* 0xB4..0xF3, bank indices checked in MsAtelGetHandler */
    GsTbl *btlSceneTable;
    BattleFieldEntry *fields;
    u8 *encounterData;
    s16 fieldCount;
    s16 btlSceneTableSize;
    u8 startedByScript;
    s8 encountKind;
    u8 encounterRate;
    u8 encountOn;
    float encounterRemainder;
    float encounterDistance;
    float noEncountChance;
    float noEncountChanceScale;
    float walkAbilityTime;
    float walkAbilityInterval;
    BattleFieldEntry *currentField;
    BattleEncounterTable *encounterTable;
    BattleEncounterGroup *currentEncounter;
    BattleEncounterMember *currentMember;
    CtbListEntry turnOrder[32]; /* 0x130, returned by MsGetCTBlist */
    GsEnt8 ent8[62];
    BattleCommandQueue commandQueue;
    float centerScale;
    float groundHeight;
    s8 f151C, f151D;
    u8 selectedFormation; /* one-based */
    u8 pad151F;
    BattleCommand previewCommand;
    BattleCommand mimicCommand;
    BattleReelEntry reelEntries[4]; /* MsGetReelEntry */
    s32 commandGil;
    s32 mimicGil;
    void *effectMemory; /* MsGetEffectMemory */
    s32 effectMemorySize;
    BattleReadCue readCues[32]; /* ring */
    u8 readCueHead;
    u8 readCueCount;
    u8 mainPhaseStarted;
    u8 commandEndPending;
    s32 encountEffectKey;
    u8 encountEffectSerial;
    u8 commonSoundReady;
    u8 pendingCommonSoundTransfers;
    u8 pendingOverdriveUnlocks;
    s32 commonSepIds[128];
    s32 effectCameras[8];
#ifndef FFX_BTL_LEGACY
    s32 streamStandbyId;
    s32 lastMessage;
#endif
    s16 battleMapNo;
    s16 fieldIndex;
    s8 groupIndex; /* scene indices set by MsBattleLabelExe */
    s8 memberIndex;
    char encounterName[0x1998 - 0x198A];
    BattleSelectionLists selection;
    u8 pad1AB6[0x1C56 - 0x1AB6];
    BattleInventoryLists inventory;
    u8 battleList[31]; /* MsGetBattleList */
    u8 activeParty[7];
    u8 savedParty[7];
    u8 reserves[17];
    u8 savedReserves[17];
    u8 pad1FF5[3];
    s32 requestedTargets;
    s32 facedTargets;
    s32 scriptTargets;
    s32 touchIgnoredChrs;
    s32 effectTitle;
    s32 parsedCommandId;
    s32 lastChrSound;
    u32 lastRegSound;
    s32 lastMagic2;
    s32 readEffectId;
    s32 voiceStreamId;
#ifndef FFX_TARGET_JP
    s32 pendingSystemMessage;
#endif
    s32 nextEffectCount;
    s32 debugFrameCounter;
    s32 framesSinceAction;
    u32 padButtons;
    u32 previousPadButtons;
    s32 stoneStartedMask;
    BattleMessageQueue messages;
    u16 pendingUseItem;
    u16 limitCommand;
    u16 endMusic;
    u16 gameOverEffect;
    s32 stoneQueue[BATTLE_STONE_CAPACITY];
    s8 startReady;
    s8 cursorType;
    s8 underwater;
    s8 regMotionFlag;
    s8 pauseCount;
    s8 titleWindowFrames;
    s8 titleWindowDuration;
    s8 damageNumbersPending;
    s8 endNumbersPending;
    s8 numberCount;
    s8 effectWait;
    s8 effectCameraOn;
    s8 effectOverlayBusy;
    s8 f2109;
    s8 placeChrsOnRead;
    s8 chrScriptsReady; /* set by Mon_LoadAll when monsters were registered */
    s8 firstAttackMode; /* passed to MsSetFirstCTB */
    s8 useDeathPosition;
    s8 retargetDuringCommand;
    u8 latestActor;
    u8 commandActor;
    u8 effectActor;
    s8 turnActor, dyingChr;
    s8 turnEndActor;
    u8 battleType;
    s8 hasPreviewCommand;
    s8 summonExchanged;
    s8 summoner;
    s8 exchangedForSummonId;
    s8 hitMotionActive;
    u8 defeatedMonsters;
    u8 phaseDelay, endDelay;
    u8 musicFadeFrames;
    s8 gameOverPhase;
    BattleEndState ending;
    s8 savedKeepFps;
    u8 keepFps;
    s8 reflected;
    s8 defenseState;
    s8 summonCameraOn;
    s8 mapCenterOn;
    s8 cameraVisibleChanged;
    s8 escapeRule;
    s8 menuSkipOn;
    s8 sep3dBusy;
    s8 sep3dOff;
    s8 summonLimit;
    s8 musicLowered;
    s8 suppressInputCue;
    s8 animaChainOff;
    s8 effectFadeStep;
    BattleEffectState effects;
    s8 chrMotionOutStarted;
    s8 noSummonReturn, counterOn;
    s8 forceActionEndCamera;
    s8 waitPartyDying;
    u8 doublecastActions;
    u8 pendingCameraRequest;
    u8 messageOff;
} GameState;

typedef struct BattleRewards {
    s8 present[18];
    s8 flags12[18];
    s8 participated[18];
    u8 pad36[2];
    s32 currentAP[18];
    s32 nextAP[18];
    s32 valueC8;
    s32 gil;
    s8 itemCount;
    s8 hasKeyItem;
    s8 equipmentCount;
    u8 padD3;
    u16 itemIds[8];
    u8 quantities[8];
    u16 keyItemId;
    u16 equipmentIds[8]; /* Category 7 for battle, 11 for field messages. */
    SaveEquipment equipment[8];
    u8 pad1AE[2];
} BattleRewards;

typedef struct W5OffTbl { u16 count; u16 off[1]; } W5OffTbl;

/* Sphere Grid bonuses accumulated from activated nodes. */
typedef struct SphereGridBonuses {
    s32 hpUnits; /* 50 HP each */
    s32 mpUnits; /* 5 MP each */
    u8 stats[8];
    u16 commandBits[6];
} SphereGridBonuses;


typedef struct W5Msg { u8 pad0[4]; s16 h4; s16 h6; } W5Msg;

#endif /* FFX_TYPES_BATTLE_SCENE_H */
