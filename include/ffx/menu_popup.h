#ifndef FFX_U3_H
#define FFX_U3_H

#include "ffx/types.h"

/* Declarations added by worker u3 (chunks c_1EAF80 .. c_22F1E0). */

int MsVoiceStatus(void);

extern u8 *D_003257A4;
extern u8 D_00693B88[];

/* 24-byte layout record copied by MenuStatus_OffsetRect (2-byte aligned: copied with ldl/ldr). DEBT(NAME): guessed */
typedef struct U3Box {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad08[0x10];
} U3Box;
extern U3Box D_00693900;
void BtlEnd_BuildList(void);

/* DEBT(TYPE): funcs.h declares func_002DA610 void; TODrawKick was compiled against an int-returning prototype */
#define func_002DA610_int(a, b) (((int (*)(int, int))func_002DA610)(a, b))

void TOMkpWindowPlain(int x, int y, int w, int h);

/* DEBT(TYPE): MsSetSaveConfigEnglish returns int, but the callers in c_20B6A8 were compiled against a void prototype */
#define MsSetSaveConfigEnglish_void(a) (((void (*)(int))MsSetSaveConfigEnglish)(a))

void TkMenuCloseSubCmdWindow(void);
void TkMenuSummonCloseWindow(void);
void TOMenuExecLayerHandle(int a, int b, int c);

/* ASCII 0x20..0x7A -> 2-byte game charset table at 0x003248C0 ({prefix, code}; prefix 0 = one byte).
 * splat split the data at 0x003248C1, so the table is reached through that label. DEBT(CAST) */
extern u8 D_003248C1[];
#define U3_CHARMAP ((u8 (*)[2])(D_003248C1 - 1))

extern BattleCommand D_003252A8;
extern s16 D_003252A4;
extern s32 D_00325670;
void TOBtlMemoryCursorPos(void);
void TOBtlCloseHelpWin(void);
extern char D_0056FD30[];

void func_001FE7F8(int kind, int x, int y);

/* DEBT(TYPE): defined with a u8 id in c_1DF4E8.c, but the script callers in c_1ED130 pass the id unmasked */
#define MsChrSePlayUnhasted_i(id, b) (((int (*)(int, int))MsChrSePlayUnhasted)(id, b))
#define MsRegSEplay3_i(id, b) (((int (*)(int, int))MsRegSEplay3)(id, b))

void TOMoveEntry(int i, int x, int y, int v);
void TOMoveWindowEntry(int i, int x, int y, int v);
CmdRec *TOAddPktWindowEntryBar(int a, CmdRec *p);
typedef struct MenuCharacterName {
    u8 text[0x20];
} MenuCharacterName;
extern MenuCharacterName D_0068F1A0[20];

/* 0x18-byte selection block D_00690640 (cleared by TOInitBtlWinChange). DEBT(NAME) */
typedef struct U3Sel {
    s16 h0;
    s16 h2;
    u8 pad04[8];
    s32 wC;
    u8 pad10[8];
} U3Sel;
extern U3Sel D_00690640;
extern CmdRec *D_00693850;

/* DEBT(TYPE): funcs.h gives these u8 id parameters; TOBtlElementLampFlags passes the id unmasked (int prototype) */
#define U3_ID_CALL(f, id) (((u8 (*)(int))(f))(id))

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1);
void TOMkpEasyMesFontLCenter(void *a, int b, int c);
void TOBtlDrawParamPlate(int a, int b, int c);
u8 *TOBtlGetChrName(int a);
int MsGetCommandTarget(int id, int v, int flag, int d);


extern u16 D_00693A98;
extern u16 D_00693A9A;
extern s32 D_00693A44;
void MenuSummon_DrawCommandRow(int a, int y, int i);
extern s16 D_00693BD0[];
struct Task;
void MenuWeapon_DrawRow(struct Task *t, int x, int y, int i, int b);
void MenuSummon_DrawGrowItemRow(int a, int x, int y, int i, int b);
void MenuSummon_DrawGrowRow(struct Task *t, int x, int y, int i, int b);

/* DEBT(TYPE): TkMn2DrawKickSyncPacket2 is void (c_225920.c); the list drawers call it through an int prototype */
#define TkMn2DrawKickSyncPacket2_int() (((int (*)(void))TkMn2DrawKickSyncPacket2)())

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
extern BattleMessagePopup D_00692560[4];
extern s16 D_006925B0;
extern s16 D_006925B2;
extern s16 D_006925B4;
/* Assembly entry ignores arguments; existing callers use both call forms. */
void TOBtlInitInfoWinMes();

extern R4Ptrs D_0068EEE8[8];
extern R4Ptrs D_0068EFC8[8];
extern MenuSlot D_0066AF48[8];
extern MenuSlot D_0066B228[8];
void TOGetPadStatus(void);
void func_0020A7A8(int a);
void TOSetExeWindowArea(int a);
void TOSetExeMessageArea(int a);

void TOMkpBtlWindowFrame(int x, int y, int w, int h);
extern s16 D_0032435C;
extern s16 D_0032435E;
extern s16 D_00324364;
extern s16 D_0032436A;
extern s16 D_0032436C;
/* 0x1C-byte number entry block D_006902A0. DEBT(NAME) */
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
extern U3NumBox D_006902A0;
extern char D_00570C90[];

void MenuStatus_DrawPage(int a, int b, int c, int d, s32 *e, s32 *f, s32 *g, s32 *h, int i);
void TkMn2MainStatusPlayerStatus(int a, int b, int c, int d);
s16 TkMn2GetStatusBG(void);
void TkMn2DrawStatusBG(int a, int b);
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int a, int b, int c, int d);
void func_001FF398(int x, int y, int w, int h, int c0, int c1);
extern s16 D_00324234;
extern s16 D_00324236;
extern s32 D_0032423C;
extern s32 D_00324240;
void func_002259B8(void);
extern char D_00571378[];

/* DEBT(TYPE): TkMn2DrawInitPacket returns int, but MenuStatus_DrawMainWindow was compiled against a void prototype */
#define TkMn2DrawInitPacket_void() (((void (*)(void))TkMn2DrawInitPacket)())

int TkMenuGetFrameCount(void);
CmdRec *func_001FE578(CmdRec *p, int a, int b, int c);
extern char D_00571CE0[];
extern char D_00571CF0[];
extern char D_00571D00[];
extern char D_00571D10[];
extern char D_00571D20[];
extern char D_00571D30[];
extern char D_00571D40[];
extern char D_00571D50[];
extern char D_00571D60[];
extern FlagRec D_00693C18;
extern s16 D_00693C40[];
extern s16 D_00693C48[];
int MsGetSameTarget(int a, int b, int c, int d);
struct MenuSlot *TOGetWindowStructAdrs(s32 idx);
struct MenuCmd *_TOGetMessageStructAdrs(s32 idx);
struct MessageInput *_TOGetSelectStructAdrs(s32 idx);

/* DEBT(TYPE): funcs.h declares MsActTargetSearch void, MsSearchScriptTarget uses its result */
typedef int (*U3D5590Fn)(int a, int b, int c, int d, int e, int f, int g, int *out);
#define MsActTargetSearch_int ((U3D5590Fn)MsActTargetSearch)

void TOInitMessage(int i);

void BtlEnd_AddAP(int id, int pos, int c);
extern char D_005713D0[];
void func_00226E10(int p, int x, int id);
void TkMn2DrawValueSR(int p, int x, int y, int id);
extern s16 D_00326278[2];
extern s16 D_00326280[2];

void *TODrawFont3d80SmallGlyph(void *list, char *s, int x, int a, int b, int c, int d, int e, int f);

void *TOAddPktSheetCellPlateRGBA(void *list, int a, int x, int y, u32 c0, u32 c1);

extern char D_00570088[];
extern s16 D_003258B0[2];
void MenuSummon_DrawFaceSlide(int x, int y, int a, int b, int c);
void MenuSummon_DrawList(int v, int a, int b);

extern char D_00570340[];
extern char D_00667620[];
/* Number item formatted by TOFuncMacroCmdValue. DEBT(NAME) */
typedef struct U3NumFmt {
    s8 b0;
    s8 b1; /* 2: insert separators */
    u8 pad02[2];
    s32 w4;
} U3NumFmt;

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_MenuStatus_DrawPage_INT ((int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *, int))MenuStatus_DrawPage)

/* Menu entry points with no other declaration (to_214650.c, to_21F9A8.c, to_212EA8.c, to_21D048.c, tk_224930.c). */
void TOBtlInit(void);
void TOBtlDrawActiveChrCursor(int character);
void TOBtlDrawCtbWindow(int x, int y);
void TOBtlDrawCursorQueue(void);
void TkMn2DrawMenuItem(int id, int x, int y, int dim);
void func_00215360(int unused);

#endif /* FFX_U3_H */
