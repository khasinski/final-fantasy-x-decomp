#ifndef FFX_V3_H
#define FFX_V3_H

/* Declarations added by worker v3 (chunks listed under "v3" in config/ws_assign8.json). */
#include "ffx/types.h"
#include "ffx/battle_excel.h"

extern char D_0056FBA8[]; /* source file name string passed to user_malloc */

extern s8 D_0031941C;
typedef struct Blk662D28 { /* DEBT(NAME): 0x870-byte block allocated by c_1D9F08 (matrix at 0x7C0) */
    float chrMatrix[31][16];
    float mat7C0[16];
    float f800;
    float f804;
    float f808;
    float f80C;
    Vec4 *up;
    union {
        struct {
            struct { float yaw[3], roll; } target, current;
        } pair;
        s32 words[8];
    } rotation;
    float f834;
    float f838;
    float f83C;
    float f840;
    float f844;
    float f848;
    float f84C;
    s32 f850;
    s32 f854;
    s32 f858;
    s32 f85C;
    s32 f860;
    float f864;
} Blk662D28;
extern Blk662D28 *g_BtlSpecialMem;
void MsTransSpPos(int a, float *pos);
void MsSetNormalUpVector(Vec4 *p);
void op_et_encount_effect_on(int a, u32 b);
void MsScreenResetShake(int a);

extern char D_0056E950[];
void MsBattleError(char *name);

int func_002EF240(char *fmt, ...);
extern char D_0056FB50[];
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
extern char D_0056F7F8[];
extern char D_0056F800[];

int MsInsertBtlCommand(BattleCommand *e, int a, int b, int c);
extern s8 g_BtlKeepFps;
void MsEffectCameraEnd(int flag);

int MsEffectResetMotionDisable(BtlChr *c);
int MsGetFileSize(int a, int b, int c);
extern char D_0056F7D0[];
extern u8 g_BtlShoutStreams[8][8];
void SndStartShoutStream(int a, int b, int c);

void MsSortCommandList(u16 *src, u16 *dst, int n);
extern char D_0056E958[];

extern char D_0056FBB0[];
int MsGetCommandTarget(int id, int v, int flag, int d);
int MsInsertInputCue(int id, int a, int b, int c, int d, int e);
int MsInsertCommandCue(int id, BattleCommand *e, int n, int a, int b, int c, int d);

extern SaveEquipment D_0031FCEE[8];
extern SaveEquipment D_0031FE9E[8];
extern s32 g_MsEventEffectCounter;
int MsSetChrPos(int id, float *pos);

extern char D_0056E960[];
extern char D_0056E970[];
void op_et_battle_init(struct Oef2Hdr *h);
int MsExchangeChr(int a, int b, int c, int d);
extern s8 g_BtlLimitFade;
int MsEffectLimitStart(int a, int b);

extern s8 g_BtlNoHeadTarget;

int MsCheckWrongStatus(BattleActionData *act);

int MsGetNextCTB(BtlChr *c, int a, int b, int d);
extern char D_0056F710[];
void MsMenuReadTextDone(CdReadRequest *req);

void MsSetCommandUse(int id, int a, int b);
void MsEffectEnd(BtlChr *c, int a, int b, int d);
void MsEffectCameraCall(int arg, int b);
extern u8 *g_BtlFileText;

extern s8 g_BtlNoChrEffectResource;

#endif
