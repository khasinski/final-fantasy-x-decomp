#ifndef FFX_U3_H
#define FFX_U3_H

#include "ffx/types.h"

/* Declarations added by worker u3 (chunks c_1EAF80 .. c_22F1E0). */

int MsVoiceStatus(void);

extern u8 *g_BtlEndCaptionText;
extern u8 g_TkMenuSummonCmdKinds[];

extern FlagRec g_TkMn2LimitPageSummonGaugePlate;
void BtlEnd_BuildList(void);

void TOMkpWindowPlain(int x, int y, int w, int h);

void TkMenuCloseSubCmdWindow(void);
void TkMenuSummonCloseWindow(void);
void TOMenuExecLayerHandle(int bank, int layer, int handle);

/* ASCII 0x20..0x7A -> 2-byte game charset table at 0x003248C0 ({prefix, code}; prefix 0 = one byte).
 * splat split the data at 0x003248C1, so the table is reached through that label. DEBT(CAST) */
extern u8 g_TOAsciiFontCodeTableByte1[];
#define U3_CHARMAP ((u8 (*)[2])(g_TOAsciiFontCodeTableByte1 - 1))

extern BattleCommand g_TOBtlPendingCommand;
extern s16 g_TOBtlActiveChrIdx;
extern s32 g_TOBtlGilInputAmount;
void TOBtlMemoryCursorPos(void);
void TOBtlCloseHelpWin(void);
extern char g_MsRandCheckDebugFmt[];

void TOMakePktShapeCursor(int mode, int x, int y);

void TOMoveEntry(int entry, int x, int y, int width);
void TOMoveWindowEntry(int entry, int x, int y, int width);
void *TOAddPktWindowEntryBar(int entry, void *list);
typedef struct MenuCharacterName {
    u8 text[0x20];
} MenuCharacterName;
extern MenuCharacterName g_TOSaveChrNames[20];

/* Block of the change window, TOInitBtlWinChange clears and fills it. */
typedef struct BtlChangeWinSel {
    s16 h0; /* TOInitBtlWinChange sets this to 3 after clearing the block. No reader. */
    s16 owner;
    u8 pad04[8];
    s32 count; /* rows, from TOGetSaveWindow */
    u8 pad10[8];
} BtlChangeWinSel;
extern BtlChangeWinSel g_TOBtlChangeWinSel;
extern GsAdPacket *g_TkMn2DrawBase;

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1);
void TOMkpEasyMesFontLCenter(void *text, int x, int y);
void TOBtlDrawParamPlate(int chr, int x, int y);
u8 *TOBtlGetChrName(int chr);
int MsGetCommandTarget(int id, int v, int flag, int d);


extern u16 g_TkMenuSummonCommandCountA;
extern u16 g_TkMenuSummonCommandCountB;
extern s32 g_TkMn2StatusPlateYStep;
void MenuSummon_DrawCommandRow(int x, int y, int index);
extern s16 g_TkMenuSummonGrowRowsPos[];
struct Task;
void MenuWeapon_DrawRow(struct Task *t, int x, int y, int index, int mode);
void MenuSummon_DrawGrowItemRow(struct Task *window, int x, int y, int index, int mode);
void MenuSummon_DrawGrowRow(struct Task *window, int x, int y, int index, int mode);

u8 *TOGetChangeMacroAddress(int id, u8 *code);
int TOGetChangeMacroWordCount(int id, u8 *code);

void TOSetMessageFunc(int id, int func);
void TOGetControlPadStatus(int id);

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
void TOStoreExeMessageWindowArea(int area);
void TOSetExeWindowArea(int area);
void TOSetExeMessageArea(int area);

void TOMkpBtlWindowFrame(int x, int y, int w, int h);
extern s16 g_TOBtlSummonPrimW;
extern s16 g_TOBtlSummonPrimH;
extern s16 g_TOBtlSummonPrimNameOfsY;
extern s16 g_TOBtlSummonPrimPlateOfsX;
extern s16 g_TOBtlSummonPrimPlateOfsY;
/* Number entry of the gil window, TOInitGilInput clears and fills it. h0 and w18 are not used, h6 is only cleared. */
typedef struct BtlGilInputBox {
    s16 h0;
    s16 lastDigit; /* index of the highest digit of maxGil */
    s16 digit; /* digit under the cursor, 0 is the lowest */
    s16 h6;
    s32 ownedGil;
    s32 maxGil;
    s32 inputGil;
    s32 remainingGil;
    s32 w18;
} BtlGilInputBox;
extern BtlGilInputBox g_TOBtlGilInputBox;
extern char g_TOBtlGilInputFmt[];

int MenuStatus_DrawPage(int x, int y, int chr, int mode, s32 *slideRatio, s32 *slideFrom, s32 *slideTo, s32 *playerPos, int openRatio);
void TkMn2MainStatusPlayerStatus(int unused, int y, int chr, int openRatio);
s16 TkMn2GetStatusBG(void);
int TkMn2DrawStatusBG(int ratio, int mode);
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a);
void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, int leftColor, int rightColor);
extern s16 g_TOMesBoxW;
extern s16 g_TOMesBoxH;
extern s32 g_TOMesBoxColor0;
extern s32 g_TOMesBoxColor1;
void TkMn2DrawEndTag(void);
extern char g_TkMn2PacketOverMsg[];

int TkMenuGetFrameCount(void);
void *TOAdpShapeCursorId45Id9(void *pkt, int mode, int x, int y);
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
struct MenuSlot *TOGetWindowStructAdrs(s32 id);
struct TOMsgWindow *_TOGetMessageStructAdrs(s32 id);
struct MessageInput *_TOGetSelectStructAdrs(s32 id);

void TOInitMessage(int id);

void BtlEnd_AddAP(int id, int amount, int index);
extern char g_TkMn2GillSeqPosGilshape2[];
void TkMn2DrawShapeXY(int x, int y, int shape);
void TkMn2DrawValueSR(int x, int y, int value, int color);
extern s16 g_TkMn2GillPlateValueOfs[2];
extern s16 g_TkMn2GillPlateBaseOfs[2];

void *TODrawFont3d80SmallGlyph(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha);

void *TOAddPktSheetCellPlateRGBA(void *list, int cell, int x, int y, u32 color0, u32 color1);

extern char g_TOFmtDecimal2[];
extern s16 g_TkMn2FaceSlideOfs[2];
void MenuSummon_DrawFaceSlide(int x, int y, int ratio, int from, int to);
void MenuSummon_DrawList(int slide, int unused, int selectionStep);

extern char g_TOMacroCmdValueFmt[];
extern char g_TONumberFmtBuf[];

/* Menu entry points with no other declaration (to_214650.c, to_21F9A8.c, to_212EA8.c, to_21D048.c, tk_224930.c). */
void TOBtlInit(void);
void TOBtlDrawActiveChrCursor(int character);
void TOBtlDrawCtbWindow(int x, int y);
void TOBtlDrawCursorQueue(void);
void TkMn2DrawMenuItem(int id, int x, int y, int color);
void TOClearBtlActiveChr(int unused);

#endif /* FFX_U3_H */
