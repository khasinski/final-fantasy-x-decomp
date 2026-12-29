/* tu_231 0x209460-0x20cc98: low; ~TOSetExeWindowArea (config/tu_map.tsv) */
/* Core of the TO message and window system. It loads the fonts, textures, tables and layout data at boot and sets the
 * language. Eight message windows, each a frame with a text and a choice or number input, are updated and drawn from
 * the main loop and, by separate functions, from the menu; the main loop version also draws the battle windows. The
 * last part reloads the language files from disc when the text switches between Japanese and English. */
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
#include "ffx/menu_screens.h"
#include "ffx/op_pad.h"
#include "ffx/message_codes.h"

enum { ANCHOR_TOP_LEFT, ANCHOR_BOTTOM_LEFT, ANCHOR_TOP_RIGHT, ANCHOR_BOTTOM_RIGHT, ANCHOR_CENTER };
enum { PRIORITY_UNUSED = 0x7FFF };

void TOSortMessageWindowPriority(s16 *order);

void TOClearWindowSlot(s32 id)
{
    memset(g_TOWindows[id], 0, sizeof(MenuSlot));
}

void TOSetExeWindowArea(int area)
{
    int i;

    if (area == TO_AREA_FIELD) {
        for (i = TO_MESSAGE_SLOTS - 1; i >= 0; i--) {
            g_TOWindows[i] = &g_TOWindowBufA[i];
        }
    } else {
        for (i = TO_MESSAGE_SLOTS - 1; i >= 0; i--) {
            g_TOWindows[i] = &g_TOWindowBufB[i];
        }
    }
}

void TOSnapWindowRect(MenuSlot *window)
{
    window->progress = 0x1000;
    window->cur[0] = window->target[0];
    window->cur[1] = window->target[1];
    window->cur[2] = window->target[2];
    window->cur[3] = window->target[3];
}

MenuSlot *TOGetWindowStructAdrs(s32 id)
{
    return g_TOWindows[id];
}

void TOOpenWindow(int id)
{
    MenuSlot *window = g_TOWindows[id];

    window->active = 1;
    window->state = TO_MSG_IDLE;
    window->init(window);
    window = g_TOWindows[id];
    window->state = TO_MSG_OPENING;
    window->update = window->opening;
}

int TOControlWindow(int id)
{
    MenuSlot *window = g_TOWindows[id];

    if (window->active == 0) {
        return 0;
    }
    return window->update(window);
}

void TOCloseWindow(int id)
{
    MenuSlot *window = g_TOWindows[id];

    if (window->active != 0) {
        window->state = TO_MSG_CLOSING;
        window->update = window->closing;
    }
}

s16 TOGetWindowType(s32 id)
{
    return g_TOWindows[id]->style;
}

void TODrawWindow(int id)
{
    MenuSlot *window = g_TOWindows[id];

    if (window->active != 0) {
        window->draw(window);
    }
}

s32 TOSetWindowStatus(s32 id, s16 status)
{
    g_TOWindows[id]->state = status;
    return 0;
}

int TOGetWindowStatus(int id)
{
    return g_TOWindows[id]->state;
}

void TOSetWindowKind(int id, int kind)
{
    MenuSlot *window = g_TOWindows[id];

    window->style = kind;
    TOInitWindowCallBack(window);
}

void TOSetWindowRect(int id, int x, int y, int w, int h)
{
    MenuSlot *window = g_TOWindows[id];

    window->width = w;
    window->height = h;
    window->target[0] = x;
    window->target[1] = y;
    window->target[2] = x + w;
    window->target[3] = y + h;
}

void _TOGetWindowRect(s32 id, s32 *x, s32 *y, s32 *w, s32 *h)
{
    MenuSlot *window = g_TOWindows[id];

    *x = window->target[0];
    *y = window->target[1];
    *w = window->width;
    *h = window->height;
}

void TOSetWindowRGBA(s32 id, u8 r, u8 g, u8 b, u8 a)
{
    g_TOWindows[id]->color.c[0] = r;
    g_TOWindows[id]->color.c[1] = g;
    g_TOWindows[id]->color.c[2] = b;
    g_TOWindows[id]->color.c[3] = a;
}

#if !defined(FFX_TARGET_JP_INTL) && !defined(FFX_MSG_LEGACY)
void TOInitLanguage(void);
#endif

#ifdef FFX_MSG_EARLY
void TOReadMessageFile(int id, void *buf, int unused);
void *TOReadMessageFileAuto(int id, int option);
void TOLoadChangeMacroTable(void);
void TOLoadAlbhedTable(void);
void *TOGetSjisConvTable(void);
#endif
#ifdef FFX_MSG_LEGACY
extern u8 *g_TOSeqSysPtr;
extern u8 *g_TOSeqMenuPtr;
extern u8 *g_TOSeqBattlePtr;
#endif

/* Windows and macro arguments share the current area. Leave field active. */
static inline void initMessageAreas(void)
{
    int i;

    TOSetExeMessageWindowArea(TO_AREA_BATTLE);
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOInitMacroCmd(i);
    }
    TOSetExeMessageWindowArea(TO_AREA_FIELD);
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOInitMessageWindow(i);
    }
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOInitMacroCmd(i);
    }
}

void TOInit(void)
{
#ifndef FFX_MSG_EARLY
    void *file;
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_US)
    enum { lang = TO_GROUP_DEFAULT };
#else
    int lang;
#endif
#endif
#ifdef FFX_MSG_EARLY
#ifndef FFX_TARGET_JP
    g_TOLang = FFXGetLang();
#endif
#elif defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_US)
    g_TOLang = FFXGetLang();
#ifdef FFX_TARGET_USA
    if (FFXGetLang() != 1 && FFXGetLang() != 6) {
        g_TOLangSwapFlag = 1;
    } else {
        g_TOLangSwapFlag = 0;
    }
#elif defined(FFX_TARGET_JP_INTL)
    if (FFXGetLang() == 1 || FFXGetLang() == 6) {
        g_TOLangSwapFlag = 0;
    } else {
        g_TOLangSwapFlag = 1;
    }
#endif
    TOMenuMakeSaveFileName(g_TOLang);
#ifdef FFX_MSG_US
    g_TOMenuOpenFlag = 0;
#endif
#else
    TOInitLanguage();
    TOMenuMakeSaveFileName();
#endif
    TOInitPadData();
    TOInitScreen();
    g_TOExeMessageWindowArea = TO_AREA_FIELD;
    g_TOMessageWindowMode = 0;
#ifdef FFX_MSG_EARLY
    g_TOMenuTexAdrs = TOReadMessageFileAuto(TO_FILE_MENU, 0);
    g_TOBtlMenuTexAdrs = TOReadMessageFileAuto(TO_FILE_BATTLE, 0);
    g_TOTextureImage = TOReadMessageFileAuto(TO_FILE_TEXTURE, 0);
    g_TOIconTexAdrs = TOReadMessageFileAuto(TO_FILE_ICONS, 0);
    g_TOStrTexAdrs = TOReadMessageFileAuto(TO_FILE_STRINGS, 0);
    g_TOClutPackAdrs = TOReadMessageFileAuto(TO_FILE_PALETTES, 0);
    g_TOSeqSysPtr = TOReadMessageFileAuto(TO_FILE_SYSTEM_SEQ, 0);
    g_TOSeqMenuPtr = TOReadMessageFileAuto(TO_FILE_MENU_SEQ, 0);
    g_TOSeqBattlePtr = TOReadMessageFileAuto(TO_FILE_BATTLE_SEQ, 0);
#else
    file = TODVDFileReadAuto(TO_GROUP_DEFAULT, TO_FILE_FTC);
    TOFTCTransfer(file);
    user_free(file, MEM_OWNER_TONI);
#ifdef FFX_TARGET_JP_INTL
    if (g_TOLangSwapFlag == 1) {
#elif defined(FFX_MSG_US)
    if (FFXGetLang() == 0) {
#else
    if (TOGetFFXLangSwapFlag() == 1) {
#endif
        file = TODVDFileReadAuto(TO_GROUP_ENGLISH, TO_FILE_FTC);
        TOFTCTransfer(file);
        user_free(file, MEM_OWNER_TONI);
    }
#if !defined(FFX_TARGET_JP_INTL) && !defined(FFX_MSG_US)
    if (TOGetFFXLang() == 0x11 || TOGetFFXLang() == 0x12) {
        lang = TO_GROUP_ENGLISH;
    } else {
        lang = TO_GROUP_DEFAULT;
    }
#endif
    g_TOMenuTexAdrs = TODVDFileReadAuto(lang, TO_FILE_MENU);
    g_TOBtlMenuTexAdrs = TODVDFileReadAuto(lang, TO_FILE_BATTLE);
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_US)
    g_TOTextureImage = TODVDFileReadAuto(lang, TO_FILE_TEXTURE);
    g_TOIconTexAdrs = TODVDFileReadAuto(lang, TO_FILE_ICONS);
    g_TOStrTexAdrs = TODVDFileReadAuto(lang, TO_FILE_STRINGS);
    g_TOClutPackAdrs = TODVDFileReadAuto(lang, TO_FILE_PALETTES);
    TODVDFileRead(lang, TO_FILE_SYSTEM_SEQ, g_TOSeqSysData);
    TODVDFileRead(lang, TO_FILE_MENU_SEQ, g_TOSeqMenuData);
    TODVDFileRead(lang, TO_FILE_BATTLE_SEQ, g_TOSeqBattleData);
#else
    g_TOStrTexAdrs = TODVDFileReadAuto(lang, TO_FILE_STRINGS);
    g_TOIconTexAdrs = TODVDFileReadAuto(lang, TO_FILE_ICONS);
    g_TOClutPackAdrs = TODVDFileReadAuto(lang, TO_FILE_PALETTES);
    TODVDFileRead(lang, TO_FILE_MACROS, g_TOChangeMacroBuf);
    g_TOChangeMacroTablePtr = g_TOChangeMacroBuf;
    TODVDFileRead(lang, TO_FILE_AL_BHED, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(lang, TO_FILE_SJIS, g_TOSjisConvTable);
    TODVDFileRead(lang, TO_FILE_BATTLE_SEQ, g_TOSeqBattleData);
    g_TOTextureImage = TODVDFileReadAuto(TO_GROUP_DEFAULT, TO_FILE_TEXTURE);
    TODVDFileRead(TO_GROUP_DEFAULT, TO_FILE_SYSTEM_SEQ, g_TOSeqSysData);
    TODVDFileRead(TO_GROUP_DEFAULT, TO_FILE_MENU_SEQ, g_TOSeqMenuData);
#endif
#ifdef FFX_MSG_US
    g_TOSeqSysPtr = g_TOSeqSysData;
    g_TOSeqMenuPtr = g_TOSeqMenuData;
    g_TOSeqBattlePtr = g_TOSeqBattleData;
#endif
#endif
#ifdef FFX_MSG_LEGACY
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(TO_SEQ_SYSTEM, g_TOSeqSysPtr);
    TkMenuSetSceneDataAdrs(TO_SEQ_MENU, g_TOSeqMenuPtr);
    TkMenuSetSceneDataAdrs(TO_SEQ_BATTLE, g_TOSeqBattlePtr);
    TOSeqClearSlots();
#else
    TOSeqClearSlots();
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(TO_SEQ_SYSTEM, g_TOSeqSysData);
    TkMenuSetSceneDataAdrs(TO_SEQ_MENU, g_TOSeqMenuData);
    TkMenuSetSceneDataAdrs(TO_SEQ_BATTLE, g_TOSeqBattleData);
    TOSeqInitParam();
#endif
    MacroDic_Load();
    g_TONameSeparatorMacro[0] = MESSAGE_MACRO_COMMAND;
    g_TONameSeparatorMacro[1] = 0x50; /* first change-macro table entry */
    g_TONameSeparatorMacro[2] = 0;
#ifdef FFX_MSG_EARLY
    TOLoadChangeMacroTable();
    TOLoadAlbhedTable();
    TOReadMessageFile(TO_FILE_SJIS, TOGetSjisConvTable(), 0);
#elif defined(FFX_TARGET_JP_INTL) || defined(FFX_MSG_US)
    TODVDFileRead(lang, TO_FILE_MACROS, g_TOChangeMacroBuf);
    g_TOChangeMacroTablePtr = g_TOChangeMacroBuf;
    TODVDFileRead(lang, TO_FILE_AL_BHED, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(lang, TO_FILE_SJIS, g_TOSjisConvTable);
#endif
    initMessageAreas();
    TODapsInit();
    TOMenuInit();
    TOBtlInit();
#ifdef FFX_MSG_LEGACY
    TOSeqInitParam();
#elif !defined(FFX_TARGET_JP_INTL)
    g_TODebugPrintFlag = 0;
#endif
}

void TOReset1(void)
{
#ifdef FFX_MSG_LEGACY
    TOInitPadData();
    TOBtlInit();
    TODapsInit();
#else
    TOInitPadData();
    g_TOExeMessageWindowArea = TO_AREA_FIELD;
    g_TOMessageWindowMode = 0;
    initMessageAreas();
    TOMenuInit();
    TOBtlInit();
    TODapsInit();
#endif
}

void TOReset2(void)
{
    TOSeqClearSlots();
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(TO_SEQ_SYSTEM, g_TOSeqSysData);
    TkMenuSetSceneDataAdrs(TO_SEQ_MENU, g_TOSeqMenuData);
    TkMenuSetSceneDataAdrs(TO_SEQ_BATTLE, g_TOSeqBattleData);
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
    s16 unusedH;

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
    TOSeqGetRect(1, g_TOSeqKeyRectNamePlt, &g_TkMenuMainBaseX, &g_TkMenuMainBaseY, &g_TOChrPlateWidth, &unusedH);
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
    TOSeqGetRect(1, g_TOSeqKeyRectHelpSubPlt, &g_TOHelpWinX, &g_TOHelpWinY, &g_TOHelpWinW, &unusedH);
    TOSeqGetColor(1, g_TOSeqKeyColHelpSubPlt0, &g_TOHelpWinColor0);
    TOSeqGetColor(1, g_TOSeqKeyColHelpSubPlt1, &g_TOHelpWinColor1);
    TOSeqGetRect(1, g_TOSeqKeyRectHelpPlt, &g_TOHelpPlateX, &g_TOHelpPlateY, &g_TOHelpPlateW, &unusedH);
    TOSeqGetColor(1, g_TOSeqKeyColHelpPlt0, &g_TOHelpPlateColor0);
    TOSeqGetColor(1, g_TOSeqKeyColHelpPlt1, &g_TOHelpPlateColor1);
    TOSeqGetPoint(1, g_TOSeqKeyPosHelpStr, &g_TOHelpTextOfsX, &g_TOHelpTextOfsY);
    TOSeqGetRect(1, g_TOSeqKeyRectPlaceSubPlt, &g_TkMenuMainPlateAX, &g_TkMenuMainPlateAY, &g_TkMenuMainPlateAW, &unusedH);
    TOSeqGetColor(1, g_TOSeqKeyColPlaceSubPlt0, &g_TkMenuMainPlateAColor0);
    TOSeqGetColor(1, g_TOSeqKeyColPlaceSubPlt1, &g_TkMenuMainPlateAColor1);
    TOSeqGetRect(1, g_TOSeqKeyRectPlacePlt, &g_TkMenuMainPlateBX, &g_TkMenuMainPlateBY, &g_TkMenuMainPlateBW, &unusedH);
    TOSeqGetColor(1, g_TOSeqKeyColPlacePlt0, &g_TkMenuMainPlateBColor0);
    TOSeqGetColor(1, g_TOSeqKeyColPlacePlt1, &g_TkMenuMainPlateBColor1);
#ifdef FFX_TARGET_JP
    /* Both place keys write the same offset pair in the original Japanese release. */
    TOSeqGetPoint(1, g_TOSeqKeyPosPlaceShape, &g_TkMenuMainPlateBTextOfsX, &g_TkMenuMainPlateBTextOfsY);
#else
    TOSeqGetPoint(1, g_TOSeqKeyPosPlaceShape, &g_TkMenuMainPlateBIconOfsX, &g_TkMenuMainPlateBIconOfsY);
#endif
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

void TOSetExeMessageWindowArea(int area)
{
    int i;

    if (area == TO_AREA_FIELD) {
        for (i = TO_MESSAGE_SLOTS - 1; i >= 0; i--) {
            g_TOMessageWindows[i] = &g_TOMessageWindowBufA[i];
        }
    } else {
        for (i = TO_MESSAGE_SLOTS - 1; i >= 0; i--) {
            g_TOMessageWindows[i] = &g_TOMessageWindowBufB[i];
        }
    }
    TOStoreExeMessageWindowArea(area);
    TOSetExeWindowArea(area);
    TOSetExeMessageArea(area);
}

void func_0020A758(void)
{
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

void TOStoreExeMessageWindowArea(s32 area)
{
    g_TOExeMessageWindowArea = area;
}

void TOInitSceneMessageWindow(void)
{
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        R4PT(i)->window->active = 0;
        R4PT(i)->message->open = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->window->state = TO_MSG_IDLE;
        R4PT(i)->message->state = TO_MSG_IDLE;
        R4PT(i)->input->state = TO_INPUT_IDLE;
    }
}

void TOTermNop(void)
{
}

void TOInitMessageWindow(int id)
{
    memset(g_TOMessageWindows[id], 0, sizeof(R4Ptrs));
    R4PT(id)->window = TOGetWindowStructAdrs(id);
    R4PT(id)->message = _TOGetMessageStructAdrs(id);
    R4PT(id)->input = _TOGetSelectStructAdrs(id);
    memset(R4PT(id)->window, 0, sizeof(MenuSlot));
    TOInitMessage(id);
    R4PT(id)->window->id = id;
    R4PT(id)->message->id = id;
    g_TOMessageWindows[id]->priority = -1;
    R4PT(id)->message->handlePad = TOFuncPadMessageNewPage;
}

void TOOpenMessageWindow(int id)
{
    g_TOMessageWindows[id]->active = 1;
    TOOpenWindow(id);
    TOOpenMessage(id);
}

void TOCloseMessageWindow(int id)
{
    TOCloseWindow(id);
    TOCloseMessage(id);
}

void TOClearMessageSlot(int id)
{
    R4PT(id)->window->active = 0;
    R4PT(id)->message->open = 0;
    R4PT(id)->input->b0 = 0;
    R4PT(id)->window->state = TO_MSG_IDLE;
    R4PT(id)->message->state = TO_MSG_IDLE;
    R4PT(id)->input->state = TO_INPUT_IDLE;
}

#ifdef FFX_MSG_EARLY
void TODebugClearPrintFlag(void);
#endif

/* A change of frame state selects the message handler for the next tick.
 * Only the focused slot can consume the pad. */
static inline void stepMessageSlots(void)
{
    int i;
    int changed;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        if (g_TOMessageWindows[i]->active != 0) {
            changed = TOControlWindow(i);
            TOControlMessage(i);
            if (changed != 0) {
                TOSetMessageFunc(i, R4PT(i)->window->state);
            }
            if (g_TOMessageWindows[i]->hasFocus == 1) {
                TOGetControlPadStatus(i);
            }
        }
    }
}

void TOControlMessageWindow(void)
{
    TOGetPadStatus();
    stepMessageSlots();
#ifdef FFX_MSG_EARLY
    /* With this check inside stepMessageSlots the early compiler stops inlining it. */
    if (toPad.hold == OP_PAD_SELECT && toPad.trigger == OP_PAD_SELECT) {
        TODebugClearPrintFlag();
    }
#endif
}

/* Both callers sort priorities but draw by slot index. */
static inline void drawMessageSlots(void)
{
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        if ((MsGetSaveMenu()->options.flags >> 9 & 1) || g_TOMessageWindows[i]->message->type != 2
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
            || g_TOMessageWindows[i]->message->fontMode != TO_FONT_EDGE
#else
            || (g_TOMessageWindows[i]->message->fontMode != TO_FONT_EDGE && g_TOMessageWindows[i]->message->fontMode != TO_FONT_ITALIC)
#endif
            || g_TOMessageWindows[i]->message->albhed == TO_MSG_AL_BHED
            || g_TOMessageWindows[i]->message->alwaysDraw != 0 || g_TOExeMessageWindowArea != TO_AREA_FIELD) {
            TODrawWindow(i);
            TODrawMessage(i);
        }
    }
}

void TODrawMessageWindow(void)
{
    s16 order[TO_MESSAGE_SLOTS];

    TOSetAddPkt();
    TOTransTexture();
    TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, TO_BUF_CMD_REC_KICK);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(order);
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOBtlInitGS();
    drawMessageSlots();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TODrawBtlWindow();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TODrawNumberQueue();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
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
    stepMessageSlots();
#ifdef FFX_MSG_EARLY
    if (toPad.hold == OP_PAD_SELECT && toPad.trigger == OP_PAD_SELECT) {
        TODebugClearPrintFlag();
    }
#endif
}

void TODrawMessageWindowForMenu(void)
{
    s16 order[TO_MESSAGE_SLOTS];

    TOSetPktBuffAdrs(TO_BUF_CMD_REC_ADDR, TO_BUF_CMD_REC_SIZE, TO_BUF_CMD_REC_KICK);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(order);
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOBtlInitGS();
    drawMessageSlots();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOClosePktbuff();
    TODrawKick();
    toPad.scanRequest = 1;
}

void TOAllCloseMessageWindow(void)
{
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOCloseWindow(i);
        TOCloseMessage(i);
    }
}

void TOAllClearMessageWindow(void)
{
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        R4PT(i)->window->active = 0;
        R4PT(i)->message->open = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->window->state = TO_MSG_IDLE;
        R4PT(i)->message->state = TO_MSG_IDLE;
        R4PT(i)->input->state = TO_INPUT_IDLE;
    }
}

void TOSetMessageWindowType(int id, int kind, int flags)
{
    TOSetWindowKind(id, kind);
    TOSetMessageType(id, flags);
}

void TOSetMessageWindowPosition(int id, int align, int x, int y)
{
    int style;
    s16 w;
    s16 h;
    int textW;
    int textH;

    R4PT(id)->align = align;
    R4PT(id)->x = x;
    R4PT(id)->y = y;
#ifndef FFX_MSG_EARLY
    R4PT(id)->message->align = align;
    R4PT(id)->message->posX = x;
    R4PT(id)->message->posY = y;
#endif

    style = R4PT(id)->window->style;
    textW = R4PT(id)->message->w;
    textH = R4PT(id)->message->h;
    w = g_TOMessageWindowFrameTable[style].left + g_TOMessageWindowFrameTable[style].right;
    h = g_TOMessageWindowFrameTable[style].top + g_TOMessageWindowFrameTable[style].bottom;
    w += textW;
    h += textH;

    switch (align) {
    case ANCHOR_TOP_LEFT:
        break;
    case ANCHOR_CENTER:
        x -= w / 2;
        y -= h / 2;
        break;
    case ANCHOR_TOP_RIGHT:
        x -= w;
        break;
    case ANCHOR_BOTTOM_RIGHT:
        x -= w;
        /* fallthrough */
    case ANCHOR_BOTTOM_LEFT:
        y -= h;
        break;
    }

    w = MENU_CLAMP(w, 0, MENU_SCREEN_W - 1);
    x = MENU_CLAMP(x, 0, MENU_SCREEN_W - 1 - w);
    if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
        h = MENU_CLAMP(h, 4, 0x7F);
        y = MENU_CLAMP(y, 4, 0x7B - h);
    } else {
        h = MENU_CLAMP(h, 4, MENU_SCREEN_H - 1);
        y = MENU_CLAMP(y, 4, MENU_SCREEN_H - 1 - 4 - h);
    }
    TOPlaceMessageWindow(id, x, y, w, h);
}

void TOSetMessageWindowPositionRect(int id, int align, int x, int y, int w, int h)
{
    switch (align) {
    case ANCHOR_TOP_LEFT:
        break;
    case ANCHOR_CENTER:
        x -= w / 2;
        y -= h / 2;
        break;
    case ANCHOR_TOP_RIGHT:
        x -= w;
        break;
    case ANCHOR_BOTTOM_RIGHT:
        x -= w;
        /* fallthrough */
    case ANCHOR_BOTTOM_LEFT:
        y -= h;
        break;
    }
    w = MENU_CLAMP(w, 0, MENU_SCREEN_W - 1);
    h = MENU_CLAMP(h, 4, MENU_SCREEN_H - 1 - 4);
    x = MENU_CLAMP(x, 0, MENU_SCREEN_W - 1 - w);
    y = MENU_CLAMP(y, 4, MENU_SCREEN_H - 1 - 4 - h);
    TOPlaceMessageWindow(id, x, y, w, h);
}

int TOGetMessageWindowWH(int id, u8 *text)
{
    s16 size[2];
    int style = R4PT(id)->window->style;
    s16 w = g_TOMessageWindowFrameTable[style].left + g_TOMessageWindowFrameTable[style].right;
    s16 h = g_TOMessageWindowFrameTable[style].top + g_TOMessageWindowFrameTable[style].bottom;

    _TOGetMessageWH(id, text, &size[0], &size[1], R4PT(id)->message->fontMode, 0);
    w += R4PT(id)->message->textW;
    h += R4PT(id)->message->textH;
    return (h << 16) | w;
}

void TOPlaceMessageWindow(int id, int x, int y, int w, int h)
{
    TOSetWindowRect(id, x, y, w, h);
    if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
        TOSetMessageArea(id, x, y, w, h);
    } else {
        int style = R4PT(id)->window->style;
        int dx = (s16)g_TOMessageWindowFrameTable[style].left;
        int dy = (s16)g_TOMessageWindowFrameTable[style].top;

        TOSetMessageArea(id, x + dx, y + dy, w - (dx + (s16)g_TOMessageWindowFrameTable[style].right), h - (dy + (s16)g_TOMessageWindowFrameTable[style].bottom));
    }
}

void TOSetSelectMessageWindow(int id, int cursor, int cancelCursor, int requiredChoices)
{
    R4PT(id)->message->inputMode = MESSAGE_INPUT_CHOICE;
    R4PT(id)->input->state = TO_INPUT_IDLE;
    R4PT(id)->input->cursor = cursor;
    R4PT(id)->input->cancelCursor = cancelCursor;
    R4PT(id)->input->choiceCount = 0;
    R4PT(id)->input->requiredChoices = requiredChoices;
    R4PT(id)->message->handlePad = TOFuncPadMessageSelect;
}

void TOSetInputValueMessageWindow(int id, int cursor, int cancelCursor, int value)
{
    cursor = MENU_CLAMP(cursor, 0, MESSAGE_INPUT_DIGITS - 1);
    cancelCursor = MENU_CLAMP(cancelCursor, 0, MESSAGE_INPUT_DIGITS - 1);
    R4PT(id)->input->cursor = cursor;
    R4PT(id)->input->cancelCursor = cancelCursor;
    R4PT(id)->input->initialValue = value;
    R4PT(id)->message->handlePad = TOFuncPadMessageInputValue;
    R4PT(id)->input->value = value;
}

void TOSetMessageWindowPriority(int id, int priority)
{
    g_TOMessageWindows[id]->priority = priority;
}

void TOSortMessageWindowPriority(s16 *order)
{
    struct {
        s16 id;
        s16 pri;
    } arr[TO_MESSAGE_SLOTS], tmp;
    int i, j;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        arr[i].id = PRIORITY_UNUSED;
        arr[i].pri = PRIORITY_UNUSED;
    }
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        R4Ptrs *window = g_TOMessageWindows[i];

        if (window->active == 1) {
            arr[i].id = i;
            arr[i].pri = window->priority;
        }
    }
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        for (j = 0; j < TO_MESSAGE_SLOTS; j++) {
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
    memset(order, -1, TO_MESSAGE_SLOTS * sizeof(*order));
    for (i = 0; i < TO_MESSAGE_SLOTS && arr[i].id != PRIORITY_UNUSED; i++) {
        *order++ = arr[i].id;
    }
}

void TOSetMessageWindowFocus(int id)
{
    int j;

    for (j = 0; j < TO_MESSAGE_SLOTS; j++) {
        g_TOMessageWindows[j]->hasFocus = 0;
    }
    g_TOMessageWindows[id]->hasFocus = 1;
}

void TOSetMessageWindowMode(s32 mode)
{
    g_TOMessageWindowMode = mode;
}

s32 TOGetMessageWindowMode(void)
{
    return g_TOMessageWindowMode;
}

#if !defined(FFX_TARGET_JP_INTL) && !defined(FFX_MSG_LEGACY)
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
#endif

u8 *TOGetFontImageAdrs(int font)
{
    return g_TOFonts[font].pixels;
}

u8 *TOGetFontWidthTblAdrs(int font)
{
#ifdef FFX_MSG_EARLY
    switch (font) {
    case 0:
        return g_TOFont0Widths;
    case 1:
        return g_TOFont1Widths;
    case 2:
        return g_TOFont2Widths;
    case 3:
        return g_TOFont3Widths;
    default:
        return 0;
    }
#else
    return g_TOFonts[font].widths;
#endif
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
#ifdef FFX_MSG_LEGACY
    return g_TOSeqSysPtr;
#else
    return &g_TOSeqSysData;
#endif
}

void *TOGetSeqMenuAdrs(void)
{
#ifdef FFX_MSG_LEGACY
    return g_TOSeqMenuPtr;
#else
    return &g_TOSeqMenuData;
#endif
}

void *TOGetSeqBattleAdrs(void)
{
#ifdef FFX_MSG_LEGACY
    return g_TOSeqBattlePtr;
#else
    return &g_TOSeqBattleData;
#endif
}

/* Each read start has its own poll state. Only the battle sequence bank
 * changes with the language. The system and menu banks stay resident. */
enum {
    SWAP_BEGIN, SWAP_DELAY,
    SWAP_MENU, SWAP_WAIT_MENU, SWAP_BATTLE, SWAP_WAIT_BATTLE,
    SWAP_STRINGS, SWAP_WAIT_STRINGS, SWAP_ICONS, SWAP_WAIT_ICONS,
    SWAP_PALETTES, SWAP_WAIT_PALETTES, SWAP_MACROS, SWAP_WAIT_MACROS,
    SWAP_AL_BHED, SWAP_WAIT_AL_BHED, SWAP_SJIS, SWAP_WAIT_SJIS,
    SWAP_CLEAR_SEQUENCE, SWAP_SEQUENCE, SWAP_WAIT_SEQUENCE, SWAP_INSTALL_SEQUENCE,
    SWAP_FIRST_FILE, SWAP_READ_FILE, SWAP_WAIT_FILE, SWAP_NEXT_FILE,
    SWAP_DRAIN_1, SWAP_DRAIN_2, SWAP_DONE
};

void TOSwapInternationalEnvInit(int english)
{
    MsSetSaveConfigEnglish(english);
    g_TOSwapEnvNBState = SWAP_BEGIN;
    switch (english) {
    case 1:
        g_TOSwapEnvLanguage = TO_GROUP_ENGLISH;
        break;
    default:
        g_TOSwapEnvLanguage = TO_GROUP_DEFAULT;
        break;
    }
    g_TOSwapEnvDone = 0;
    g_TOSwapEnvExecFlag = 0;
    g_TOSwapEnvBattleReadIdx = 0;
}

#ifndef FFX_TARGET_OCT26
s32 TOSwapInternationalEnvExec(void)
{
    g_TOSwapEnvExecFlag = 1;
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_MENU, TOGetMenuTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_BATTLE, TOGetBtlMenuTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_STRINGS, TOGetStrTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_ICONS, TOGetIconTexAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_PALETTES, TOGetClutPackAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_MACROS, g_TOChangeMacroBuf);
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_AL_BHED, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_SJIS, g_TOSjisConvTable);
    TOSeqInitAllScene(TO_SEQ_BATTLE);
    TODVDFileRead(g_TOSwapEnvLanguage, TO_FILE_BATTLE_SEQ, g_TOSeqBattleData);
    TkMenuSetSceneDataAdrs(TO_SEQ_BATTLE, g_TOSeqBattleData);
    TOSeqInitParam();
    MsBattleReadData();
    g_TOSwapEnvExecFlag = 0;
    g_TOSwapEnvDone = 1;
    return 1;
}

#endif

s32 TOSwapInternationalEnvExecNonBlock(void)
{
    s32 *state = &g_TOSwapEnvNBState;

    switch (*state) {
    case SWAP_BEGIN:
        g_TOSwapEnvExecFlag = 1;
        *state = SWAP_DELAY;
        break;
    case SWAP_DELAY:
        *state = SWAP_MENU;
        break;
    case SWAP_MENU:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_MENU, TOGetMenuTexAdrs());
        *state = SWAP_WAIT_MENU;
        break;
    case SWAP_WAIT_MENU:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_BATTLE;
        }
        break;
    case SWAP_BATTLE:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_BATTLE, TOGetBtlMenuTexAdrs());
        *state = SWAP_WAIT_BATTLE;
        break;
    case SWAP_WAIT_BATTLE:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_STRINGS;
        }
        break;
    case SWAP_STRINGS:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_STRINGS, TOGetStrTexAdrs());
        *state = SWAP_WAIT_STRINGS;
        break;
    case SWAP_WAIT_STRINGS:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_ICONS;
        }
        break;
    case SWAP_ICONS:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_ICONS, TOGetIconTexAdrs());
        *state = SWAP_WAIT_ICONS;
        break;
    case SWAP_WAIT_ICONS:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_PALETTES;
        }
        break;
    case SWAP_PALETTES:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_PALETTES, TOGetClutPackAdrs());
        *state = SWAP_WAIT_PALETTES;
        break;
    case SWAP_WAIT_PALETTES:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_MACROS;
        }
        break;
    case SWAP_MACROS:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_MACROS, g_TOChangeMacroBuf);
        *state = SWAP_WAIT_MACROS;
        break;
    case SWAP_WAIT_MACROS:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_AL_BHED;
        }
        break;
    case SWAP_AL_BHED:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_AL_BHED, TOGetFFXToAlbhedTblAdrs());
        *state = SWAP_WAIT_AL_BHED;
        break;
    case SWAP_WAIT_AL_BHED:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_SJIS;
        }
        break;
    case SWAP_SJIS:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_SJIS, g_TOSjisConvTable);
        *state = SWAP_WAIT_SJIS;
        break;
    case SWAP_WAIT_SJIS:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_CLEAR_SEQUENCE;
        }
        break;
    case SWAP_CLEAR_SEQUENCE:
        TOSeqInitAllScene(TO_SEQ_BATTLE);
        *state = SWAP_SEQUENCE;
        /* fallthrough */
    case SWAP_SEQUENCE:
        TODVDFileStartRead(g_TOSwapEnvLanguage, TO_FILE_BATTLE_SEQ, g_TOSeqBattleData);
        *state = SWAP_WAIT_SEQUENCE;
        break;
    case SWAP_WAIT_SEQUENCE:
        if (TODVDFileReadPoll() == 0) {
            *state = SWAP_INSTALL_SEQUENCE;
        }
        break;
    case SWAP_INSTALL_SEQUENCE:
        TkMenuSetSceneDataAdrs(TO_SEQ_BATTLE, g_TOSeqBattleData);
        TOSeqInitParam();
        *state = SWAP_FIRST_FILE;
#ifdef FFX_TARGET_OCT26
        /* fallthrough */
#else
        break;
#endif
    case SWAP_FIRST_FILE:
        *state = SWAP_READ_FILE;
        g_TOSwapEnvBattleReadIdx = 0;
        break;
    case SWAP_READ_FILE:
        if (MsBattleReadDataNB(g_TOSwapEnvBattleReadIdx) != 0) {
            *state = SWAP_WAIT_FILE;
        } else {
            *state = SWAP_DRAIN_1;
        }
        break;
    case SWAP_WAIT_FILE:
        if (GetCD()->sync(1) == 0) {
            *state = SWAP_NEXT_FILE;
        }
        break;
    case SWAP_NEXT_FILE:
        *state = SWAP_READ_FILE;
        g_TOSwapEnvBattleReadIdx++;
        break;
    case SWAP_DRAIN_1:
        *state = SWAP_DRAIN_2;
        break;
    case SWAP_DRAIN_2:
        *state = SWAP_DONE;
        break;
    case SWAP_DONE:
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
#ifdef FFX_TARGET_OCT26
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 1) {
#else
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_TARGET_USA)
    int swapFlag = g_TOLangSwapFlag;
#else
    int swapFlag = TOGetFFXLangSwapFlag();
#endif

    if (swapFlag == 1 && MsGetSaveConfigEnglish() == swapFlag) {
#endif
        return TO_GROUP_ENGLISH;
    }
    return TO_GROUP_DEFAULT;
}

enum { ATEL_BEGIN, ATEL_DELAY, ATEL_READ_TEXT, ATEL_WAIT_TEXT, ATEL_READY = 6 };

void TOSwapInternationalEnvInitMenu(int english)
{
    MsSetSaveConfigEnglish(english);
    g_TOSwapEnvMenuState = ATEL_BEGIN;
    switch (english) {
    case 1:
        g_TOSwapEnvMenuLanguage = TO_GROUP_ENGLISH;
        break;
    default:
        g_TOSwapEnvMenuLanguage = TO_GROUP_DEFAULT;
        break;
    }
    g_TOSwapEnvMenuDone = 0;
}

int TOSwapInternationalEnvExecMenu(void)
{
    s32 *state = &g_TOSwapEnvMenuState;

    switch (*state) {
    case ATEL_BEGIN:
        *state = ATEL_DELAY;
        break;
    case ATEL_DELAY:
        *state = ATEL_READ_TEXT;
        break;
    case ATEL_READ_TEXT:
        TODVDFileStartRead(g_TOSwapEnvMenuLanguage, TO_FILE_ATEL_TEXT, MENU_ATEL_TEXT);
        *state = ATEL_WAIT_TEXT;
        break;
    case ATEL_WAIT_TEXT:
        if (TODVDFileReadPoll() == 0) {
            *state = ATEL_READY;
        }
        break;
    case ATEL_READY:
        g_TOSwapEnvMenuDone = 1;
        break;
    }
    return g_TOSwapEnvMenuDone;
}

#ifndef FFX_PARTIAL_EE
MessageFrameInsets g_TOMessageWindowFrameTable[12] PAL_DATA("message_frame") = {
    {20, 10, 20, 10}, {32, 12, 32, 12}, {16, 8, 16, 8}, {0, 0, 0, 0},
    {16, 8, 16, 8}, {16, 8, 16, 8}, {16, 8, 16, 8}, {16, 8, 16, 8},
    {16, 8, 16, 8}, {16, 8, 16, 8}, {16, 8, 16, 8}, {16, 8, 16, 8}
};
#endif

#ifndef FFX_PARTIAL_EE
/* Initial DVD groups for the two TOSwapInternationalEnvInit paths. */
s32 g_TOSwapEnvLanguage PAL_DATA("swap_lang") = TO_GROUP_DEFAULT;
s32 g_TOSwapEnvMenuLanguage PAL_DATA("swap_menu_lang") = TO_GROUP_DEFAULT;
#endif

#ifndef FFX_PARTIAL_EE
/* TOInit writes the two-byte name separator and its terminator. */
u8 g_TONameSeparatorMacro[3] PAL_DATA("menu_name_sep") = { 0 };
#endif
