#ifndef FFX_R3_H
#define FFX_R3_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* r3 area: globals/prototypes first needed by chunks c_1BB140..c_1ED130 */
extern u8 g_SaveOutParty[];
extern u16 g_SaveItemIds[]; /* 0x70 item type ids (MsSaveItemTypeBuffer) */
extern u8 g_SaveItemCounts[];
int Battle_ScriptPlayMotion(Actor *a, void *u, ScriptCtx *c, int flag);
BtlChr *Atel_BtlMoveTargetDist(Actor *a, void *b, ScriptCtx *c, float f);
extern s32 D_00662EE8;
extern s8 g_BtlDebugNoDamageMonster;
extern s8 g_BtlDebugNoDamageParty;
void Ch_RegMotionDispose(void);

/* MsNumberRegist displays a value or one of the three hit messages. */
enum {
    BTL_NUMBER_HP,
    BTL_NUMBER_MP,
    BTL_NUMBER_CTB,
    BTL_NUMBER_MISS,
    BTL_NUMBER_BLOCK,
    BTL_NUMBER_OVERKILL
};
/* The battle exit check waits for both classes. Only the first delays damage completion. */
enum {
    BTL_NUMBER_WAIT_DAMAGE = 1,
    BTL_NUMBER_WAIT_END = 2,
    BTL_NUMBER_NO_WAIT = 3,
    BTL_NUMBER_WAIT_MASK = 0x7F,
    BTL_NUMBER_CLAMP = 0x80
};
int MsNumberRegist(int chr, int kind, int value, int pairedValue, int unused, int effectFlags, int displayFlags);
extern BattleCommand g_MsActionRequestCommand;
extern s32 g_MsActionRequestSlot;
extern s32 g_MsActionRequestForceInsert;
extern struct BattleNumberEvent *g_BtlNumberList;
extern struct BattleNumberEvent **g_BtlNumberTail;
extern char g_MsNumberMemLabel[];
extern u8 g_BtlNumberDigits[];
extern char g_MsScriptPrintStarFmt[];
extern char g_MsScriptPrintHashFmt[];
extern SaveCommandUse g_SaveCommandUse[18];
extern char g_MsBtlExeDebugFmt[];
extern char g_MsScriptPrintFloatFmt[];
float MsNearRag(float a, float b);
int MsBattleLabelExe(int a, int b, int c);
void MsSetChrMotionInfo(int id, int a, float f);
int MsGetComInfo(int id, int a, int b);
int MsChrAddExtraCommand(int id, int a, int b, int c);
int MsChrRelifeByMask(Actor *a, int b, int c);
int MsSetCommandScriptTarget(int id, int a, int b);
int MsCheckCommandCueExe(int id);
int MsGetDamageInfo(int a, int b, int *x, int *y, int *z);
int MsChrDelExtraCommand(int id, int a, int b);
int MsSetVoiceCheck(int a, int b, int c, Actor *d, int *e);
int MsSetHeadTarget(int a, int b);
int MsAtelRequestCamera(int a, int b, int c, int d, int e, int f, Actor *g, int *h);
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
void yiAssert(int cont, char *file, char *fmt, ...);
extern char g_MsEventEffectSyncAssertName[];
extern char g_MsEventEffectIdFmt[];
void MsEventEffectProcess(void);
int MsPauseChrEffect(int a, int b);
void TOBtlCloseSignWindow(void);
float MsGetMoveTargetDist(int id, int v, int flag);
int MsSetChrDirF(int id, float v);
extern s8 g_BtlDebugFull;
extern s8 g_MsTurnActor;
extern s8 g_MsDyingChr;
extern s8 g_BtlReflected;
void MsAutoInsertAbility(int a, int b, int c, int d, int e);
void MsUseChrMpLimit(int id);

extern s8 g_BtlInputCueCount;
extern s8 g_BtlCommandCueCount;
int MsDeleteCommandCue(int a, int b, int c);
int MsDeleteInputCue(int a, int b, int c, int d);
void MsMoveSplineRegist(u32 idx, int chr_id, int mode, const float *pos);
struct Chr;
void op_et_prayeff_send_read_through(int key);
int MsSystemMessageCheck(void);
u32 MsChrSePlay2(int id, int b);
u32 MsRegSEplay2(int id, u32 v);
int MsSoundStreamPlay(int a, int b);
int MsAutoCommandStatusCheck(BtlChr *c, int b, int d, int e);
extern u8 g_BtlPartySaved[7];
void MsBtlChrFree(int id, int v);
int MsGetChrInfo(int a, int b, int c, void *d);
void Ch_NeckSetRot(Chr *chr, float a, float b);
/* Both queues of GameState (ent8 and commandQueue). BtlChr.fAA4 is an index of inputs. */
typedef struct BattleCueQueues {
    GsEnt8 inputs[62];
    BattleCommandQueue commands;
} BattleCueQueues;
extern BattleCueQueues g_BtlInputCue;
int MsMessageCueRegist(int op, int subject, int detail, int skipBelow, int duration);
int MsActChangeCommand(int id, int a, int b);
float MsGetChrGround(int id);
float MsPointLen2D(float *a, float *b);
float MsPointLen(float *a, float *b);
int MsSetCommonEffect8(int id, int a, int b);
int MsSetCommonEffect7(int id, int a, int b);
void MsSetTargetDir(int a, int b);
extern char g_MsBtlOffInitFmt[];
extern char g_MsBtlOff2InitFmt[];
int MsSetChrTransparentVisible(int id, float f1, float f2, int a, int b);
int MsEffectSignal(int id, int a, int b);
int MsAtelRequestSystem(int a, int b, Actor *act, int *out);
int ms_motion_trans(BtlChr *c, int v);
int MsActCommandAdd(int id, int a, int b, int c, int d);
int MsActTargetSearch(int a, int b, int c, int d, int e, int f, int g, int *out);
float MsGetChrTargetDist(int id, int v);
extern char g_MsUseCommandDebugFmt[];
int MsCheckUseCommand(int id, BattleActionData *t, int v);
void MsMoveSpline(int a, int b, int c, float f, int d);
extern s8 g_BtlDebugTrace;
extern char g_MsScriptCallFmt[];
extern char g_MsSetCommandFmt[];
int MsRegistCommandCue(int id, BattleCommand *p, int a, int b, int c);
int MsSearchScriptTarget(int id, int a, int b, int c, int d, int e);
int MsCameraFree(int h);
/* Paths collected by MsMoveSplineRegist and started by MsMoveSpline. */
extern SplineBuffer g_BtlMoveSplineData[3];

void MsEffectReflect(int id, BtlChr *chr);

void MsProvOff(int id);

#endif
