#ifndef FFX_R5_H
#define FFX_R5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* DEBT(NAME): menu list view; the byte index selects a one-based halfword entry. */
int func_002249B8(SaveEquipment *equipment);

#ifndef SYS_TBL
#define SYS_TBL ((SysEntry *)0x1D57300)
#endif

extern SgDBuffDc *D_00692CF0; /* draw environment from Sg_GetDBuffDC (TOInitMenuGraph) */
extern s32 D_00693030;
extern int D_00693AB0;
extern ExcelTable *D_00694090;

/* DEBT(NAME): record with a halfword counter at 0x30 (D_00693E40) */
typedef struct R5A { u8 pad00[0x30]; u16 h30; } R5A;
extern R5A *D_00693E40;
extern u8 *D_0069BCD8;
extern char D_00573300[];
extern char D_00573310[];
extern s16 D_0069BEC8[];
extern s16 D_0069BED0[];

extern Task *D_00693AA8;
extern Task *D_00693B78;
extern Task *D_00693FD0;
extern Task *D_00326030;
extern s32 D_00693BEC;
extern int D_00693AC0;
extern s16 D_00693888[];
extern char D_00571E00[];
extern char D_00571E08[];
extern u16 *D_00693D60;
extern int D_00694110;
extern ExcelTable *D_00694118;
extern int D_00693E20;
/* 4-byte records, first byte is an in-use flag */
typedef struct Flag4 { u8 on; u8 b1; u8 b2; u8 pad3; } Flag4; /* D_00693E48: text cells, on = first byte of the character */
extern Flag4 D_00693E48[];
extern Task *TkMenuOpenSubCmdWindowMain(MenuSelectionCheck check, u8 **labels, u8 **help, s32 count, s32 width, s32 mode);
/* DEBT(TYPE): the shop sign-extends the result of this call. The definition returns int. */
long func_00266DE8(int shop, int price);

extern Task D_0069A880[32];
extern char D_005726B8[];
extern char D_005726C8[];
/* TkMenuWShopDebugDraw / TkMenuIShopDebugDraw debug overlay format strings and labels */
extern char D_005726D0[], D_005726D8[], D_005726E8[], D_005726F8[], D_00572708[], D_00572718[], D_00572728[];
extern char D_00572738[], D_00572748[], D_00572758[], D_00572760[], D_00572768[], D_00572770[], D_00572778[];
extern char D_00572780[], D_00572788[];
extern char D_00572B10[], D_00572B18[], D_00572B28[], D_00572B38[], D_00572B48[], D_00572B58[], D_00572B68[];
extern char D_00572B78[], D_00572B88[], D_00572B98[], D_00572BA0[], D_00572BA8[], D_00572BB0[], D_00572BB8[];
extern char D_00572BC0[];
extern char D_00326EF0[];
extern int D_00693FF4;
extern s16 D_00693A74;
extern s16 D_00693A76;
extern s16 D_0069BCE4;
int MenuShop_WeaponPrice(SaveEquipment *w);
extern int TODapsPrintf();
void TODapsSetPos(int x, int y);
s32 Get_g_AtelShopRatio(void);

/* DEBT(NAME): two floats, the second one is an angle kept in [-pi, pi] */
typedef struct R5Ang { float f0; float ang; } R5Ang;
extern R5Ang D_006929C0;
extern u16 D_006938B8[];
extern u16 D_006939A8[];
extern u16 D_00693960[];
extern u16 D_006939C0[];
extern u16 D_00693978[];
extern char D_00571838[];
extern char D_005717D0[];
extern char D_00571B70[];
extern Task *D_00693B7C;
extern s16 D_00693C38[];
extern s16 D_00693C30[2]; /* x, y */
extern u32 D_0032587C;
extern u32 D_00325880;
extern s16 D_00693D6A;
extern u8 D_00693F68;
extern MenuConfigItem **D_00693F70;

/* Offsets select the current and base values in PartySlot. */
typedef struct AeonStat {
    int index;
    int helpId;
    int nameId;
    u16 currentOffset;
    u16 baseOffset;
    s32 width;
    s32 limit;
    int (*materialCost)(int aeonId, int currentValue);
} AeonStat;

extern AeonStat D_00325900[10];
extern u8 D_006930B0;
extern s32 D_006930A0;
extern s32 D_006930A4;
extern u8 D_006930B2;
extern s16 D_00693C08[];
extern s16 D_00693C10[];
extern ExcelTable *D_0069411C;
extern char D_00571860[];
extern char D_00571870[];
extern char D_00571880[];
extern char D_00571890[];
extern char D_005718A0[];
extern CmdRec *D_0069384C;
extern s16 D_00693AC8[];
extern s16 D_00693AD0[];
extern s16 D_00693AD8[];
extern s16 D_00693AE0[];
extern s16 D_00693AE8[];
extern void (*D_00325678[])();

extern s32 D_003258C8;
extern s32 D_003258CC;
extern s32 D_003258D0;
extern s32 D_003258D4;
extern Task *D_00693878;
extern char D_00571830[];
extern char D_00571CB8[];
extern char D_00571B68[];
extern s32 D_00693340;
extern s32 D_00693334;
extern s32 D_0069333C;
extern s32 D_00693328;
extern u16 *D_003257B4;
extern void MenuSummon_CmdWindowCtrl();
extern void MenuSummon_WindowDraw();
extern int func_0022F9E8(Task *window, int index, int action);
extern void TOMenuDrawWorldMapWindow();
extern void MenuStatus_DrawMainWindow();
extern void UpdateGearCustomizationMenuState();
extern void MenuKaizou_Draw();
extern void MenuKaizou_ResetState(Task *window);
extern void MenuWShop_StockWindowCtrl();
extern void MenuWShop_DrawBuyList();
extern void MenuWShop_BuyWindowCtrl();
extern void MenuWShop_BuyListDraw();
extern void MenuWShop_DrawGil(Task *window);
extern void TkMenuHelpWindowUpdate(Task *window);
extern void TkMenuHelpWindowDraw(Task *window);

extern int D_00693D64;
/* Item counts are stored as words. Task initialization reads the low half. */
typedef union ShopCount {
    s32 value;
    u16 low;
} ShopCount;
extern ShopCount D_00693FF0;
extern ShopCount D_00694114;
extern Task *D_0069BB88;

void TkMenuEquip_DrawCursor(void);
/* DEBT(TYPE): this caller retains the legacy implicit-int declaration view. */
#define CALL_TkMenuEquip_DrawCursor_INT ((int (*)(void))TkMenuEquip_DrawCursor)


/* Active-character cursor vertices and colors. */
extern float D_00692950[4];
extern float D_00692960[4];
extern float D_00692970[4];
extern float D_00692980[4];
extern float D_00692990[4];
extern float D_006929A0[4];
extern const char D_00571178[];
extern const char D_00571180[];
extern const char D_00571188[];
extern const char D_00571190[];
extern int D_00692BF0;
extern int D_00692BF4;
extern int D_00692BF8;
extern int D_00692BFC;

/* Active-character cursor transforms and projected vertices. */
extern float D_006929B0[4];
extern float D_006929D0[4][4], D_00692A10[4][4], D_00692A50[4][4];
extern float D_00692AD0[4][4], D_00692B10[4][4], D_00692B50[4][4];
extern int D_00692B90[4], D_00692BA0[4], D_00692BB0[4];
extern void MsGetChrHeadPos(int character, float *position);
extern float MsRotTransPers(void *screen, void *matrix, void *vertex, int mode);
extern void TOMkpActiveChrCursor(int x0, int y0, int x1, int y1, int x2, int y2, u32 color0, u32 color1);

#endif
