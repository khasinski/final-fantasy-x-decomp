#ifndef FFX_Q5_H
#define FFX_Q5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

extern MessageInput *D_00669AE0[];

/* Each macro argument keeps the original type while the formatter edits its working copy. */
typedef struct MenuMacroArg {
    s8 baseType;
    s8 type;
    u8 pad02[2];
    s32 value;
} MenuMacroArg;
extern MenuMacroArg *D_0066AB00[][32];

/* Pad state block at D_003238D0 (0x40 bytes). DEBT(NAME): guessed from the h12/h22 accessors. */
typedef struct PadBlock {
    /* 0x00 */ u8 pad00[0x12];
    /* 0x12 */ u16 h12;
    /* 0x14 */ u16 h14;
    /* 0x16 */ u16 h16;
    /* 0x18 */ u8 pad18[6];
    /* 0x1E */ u8 b1E;
    /* 0x1F */ u8 b1F;
    /* 0x20 */ u8 b20;
    /* 0x21 */ u8 b21;
    /* 0x22 */ u16 h22;
    /* 0x24 */ u16 h24;
    /* 0x26 */ u16 h26;
    /* 0x28 */ u8 pad28[0x18];
} PadBlock;
extern PadBlock D_003238D0;

/* Four-entry request queue (c_2203B8): count, halfword args, word args. DEBT(NAME): guessed. */
typedef struct ReqQueue {
    /* 0x00 */ s16 n;
    /* 0x02 */ u8 pad02[2];
    /* 0x04 */ s16 h[4];
    /* 0x0C */ s32 w[4];
} ReqQueue;
extern ReqQueue D_00692C00;
extern ReqQueue D_00692C20;

extern MenuCmd *D_00668740[];
extern MenuSlot *D_0066B508[];

extern s8 D_00319435;

extern u8 D_0056FE60[];

extern u8 D_006632D0[];

extern s32 D_0032363C;

extern u8 D_006673D8[];


extern u8 D_005700B0[];

extern u8 D_005702D0[];

extern u8 *D_003241C0;

extern u8 D_00570358[];

extern s32 D_0068EEDC;

extern s32 D_0068EEE0;

extern s32 D_0068F190;

extern s32 D_0068F194;

extern s32 D_0068F198;

extern u8 *D_0066B590;

extern u8 *D_0066B594;

extern u8 *D_0066B58C;

extern u8 *D_0066B588;

extern u8 *D_0066B598;

extern u8 D_0066B5A0[];

extern u8 D_0066BDA0[];

extern u8 D_00670DA0[];

extern s32 D_003238B4;

extern u8 D_00570A48[];

extern s8 D_00323958;

extern s16 D_003249A8;

extern s8 D_003249AA;

typedef struct InfoWinParam {
    s16 character;
    s16 framesLeft;
    s16 statusIndex, statusCount;
    u16 statusText[38];
    s16 hp, maxHp;
} InfoWinParam;

typedef struct LibraState {
    s16 phase;
    InfoWinParam info;
} LibraState;

extern InfoWinParam D_00692508;
extern LibraState D_006925C0;




extern s8 D_006928A0;

extern u16 D_003238E2;

extern u16 D_003238E4;

extern u16 D_003238E6;

extern u16 D_003238E8;

extern u16 D_003238EA;

extern u16 D_003238EC;

extern s32 D_00693088;

extern s32 D_0032579C;

extern s32 D_003257A0;

extern s32 D_0031FCBC;

extern s32 D_00693848;

extern s32 D_00693854;

extern s32 D_00693858;

extern s32 D_0069385C;

extern s16 D_00693A74;

extern s16 D_00693A76;




void TOSeqDraw(int i, int b);

void TODapsInit(void);

extern float D_0069266C;

extern float D_00692668;

extern s8 D_00690298;

extern s32 D_006932F8;

extern s16 D_00323638;

extern s16 D_0032363A;

extern s32 D_00693AB4;

extern s32 D_003257E8[]; /* 2 entries, [0] is current */

extern s32 D_003257F0[]; /* 2 entries, [0] is current */

extern s32 D_003257F8[]; /* 2 entries, [0] is current */

extern s32 D_00325800[]; /* 2 entries, [0] is current */

extern s32 D_003257E0;

extern s32 D_006632B4;

extern s32 D_006632B8;

extern s32 D_006632BC;

s32 TOGetWordCount(s32 id, u8 *text);
int TOGetWordCountLimit(int id, u8 *text, int limit);
s32 TOTextScrollStepLang(MenuCmd *win);
s32 func_00202B18();

void *TOAdpSetEnvScreenScissor(void *list);

void *TOAdpSetEnvSubFont(void *list);

void *func_001F8800(void *list, int a, int b);

void *TOAddPktMenuIcon(void *list, int a, int b, u8 c);

void *func_001F9938(void *list, int a, int b, int c);

void *func_001F9D50(void *list, int a, int b, int c);

void *TOAddPktBaseMesFontPlain(void *list, void *a, int b, int c);

void *func_001F6F88(void *list, int a, int b, int c, int d);

void *TOAdpValueFontSRight(void *list, int a, int b, int c, int d);

void *TOAdpWindowFrameSheet3F00(void *list, int a, int b, int c, int d);

void *TOAddPktMenuWeaponNameIcon(void *list, int a, int b, int c, int d);

void *TOAddPktMesValue(void *list, int a, int b, int c, int d);

void *TOAdpValueFontLClutRight(void *list, int a, int b, int c, int d);

void *TOAddPktBaseMesFont(void *list, void *a, int b, int c, int d);

void *TOAddPktBaseMesFontL(void *list, int a, void *b, int c, int d);

void *TOAdpShapeDaDb(void *list, int a, int b, int c, int d, int e);

void *TOAdpShapeDaDbIconD7(void *list, int a, int b, int c, int d, int e);

void *TOAdpShapeDaDbIcon10b(void *list, int a, int b, int c, int d, int e);

void *TOAdpShapeDaDbIcon10a(void *list, int a, int b, int c, int d, int e);

void *TOAdpMenuIconWeaponName(void *list, int a, int b, int c, int d);

void *TOAdpMenuIconAbilityName(void *list, int a, int b, int c, int d);

void *TOAdpMenuIconImportantName(void *list, int a, int b, int c, int d);

void *TOAdpMenuIconChrName(void *list, int a, int b, int c, int d);

void *TOAdpValueFontM(void *list, int a, int b, int c, int d);

void *TOAdpValueFontMClutRight(void *list, int a, int b, int c, int d);

void *TOAdpValueFont3d80(void *list, int a, int b, int c, int d);

void *TODrawUIPicture(void *list, int a, int b, int c, int d);

void *TOAddPktMesValueType(void *list, int a, int b, int c, int d, int e);

void *TOAdpValueFontLClutRightType(void *list, int a, int b, int c, int d, int e);

void *TOAddPktBaseMesFontAlpha(void *list, void *a, int b, int c, int d, int e);

void *TOAddPktBaseMesFontLClut(void *list, int a, void *b, int c, int d, int e);

void *TOAddPktMesFont1612Grey(void *list, u8 *a, int b, int c, int d, int e);

void *TOAdpFaceSprite(void *list, int a, int b, int c, int d, int e, int f, int g);

void *func_00200040(void *list, int a, int b, int c, int d, int e, int f, int g);

void *TOAdpMovieImage(void *list, int a, int b, int c, int d, int e);

void *func_001F9B48(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

void *func_001F9200(void *list, int a, int b, int c, int d, int e, int f, u8 g);

void *TOAddPktBaseMesFontLClutAlpha(void *list, int a, void *b, int c, int d, int e, int f);

void *func_001F9960(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

void *TOMkpShapePartIndexXYWHC2(void *list, int a, int b, int c, int d, int e, int f, int g);

extern Task *D_00693360;

extern Task *D_00693AA8;

extern Task *D_00693B78;

extern Task *D_00693C50;

extern Task *D_00693C54;

void TODrawPlainText(u8 *str, int x, int y, u8 a3, u8 a4);

void func_00246CB8(int a, int b, int c);

extern s8 D_003249AC;

extern s16 D_00692500;

extern s32 D_00323640;

extern s8 D_00692C3C;

extern s16 D_00325694;

void SndStartStream(void);

extern s8 D_003249AB;

extern u8 D_00692480[];

extern s16 D_003249B8;

extern Ent8 D_00692928[];

void TOInitWindowCallBack(MenuSlot *s);

s32 TOWinGrowRightEnd();

void *func_001F8418(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

void *TOAdpBarCaps(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

void *func_001F9378(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

void *func_001F9D78(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);

extern MenuShapeBank D_00321328;

extern MenuShapeBank D_00322190;

extern MenuShapeBank D_00323440;

extern char D_00571138[];

extern s8 D_003249AE;

extern char D_00570CC0[];

extern char D_00570FA0[];

int TOSeqCheckTermScene(int a, const char *name);

extern s32 D_00323950;

extern s32 D_00323954;



void TOMenuClearControlPadBuff(void);

extern CmdRec *D_0069384C;

extern Task *D_00693B80;

extern char D_00571BB0[];

extern Task *D_00693B84;

typedef struct Slot16 {
    s16 h0; /* dirty flag */
    s16 h2; /* x */
    s16 h4; /* y */
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
} Slot16;
extern Slot16 D_006672D8[];

void SetSummonGrowMax(void);

int MsEffectGetCameraBuf(int v);


void MsMoveSplineSet(int v);

extern s8 D_00319433;

int MsEffectSetGuard(int v);

extern char D_00570C08[];

extern char D_00570C10[];

extern char D_00570C20[];

extern char D_00570C28[];

extern char D_00570C38[];

extern char D_00570C40[];

extern char D_005719B0[];

extern char D_005719B8[];

extern char D_005719C0[];

extern s32 D_00692038;

extern s32 D_00690698;

extern u8 D_00690678[];

int TOSeqStartSceneDrawContinue(int a, const char *name);

extern u8 D_00693090;

extern Task *D_00693860[];

extern s32 D_00693C00;

void func_00204C60(int id);

typedef struct Ent32 {
    s16 h0;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s8 b8; /* first byte of the name */
    u8 pad9[0x13];
    s32 w1C; /* table index for TkMenuIsTermScene */
} Ent32;
extern Ent32 D_0068F440[][8];

typedef struct LimitTimerState {
    s32 state;
    s16 x, y;
    s32 unk08;
    float elapsedFrames;
    float duration, remaining, displayed;
} LimitTimerState;
extern LimitTimerState D_00692658;

void TOInitPadData(void);

void TOSetExeMessageWindowArea(int a);

extern s32 D_003249A0;

extern char D_00570F80[];

extern s16 D_00692656;

extern s32 D_00693BEC;

int msVoiceCheckStanby(int a);

extern R4Ptrs *D_0068F0A8[];

void TOOpenWindow(int i);

void TOOpenMessage(int i);

extern char D_0068FA60[]; /* text with inline control codes (8 = locate), built by to_20E8A0.c */

extern s16 D_00690262;

extern s16 D_00324976;

extern s16 D_00690260;

extern char D_00570E28[];

int TOSeqStartSceneNoErase(int a, const char *name);

extern s32 D_00318C70;


extern Rec0E D_006930B8[];

typedef struct Rec12 {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8;
} Rec12;
extern Rec12 D_0068F740[];

extern s32 D_0068F8C0;

extern u8 *D_003257B0;

extern u8 *D_003257AC;

extern s16 D_00693310;

extern s32 D_00693328;

extern s32 D_00693338[];

extern u16 *D_003257B4;

int SwapSaveGear(int a, int b);

void _TOBtlGetMainPad(BattleMenuWindow *wk);

extern u32 D_006930A8;

extern u32 D_006930AC;

extern s32 D_00693AA0;

extern s32 D_00693ABC;

void TkMn2GetStatusWeaponMesPos(s16 *out, int a);

u32 MsEtCriticalEffect(int id, int v);

int MsCheckRestMotion(int id, BtlChr *c);

void AtelCommonSetUp(int ctrl_id, u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int arg4, AtelDbgWork *dbg);

#endif
