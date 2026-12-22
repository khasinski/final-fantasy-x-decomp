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

/* initializer of a local 3-pointer table, D_00573F88 = { D_00370918, g_pppScreenMatrix, g_pppCameraMatrix } */
typedef struct PtrTab3 { void *p[3]; } PtrTab3;
extern PtrTab3 D_00573F88;

typedef struct WkfCw1C {
    u8 pad0[0xC];
    float fC;
    u8 pad10[0xC];
    int w1C;
} WkfCw1C;




extern char g_OpDvdDebugPrintFmt[]; /* printf format of op_dvd_debug_print/op_dvd_debug_print2 */


void TkMenuDrawInitString(void);
void TkMenuDrawEndTag(void);
void TkMenuSendDmaVif1(u8 *buf);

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

double func_002E9290(double a); /* newlib libm sqrt wrapper (w_sqrt.c, name "sqrt") */
double func_002EBC70(double a, double b); /* libgcc fp-bit.c __muldf3 */

extern char g_TOMenuYesNoSeqScene7[];
extern char g_TkMenuDebugNoTaskStr[];
/* Memory card path separator including its terminator. */
extern char g_MenuSavePathSlash[2];

extern u8 g_TkMenuLoadMode;
extern s16 g_TkMn2IShopGilPlatePos[2];
void TkMn2DrawGillPlate(int x, int y, int n);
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

int op_et_eff_send_andsignal(int key, int b);

extern int D_0036F204;
extern char g_pppMemAllocErrFmt[];
extern char g_OpEtWeaponFreeMsg[];
typedef struct U4Id4 { u16 id; u8 pad2[2]; } U4Id4;
extern U4Id4 g_TkMenuNameEntryCharInfoJp[];
extern U4Id4 g_TkMenuNameEntryCharInfoIntl[];
void MenuNameEntry_ParseName(u8 *s);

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
void TkMn2DrawShapeByKind(int x, int y, int a);
void TkMn2DrawShapeXY(int x, int y, int a);
void TkMn2DrawMesL(int x, int y, u8 *text, int style);
void TkMn2DrawMesExtL(int x, int y, u8 *text, int style);

void eiAbmStart(void);
void eiAbmCalc(void);

/* also declared in s0.h / r0.h / q5.h (headers these chunks do not include) */
int sceGsSetDefLoadImage(void *ctx, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g);
int sceGsExecLoadImage(void *packet, void *src);
void *TOAdpWindowFrameSheet3E00(void *list, int a, int b, int c, int d);

extern s16 g_TkMn2IShopChoPlateWidth;
extern ExcelTable *g_MenuWShopAbilityPriceTable;
extern ExcelTable *g_MenuWShopStockTable;
Task *MenuWShop_OpenSubWindow4(void);
Task *MenuIShop_OpenWindow3(void);
void MenuMain_StoreFrameBlock(void *dst, int src, int size);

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
void TkStopVibrate(int v);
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
void MenuItem_SortGear(SysEntry *tbl, int ofs, int size);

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
void MenuKaizou_DrawRow(struct Task *t, int x, int y, int i, int b);
void MenuKaizouItem_DrawRow(Task *task, int x, int y, int index, int page);
void MenuWShop_StockWindowCtrl(Task *t);


extern FlagRec g_TkMenuNameEntryFramePlate;
void TkMn2DrawCommonWindow(FlagRec *a);
void MenuNameEntry_DrawTypedName(Task *a);
void MenuNameEntry_DrawKeys(Task *a);
void MenuNameEntry_DrawKeyCursor(Task *a, int b, int c);

int TkMenuMainGetIgnoreJoinFlag(void);
extern int g_pppFpTexBuf;
extern char g_pppFpTexAllocName[];

void MenuWShop_DrawBuyRow(Task *list, int x, int y, int index, int fixed, ShopStock *stock);
void MenuWShop_DrawSellRow(Task *list, int x, int y, int index, int fixed, ShopStock *unused);

extern struct Pt16s g_TkMn2WShopOwnerFacePos;
int TkMn2DrawChrSmallPlate(int x, int y, int n);
void MenuWShop_DrawCompare(Task *t, int a);
Task *TkMenuOpenNameEntryWindow(int a0, int a1);

void Atel_NameToLang1(u8 *src, u8 *dst); /* as in q1.h */

void *TOAdpStrFontS(void *list, void *p, int a, int b, int c); /* as in r4.h */

void *TOAddPktMesFontLStyle(void *list, void *a, int b, int c, int d); /* as in r4.h */

void *TOAddPktBaseMesFont(void *list, void *a, int b, int c, int d); /* as in q5.h */
WorkEnt2 *abmap_find_linked_node(WorkEnt2 *p, int id, u16 *out);

void op_fp_effect_init(void);
void MenuConfig_DrawOptionRow(int a, int b, int i);


#endif
