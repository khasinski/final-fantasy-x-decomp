#ifndef FFX_TYPES_BATTLE_SCENE_H
#define FFX_TYPES_BATTLE_SCENE_H

/* ======== types from the 0x1D1DF8-0x1F9938 battle actor helpers and event-script opcodes (w5) ======== */

/* Chunks c_1D1DF8..c_1F9938 (0x1D1DF8-0x1F9938): battle/field actor helpers (BtlChr accessors)
   and the event-script opcode handlers (they fetch their argument via AtelPopStackInteger). */

typedef struct GsEnt8 { /* 8-byte entry: id/sub pair */
    u8 id;
    u8 sub;
    u8 f2;
    u8 f3;
    u8 f4;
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

typedef struct BattleMessage {
    u8 op;
    u8 skipBelow;
    u8 duration;
    u8 pad3;
    s32 arg0;
    s32 arg1;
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

typedef union BattleEffectState {
    struct {
        s8 actorId;
        u8 effectId;
        s8 stoneEnabled;
        s8 stoneCount;
        s8 stoneActive;
        s8 stoneMoves;
        u8 randomTargetCount;
        s8 f213F;
    } bytes;
    u64 packed;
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
    u64 packed;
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

/* Game/system work area at D_003172F0 (0x2148 bytes).
   About a hundred named globals between 0x3172F0 and 0x319438 (g_BtlCameraState, g_BtlDebugCameraSleepOn, ...) are
   members of it, and those members have their names.
   DEBT(NAME): the meaning of the members named by letter and offset is unknown. The other names follow the use. */
typedef struct GameState {
    u8 pad0[0x10];
    s8 battlePhase;
    u8 pad11[0x1];
    s8 encountRequest;
    s8 battleResult;
    s8 cameraState;
    s8 systemRequestIsVoice;
    s8 specialKind;
    u8 f17;
    s8 f18;
    u8 f19;
    u8 pad1A[2];
    s32 f1C;
    s32 f20;
    u8 pad24[0x1];
    s8 f25;
    u8 debugPcFileTableSelect;
    s8 encountFade;
    s8 debugNoDamageMonster;
    s8 debugNoDamageParty;
    s8 autoOff;
    s8 forceCtbOne;
    u8 debugCameraSleepOn;
    u8 f2D;
    s8 f2E;
    u8 pad2F;
    s8 noEffectLoad;
    u8 debugFreeMp;
    s8 forceEffectZero;
    s8 f33;
    u8 pad34[0x35 - 0x34];
    s8 debugFull;
    s8 f36, f37, debugNoVariance, debugNoCrit;
    s8 forceHit;
    s8 debugTrace; /* debug print switch (Native_706c_btlSoundEffectNormal) */
    s8 debugNoCost;
    u8 debugAlwaysCrit;
    s8 forceDamage1, forceDamage10000, forceDamage100000;
    s8 forceRareDrop, multiplyAP100, multiplyGil100;
    s8 noOverkill;
    u8 debugLookAll, limitFrozen, noChrEffectResource;
    s8 f48;
    u8 f49;
    s8 f4A;
    u8 mapCircleOn;
    s8 f4C;
    s8 forcePartyHpOne, forceMonsterHpOne;
    s8 f4F;
    s8 loadExtraEquipment;
    u8 pad51;
    s8 menuSkipAll;
    u8 firstAttackSet;
    s8 f54;
    s8 debugEffectScript;
    u8 noHeadTarget;
    s8 f57;
    s8 f58;
    u8 f59;
    u8 f5A;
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
    ExcelTable *p90;
    ExcelTable *p94;
    u16 h98;
    u16 h9A;
    u8 pad9C[0x2];
    u16 h9E;
    u16 hA0;
    u16 hA2; /* sizes of the resident tables (MsBattleInit) */
    u16 hA4;
    u16 hA6;
    u16 hA8;
    u16 hAA;
    u8 padAC[0x2];
    u16 hAE;
    u16 hB0;
    u8 padB2[0xB4 - 0xB2];
    BattleSceneBank sceneBanks[2]; /* 0xB4..0xF3, bank indices checked in MsAtelGetHandler */
    GsTbl *pF4;
    BattleFieldEntry *pF8;
    u8 *encounterData;
    s16 h100;
    s16 h102;
    u8 startedByScript;
    s8 f105;
    u8 encounterRate;
    u8 encountOn;
    float encounterRemainder;
    float encounterDistance;
    float f110;
    float f114;
    float f118;
    float f11C;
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
    u8 reelEntries[4][4]; /* MsGetReelEntry */
    s32 commandGil;
    s32 mimicGil;
    void *effectMemory; /* MsGetEffectMemory */
    s32 effectMemorySize;
    BattleReadCue readCues[32]; /* ring */
    u8 readCueHead;
    u8 readCueCount;
    u8 mainPhaseStarted;
    u8 f1753;
    s32 f1754;
    u8 f1758;
    u8 f1759;
    u8 f175A;
    u8 pendingOverdriveUnlocks;
    s32 w175C[128];
    s32 f195C[8];
    s32 streamStandbyId;
    s32 lastMessage;
    s16 f1984;
    s16 h1986;
    s8 f1988; /* scene indices set by MsBattleLabelExe */
    s8 f1989;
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
    s32 f1FF8;
    s32 f1FFC;
    s32 scriptTargets;
    s32 f2004;
    s32 effectTitle;
    s32 f200C;
    s32 f2010;
    u32 w2014;
    s32 lastMagic2;
    s32 f201C;
    s32 voiceStreamId;
    s32 pendingSystemMessage;
    s32 f2028;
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
    s8 f2101;
    s8 f2102;
    s8 f2103;
    s8 f2104;
    s8 f2105;
    s8 effectWait;
    s8 f2107;
    s8 effectOverlayBusy;
    s8 f2109;
    s8 placeChrsOnRead;
    s8 chrScriptsReady; /* set by Mon_LoadAll when monsters were registered */
    s8 firstAttackMode; /* passed to MsSetFirstCTB */
    s8 f210D;
    s8 retargetDuringCommand;
    u8 f210F;
    u8 commandActor;
    u8 f2111;
    s8 turnActor, dyingChr;
    s8 turnEndActor;
    u8 battleType;
    s8 hasPreviewCommand;
    s8 summonExchanged;
    s8 summoner;
    s8 f2119;
    s8 f211A;
    u8 defeatedMonsters;
    u8 phaseDelay, endDelay;
    u8 musicFadeFrames;
    s8 gameOverPhase;
    BattleEndState ending;
    s8 savedKeepFps;
    u8 keepFps;
    s8 reflected;
    s8 f212B;
    s8 summonCameraOn;
    s8 f212D;
    s8 cameraVisibleChanged;
    s8 escapeRule;
    s8 menuSkipOn;
    s8 f2131;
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
    s8 f2144;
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
