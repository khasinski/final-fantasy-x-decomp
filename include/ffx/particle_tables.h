#ifndef FFX_U4_H

#define FFX_U4_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/particle_prog_ext.h"

/* assert strings (file name / expression) passed to movie_err */
extern char g_ReadDebugSrcFileName[];
extern char g_ReadDebugAssertFdValid[];

/* initializer of a local 3-pointer table, g_pppPropOpsAndMatrixPtrs = { g_pppPropOpsFull, g_pppScreenMatrix, g_pppCameraMatrix } */
typedef struct PtrTab3 { void *p[3]; } PtrTab3;
extern PtrTab3 g_pppPropOpsAndMatrixPtrs;

typedef struct WkfCw1C {
    u8 pad0[0xC];
    float fC;
    u8 pad10[0xC];
    int w1C;
} WkfCw1C;




extern char g_OpDvdDebugPrintFmt[]; /* printf format of op_dvd_debug_print/op_dvd_debug_print2 */


void TkMenuDrawInitString(void);
void TkMenuDrawEndTag(void);
void TkMenuSendDmaVif1(void *buf);

/* GS privileged registers of read circuit 2 */
#define GS_DISPFB2  (*(volatile unsigned long *)0x12000090) /* volatile: GS DISPFB2 (HW MMIO) */
#define GS_DISPLAY2 (*(volatile unsigned long *)0x120000A0) /* volatile: GS DISPLAY2 (HW MMIO) */

#define GS_PMODE    (*(volatile unsigned long *)0x12000000) /* volatile: GS PMODE (HW MMIO) */
#define GS_DISPFB1  (*(volatile unsigned long *)0x12000070) /* volatile: GS DISPFB1 (HW MMIO) */
#define GS_DISPLAY1 (*(volatile unsigned long *)0x12000080) /* volatile: GS DISPLAY1 (HW MMIO) */

/* initializers of local 4-word tables (NkzGetTidusLimitCursorSpeed, NkzGetTidusLimitTargetWidth) */
typedef struct IntTab4 { int v[4]; } IntTab4;
extern IntTab4 g_NkzTidusLimitCursorSpeedTable;
extern IntTab4 g_NkzTidusLimitTargetWidthTable;

Chr *Ch_HandleGetNext(void);

double sqrt(double a); /* newlib libm sqrt wrapper (w_sqrt.c, name "sqrt") */
double dpmul(double a, double b); /* libgcc fp-bit.c __muldf3 */

extern char g_TOMenuYesNoSeqScene7[];
extern char g_TkMenuDebugNoTaskStr[];
/* Memory card path separator including its terminator. */
extern char g_MenuSavePathSlash[2];

extern u8 g_TkMenuWritingSave;
extern s16 g_TkMn2IShopGilPlatePos[2];
void TkMn2DrawGillPlate(int x, int y, int gil);
void op_oef2_tex_clut_ovl_clear(u32 mask);

extern s16 g_TkMenuIShopRowPairPos[2]; /* text origin x, y */
extern s16 g_TkMenuIShopRowPairRightX;    /* alternative x origin */
extern char g_MenuSaveIconSysFileName[];

int opus_get_eff_status_index(int key, int resourceIndex, int add);
extern char g_OpEtEffSendSignalFmt[];
extern char g_OpEtEffSendAndSignalFmt[];
extern Pt16 g_TkMenuNameEntryCursorTableIntl[];
extern Pt16 g_TkMenuNameEntryCursorTableJp[];
extern Pt16 g_TkMenuNameEntryCursorTableNoCharJp[];
extern Pt16 g_TkMenuNameEntryCursorTableNoCharIntl[];

void op_et_eff_send_andsignal(int key, int mask);

extern int g_pppMemAllocFailed;
extern char g_pppMemAllocErrFmt[];
extern char g_OpEtWeaponFreeMsg[];
typedef struct U4Id4 {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 maxLength; /* of the typed name, in characters; name guessed from MenuNameEntry_TypeKey */
} U4Id4;
extern U4Id4 g_TkMenuNameEntryCharInfoJp[];
extern U4Id4 g_TkMenuNameEntryCharInfoIntl[];
void MenuNameEntry_ParseName(u8 *text);

/* layout names looked up by TkMn2GetMainPos */
extern char g_TkMn2SeqRectNoActive[], g_TkMn2SeqPosNoActive[], g_TkMn2SeqPosNmBlkLine[], g_TkMn2SeqRectNmBlkLine[], g_TkMn2SeqColNoActive0[], g_TkMn2SeqColNoActive1[];
extern s16 g_TkMn2MainPlateRect[4];
extern s16 g_TkMn2MainPos[4];
extern s16 g_TkMn2MainRect[4];

extern int g_TkMenuSaveLoadDoneFlag;
extern Task *D_0069A640;
extern u8 g_TkMenuSaveChoiceEnabled[2];
void MenuSaveLoad_ResetToggles(void);

extern SaveData *g_MenuTutoSaveBackupPtr; /* backup copy of the save block taken before a menu edits it */

extern s16 g_TkMenuWeaponAbilityIconOfs[2];
void TkMn2DrawShapeByKind(int x, int y, int kind);
void TkMn2DrawShapeXY(int x, int y, int shape);

void eiAbmStart(void);
void eiAbmCalc(void);

/* also declared in s0.h / r0.h / q5.h (headers these chunks do not include) */
void *TOAdpWindowFrameSheet3E00(void *list, int x0, int y0, int x1, int y1);

extern s16 g_TkMn2IShopChoPlateWidth;
extern ExcelTable *g_MenuWShopAbilityPriceTable;
extern ExcelTable *g_MenuWShopStockTable;
Task *MenuWShop_OpenSubWindow4(void);
Task *MenuIShop_OpenGilWindow(void);
void MenuMain_StoreFrameBlock(void *buffer, int y, int size);

/* PAL group 47. Item and equipment shops use parallel stock tables. */
typedef struct ShopStock {
    u16 pricePercent;
    u16 ids[16];
} ShopStock;

typedef struct ShopPrice {
    s32 gil;
} ShopPrice;

extern char g_OpOvlEffectFreeMsg[];
void opus_check_forced_draw(void);
void opus_map_rgba_free(void);
typedef struct YanagiFieldKey {
    u32 frame;
    float radius;
    u32 count;
    u8 padC[4];
    float velocity[4];
    float variation[4];
    float length;
    float lengthVariation;
} YanagiFieldKey;

typedef struct YanagiStreak {
    float pos[4];
    float vel[4];
    float ofs[4];
} YanagiStreak;

typedef struct YanagiFieldWork {
    YanagiFieldKey *key;
    YanagiStreak *particles;
} YanagiFieldWork;

int pppDrawRainAlloc(YanagiFieldKey *key, YanagiFieldWork *w);
void pppDrawRainGetCameraPos(void *buf);
void pppDrawRainRespawnDrop(YanagiStreak *m, YanagiFieldKey *key, float *pos, int a);
void pppDrawRainStep(ScriptWork *base, YanagiFieldKey *k, T6_PrEnt *ctx);
void pppDrawRainLines(ScriptWork *base, YanagiFieldKey *k, T6_PrEnt *ctx);

/* script key with two wrap sizes (in 1/256 units) and a step */
typedef struct U4WrapKey {
    u32 frame, tbp0, cbp;
    int w, h;
    int drawWidth, drawHeight;
    int dx, dy;
    u8 alpha, fix;
} U4WrapKey;
typedef struct U4WrapPos {
    U4WrapKey *key;
    int x;
    int y;
} U4WrapPos;

void MenuNameEntry_DrawTargetFace(Task *window);
extern u16 g_TkMenuItemGearCounts[7][2]; /* sizes of the two halves of 7 blocks */
void MenuItem_SortGear(MenuListRow *tbl, int ofs, int count);

/* script work area that follows a vector source (pppCopyVecFromRef) */
typedef struct U4VecSrc {
    float v[3];
    u8 padC[4];
    float *src;
} U4VecSrc;

/* flag tables picked by MenuConfig_SelectRowList */
extern MenuConfigItem *g_TkMenuConfigRowListOtherLangHdd[];
extern MenuConfigItem *g_TkMenuConfigRowListOtherLangNoHdd[];
extern MenuConfigItem *g_TkMenuConfigRowListJpHdd[];
extern MenuConfigItem *g_TkMenuConfigRowListJpNoHdd[];
void MenuConfig_LoadLayout(void);

extern struct Pt16s g_TkMenuKaizouRowsPos; /* list origin x, y (Pt16s, q6.h) */
void MenuKaizou_DrawRow(struct Task *window, int x, int y, int index, int mode);
void MenuKaizouItem_DrawRow(Task *window, int x, int y, int index, int mode);
void MenuWShop_StockWindowCtrl(Task *t);


extern FlagRec g_TkMenuNameEntryFramePlate;
void TkMn2DrawCommonWindow(FlagRec *plate);
void MenuNameEntry_DrawTypedName(Task *unused);
void MenuNameEntry_DrawKeys(Task *unused);
void MenuNameEntry_DrawKeyCursor(Task *unused, int offsetX, int offsetY);

int TkMenuMainGetIgnoreJoinFlag(void);
extern char *g_pppFpTexBuf;
extern char g_pppFpTexAllocName[];

void MenuWShop_DrawBuyRow(Task *list, int x, int y, int index, int mode, ShopStock *stock);
void MenuWShop_DrawSellRow(Task *list, int x, int y, int index, int mode, ShopStock *unused);

extern struct Pt16s g_TkMn2WShopOwnerFacePos;
int TkMn2DrawChrSmallPlate(int x, int y, int chr); /* no return value */
void MenuWShop_DrawCompare(Task *t, int is_buy);
Task *TkMenuOpenNameEntryWindow(int mode, int chr);

void Atel_NameToLang1(u8 *src, u8 *dst); /* as in q1.h */

void *TOAdpStrFontS(void *list, u8 *text, int x, int y, int clut); /* as in r4.h */

void *TOAddPktMesFontLStyle(void *list, void *text, int x, int y, int clut); /* as in r4.h */

void *TOAddPktBaseMesFont(void *list, void *text, int x, int y, int clut); /* as in q5.h */
AbmLink *abmap_find_linked_node(AbmLink *p, int id, u16 *out);

void op_fp_effect_init(void);
void MenuConfig_DrawOptionRow(int x, int y, int row);


#endif
