#ifndef FFX_U2_H
#define FFX_U2_H

/* Declarations added by worker u2 (chunks listed under "u2" in config/ws_assign7.json). */

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* c_1A2D58 */
int MsGetChrDir(int id, float *out);
float rcefAngleWrap(float a);
float acosf(float a); /* newlib libm acosf wrapper (wf_acos.c, name "acosf") */

/* c_1A65E0 */
int MsCameraFindTopSlot(int id);

/* c_1E08F0 */
int MsSystemMessageOpen(int a);

/* c_1C7090 */
int MsThreatProcess(int id, BtlChr *c);

/* c_1E1930 */
extern char g_MsRegMotionMemLabel[]; /* source file name string passed to user_malloc */
void Ch_RegMotionEntryCache(void *h);
void Ch_RegMotionSetup(void *data);
void MsRegMotionReadDone(CdReadRequest *req);

/* c_1E5EF8, c_1C3578, c_1DC060 */
int MsDeathEffectStart(int id, int kind);
int MsGetRndChr(int id, int b);
int MsGetCommandUse(int id, int k);
extern s8 g_BtlDebugAlwaysCrit; /* also in s4.h */
extern s8 g_BtlDebugNoCost; /* also in s4.h */
extern s8 g_BtlDebugFreeMp; /* also in s4.h */

/* c_1B8BC8, c_1DF4E8, c_1E08F0 */
int MsChrUnableToAct(int n);
/* MsAtelRequestExe uses the controller to select a scene bank, monster or camera request table. */
enum BattleScriptController {
    BTL_SCRIPT_SCENE = 2,
    BTL_SCRIPT_MONSTER = 3,
    BTL_SCRIPT_CAMERA = 4
};
void MsAtelRequestAdd(int controller, int source, int tag, int index);
int MsAtelRequestExe(int controller, int source, int tag, int flags, Actor *caller, int *sameActor);
void MsClearBodyHitBits(s32 h);

/* c_1B0528, c_1E2968 */
int MsBtlReadCueRegistWeapon(int p);
void MsBtlReadCueRegist(int a, int b, int c, int d, int e);
void TOBtlInitTidusLimitWindow(void);
void TOBtlOpenTidusLimitWindow(int kind);
void TOBtlInitAuronLimitWindow(void);
void TOBtlOpenAuronLimitWindow(int kind);
void TOBtlInitLuluLimitWindow(void);
void TOBtlOpenLuluLimitWindow(int commandId);

/* c_1E8F58, c_1E9F68 */
int MsSetChrTarget(int id, int mask);

/* c_1DAF08 */
int MsDamageCheckDeath(int a, int b, int c, int d);
void MsSubHP(int a, BtlChr *c, int n, int x, int y, int flags, int z);

/* c_1CB4E0: debug overlay format strings */
extern char g_MsDebugStatusPhaseFmt[];
extern char g_MsDebugStatusSoundFmt[];
extern char g_MsDebugStatusVsFmt[];
extern char g_MsDebugStatusYoujinbouFmt[];
extern char g_MsDebugStatusMotionFmt[];
extern char g_MsDebugStatusEventFmt[];
extern char g_MsDebugStatusEffectStateFmt[];
extern char g_MsDebugStatusChrFlagsFmt[];
extern char g_MsDebugStatusReadFmt[];
extern char g_MsDebugStatusCounterFmt[];
int MsSEPtransCheckWave(void);
int MsGetEndBattleStatus(int a);
int SndSqsIopSoundErrorStatus(void);
int MsGetSummonEnergy(int a);
int MsCheckChrMotionAll(int a);

/* c_1CD748, c_1D1DF8 */
int MsAtelRequestCancel(int a, int b, int c);
void MsMoveChrOne(int id);

void Ch_NeckSetTarget(Chr *chr, Chr *target);

/* MsGetChrAbilityMap fills the first ten values. The remaining four
 * correspond to the damage modifiers in the auto-ability percentage table. */
typedef union PartyStatBlock {
    struct {
        s32 stats[8];
        s32 maxHp;
        s32 maxMp;
        s32 physicalBoost;
        s32 magicBoost;
        s32 physicalReduction;
        s32 magicReduction;
    } fields;
    s32 values[14];
} PartyStatBlock;

/* c_1DD2D0 */
extern s32 g_MsFieldItemTable0Size; /* sizes and buffers of two resident files loaded by MsFieldItemRead */
extern s32 g_MsFieldItemTable1Size;
extern char g_MsFieldItemMemLabel[];
extern char g_MsFieldItemWeaponMemLabel[];

/* c_1E9F68, c_1BE1F8 */
extern char g_MsDirectCommandFmt[];
extern s8 g_BtlAutoOff; /* also in s4.h */
void MsReturnParty(void);

/* c_1E08F0 */
int Ch_ModelPurgePacket(Chr *c, int a);

/* c_1C7090, c_1D1DF8 */
int MsOrderKey(int id);
int MsCheckChrTouch(int id, BtlChr *c);
void msSetChrWeight(Chr **p, float v);

/* c_1E4E08 */
u8 *MsGetTargetList(int id, int *n);
int MsGetChrLinkSet(int id, int mask);

/* c_1CE790, c_1E1930, c_1C7090 */
void MsStatusEffect(int id, BtlChr *c, BattleStatusEffect *e, int on, s32 *w);
int MsGetColorStatus(int id);
void op_et_astatus_effect_change(Chr *chr, int v);

/* c_1B0528 */
extern char g_MsReadWeaponMemLabel[];
void MsCDreadWeaponDone(CdReadRequest *req);
void *MsGetReelEntry(u32 i);

/* c_1BF2B8, c_1CB4E0 */
u16 *MsSaveItemTypeBuffer(int *n);
#ifdef FFX_BTL_LEGACY
int MsGetCursorTarget(int id, int kind, BattleActionData *t, int arg);
#else
int MsGetCursorTarget(int id, int kind, BattleActionData *t, int k, int arg);
#endif
int MsGetRandomGroupTarget(int r);


#endif
