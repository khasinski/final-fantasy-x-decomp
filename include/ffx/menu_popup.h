#ifndef FFX_U3_H
#define FFX_U3_H

#include "ffx/types.h"

/* Declarations added by worker u3 (chunks c_1EAF80 .. c_22F1E0). */

int MsVoiceStatus(void);

extern u8 *g_BtlEndCaptionText;
extern u8 g_TkMenuSummonCmdKinds[];

/* 24-byte layout record copied by MenuStatus_OffsetRect (2-byte aligned: copied with ldl/ldr). DEBT(NAME): guessed */
typedef struct U3Box {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad08[0x10];
} U3Box;
extern U3Box g_TkMn2LimitPageSummonGaugePlate;
void BtlEnd_BuildList(void);

/* DEBT(TYPE): funcs.h declares func_002DA610 void; TODrawKick was compiled against an int-returning prototype */
#define func_002DA610_int(a, b) (EE_PROTO(int (*)(int, int), func_002DA610)(a, b))

void TOMkpWindowPlain(int x, int y, int w, int h);

/* DEBT(TYPE): MsSetSaveConfigEnglish returns int, but the callers in c_20B6A8 were compiled against a void prototype */
#define MsSetSaveConfigEnglish_void(a) (EE_PROTO(void (*)(int), MsSetSaveConfigEnglish)(a))

void TkMenuCloseSubCmdWindow(void);
void TkMenuSummonCloseWindow(void);
void TOMenuExecLayerHandle(int a, int b, int c);

/* ASCII 0x20..0x7A -> 2-byte game charset table at 0x003248C0 ({prefix, code}; prefix 0 = one byte).
 * splat split the data at 0x003248C1, so the table is reached through that label. DEBT(CAST) */
extern u8 D_003248C1[];
#define U3_CHARMAP ((u8 (*)[2])(D_003248C1 - 1))

extern BattleCommand g_TOBtlPendingCommand;
extern s16 g_TOBtlActiveChrIdx;
extern s32 g_TOBtlGilInputAmount;
void TOBtlMemoryCursorPos(void);
void TOBtlCloseHelpWin(void);
extern char g_MsRandCheckDebugFmt[];

void TOMakePktShapeCursor(int kind, int x, int y);

/* DEBT(TYPE): defined with a u8 id in c_1DF4E8.c, but the script callers in c_1ED130 pass the id unmasked */
#define MsChrSePlayUnhasted_i(id, b) (EE_PROTO(int (*)(int, int), MsChrSePlayUnhasted)(id, b))
#define MsRegSEplay3_i(id, b) (EE_PROTO(int (*)(int, int), MsRegSEplay3)(id, b))

void TOMoveEntry(int i, int x, int y, int v);
void TOMoveWindowEntry(int i, int x, int y, int v);
CmdRec *TOAddPktWindowEntryBar(int a, CmdRec *p);
typedef struct MenuCharacterName {
    u8 text[0x20];
} MenuCharacterName;
extern MenuCharacterName g_TOSaveChrNames[20];

/* 0x18-byte selection block g_TOBtlChangeWinSel (cleared by TOInitBtlWinChange). DEBT(NAME) */
typedef struct U3Sel {
    s16 h0;
    s16 h2;
    u8 pad04[8];
    s32 wC;
    u8 pad10[8];
} U3Sel;
extern U3Sel g_TOBtlChangeWinSel;
extern CmdRec *g_TkMn2DrawBase;

/* DEBT(TYPE): funcs.h gives these u8 id parameters; TOBtlElementLampFlags passes the id unmasked (int prototype) */
#define U3_ID_CALL(f, id) (EE_PROTO(u8 (*)(int), f)(id))

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1);
void TOMkpEasyMesFontLCenter(void *a, int b, int c);
void TOBtlDrawParamPlate(int a, int b, int c);
u8 *TOBtlGetChrName(int a);
int MsGetCommandTarget(int id, int v, int flag, int d);


extern u16 g_TkMenuSummonCommandCountA;
extern u16 g_TkMenuSummonCommandCountB;
extern s32 g_TkMn2StatusPlateYStep;
void MenuSummon_DrawCommandRow(int a, int y, int i);
extern s16 g_TkMenuSummonGrowRowsPos[];
struct Task;
void MenuWeapon_DrawRow(struct Task *t, int x, int y, int i, int b);
void MenuSummon_DrawGrowItemRow(struct Task *t, int x, int y, int i, int b);
void MenuSummon_DrawGrowRow(struct Task *t, int x, int y, int i, int b);

/* DEBT(TYPE): TkMn2DrawKickSyncPacket2 is void (c_225920.c); the list drawers call it through an int prototype */
#define TkMn2DrawKickSyncPacket2_int() (EE_PROTO(int (*)(void), TkMn2DrawKickSyncPacket2)())

u8 *TOGetChangeMacroAddress(int a, u8 *b);
int TOGetChangeMacroWordCount(int a, u8 *b);

void TOSetMessageFunc(int i, int v);
void TOGetControlPadStatus(int i);

typedef struct BattleMessagePopup {
    s16 state;
    s16 originX, originY;
    s16 windowWidth;
    s16 unk08;
    s16 x, y;
    s16 textWidth;
    u8 *text;
} BattleMessagePopup;
extern BattleMessagePopup g_TOBtlInfoWinMesPopups[4];
extern s16 g_TOBtlInfoWinMesCount;
extern s16 g_TOBtlInfoWinMesOriginX;
extern s16 g_TOBtlInfoWinMesOriginY;
/* Assembly entry ignores arguments; existing callers use both call forms. */
void TOBtlInitInfoWinMes();

extern R4Ptrs g_TOMessageWindowBufA[8];
extern R4Ptrs g_TOMessageWindowBufB[8];
extern MenuSlot g_TOWindowBufA[8];
extern MenuSlot g_TOWindowBufB[8];
void TOGetPadStatus(void);
void TOStoreExeMessageWindowArea(int a);
void TOSetExeWindowArea(int a);
void TOSetExeMessageArea(int a);

void TOMkpBtlWindowFrame(int x, int y, int w, int h);
extern s16 g_TOBtlSummonPrimW;
extern s16 g_TOBtlSummonPrimH;
extern s16 g_TOBtlSummonPrimNameOfsY;
extern s16 g_TOBtlSummonPrimPlateOfsX;
extern s16 g_TOBtlSummonPrimPlateOfsY;
/* 0x1C-byte number entry block g_TOBtlGilInputBox. DEBT(NAME) */
typedef struct U3NumBox {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
} U3NumBox;
extern U3NumBox g_TOBtlGilInputBox;
extern char g_TOBtlGilInputFmt[];

void MenuStatus_DrawPage(int a, int b, int c, int d, s32 *e, s32 *f, s32 *g, s32 *h, int i);
void TkMn2MainStatusPlayerStatus(int a, int b, int c, int d);
s16 TkMn2GetStatusBG(void);
void TkMn2DrawStatusBG(int a, int b);
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int a, int b, int c, int d);
void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, int c0, int c1);
extern s16 g_TOMesBoxW;
extern s16 g_TOMesBoxH;
extern s32 g_TOMesBoxColor0;
extern s32 g_TOMesBoxColor1;
void TkMn2DrawEndTag(void);
extern char g_TkMn2PacketOverMsg[];

/* DEBT(TYPE): TkMn2DrawInitPacket returns int, but MenuStatus_DrawMainWindow was compiled against a void prototype */
#define TkMn2DrawInitPacket_void() (EE_PROTO(void (*)(void), TkMn2DrawInitPacket)())

int TkMenuGetFrameCount(void);
CmdRec *TOAdpShapeCursorId45Id9(CmdRec *p, int a, int b, int c);
extern char g_TkMenuLimitSeqPos4nameplt[];
extern char g_TkMenuLimitSeqRect2lgplt[];
extern char g_TkMenuLimitSeqRectLwplt[];
extern char g_TkMenuLimitSeqColLwplt0[];
extern char g_TkMenuLimitSeqColLwplt1[];
extern char g_TkMenuLimitSeqPos2llplt[];
extern char g_TkMenuLimitSeqPos2lrplt[];
extern char g_TkMenuLimitSeqRectLscroll[];
extern char g_TkMenuLimitSeqRectLmojiplt[];
extern FlagRec g_TkMenuLimitWindowPlate;
extern s16 g_TkMenuSelListScrollBarRect[];
extern s16 g_TkMenuLimitFrameRect[];
int MsGetSameTarget(int a, int b, int c, int d);
struct MenuSlot *TOGetWindowStructAdrs(s32 idx);
struct MenuCmd *_TOGetMessageStructAdrs(s32 idx);
struct MessageInput *_TOGetSelectStructAdrs(s32 idx);

/* DEBT(TYPE): funcs.h declares MsActTargetSearch void, MsSearchScriptTarget uses its result */
typedef int (*U3D5590Fn)(int a, int b, int c, int d, int e, int f, int g, int *out);
#define MsActTargetSearch_int ((U3D5590Fn)MsActTargetSearch)

void TOInitMessage(int i);

void BtlEnd_AddAP(int id, int pos, int c);
extern char g_TkMn2GillSeqPosGilshape2[];
void TkMn2DrawShapeXY(int p, int x, int id);
void TkMn2DrawValueSR(int p, int x, int y, int id);
extern s16 g_TkMn2GillPlateValueOfs[2];
extern s16 g_TkMn2GillPlateBaseOfs[2];

void *TODrawFont3d80SmallGlyph(void *list, char *s, int x, int a, int b, int c, int d, int e, int f);

void *TOAddPktSheetCellPlateRGBA(void *list, int a, int x, int y, u32 c0, u32 c1);

extern char g_TOFmtDecimal2[];
extern s16 g_TkMn2FaceSlideOfs[2];
void MenuSummon_DrawFaceSlide(int x, int y, int a, int b, int c);
void MenuSummon_DrawList(int v, int a, int b);

extern char g_TOMacroCmdValueFmt[];
extern char g_TONumberFmtBuf[];
/* Number item formatted by TOFuncMacroCmdValue. DEBT(NAME) */
typedef struct U3NumFmt {
    s8 b0;
    s8 b1; /* 2: insert separators */
    u8 pad02[2];
    s32 w4;
} U3NumFmt;

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_MenuStatus_DrawPage_INT EE_PROTO(int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *, int), MenuStatus_DrawPage)

/* Menu entry points with no other declaration (to_214650.c, to_21F9A8.c, to_212EA8.c, to_21D048.c, tk_224930.c). */
void TOBtlInit(void);
void TOBtlDrawActiveChrCursor(int character);
void TOBtlDrawCtbWindow(int x, int y);
void TOBtlDrawCursorQueue(void);
void TkMn2DrawMenuItem(int id, int x, int y, int dim);
void TOClearBtlActiveChr(int unused);

#endif /* FFX_U3_H */
