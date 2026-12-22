#ifndef FFX_T4_H
#define FFX_T4_H

void TOBtlStartLimitTimer(void);
void TOBtlStopLimitTimer(void);
void TOBtlStandbyLimitTimer(void);
float TOBtlGetLimitTimerNowTime(void);
float TOBtlGetLimitTimerStartTime(void);

int func_002EEE88(const void *a, const void *b, int n);
void *func_002EEFCC(void *dst, const void *source, int count);

/* stick-rotation patterns (c_21A660): copied from the rodata object; the original was likely a local
   initialiser, which would put a gcc .rodata block into a switch chunk */
typedef struct DirSeq8 {
    s8 d[8];
} DirSeq8;
extern DirSeq8 g_TOBtlLuluLimitClockwiseSeq;
extern DirSeq8 g_TOBtlLuluLimitCounterClockwiseSeq;
extern char g_TOBtlLimitWinSeqDum225[];
extern char g_TOBtlAuronLimitSeqDum217[];
extern char g_TOBtlLuluLimitSeqDum209[];
extern char g_TOBtlLuluLimitSeqDum210[];
extern char g_TOBtlLuluLimitSeqDum211[];
extern char g_TOBtlLuluLimitSeqDum212[];
extern char g_TOBtlLuluLimitSeqBlulu[];
extern char g_TOBtlLuluLimitSeqBlulu2[];
extern char g_TOBtlLuluLimitSeqBgoodl[];

float NkzGetAuronLimitTime(int i);
float NkzGetTidusLimitTime(int i);
float NkzGetLuluLimitTime(int i);
void NkzSetLuluLimitTbl(int kind);
int NkzGetTidusLimitCursorSpeed(int i);
int NkzGetTidusLimitTargetWidth(int i);
extern char g_TOBtlTidusLimitSeqDum202[];
extern char g_TOBtlTidusLimitSeqDum2021[];
extern char g_TOBtlTidusLimitSeqDum203[];

extern s16 g_TOBtlWindowLayoutPosX; /* default list position */
extern s16 g_TOBtlWindowLayoutPosY;
extern s16 g_TOBtlWindowMinWidth; /* minimum frame right edge */
void TOBtlScanCommandWH(BattleMenuWindow *list);

extern int g_TOBtlWinFrameColor0;
extern int g_TOBtlWinFrameColor1;
void TOMkpMenuIcon(int x, int y, int icon);
void TOMkpMesValueType(int digits, int value, int x, int y, int dim);
void TOMkpScrollBar(int x, int y, int w, int h, int pages, int rows, int page);
int MsGetCommandMP(int owner, BattleActionData *ent);
int TOCheckBtlCommandUse(int owner, int item);

/* boot/load sequencer of c_20B6A8 */
extern s32 g_TOSwapEnvNBState; /* step */
extern s32 g_TOSwapEnvLanguage;
extern s32 g_TOSwapEnvDone; /* done flag */
extern s32 g_TOSwapEnvBattleReadIdx;
extern u8 g_TOChangeMacroBuf[];
extern u8 g_TOSjisConvTable[];
extern char g_TOSwapEnvReadStateFmt[];
extern char g_TOSwapEnvCountFmt[];
void *TOGetFFXToAlbhedTblAdrs(void);
void TOSeqInitAllScene(int i);
void TODapsSetPos(int x, int y);

void TODapsPrintf(char *fmt, ...);

/* 2D draw primitive keyframe (c_20E7E0); the low 11 bits of the flags select the kind.
   R4Msg is a view of the same record. DEBT(NAME): member names are offsets. */
typedef struct UiPrim {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 arg;
    /* 0x04 */ u32 col0; /* RGBA, one byte per channel */
    /* 0x08 */ u32 col1;
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
    /* 0x10 */ s16 p10;
    /* 0x12 */ s16 p12;
    /* 0x14 */ union {
        s16 s;
        u16 u;
    } p14;
    /* 0x16 */ s16 p16;
    /* 0x18 */ s16 p18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s16 p1C;
    /* 0x1E */ s16 p1E;
} UiPrim;

#define UI_PRIM_KIND 0x7FF
#define UI_PRIM_EASE 0x7000 /* easing of the blend, see MenuScene_KeyEase */
#define UI_PRIM_SCREEN 0x8000 /* add the screen offset g_TkMenuSceneOffsetX/g_TkMenuSceneOffsetY */

/* blend between key values v and w: t == 1 gives v */
#define UI_LERP(v, w, t) ((w) == (v) ? (v) : (int)((w) * (1.0f - (t)) + (v) * (t)))

extern s32 g_TkMenuSceneOffsetX; /* screen offset x */
extern s32 g_TkMenuSceneOffsetY; /* screen offset y */
void TOSeqDrawRect(UiPrim *p);
void TOMkpUiPrimLine(UiPrim *p);
void TOMakePktSeqPrimLayout(UiPrim *p);
struct R4Msg;
void TOMakePktSeqPrimMes(struct R4Msg *m);
void TOMakePktSeqPrimFunc(struct R4Msg *m);

/* group of animation tracks: count, then the tracks */
typedef struct MenuTrackGroup {
    s32 count;
    MenuTrack tracks[0];
} MenuTrackGroup;

void MenuScene_KeyLerp(u16 flags, UiPrim *a, UiPrim *b, float t);
float func_002E8648(float x);
float MenuScene_KeyEase(u16 flags, int t, int dur);

/* window frame metrics, indexed by R4Hdr.h4 */
typedef struct R4Frame {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} R4Frame;
extern R4Frame g_TOMessageWindowFrameTable[];
s32 TOGetMessageWindowMode(void);

/* DEBT(NAME): clamp used by the window placement code of c_20A6A8 */
#define R4_CLAMP(v, lo, hi) ((v) > (hi) ? (hi) : (v) < (lo) ? (lo) : (v))

/* task handlers installed by TOBtlSetCallback */
int MsCheckLeftWindow(int id);
void TOInitGilInput(int t);
int TOOpenBtlWinMain(BattleMenuWindow *window);
int TODrawWaitBtlWinMain(BattleMenuWindow *window);
int TOOpenBtlWinRight(BattleMenuWindow *window);
int TOWaitBtlWinRight(BattleMenuWindow *window);
int TOCloseBtlWinRight(BattleMenuWindow *window);
int TODrawWaitBtlWinRight(BattleMenuWindow *window);
int TOOpenBtlWinLeft(BattleMenuWindow *window);
int TOWaitBtlWinLeft(BattleMenuWindow *window);
int TOCloseBtlWinLeft(BattleMenuWindow *window);
int TODrawWaitBtlWinLeft(BattleMenuWindow *window);
int TOOpenBtlWinSub(BattleMenuWindow *window);
int TOWaitBtlWinStd(BattleMenuWindow *window);
int TOCloseBtlWinSub(BattleMenuWindow *window);
int TODrawWaitBtlWinSub(BattleMenuWindow *window);
int TOOpenBtlWinWeapon(BattleMenuWindow *window);
int TOWaitBtlWinWeapon(BattleMenuWindow *window);
int TOCloseBtlWinWeapon(BattleMenuWindow *window);
int TODrawWaitBtlWinWeapon(BattleMenuWindow *window);
int TOOpenBtlWinSummon(BattleMenuWindow *window);
int TOWaitBtlWinSummon(BattleMenuWindow *window);
int TOCloseBtlWinSummon(BattleMenuWindow *window);
int TODrawWaitBtlWinSummon(BattleMenuWindow *window);
int TOInitBtlWinChange(BattleMenuWindow *window);
int TOOpenBtlWinChange(BattleMenuWindow *window);
int TOWaitBtlWinChange(BattleMenuWindow *window);
int TOCloseBtlWinChange(BattleMenuWindow *window);
int TODrawWaitBtlWinChange(BattleMenuWindow *window);
int TOOpenBtlWinPrepare(BattleMenuWindow *window);
int TOWaitBtlWinPrepare(BattleMenuWindow *window);
int TOCloseBtlWinPrepare(BattleMenuWindow *window);
int TODrawWaitBtlWinPrepare(BattleMenuWindow *window);
int TOOpenBtlWinInputGil(BattleMenuWindow *window);
int TOWaitBtlWinInputGil(BattleMenuWindow *window);
int TODrawWaitBtlWinInputGil(BattleMenuWindow *window);
int TOOpenBtlLimitBreak(BattleMenuWindow *window);


void TODrawPlainTextStyle(u8 *text, int x, int y, u8 dim);
void TOBtlAddCursorQueue(int a, s16 x, s16 y);

void TOMkpButtonIcon(int c, int x, int y);

/* GS image upload packet: GIF tag + BITBLTBUF/TRXPOS/TRXREG/TRXDIR (A+D), then the IMAGE tag */
extern u64 g_TOGsCopyPacket[24];

void TODrawMenuPlateXYWC2_Rfix(int a, int b, int x, int y, int w, u32 c0, u32 c1);

extern char g_TOMeswinSrcFileName[];
void TODVDFileRead(int group, int id, void *buf);

extern s8 g_TOMovieMessageEnable;
extern s8 g_TOMovieMessageFlagB;
extern s8 g_TOMovieMessageFlagC;
extern void *g_TOMovieMsgImageBuf;
void TOClearMessageSlot(int i);
void TOSetMessageWindowMode(s32 v);

extern char g_TONumberQueueFmt[];

int TOMkpPlainDrawRegs(void); /* DEBT(TYPE): defined void in c_1F1408, hands back TOCtrlPkt()'s result by tail call */

void MsGetChrTargetPos(int id, s32 *a, s32 *b); /* DEBT(TYPE): defined with a u8 id in c_1B6B40 */
void TOMkpSetEnvWindowSheet(void);
void TOMakePktShapeCursor(int kind, int x, int y);

void TOMkpSetEnvSubFont(void);

int MenuScene_TrackStep(u8 *root, MenuTrackGroup *grp, MenuTrack *an, s32 *ofs);
int TkMenuExecScene(int a, int idx);
int TkMenuGetSceneHandle(int a, const char *name);
int func_002F05E8(const void *a, const void *b);

/* window frame drawn by the MenuSlot draw callbacks (c_208588) */
typedef struct UiBox {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} UiBox;
typedef struct UiFrame {
    UiRgba col;
    UiBox box;
    u8 pad0C[8]; /* DEBT(PADDING): size taken from the stack frame of the users */
} UiFrame;
void TOMkpWindowPlain(int x, int y, int w, int h);
void TODrawScissorXY2(int x0, int y0, int x1, int y1);

#endif
