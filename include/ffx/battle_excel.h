#ifndef FFX_Q4_H
#define FFX_Q4_H

#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* q4 area: globals and records first seen in chunks c_1A8850..c_1EC020 */
extern u8 g_MsVectorBuildDateString[];
extern s32 g_BtlComBufCount;
extern u8 g_BtlMoveTarget[];
extern s32 ZanmatoSep;
extern s32 g_KernelImportantSize;
extern ExcelTable *g_KernelImportant; /* important-item text table (MsImportantRead) */
extern s32 g_WeaponNameTableSize;
extern ExcelTable *g_WeaponNameTable; /* weapon-name text table (MsWeaponNameRead) */
extern s32 g_SepTransCount;
extern s32 g_BtlMemCheck;
/* Address of the reserved block. An integer in the original: MsMemCheckSum matches only with a signed integer (12 off with any
   pointer type or u32, 19 as a struct or an array with g_BtlMemCheck). */
extern sptr g_BtlMemCheckBuf;
extern void *g_BtlRegMotion;
extern s8 g_BtlRegMotionFlag;
extern s8 g_BtlBattleType;
extern u8 g_BtlCheckPartyPos;
extern u8 g_BtlScriptListCount;
extern u8 g_BtlScriptListIndex;

extern s32 g_BtlMoveSplineCounts[];
extern float g_BtlEffectCameraFloats[];
extern s32 g_BtlEffectCameraWords[];
extern BattleReelEntry g_BtlReelEntries[4];
extern u16 g_BtlRandFixed;
extern float g_MsBtlCenterScale;

void TOBtlSetStatusWinDisp(s8);
void MsRegMotionDispose(void);
int MsGetVoiceEventFlag(void);

typedef struct BattleExcelFile {
    s8 loading;
    u8 pad1[3];
    s32 size;
    ExcelTable *data;
} BattleExcelFile;
extern BattleExcelFile g_BtlMenuText[17];
extern struct BattleNumberEvent *g_BtlNumbers;
/* Playing 3D sound effect (MsSEP3Dregist). MsSEP3Dprocess follows its source and frees it when the sound has ended. */
typedef struct Sep3dNode {
    u8 used;
    u8 posMode;     /* mode of MsSEP3DPos if the sound follows the character, else 0 */
    u8 chrId;
    u8 delay;       /* calls of MsSEP3Dprocess to skip before the first check */
    s16 fadeFrames; /* length of the fade-out, 0 for none */
    s16 fadeLeft;
    s32 key;        /* sound handle */
    struct Sep3dNode *next;
    float pos[4];
} Sep3dNode;
extern Sep3dNode *g_Sep3dList;
extern Sep3dNode g_MsSEP3DNodeTable[16];


typedef struct BattleSoundTransfer {
    void *data;
    int size;
    union {
        struct {
            u8 wave;
            u8 owner;
            u8 state;
            u8 padB;
        } fields;
        u32 flags;
    } status;
} BattleSoundTransfer;

extern BattleSoundTransfer g_SepTransQueue[16];
int MsSEPtransProcess(void);
extern s32 g_SepTransHead;
extern u16 g_BtlScriptList[];
u32 MsChrSeGet(u32 id, int b);
int MsResetAvoidFlag(int a, int b);
int MsActionRequest(int id, int b, int c, int d, int e, BattleCommand *command);
int MsCheckSummon(int id, BtlChr *chr, int mode, BattleCommand *command);
void TkChPatchM160(Chr *chr, int v);
int MsDetachWeapon(int a, int b);
void MsSelectRandomFormation(int partyCount);
typedef struct MagicEffectOverride {
    u16 commandId;
    u16 magicEffect[2];
} MagicEffectOverride;
extern MagicEffectOverride g_BtlComBufEntries[8];
extern SphereGridBonuses g_BtlAbilityMap[];
extern s16 g_SaveMenuOptionsHigh;
void MsSetRamChr(int a, int b);
int MsGetBasicDivide(int a, int b, int c);
void MsRelife(int a, BtlChr *chr, int on);
void MsAttachWeaponData(int a);
int MsBtlReadWeapon(void);
extern s32 g_MsRndSeedClock;
extern ExcelTable *g_MsFieldItemTable0;
extern ExcelTable *g_MsFieldItemTable1;
int MsRandCheck(int a, int b);
int MsSetChrEffect(int a, int b, int c, int d, int e);
typedef struct MsAtelCandidate {
    s16 controller;
    s16 source;
    s16 tag;
    s16 index;
} MsAtelCandidate;
extern MsAtelCandidate g_MsAtelRequestCandidates[16];
int MsSetChrWeak(int a, int b);
s32 MsCameraGet(s32 a, s32 b, s32 c);
void Ch_SetPos(Chr *chr, float x, float z);
void op_et_bindeff_off_signal(Chr *chr);
int op_et_eff(struct Oef2Hdr *effect, int table, int entry, int effectKey);
void Ch_SetPos3(Chr *chr, float x, float y, float z);
BtlChr *MsGetWeaponSpecial(int kind, int flag);
extern float g_BtlGround;
int MsSetChrSpecular(int id, float f, int b);
int MsLimitTidusLearn(int id);
void MsSetChrHeight(int id);
float MsGetChrHeight(int id);
float MsGetChrWidth(int id);
float MsGetChrCamWidth(int id);
float MsGetChrCamHeight(int id);
float MsGetChrBtlPosHeight2(int id);

/* Data used by the newly recovered script/debug helpers. */
extern char g_MsWeaponNameMemLabel[];

#endif
