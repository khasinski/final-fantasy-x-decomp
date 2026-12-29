#ifndef FFX_V3_H
#define FFX_V3_H

/* Declarations added by worker v3 (chunks listed under "v3" in config/ws_assign8.json). */
#include "ffx/types.h"
#include "ffx/battle_excel.h"

extern char g_MsScriptAllocMemLabel[]; /* source file name string passed to user_malloc */

extern s8 g_BtlSpCameraOn;
/* Work of MsBattleSpecial. The members described here take 0x868 bytes, MsBattleSpecialInit allocates 0x870. */
typedef struct BattleSpecialWork {
    float chrMatrix[31][16];
    float seaMatrix[16];
    float seaAngle[4]; /* also the rotation of the characters (MsSpecialChrMatrix) */
    Vec4 *up;
    union {
        struct {
            struct { float yaw[3], roll; } target, current;
        } pair;
        s32 words[8];
    } rotation;
    float yawDrift;
    float rollVelocity;
    float previousRollVelocity;
    float previousAngle;
    float height; /* MsTransSpPos moves positions by it */
    float bobPhase;
    float shakePhase;
    s32 previousHeadingStep;
    s32 rollReversed;
    s32 shakeDelay;
    s32 shakeFramesLeft;
    s32 shakeDuration;
    float object2Pitch;
} BattleSpecialWork;
extern BattleSpecialWork *g_BtlSpecialMem;
void MsTransSpPos(int a, float *pos);
void MsSetNormalUpVector(Vec4 *p);
void op_et_encount_effect_on(int a, u32 b);
void MsScreenResetShake(int a);

extern char g_MsEtEffectIdErrMsg[];
void MsBattleError(char *name);

extern char g_MsResetWeaponFmt[];
void MsSetRamChrParam(int id);
int MsSetWeaponEffectAttribute(int id, BtlChr *c);


/* MsNumberRegist queues one event per digit or message glyph. */
typedef struct BattleNumberEvent {
    s8 flags; /* zero when free, bit 7 selects the clamped position */
    s8 color;
    s8 character;
    s8 index;
    s8 glyph;
    s8 delay;
    s8 age;
    s8 lifetime;
    s16 offsetX;
    s16 offsetY;
    u8 width;
    u8 height;
    u8 padE[2];
    struct BattleNumberEvent *next;
} BattleNumberEvent;

int MsCalcDamageCommand(BtlChr *src, BtlChr *dst, const BattleActionData *cmd, int d, int e, int f, int g, int h, int *out_def, int *out_mdef, int k);
extern char g_MsMemReserveLabel[];
extern char g_MsMemOverErrMsg[];

int MsInsertBtlCommand(BattleCommand *e, int a, int b, int c);
extern s8 g_BtlKeepFps;
void MsEffectCameraEnd(int flag);

int MsGetFileSize(int a, int b, int c);
extern char g_MsImportantTextMemLabel[];
extern u8 g_BtlShoutStreams[8][8];
void SndStartShoutStream(int a, int b, int c);

void MsSortCommandList(u16 *src, u16 *dst, int n);
extern char g_MsEtEffectTexMemLabel[];

extern char g_MsMotionTerminateFmt[];
int MsGetCommandTarget(int id, int v, int flag, int d);
int MsInsertInputCue(int id, int a, int b, int c, int d, int e);
int MsInsertCommandCue(int id, BattleCommand *e, int n, int a, int b, int c, int d);

extern SaveEquipment g_BtlGetDataEquipment[8];
extern SaveEquipment g_BtlGetDataMesEquipment[8];
extern s32 g_MsEventEffectCounter;
int MsSetChrPos(int id, float *pos);

extern char g_MsEtEffectMemOverErrMsg[];
extern char g_MsEtEffectDataMemLabel[];
void op_et_battle_init(struct Oef2Hdr *effect);
int MsExchangeChr(int a, int b, int c, int d);
extern s8 g_BtlLimitFade;
int MsEffectLimitStart(int a, int b);

extern s8 g_BtlNoHeadTarget;

int MsCheckWrongStatus(BattleActionData *act);

int MsGetNextCTB(BtlChr *c, int a, int b, int d);
extern char g_MsMenuTextMemLabel[];
void MsMenuReadTextDone(CdReadRequest *req);

void MsSetCommandUse(int id, int a, int b);
void MsEffectEnd(BtlChr *c, int a, int b, int d);
void MsEffectCameraCall(int arg, int b);
extern u8 *g_BtlFileText;

extern s8 g_BtlNoChrEffectResource;

#endif
