/* tu_231 0x209460-0x20cc98: low; ~TOSetExeWindowArea (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_work_addr.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/globals.h"

void TOSortMessageWindowPriority(s16 *out);

void TOClearWindowSlot(s32 i)
{
    memset(g_TOWindows[i], 0, sizeof(MenuSlot));
}

void TOSetExeWindowArea(int a)
{
    int i;

    if (a == 0) {
        for (i = 7; i >= 0; i--) {
            g_TOWindows[i] = &g_TOWindowBufA[i];
        }
    } else {
        for (i = 7; i >= 0; i--) {
            g_TOWindows[i] = &g_TOWindowBufB[i];
        }
    }
}

void TOSnapWindowRect(MenuSlot *w)
{
    w->progress = 0x1000;
    w->cur[0] = w->target[0];
    w->cur[1] = w->target[1];
    w->cur[2] = w->target[2];
    w->cur[3] = w->target[3];
}

MenuSlot *TOGetWindowStructAdrs(s32 idx)
{
    return g_TOWindows[idx];
}

void TOOpenWindow(int i)
{
    MenuSlot *s = g_TOWindows[i];

    s->active = 1;
    s->state = 0;
    s->init(s);
    s = g_TOWindows[i];
    s->state = 1;
    s->update = s->opening;
}

int TOControlWindow(int i)
{
    MenuSlot *m = g_TOWindows[i];

    if (m->active == 0) {
        return 0;
    }
    return m->update(m);
}

void TOCloseWindow(int i)
{
    MenuSlot *s = g_TOWindows[i];

    if (s->active != 0) {
        s->state = 3;
        s->update = s->closing;
    }
}

s16 TOGetWindowType(s32 i)
{
    return g_TOWindows[i]->style;
}

void TODrawWindow(int i)
{
    MenuSlot *s = g_TOWindows[i];

    if (s->active != 0) {
        s->draw(s);
    }
}

s32 TOSetWindowStatus(s32 i, s16 v)
{
    g_TOWindows[i]->state = v;
    return 0;
}

int TOGetWindowStatus(int i)
{
    return g_TOWindows[i]->state;
}

void TOSetWindowKind(int i, int v)
{
    MenuSlot *s = g_TOWindows[i];

    s->style = v;
    TOInitWindowCallBack(s);
}

void TOSetWindowRect(int i, int x, int y, int w, int h)
{
    MenuSlot *m = g_TOWindows[i];

    m->width = w;
    m->height = h;
    m->target[0] = x;
    m->target[1] = y;
    m->target[2] = x + w;
    m->target[3] = y + h;
}

void _TOGetWindowRect(s32 i, s32 *x, s32 *y, s32 *w, s32 *h)
{
    MenuSlot *s = g_TOWindows[i];

    *x = s->target[0];
    *y = s->target[1];
    *w = s->width;
    *h = s->height;
}

void TOSetWindowRGBA(s32 i, u8 a, u8 b, u8 c, u8 d)
{
    g_TOWindows[i]->color.c[0] = a;
    g_TOWindows[i]->color.c[1] = b;
    g_TOWindows[i]->color.c[2] = c;
    g_TOWindows[i]->color.c[3] = d;
}

void TOInitLanguage(void);

void TOInit(void)
{
    void *p;
    int lang;
    int i;

    TOInitLanguage();
    TOMenuMakeSaveFileName();
    TOInitPadData();
    TOInitScreen();
    g_TOExeMessageWindowArea = 0;
    g_TOMessageWindowMode = 0;
    p = TODVDFileReadAuto(0x12, 0);
    TOFTCTransfer(p);
    user_free(p, 2);
    if (TOGetFFXLangSwapFlag() == 1) {
        p = TODVDFileReadAuto(4, 0);
        TOFTCTransfer(p);
        user_free(p, 2);
    }
    if (TOGetFFXLang() == 0x11 || TOGetFFXLang() == 0x12) {
        lang = 4;
    } else {
        lang = 0x12;
    }
    g_TOMenuTexAdrs = TODVDFileReadAuto(lang, 0xB);
    g_TOBtlMenuTexAdrs = TODVDFileReadAuto(lang, 0xA);
    g_TOStrTexAdrs = TODVDFileReadAuto(lang, 0xF);
    g_TOIconTexAdrs = TODVDFileReadAuto(lang, 0xE);
    g_TOClutPackAdrs = TODVDFileReadAuto(lang, 8);
    TODVDFileRead(lang, 6, g_TOChangeMacroBuf);
    g_TOChangeMacroTablePtr = g_TOChangeMacroBuf;
    TODVDFileRead(lang, 5, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(lang, 7, g_TOSjisConvTable);
    TODVDFileRead(lang, 0x16, g_TOSeqBattleData);
    g_TOTextureImage = TODVDFileReadAuto(0x12, 0x13);
    TODVDFileRead(0x12, 0x14, g_TOSeqSysData);
    TODVDFileRead(0x12, 0x15, g_TOSeqMenuData);
    TOSeqClearSlots();
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(0, g_TOSeqSysData);
    TkMenuSetSceneDataAdrs(1, g_TOSeqMenuData);
    TkMenuSetSceneDataAdrs(2, g_TOSeqBattleData);
    TOSeqInitParam();
    MacroDic_Load();
    g_TONameSeparatorMacro[0] = 0x12;
    g_TONameSeparatorMacro[1] = 0x50;
    g_TONameSeparatorMacro[2] = 0;
    TOSetExeMessageWindowArea(1);
    for (i = 0; i < 8; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < 8; i++) {
        TOInitMacroCmd(i);
    }
    TOSetExeMessageWindowArea(0);
    for (i = 0; i < 8; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < 8; i++) {
        TOInitMacroCmd(i);
    }
    TODapsInit();
    TOMenuInit();
    TOBtlInit();
    g_TODebugPrintFlag = 0;
}

void TOReset1(void)
{
    int i;

    TOInitPadData();
    g_TOExeMessageWindowArea = 0;
    g_TOMessageWindowMode = 0;
    TOSetExeMessageWindowArea(1);
    for (i = 0; i < 8; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < 8; i++) {
        TOInitMacroCmd(i);
    }
    TOSetExeMessageWindowArea(0);
    for (i = 0; i < 8; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < 8; i++) {
        TOInitMacroCmd(i);
    }
    TOMenuInit();
    TOBtlInit();
    TODapsInit();
}

void TOReset2(void)
{
    TOSeqClearSlots();
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(0, g_TOSeqSysData);
    TkMenuSetSceneDataAdrs(1, g_TOSeqMenuData);
    TkMenuSetSceneDataAdrs(2, g_TOSeqBattleData);
    TOSeqInitParam();
}

extern int g_TOCursorColorHand;
extern int g_TOCursorColorMode4;
extern int g_TOCursorColorMode5;
extern u8 g_TOSeqColor0R;
extern u8 g_TOSeqColor0B;
extern u8 g_TOSeqColor0G;
extern u8 g_TOSeqColor0A;
extern u8 g_TkMenuColor0R;
extern u8 g_TkMenuColor0B;
extern u8 g_TkMenuColor0G;
extern u8 g_TkMenuColor0A;
extern u8 g_TkMenuColor1R;
extern u8 g_TkMenuColor1B;
extern u8 g_TkMenuColor1G;
extern u8 g_TkMenuColor1A;
extern s16 g_TOSeqComStrX;
extern s16 g_TOSeqComStrY;
extern int g_TkMenuMainPlateAColor0;
extern int g_TkMenuMainPlateAColor1;
extern int g_TkMenuMainPlateBColor0;
extern int g_TkMenuMainPlateBColor1;
extern int g_MenuItemTargetShadowColor0;
extern int g_MenuItemTargetShadowColor1;
extern int g_MenuItemTargetBackColor0;
extern int g_MenuItemTargetBackColor1;
extern int g_TOSeqInmLineColor0;
extern int g_TOSeqInmLineColor1;
extern int g_MenuItemTargetFrameColor0;
extern int g_MenuItemTargetFrameColor1;
extern int g_TOSeqCNamePltColor0;
extern int g_TOSeqCNamePltColor1;
extern s16 g_TOSeqCNameX;
extern s16 g_TOSeqCNameY;
extern s16 g_TOSeqCScrollX;
extern s16 g_TOSeqCScrollY;
extern s16 g_TOSeqCScrollW;
extern s16 g_TOSeqCScrollH;
extern int g_TOChrPlateAltColor0;
extern int g_TOChrPlateAltColor1;
extern s16 g_TOSeqSnoPltX;
extern s16 g_TOSeqSnoPltY;
extern s16 g_TOSeqSnoPltW;
extern s16 g_TOSeqSnoPltH;
extern int g_TOSeqSnoPltColor0;
extern int g_TOSeqSnoPltColor1;
extern s16 g_TOSeqSnoPltPosX;
extern s16 g_TOSeqSnoPltPosY;
extern int g_TOBtlStatusWinColorA0;
extern int g_TOBtlStatusWinColorA1;
extern int g_TOBtlStatusWinColorB0;
extern int g_TOBtlStatusWinColorB1;
extern int g_TOSeqColorDum54;
extern s16 g_TOSeqNumDum60;
extern const char g_TOSeqKeyColMssgWind0[];
extern const char g_TOSeqKeyColMssgWind1[];
extern const char g_TOSeqKeyCursorColorMode5[];
extern const char g_TOSeqKeyCursorColorMode4[];
extern const char g_TOSeqKeyCursorColorHand[];
extern const char g_TOSeqKeyColBsoPlt0[];
extern const char g_TOSeqKeyColBsoPlt1[];
extern const char g_TOSeqKeyColBitemPlt0[];
extern const char g_TOSeqKeyColBitemPlt1[];
extern const char g_TOSeqKeyColBabPlt0[];
extern const char g_TOSeqKeyColBabPlt1[];
extern const char g_TOSeqKeyColLmtPlt0[];
extern const char g_TOSeqKeyColLmtPlt1[];
extern const char g_TOSeqKeyColMenuBg[];
extern const char g_TOSeqKeyColMenuBg0[];
extern const char g_TOSeqKeyColMenuBg1[];
extern const char g_TOSeqKeyRectNamePlt[];
extern const char g_TOSeqKeyNumNamePltSpc[];
extern const char g_TOSeqKeyColNamePlt0[];
extern const char g_TOSeqKeyColNamePlt1[];
extern const char g_TOSeqKeyPosNameStr[];
extern const char g_TOSeqKeyPosHpTex[];
extern const char g_TOSeqKeyPosHpStr[];
extern const char g_TOSeqKeyPosMpTex[];
extern const char g_TOSeqKeyPosMpStr[];
extern const char g_TOSeqKeyPosSlvShape[];
extern const char g_TOSeqKeyPosSpStr[];
extern const char g_TOSeqKeyRectComPlt[];
extern const char g_TOSeqKeyColComPlt0[];
extern const char g_TOSeqKeyColComPlt1[];
extern const char g_TOSeqKeyNumComPltSpc[];
extern const char g_TOSeqKeyPosComStr[];
extern const char g_TOSeqKeyRectHelpSubPlt[];
extern const char g_TOSeqKeyColHelpSubPlt0[];
extern const char g_TOSeqKeyColHelpSubPlt1[];
extern const char g_TOSeqKeyRectHelpPlt[];
extern const char g_TOSeqKeyColHelpPlt0[];
extern const char g_TOSeqKeyColHelpPlt1[];
extern const char g_TOSeqKeyPosHelpStr[];
extern const char g_TOSeqKeyRectPlaceSubPlt[];
extern const char g_TOSeqKeyColPlaceSubPlt0[];
extern const char g_TOSeqKeyColPlaceSubPlt1[];
extern const char g_TOSeqKeyRectPlacePlt[];
extern const char g_TOSeqKeyColPlacePlt0[];
extern const char g_TOSeqKeyColPlacePlt1[];
extern const char g_TOSeqKeyPosPlaceShape[];
extern const char g_TOSeqKeyPosPlaceStr[];
extern const char g_TOSeqKeyColIsnmPlt[];
extern const char g_TOSeqKeyColIbnmPlt0[];
extern const char g_TOSeqKeyColIbnmPlt1[];
extern const char g_TOSeqKeyColInmLine[];
extern const char g_TOSeqKeyColInmPlt0[];
extern const char g_TOSeqKeyColInmPlt1[];
extern const char g_TOSeqKeyColCnamePlt0[];
extern const char g_TOSeqKeyColCnamePlt1[];
extern const char g_TOSeqKeyPosCname[];
extern const char g_TOSeqKeyRectCscroll[];
extern const char g_TOSeqKeyCol5NamePlt0[];
extern const char g_TOSeqKeyCol5NamePlt1[];
extern const char g_TOSeqKeyRectSnoPlt[];
extern const char g_TOSeqKeyColSnoPlt0[];
extern const char g_TOSeqKeyColSnoPlt1[];
extern const char g_TOSeqKeyPosSnoPlt[];
extern const char g_TOSeqKeyBtlWindowLayoutPos[];
extern const char g_TOSeqKeyBtlWinFrameColor0[];
extern const char g_TOSeqKeyBtlWinFrameColor1[];
extern const char g_TOSeqKeyBtlStatusWinPos[];
extern const char g_TOSeqKeyBtlStatusWinWidth[];
extern const char g_TOSeqKeyBtlStatusWinRowStep[];
extern const char g_TOSeqKeyBtlStatusWinColorA0[];
extern const char g_TOSeqKeyBtlStatusWinColorA1[];
extern const char g_TOSeqKeyBtlStatusWinColorB0[];
extern const char g_TOSeqKeyBtlStatusWinColorB1[];
extern const char g_TOSeqKeyBtlStatusWinPartOfs[];
extern const char g_TOSeqKeyBtlParamPlateRect[];
extern const char g_TOSeqKeyBtlParamPlateColor[];
extern const char g_TOSeqKeyBtlParamHpIconOfs[];
extern const char g_TOSeqKeyBtlParamHpValueOfs[];
extern const char g_TOSeqKeyBtlParamMpIconOfs[];
extern const char g_TOSeqKeyBtlParamMpValueOfs[];
extern const char g_TOSeqKeyBtlGaugeFrameRect[];
extern const char g_TOSeqKeyDum54[];
extern const char g_TOSeqKeyBtlGaugeFillRect[];
extern const char g_TOSeqKeyBtlSummonListRect[];
extern const char g_TOSeqKeyBtlSummonListRowPitch[];
extern const char g_TOSeqKeyBtlSummonPrimNameOfs[];
extern const char g_TOSeqKeyBtlChangePrimShapeOfs[];
extern const char g_TOSeqKeyBtlSummonPrimPlateOfs[];
extern const char g_TOSeqKeyBtlCtbWindowPos[];
extern const char g_TOSeqKeyDum60[];

extern s16 g_TOChrPlateWidth;
extern int g_TOChrPlateColor0;
extern int g_TOChrPlateColor1;
extern s16 g_TOChrPlateNameX;
extern s16 g_TOChrPlateNameY;
extern s16 g_TOChrPlateApBaseX;
extern s16 g_TOChrPlateApBaseY;
extern s16 g_TOChrPlateSLvValueDX;
extern s16 g_TOChrPlateSLvValueDY;
extern int g_TOHelpPlateColor0;
extern int g_TOHelpPlateColor1;
extern s16 g_TOHelpTextOfsX;
extern s16 g_TOHelpTextOfsY;

void TOSeqInitParam(void)
{
    s16 dummy;

    TOSeqGetColor(1, g_TOSeqKeyColMssgWind0, &g_TOSeqWindowColor0);
    TOSeqGetColor(1, g_TOSeqKeyColMssgWind1, &g_TOSeqWindowColor1);
    TOSeqGetColor(1, g_TOSeqKeyCursorColorMode5, &g_TOCursorColorMode5);
    TOSeqGetColor(1, g_TOSeqKeyCursorColorMode4, &g_TOCursorColorMode4);
    TOSeqGetColor(1, g_TOSeqKeyCursorColorHand, &g_TOCursorColorHand);
    TOSeqGetColor(1, g_TOSeqKeyColBsoPlt0, &g_TOSeqShapeKindGroup0ColorA);
    TOSeqGetColor(1, g_TOSeqKeyColBsoPlt1, &g_TOSeqShapeKindGroup0ColorB);
    TOSeqGetColor(1, g_TOSeqKeyColBitemPlt0, &g_TOSeqShapeKindGroup1ColorA);
    TOSeqGetColor(1, g_TOSeqKeyColBitemPlt1, &g_TOSeqShapeKindGroup1ColorB);
    TOSeqGetColor(1, g_TOSeqKeyColBabPlt0, &g_TOSeqShapeKindGroup2ColorA);
    TOSeqGetColor(1, g_TOSeqKeyColBabPlt1, &g_TOSeqShapeKindGroup2ColorB);
    TOSeqGetColor(1, g_TOSeqKeyColLmtPlt0, &g_TOSeqShapeKindGroup3ColorA);
    TOSeqGetColor(1, g_TOSeqKeyColLmtPlt1, &g_TOSeqShapeKindGroup3ColorB);
    TOSeqGetColorRGBA(1, g_TOSeqKeyColMenuBg, &g_TOSeqColor0R, &g_TOSeqColor0G, &g_TOSeqColor0B, &g_TOSeqColor0A);
    TOSeqGetColorRGBA(1, g_TOSeqKeyColMenuBg0, &g_TkMenuColor0R, &g_TkMenuColor0G, &g_TkMenuColor0B, &g_TkMenuColor0A);
    TOSeqGetColorRGBA(1, g_TOSeqKeyColMenuBg1, &g_TkMenuColor1R, &g_TkMenuColor1G, &g_TkMenuColor1B, &g_TkMenuColor1A);
    TOSeqGetRect(1, g_TOSeqKeyRectNamePlt, &g_TkMenuMainBaseX, &g_TkMenuMainBaseY, &g_TOChrPlateWidth, &dummy);
    TOSeqGetNum(1, g_TOSeqKeyNumNamePltSpc, &g_TkMenuMainRowStep);
    TOSeqGetColor(1, g_TOSeqKeyColNamePlt0, &g_TOChrPlateColor0);
    TOSeqGetColor(1, g_TOSeqKeyColNamePlt1, &g_TOChrPlateColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosNameStr, &g_TOChrPlateNameX, &g_TOChrPlateNameY);
    TOSeqGetPoint(1, g_TOSeqKeyPosHpTex, &g_TOChrPlateHpIconX, &g_TOChrPlateHpIconY);
    TOSeqGetPoint(1, g_TOSeqKeyPosHpStr, &g_TOChrPlateHpX, &g_TOChrPlateHpY);
    TOSeqGetPoint(1, g_TOSeqKeyPosMpTex, &g_TOChrPlateMpIconX, &g_TOChrPlateMpIconY);
    TOSeqGetPoint(1, g_TOSeqKeyPosMpStr, &g_TOChrPlateMpX, &g_TOChrPlateMpY);
    TOSeqGetPoint(1, g_TOSeqKeyPosSlvShape, &g_TOChrPlateApBaseX, &g_TOChrPlateApBaseY);
    TOSeqGetPoint(1, g_TOSeqKeyPosSpStr, &g_TOChrPlateSLvValueDX, &g_TOChrPlateSLvValueDY);
    TOSeqGetRect(1, g_TOSeqKeyRectComPlt, &g_MenuMainCmdWindowX, &g_MenuMainCmdWindowY, &g_TOMesBoxW, &g_TOMesBoxH);
    TOSeqGetColor(1, g_TOSeqKeyColComPlt0, &g_TOMesBoxColor0);
    TOSeqGetColor(1, g_TOSeqKeyColComPlt1, &g_TOMesBoxColor1);
    TOSeqGetNum(1, g_TOSeqKeyNumComPltSpc, &g_MenuMainOptionRowStep);
    TOSeqGetPoint(1, g_TOSeqKeyPosComStr, &g_TOSeqComStrX, &g_TOSeqComStrY);
    TOSeqGetRect(1, g_TOSeqKeyRectHelpSubPlt, &g_TOHelpWinX, &g_TOHelpWinY, &g_TOHelpWinW, &dummy);
    TOSeqGetColor(1, g_TOSeqKeyColHelpSubPlt0, &g_TOHelpWinColor0);
    TOSeqGetColor(1, g_TOSeqKeyColHelpSubPlt1, &g_TOHelpWinColor1);
    TOSeqGetRect(1, g_TOSeqKeyRectHelpPlt, &g_TOHelpPlateX, &g_TOHelpPlateY, &g_TOHelpPlateW, &dummy);
    TOSeqGetColor(1, g_TOSeqKeyColHelpPlt0, &g_TOHelpPlateColor0);
    TOSeqGetColor(1, g_TOSeqKeyColHelpPlt1, &g_TOHelpPlateColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosHelpStr, &g_TOHelpTextOfsX, &g_TOHelpTextOfsY);
    TOSeqGetRect(1, g_TOSeqKeyRectPlaceSubPlt, &g_TkMenuMainPlateAX, &g_TkMenuMainPlateAY, &g_TkMenuMainPlateAW, &dummy);
    TOSeqGetColor(1, g_TOSeqKeyColPlaceSubPlt0, &g_TkMenuMainPlateAColor0);
    TOSeqGetColor(1, g_TOSeqKeyColPlaceSubPlt1, &g_TkMenuMainPlateAColor1);
    TOSeqGetRect(1, g_TOSeqKeyRectPlacePlt, &g_TkMenuMainPlateBX, &g_TkMenuMainPlateBY, &g_TkMenuMainPlateBW, &dummy);
    TOSeqGetColor(1, g_TOSeqKeyColPlacePlt0, &g_TkMenuMainPlateBColor0);
    TOSeqGetColor(1, g_TOSeqKeyColPlacePlt1, &g_TkMenuMainPlateBColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosPlaceShape, &g_TkMenuMainPlateBIconOfsX, &g_TkMenuMainPlateBIconOfsY);
    TOSeqGetPoint(1, g_TOSeqKeyPosPlaceStr, &g_TkMenuMainPlateBTextOfsX, &g_TkMenuMainPlateBTextOfsY);
    TOSeqGetColor(1, g_TOSeqKeyColIsnmPlt, &g_MenuItemTargetShadowColor0);
    TOSeqGetColor(1, g_TOSeqKeyColIsnmPlt, &g_MenuItemTargetShadowColor1);
    TOSeqGetColor(1, g_TOSeqKeyColIbnmPlt0, &g_MenuItemTargetBackColor0);
    TOSeqGetColor(1, g_TOSeqKeyColIbnmPlt1, &g_MenuItemTargetBackColor1);
    TOSeqGetColor(1, g_TOSeqKeyColInmLine, &g_TOSeqInmLineColor0);
    TOSeqGetColor(1, g_TOSeqKeyColInmLine, &g_TOSeqInmLineColor1);
    TOSeqGetColor(1, g_TOSeqKeyColInmPlt0, &g_MenuItemTargetFrameColor0);
    TOSeqGetColor(1, g_TOSeqKeyColInmPlt1, &g_MenuItemTargetFrameColor1);
    TOSeqGetColor(1, g_TOSeqKeyColCnamePlt0, &g_TOSeqCNamePltColor0);
    TOSeqGetColor(1, g_TOSeqKeyColCnamePlt1, &g_TOSeqCNamePltColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosCname, &g_TOSeqCNameX, &g_TOSeqCNameY);
    TOSeqGetRect(1, g_TOSeqKeyRectCscroll, &g_TOSeqCScrollX, &g_TOSeqCScrollY, &g_TOSeqCScrollW, &g_TOSeqCScrollH);
    TOSeqGetColor(1, g_TOSeqKeyCol5NamePlt0, &g_TOChrPlateAltColor0);
    TOSeqGetColor(1, g_TOSeqKeyCol5NamePlt1, &g_TOChrPlateAltColor1);
    TOSeqGetRect(1, g_TOSeqKeyRectSnoPlt, &g_TOSeqSnoPltX, &g_TOSeqSnoPltY, &g_TOSeqSnoPltW, &g_TOSeqSnoPltH);
    TOSeqGetColor(1, g_TOSeqKeyColSnoPlt0, &g_TOSeqSnoPltColor0);
    TOSeqGetColor(1, g_TOSeqKeyColSnoPlt1, &g_TOSeqSnoPltColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosSnoPlt, &g_TOSeqSnoPltPosX, &g_TOSeqSnoPltPosY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlWindowLayoutPos, &g_TOBtlWindowLayoutPosX, &g_TOBtlWindowLayoutPosY);
    TOSeqGetColor(2, g_TOSeqKeyBtlWinFrameColor0, &g_TOBtlWinFrameColor0);
    TOSeqGetColor(2, g_TOSeqKeyBtlWinFrameColor1, &g_TOBtlWinFrameColor1);
    TOSeqGetPoint(2, g_TOSeqKeyBtlStatusWinPos, &g_TOBtlStatusWinX, &g_TOBtlStatusWinY);
    TOSeqGetNum(2, g_TOSeqKeyBtlStatusWinWidth, &g_TOBtlStatusWinWidth);
    TOSeqGetNum(2, g_TOSeqKeyBtlStatusWinRowStep, &g_TOBtlStatusWinRowStep);
    TOSeqGetColor(2, g_TOSeqKeyBtlStatusWinColorA0, &g_TOBtlStatusWinColorA0);
    TOSeqGetColor(2, g_TOSeqKeyBtlStatusWinColorA1, &g_TOBtlStatusWinColorA1);
    TOSeqGetColor(2, g_TOSeqKeyBtlStatusWinColorB0, &g_TOBtlStatusWinColorB0);
    TOSeqGetColor(2, g_TOSeqKeyBtlStatusWinColorB1, &g_TOBtlStatusWinColorB1);
    TOSeqGetPoint(2, g_TOSeqKeyBtlStatusWinPartOfs, &g_TOBtlStatusWinPartOfsX, &g_TOBtlStatusWinPartOfsY);
    TOSeqGetRect(2, g_TOSeqKeyBtlParamPlateRect, &g_TOBtlStatusWinParamOfsX, &g_TOBtlStatusWinParamOfsY, &g_TOBtlParamPlateW, &g_TOBtlParamPlateH);
    TOSeqGetColorRGBA(2, g_TOSeqKeyBtlParamPlateColor, &g_TOBtlParamPlateColorR, &g_TOBtlParamPlateColorG, &g_TOBtlParamPlateColorB, &g_TOBtlParamPlateColorA);
    TOSeqGetPoint(2, g_TOSeqKeyBtlParamHpIconOfs, &g_TOBtlParamPlateHpIconOfsX, &g_TOBtlParamPlateHpIconOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlParamHpValueOfs, &g_TOBtlParamPlateHpValueOfsX, &g_TOBtlParamPlateHpValueOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlParamMpIconOfs, &g_TOBtlParamPlateMpIconOfsX, &g_TOBtlParamPlateMpIconOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlParamMpValueOfs, &g_TOBtlParamPlateMpValueOfsX, &g_TOBtlParamPlateMpValueOfsY);
    TOSeqGetRect(2, g_TOSeqKeyBtlGaugeFrameRect, &g_TOBtlGaugeFrameX, &g_TOBtlGaugeFrameY, &g_TOBtlGaugeFrameW, &g_TOBtlGaugeFrameH);
    TOSeqGetColor(2, g_TOSeqKeyDum54, &g_TOSeqColorDum54);
    TOSeqGetRect(2, g_TOSeqKeyBtlGaugeFillRect, &g_TOBtlGaugeFillOfsX, &g_TOBtlGaugeFillOfsY, &g_TOBtlGaugeFillW, &g_TOBtlGaugeFillH);
    TOSeqGetRect(2, g_TOSeqKeyBtlSummonListRect, &g_TOBtlSummonListX, &g_TOBtlChangeListY, &g_TOBtlSummonPrimW, &g_TOBtlSummonPrimH);
    TOSeqGetNum(2, g_TOSeqKeyBtlSummonListRowPitch, &g_TOBtlSummonListRowPitch);
    TOSeqGetPoint(2, g_TOSeqKeyBtlSummonPrimNameOfs, &g_TOBtlChangePrimNameOfsX, &g_TOBtlSummonPrimNameOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlChangePrimShapeOfs, &g_TOBtlChangePrimShapeOfsX, &g_TOBtlChangePrimShapeOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlSummonPrimPlateOfs, &g_TOBtlSummonPrimPlateOfsX, &g_TOBtlSummonPrimPlateOfsY);
    TOSeqGetPoint(2, g_TOSeqKeyBtlCtbWindowPos, &g_TOBtlCtbWindowX, &g_TOBtlCtbWindowY);
    TOSeqGetNum(2, g_TOSeqKeyDum60, &g_TOSeqNumDum60);
}

void TOSetExeMessageWindowArea(int a)
{
    int i;

    if (a == 0) {
        for (i = 7; i >= 0; i--) {
            g_TOMessageWindows[i] = &g_TOMessageWindowBufA[i];
        }
    } else {
        for (i = 7; i >= 0; i--) {
            g_TOMessageWindows[i] = &g_TOMessageWindowBufB[i];
        }
    }
    TOStoreExeMessageWindowArea(a);
    TOSetExeWindowArea(a);
    TOSetExeMessageArea(a);
}

void func_0020A758(void) {
}

s32 TOGetInternationalBaseDicType(void)
{
    s32 type;

    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            type = 0;
        } else {
            type = 4;
        }
    } else {
        type = 4;
    }
    return type;
}

s32 TOGetExeMessageWindowArea(void)
{
    return g_TOExeMessageWindowArea;
}

void TOStoreExeMessageWindowArea(s32 v)
{
    g_TOExeMessageWindowArea = v;
}

void TOInitSceneMessageWindow(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        R4PT(i)->window->active = 0;
        R4PT(i)->message->open = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->window->state = 0;
        R4PT(i)->message->state = 0;
        R4PT(i)->input->state = 0;
    }
}

void TOTermNop(void) {
}

void TOInitMessageWindow(int i)
{
    memset(g_TOMessageWindows[i], 0, 0x1C);
    R4PT(i)->window = TOGetWindowStructAdrs(i);
    R4PT(i)->message = _TOGetMessageStructAdrs(i);
    R4PT(i)->input = _TOGetSelectStructAdrs(i);
    memset(R4PT(i)->window, 0, 0x5C);
    TOInitMessage(i);
    R4PT(i)->window->id = i;
    R4PT(i)->message->id = i;
    g_TOMessageWindows[i]->priority = -1;
    R4PT(i)->message->handlePad = TOFuncPadMessageNewPage;
}

void TOOpenMessageWindow(int w)
{
    g_TOMessageWindows[w]->active = 1;
    TOOpenWindow(w);
    TOOpenMessage(w);
}

void TOCloseMessageWindow(int i)
{
    TOCloseWindow(i);
    TOCloseMessage(i);
}

void TOClearMessageSlot(int i)
{
    R4PT(i)->window->active = 0;
    R4PT(i)->message->open = 0;
    R4PT(i)->input->b0 = 0;
    R4PT(i)->window->state = 0;
    R4PT(i)->message->state = 0;
    R4PT(i)->input->state = 0;
}

void TOControlMessageWindow(void)
{
    int i;
    int r;

    TOGetPadStatus();
    for (i = 0; i < 8; i++) {
        if (g_TOMessageWindows[i]->active != 0) {
            r = TOControlWindow(i);
            TOControlMessage(i);
            if (r != 0) {
                TOSetMessageFunc(i, R4PT(i)->window->state);
            }
            if (g_TOMessageWindows[i]->hasFocus == 1) {
                TOGetControlPadStatus(i);
            }
        }
    }
}

void TODrawMessageWindow(void)
{
    s16 area[8];
    int i;

    TOSetAddPkt();
    TOTransTexture();
    TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, 0xF0000);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(area);
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOBtlInitGS();
    for (i = 0; i < 8; i++) {
        if ((MsGetSaveMenu()->options.flags >> 9 & 1) || g_TOMessageWindows[i]->message->type != 2
            || (g_TOMessageWindows[i]->message->fontMode != 1 && g_TOMessageWindows[i]->message->fontMode != 3) || g_TOMessageWindows[i]->message->albhed == 0x4000
            || g_TOMessageWindows[i]->message->alwaysDraw != 0 || g_TOExeMessageWindowArea != 0) {
            TODrawWindow(i);
            TODrawMessage(i);
        }
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TODrawBtlWindow();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TODrawNumberQueue();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    if (g_TODebugPrintFlag != 0) {
        TOMkpPadButtonState(0xA, 0x172);
    }
    TOClosePktbuff();
    TODrawKick();
    toPad.scanRequest = 1;
    TOInitAddPkt();
    TODapsDraw();
}

void TOControlMessageWindowForMenu(void)
{
    int i;
    int r;

    for (i = 0; i < 8; i++) {
        if (g_TOMessageWindows[i]->active != 0) {
            r = TOControlWindow(i);
            TOControlMessage(i);
            if (r != 0) {
                TOSetMessageFunc(i, R4PT(i)->window->state);
            }
            if (g_TOMessageWindows[i]->hasFocus == 1) {
                TOGetControlPadStatus(i);
            }
        }
    }
}

void TODrawMessageWindowForMenu(void)
{
    s16 area[8];
    int i;

    TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, 0xF0000);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(area);
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOBtlInitGS();
    for (i = 0; i < 8; i++) {
        if ((MsGetSaveMenu()->options.flags >> 9 & 1) || g_TOMessageWindows[i]->message->type != 2
            || (g_TOMessageWindows[i]->message->fontMode != 1 && g_TOMessageWindows[i]->message->fontMode != 3) || g_TOMessageWindows[i]->message->albhed == 0x4000
            || g_TOMessageWindows[i]->message->alwaysDraw != 0 || g_TOExeMessageWindowArea != 0) {
            TODrawWindow(i);
            TODrawMessage(i);
        }
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOClosePktbuff();
    TODrawKick();
    toPad.scanRequest = 1;
}

void TOAllCloseMessageWindow(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        TOCloseWindow(i);
        TOCloseMessage(i);
    }
}

void TOAllClearMessageWindow(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        R4PT(i)->window->active = 0;
        R4PT(i)->message->open = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->window->state = 0;
        R4PT(i)->message->state = 0;
        R4PT(i)->input->state = 0;
    }
}

void TOSetMessageWindowType(int i, int mode, int v)
{
    TOSetWindowKind(i, mode);
    TOSetMessageType(i, v);
}

void TOSetMessageWindowPosition(int i, int align, int x, int y)
{
    int k;
    s16 w;
    s16 h;
    int maxy;
    int tw;
    int th;

    R4PT(i)->align = align;
    R4PT(i)->x = x;
    R4PT(i)->y = y;
    R4PT(i)->message->align = align;
    R4PT(i)->message->posX = x;
    R4PT(i)->message->posY = y;

    k = R4PT(i)->window->style;
    tw = R4PT(i)->message->w;
    th = R4PT(i)->message->h;
    w = g_TOMessageWindowFrameTable[k].x + g_TOMessageWindowFrameTable[k].w;
    h = g_TOMessageWindowFrameTable[k].y + g_TOMessageWindowFrameTable[k].h;
    w += tw;
    h += th;

    switch (align) {
    case 0:
        break;
    case 4:
        x -= (s16)(w / 2);
        y -= (s16)(h / 2);
        break;
    case 2:
        x -= w;
        break;
    case 3:
        x -= w;
        /* fallthrough */
    case 1:
        y -= h;
        break;
    }

    w = MENU_CLAMP(w, 0, 0x1FF);
    x = MENU_CLAMP(x, 0, 0x1FF - w);
    if (TOGetMessageWindowMode() == 1) {
        h = MENU_CLAMP(h, 4, 0x7F);
        y = MENU_CLAMP(y, 4, 0x7B - h);
    } else {
        h = MENU_CLAMP(h, 4, 0x19F);
        y = MENU_CLAMP(y, 4, 0x19B - h);
    }
    TOPlaceMessageWindow(i, x, y, w, h);
}

void TOSetMessageWindowPositionRect(int i, int align, int x, int y, int w, int h)
{
    switch (align) {
    case 0:
        break;
    case 4:
        x -= w / 2;
        y -= h / 2;
        break;
    case 2:
        x -= w;
        break;
    case 3:
        x -= w;
        /* fallthrough */
    case 1:
        y -= h;
        break;
    }
    w = MENU_CLAMP(w, 0, 0x1FF);
    h = MENU_CLAMP(h, 4, 0x19B);
    x = MENU_CLAMP(x, 0, 0x1FF - w);
    y = MENU_CLAMP(y, 4, 0x19B - h);
    TOPlaceMessageWindow(i, x, y, w, h);
}

int TOGetMessageWindowWH(int font, u8 *text)
{
    s16 size[2];
    int k = R4PT(font)->window->style;
    s16 x = g_TOMessageWindowFrameTable[k].x + g_TOMessageWindowFrameTable[k].w;
    s16 y = g_TOMessageWindowFrameTable[k].y + g_TOMessageWindowFrameTable[k].h;

    _TOGetMessageWH(font, text, &size[0], &size[1], R4PT(font)->message->fontMode, 0);
    x += R4PT(font)->message->textW;
    y += R4PT(font)->message->textH;
    return (y << 16) | x;
}

void TOPlaceMessageWindow(int id, int x, int y, int w, int h)
{
    TOSetWindowRect(id, x, y, w, h);
    if (TOGetMessageWindowMode() == 1) {
        TOSetMessageArea(id, x, y, w, h);
    } else {
        int k = R4PT(id)->window->style;
        int dx = (s16)g_TOMessageWindowFrameTable[k].x;
        int dy = (s16)g_TOMessageWindowFrameTable[k].y;

        TOSetMessageArea(id, x + dx, y + dy, w - (dx + (s16)g_TOMessageWindowFrameTable[k].w), h - (dy + (s16)g_TOMessageWindowFrameTable[k].h));
    }
}

void TOSetSelectMessageWindow(int i, int a, int b, int c)
{
    R4PT(i)->message->inputMode = MESSAGE_INPUT_CHOICE;
    R4PT(i)->input->state = 0;
    R4PT(i)->input->cursor = a;
    R4PT(i)->input->cancelCursor = b;
    R4PT(i)->input->choiceCount = 0;
    R4PT(i)->input->requiredChoices = c;
    R4PT(i)->message->handlePad = TOFuncPadMessageSelect;
}

void TOSetInputValueMessageWindow(int i, int x, int y, int v)
{
    int n;

    if (x < 8) {
        n = x;
        if (n < 0) {
            n = 0;
        }
    } else {
        n = 7;
    }
    if (y < 8) {
        if (y < 0) {
            y = 0;
        }
    } else {
        y = 7;
    }
    R4PT(i)->input->cursor = n;
    R4PT(i)->input->cancelCursor = y;
    R4PT(i)->input->initialValue = v;
    R4PT(i)->message->handlePad = TOFuncPadMessageInputValue;
    R4PT(i)->input->value = v;
}

void TOSetMessageWindowPriority(int i, int v)
{
    g_TOMessageWindows[i]->priority = v;
}

void TOSortMessageWindowPriority(s16 *out)
{
    struct {
        s16 id;
        s16 pri;
    } arr[8], tmp;
    int i, j;

    for (i = 0; i < 8; i++) {
        arr[i].id = 0x7FFF;
        arr[i].pri = 0x7FFF;
    }
    for (i = 0; i < 8; i++) {
        R4Ptrs *p = g_TOMessageWindows[i];

        if (p->active == 1) {
            arr[i].id = i;
            arr[i].pri = p->priority;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (arr[j].pri < arr[i].pri) {
                tmp.id = arr[i].id;
                tmp.pri = arr[i].pri;
                arr[i].id = arr[j].id;
                arr[i].pri = arr[j].pri;
                arr[j].id = tmp.id;
                arr[j].pri = tmp.pri;
            }
        }
    }
    memset(out, -1, 0x10);
    for (i = 0; i < 8 && arr[i].id != 0x7FFF; i++) {
        *out++ = arr[i].id;
    }
}

void TOSetMessageWindowFocus(int i)
{
    int j;

    for (j = 0; j < 8; j++) {
        g_TOMessageWindows[j]->hasFocus = 0;
    }
    g_TOMessageWindows[i]->hasFocus = 1;
}

void TOSetMessageWindowMode(s32 v)
{
    g_TOMessageWindowMode = v;
}

s32 TOGetMessageWindowMode(void)
{
    return g_TOMessageWindowMode;
}

void TOInitLanguage(void)
{
    switch (FFXGetLang()) {
    case 0:
        switch (FFXGetAsiaMode()) {
        case 0:
            g_TOLang = 0;
            g_TOLangSwapFlag = 1;
            g_TOVideoMode = 0;
            break;
        case 1:
            g_TOLang = 0x11;
            g_TOLangSwapFlag = 1;
            g_TOVideoMode = 0;
            break;
        case 2:
            g_TOLang = 0x12;
            g_TOLangSwapFlag = 1;
            g_TOVideoMode = 0;
            break;
        }
        break;
    case 1:
        g_TOLang = 1;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 0;
        break;
    case 6:
        g_TOLang = 2;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 1;
        break;
    case 2:
        g_TOLang = 3;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 1;
        break;
    case 3:
        g_TOLang = 4;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 1;
        break;
    case 4:
        g_TOLang = 5;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 1;
        break;
    case 5:
        g_TOLang = 6;
        g_TOLangSwapFlag = 0;
        g_TOVideoMode = 1;
        break;
    }
}

s32 TOGetFFXLang(void)
{
    return g_TOLang;
}

s32 TOGetFFXLangSwapFlag(void)
{
    return g_TOLangSwapFlag;
}

s32 TOGetFFXVideoMode(void)
{
    return g_TOVideoMode;
}

u8 *TOGetFontImageAdrs(int i)
{
    return g_TOFonts[i].pixels;
}

u8 *TOGetFontWidthTblAdrs(int i)
{
    return g_TOFonts[i].widths;
}

void *TOGetMenuTexAdrs(void)
{
    return g_TOMenuTexAdrs;
}

void *TOGetBtlMenuTexAdrs(void)
{
    return g_TOBtlMenuTexAdrs;
}

void *TOGetStrTexAdrs(void)
{
    return g_TOStrTexAdrs;
}

void *TOGetIconTexAdrs(void)
{
    return g_TOIconTexAdrs;
}

void *TOGetClutPackAdrs(void)
{
    return g_TOClutPackAdrs;
}

void *TOGetSeqSysAdrs(void)
{
    return &g_TOSeqSysData;
}

void *TOGetSeqMenuAdrs(void)
{
    return &g_TOSeqMenuData;
}

void *TOGetSeqBattleAdrs(void)
{
    return &g_TOSeqBattleData;
}

void TOSwapInternationalEnvInit(int a)
{
    MsSetSaveConfigEnglish(a);
    g_TOSwapEnvNBState = 0;
    switch (a) {
    case 1:
        g_TOSwapEnvLanguage = 4;
        break;
    default:
        g_TOSwapEnvLanguage = 0x12;
        break;
    }
    g_TOSwapEnvDone = 0;
    g_TOSwapEnvExecFlag = 0;
    g_TOSwapEnvBattleReadIdx = 0;
}

s32 TOSwapInternationalEnvExec(void)
{
    g_TOSwapEnvExecFlag = 1;
    TODVDFileRead(g_TOSwapEnvLanguage, 0xB, TOGetMenuTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 0xA, TOGetBtlMenuTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 0xF, TOGetStrTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 0xE, TOGetIconTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 8, TOGetClutPackAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 6, g_TOChangeMacroBuf);
    TODVDFileRead(g_TOSwapEnvLanguage, 5, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, 7, g_TOSjisConvTable);
    TOSeqInitAllScene(2);
    TODVDFileRead(g_TOSwapEnvLanguage, 0x16, g_TOSeqBattleData);
    TkMenuSetSceneDataAdrs(2, g_TOSeqBattleData);
    TOSeqInitParam();
    MsBattleReadData();
    g_TOSwapEnvExecFlag = 0;
    g_TOSwapEnvDone = 1;
    return 1;
}

s32 TOSwapInternationalEnvExecNonBlock(void)
{
    s32 *st = &g_TOSwapEnvNBState;

    switch (*st) {
    case 0:
        g_TOSwapEnvExecFlag = 1;
        *st = 1;
        break;
    case 1:
        *st = 2;
        break;
    case 2:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 0xB, TOGetMenuTexAdrs());
        *st = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            *st = 4;
        }
        break;
    case 4:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 0xA, TOGetBtlMenuTexAdrs());
        *st = 5;
        break;
    case 5:
        if (TODVDFileReadPoll() == 0) {
            *st = 6;
        }
        break;
    case 6:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 0xF, TOGetStrTexAdrs());
        *st = 7;
        break;
    case 7:
        if (TODVDFileReadPoll() == 0) {
            *st = 8;
        }
        break;
    case 8:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 0xE, TOGetIconTexAdrs());
        *st = 9;
        break;
    case 9:
        if (TODVDFileReadPoll() == 0) {
            *st = 10;
        }
        break;
    case 10:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 8, TOGetClutPackAdrs());
        *st = 11;
        break;
    case 11:
        if (TODVDFileReadPoll() == 0) {
            *st = 12;
        }
        break;
    case 12:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 6, g_TOChangeMacroBuf);
        *st = 13;
        break;
    case 13:
        if (TODVDFileReadPoll() == 0) {
            *st = 14;
        }
        break;
    case 14:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 5, TOGetFFXToAlbhedTblAdrs());
        *st = 15;
        break;
    case 15:
        if (TODVDFileReadPoll() == 0) {
            *st = 16;
        }
        break;
    case 16:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 7, g_TOSjisConvTable);
        *st = 17;
        break;
    case 17:
        if (TODVDFileReadPoll() == 0) {
            *st = 18;
        }
        break;
    case 18:
        TOSeqInitAllScene(2);
        *st = 19;
        /* fallthrough */
    case 19:
        TODVDFileStartRead(g_TOSwapEnvLanguage, 0x16, g_TOSeqBattleData);
        *st = 20;
        break;
    case 20:
        if (TODVDFileReadPoll() == 0) {
            *st = 21;
        }
        break;
    case 21:
        TkMenuSetSceneDataAdrs(2, g_TOSeqBattleData);
        TOSeqInitParam();
        *st = 22;
        break;
    case 22:
        *st = 23;
        g_TOSwapEnvBattleReadIdx = 0;
        break;
    case 23:
        if (MsBattleReadDataNB(g_TOSwapEnvBattleReadIdx) != 0) {
            *st = 24;
        } else {
            *st = 26;
        }
        break;
    case 24:
        if (GetCD()->f8(1) == 0) {
            *st = 25;
        }
        break;
    case 25:
        *st = 23;
        g_TOSwapEnvBattleReadIdx++;
        break;
    case 26:
        *st = 27;
        break;
    case 27:
        *st = 28;
        break;
    case 28:
        g_TOSwapEnvDone = 1;
        g_TOSwapEnvExecFlag = 0;
        break;
    }
    if (g_TODebugPrintFlag) {
        TODapsSetPos(0x1E, 0x1E);
        TODapsPrintf(g_TOSwapEnvReadStateFmt, g_TOSwapEnvNBState);
        TODapsPrintf(g_TOSwapEnvCountFmt, g_TOSwapEnvBattleReadIdx);
    }
    return g_TOSwapEnvDone;
}

s32 TOGetSwapEnvExecFlag(void)
{
    return g_TOSwapEnvExecFlag;
}

int TOGetMenuLangFileGroup(void)
{
    int r = TOGetFFXLangSwapFlag();

    if (r == 1 && MsGetSaveConfigEnglish() == r) {
        return 4;
    }
    return 0x12;
}

void TOSwapInternationalEnvInitMenu(int a)
{
    MsSetSaveConfigEnglish(a);
    g_TOSwapEnvMenuState = 0;
    switch (a) {
    case 1:
        g_TOSwapEnvMenuLanguage = 4;
        break;
    default:
        g_TOSwapEnvMenuLanguage = 0x12;
        break;
    }
    g_TOSwapEnvMenuDone = 0;
}

int TOSwapInternationalEnvExecMenu(void)
{
    s32 *st = &g_TOSwapEnvMenuState;

    switch (*st) {
    case 0:
        *st = 1;
        break;
    case 1:
        *st = 2;
        break;
    case 2:
        TODVDFileStartRead(g_TOSwapEnvMenuLanguage, 0xD, MENU_ATEL_TEXT);
        *st = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            *st = 6;
        }
        break;
    case 6:
        g_TOSwapEnvMenuDone = 1;
        break;
    }
    return g_TOSwapEnvMenuDone;
}
