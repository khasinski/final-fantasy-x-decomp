/* tu_231 0x209460-0x20cc98: low; ~TOSetExeWindowArea (config/tu_map.tsv) */
#define TODrawMessageWindowForMenu _hdr_TODrawMessageWindowForMenu
#define TODrawMessageWindow _hdr_TODrawMessageWindow
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/globals.h"
#undef TODrawMessageWindow
#undef TODrawMessageWindowForMenu

void TOSortMessageWindowPriority(s16 *out);

void TOClearWindowSlot(s32 i)
{
    func_002EF0D0(D_0066B508[i], 0, sizeof(MenuSlot));
}

void TOSetExeWindowArea(int a)
{
    int i;

    if (a == 0) {
        for (i = 7; i >= 0; i--) {
            D_0066B508[i] = &D_0066AF48[i];
        }
    } else {
        for (i = 7; i >= 0; i--) {
            D_0066B508[i] = &D_0066B228[i];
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
    return D_0066B508[idx];
}

void TOOpenWindow(int i)
{
    MenuSlot *s = D_0066B508[i];

    s->active = 1;
    s->state = 0;
    s->init(s);
    s = D_0066B508[i];
    s->state = 1;
    s->update = s->opening;
}

int TOControlWindow(int i)
{
    MenuSlot *m = D_0066B508[i];

    if (m->active == 0) {
        return 0;
    }
    return m->update(m);
}

int TOCloseWindow(int i)
{
    MenuSlot *s = D_0066B508[i];

    if (s->active != 0) {
        s->state = 3;
        s->update = s->closing;
    }
}

s16 TOGetWindowType(s32 i)
{
    return D_0066B508[i]->style;
}

void TODrawWindow(int i)
{
    MenuSlot *s = D_0066B508[i];

    if (s->active != 0) {
        s->draw(s);
    }
}

s32 TOSetWindowStatus(s32 i, s16 v)
{
    D_0066B508[i]->state = v;
    return 0;
}

int TOGetWindowStatus(int i)
{
    return D_0066B508[i]->state;
}

int TOSetWindowKind(int i, int v)
{
    MenuSlot *s = D_0066B508[i];

    s->style = v;
    TOInitWindowCallBack(s);
}

void TOSetWindowRect(int i, int x, int y, int w, int h)
{
    MenuSlot *m = D_0066B508[i];

    m->width = w;
    m->height = h;
    m->target[0] = x;
    m->target[1] = y;
    m->target[2] = x + w;
    m->target[3] = y + h;
}

void _TOGetWindowRect(s32 i, s32 *x, s32 *y, s32 *w, s32 *h)
{
    MenuSlot *s = D_0066B508[i];

    *x = s->target[0];
    *y = s->target[1];
    *w = s->width;
    *h = s->height;
}

void TOSetWindowRGBA(s32 i, u8 a, u8 b, u8 c, u8 d)
{
    D_0066B508[i]->color.r = a;
    D_0066B508[i]->color.g = b;
    D_0066B508[i]->color.b = c;
    D_0066B508[i]->color.a = d;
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
    D_0068EEDC = 0;
    D_0068EEE0 = 0;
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
    D_0066B590 = TODVDFileReadAuto(lang, 0xB);
    D_0066B594 = TODVDFileReadAuto(lang, 0xA);
    D_0066B58C = TODVDFileReadAuto(lang, 0xF);
    D_0066B588 = TODVDFileReadAuto(lang, 0xE);
    D_0066B598 = TODVDFileReadAuto(lang, 8);
    TODVDFileRead(lang, 6, D_00324140);
    D_003241C0 = D_00324140;
    TODVDFileRead(lang, 5, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(lang, 7, D_00323960);
    TODVDFileRead(lang, 0x16, D_00670DA0);
    D_0066B584 = TODVDFileReadAuto(0x12, 0x13);
    TODVDFileRead(0x12, 0x14, D_0066B5A0);
    TODVDFileRead(0x12, 0x15, D_0066BDA0);
    TOSeqClearSlots();
    TkMenuInitSeq();
    TkMenuSetSceneDataAdrs(0, D_0066B5A0);
    TkMenuSetSceneDataAdrs(1, D_0066BDA0);
    TkMenuSetSceneDataAdrs(2, D_00670DA0);
    TOSeqInitParam();
    MacroDic_Load();
    D_00323910[0] = 0x12;
    D_00323910[1] = 0x50;
    D_00323910[2] = 0;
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
    D_00323958 = 0;
}

void TOReset1(void)
{
    int i;

    TOInitPadData();
    D_0068EEDC = 0;
    D_0068EEE0 = 0;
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
    TkMenuSetSceneDataAdrs(0, D_0066B5A0);
    TkMenuSetSceneDataAdrs(1, D_0066BDA0);
    TkMenuSetSceneDataAdrs(2, D_00670DA0);
    TOSeqInitParam();
}

extern int D_003241CC;
extern int D_003241D0;
extern int D_003241D4;
extern u8 D_003241F8;
extern u8 D_003241F9;
extern u8 D_003241FA;
extern u8 D_003241FB;
extern u8 D_003241FC;
extern u8 D_003241FD;
extern u8 D_003241FE;
extern u8 D_003241FF;
extern u8 D_00324200;
extern u8 D_00324201;
extern u8 D_00324202;
extern u8 D_00324203;
extern s16 D_00324244;
extern s16 D_00324246;
extern int D_00324278;
extern int D_0032427C;
extern int D_00324288;
extern int D_0032428C;
extern int D_00324298;
extern int D_0032429C;
extern int D_003242A0;
extern int D_003242A4;
extern int D_003242A8;
extern int D_003242AC;
extern int D_003242B0;
extern int D_003242B4;
extern int D_003242C0;
extern int D_003242C4;
extern s16 D_003242C8;
extern s16 D_003242CA;
extern s16 D_003242DC;
extern s16 D_003242DE;
extern s16 D_003242E0;
extern s16 D_003242E2;
extern int D_003242E4;
extern int D_003242E8;
extern s16 D_003242EC;
extern s16 D_003242EE;
extern s16 D_003242F0;
extern s16 D_003242F2;
extern int D_003242F4;
extern int D_003242F8;
extern s16 D_003242FC;
extern s16 D_003242FE;
extern int D_00324314;
extern int D_00324318;
extern int D_0032431C;
extern int D_00324320;
extern int D_0032434C;
extern s16 D_00324378;
extern const char D_00570370[];
extern const char D_00570380[];
extern const char D_00570390[];
extern const char D_00570398[];
extern const char D_005703A0[];
extern const char D_005703A8[];
extern const char D_005703B8[];
extern const char D_005703C8[];
extern const char D_005703D8[];
extern const char D_005703E8[];
extern const char D_005703F8[];
extern const char D_00570408[];
extern const char D_00570418[];
extern const char D_00570428[];
extern const char D_00570438[];
extern const char D_00570448[];
extern const char D_00570458[];
extern const char D_00570468[];
extern const char D_00570478[];
extern const char D_00570488[];
extern const char D_00570498[];
extern const char D_005704A8[];
extern const char D_005704B8[];
extern const char D_005704C8[];
extern const char D_005704D8[];
extern const char D_005704E8[];
extern const char D_005704F8[];
extern const char D_00570508[];
extern const char D_00570518[];
extern const char D_00570528[];
extern const char D_00570538[];
extern const char D_00570548[];
extern const char D_00570558[];
extern const char D_00570568[];
extern const char D_00570578[];
extern const char D_00570588[];
extern const char D_00570598[];
extern const char D_005705A8[];
extern const char D_005705B8[];
extern const char D_005705C8[];
extern const char D_005705E0[];
extern const char D_005705F8[];
extern const char D_00570610[];
extern const char D_00570620[];
extern const char D_00570630[];
extern const char D_00570640[];
extern const char D_00570650[];
extern const char D_00570660[];
extern const char D_00570670[];
extern const char D_00570680[];
extern const char D_00570690[];
extern const char D_005706A0[];
extern const char D_005706B0[];
extern const char D_005706C0[];
extern const char D_005706D0[];
extern const char D_005706E0[];
extern const char D_005706F0[];
extern const char D_00570700[];
extern const char D_00570710[];
extern const char D_00570720[];
extern const char D_00570730[];
extern const char D_00570740[];
extern const char D_00570750[];
extern const char D_00570760[];
extern const char D_00570768[];
extern const char D_00570770[];
extern const char D_00570778[];
extern const char D_00570780[];
extern const char D_00570788[];
extern const char D_00570790[];
extern const char D_00570798[];
extern const char D_005707A0[];
extern const char D_005707A8[];
extern const char D_005707B0[];
extern const char D_005707B8[];
extern const char D_005707C0[];
extern const char D_005707C8[];
extern const char D_005707D0[];
extern const char D_005707D8[];
extern const char D_005707E0[];
extern const char D_005707E8[];
extern const char D_005707F0[];
extern const char D_005707F8[];
extern const char D_00570800[];
extern const char D_00570808[];
extern const char D_00570810[];
extern const char D_00570818[];
extern const char D_00570820[];
extern const char D_00570828[];
extern const char D_00570830[];

extern s16 D_00324208;
extern int D_0032420C;
extern int D_00324210;
extern s16 D_00324214;
extern s16 D_00324216;
extern s16 D_00324228;
extern s16 D_0032422A;
extern s16 D_0032422C;
extern s16 D_0032422E;
extern int D_00324264;
extern int D_00324268;
extern s16 D_0032426C;
extern s16 D_0032426E;

void TOSeqInitParam(void)
{
    s16 dummy;

    TOSeqGetColor(1, D_00570370, &D_003241C4);
    TOSeqGetColor(1, D_00570380, &D_003241C8);
    TOSeqGetColor(1, D_00570390, &D_003241D4);
    TOSeqGetColor(1, D_00570398, &D_003241D0);
    TOSeqGetColor(1, D_005703A0, &D_003241CC);
    TOSeqGetColor(1, D_005703A8, &D_003241D8);
    TOSeqGetColor(1, D_005703B8, &D_003241DC);
    TOSeqGetColor(1, D_005703C8, &D_003241E0);
    TOSeqGetColor(1, D_005703D8, &D_003241E4);
    TOSeqGetColor(1, D_005703E8, &D_003241E8);
    TOSeqGetColor(1, D_005703F8, &D_003241EC);
    TOSeqGetColor(1, D_00570408, &D_003241F0);
    TOSeqGetColor(1, D_00570418, &D_003241F4);
    TOSeqGetColorRGBA(1, D_00570428, &D_003241F8, &D_003241FA, &D_003241F9, &D_003241FB);
    TOSeqGetColorRGBA(1, D_00570438, &D_003241FC, &D_003241FE, &D_003241FD, &D_003241FF);
    TOSeqGetColorRGBA(1, D_00570448, &D_00324200, &D_00324202, &D_00324201, &D_00324203);
    TOSeqGetRect(1, D_00570458, &D_00324204, &D_00324206, &D_00324208, &dummy);
    TOSeqGetNum(1, D_00570468, &D_0032420A);
    TOSeqGetColor(1, D_00570478, &D_0032420C);
    TOSeqGetColor(1, D_00570488, &D_00324210);
    TOSeqGetPoint(1, D_00570498, &D_00324214, &D_00324216);
    TOSeqGetPoint(1, D_005704A8, &D_00324218, &D_0032421A);
    TOSeqGetPoint(1, D_005704B8, &D_0032421C, &D_0032421E);
    TOSeqGetPoint(1, D_005704C8, &D_00324220, &D_00324222);
    TOSeqGetPoint(1, D_005704D8, &D_00324224, &D_00324226);
    TOSeqGetPoint(1, D_005704E8, &D_00324228, &D_0032422A);
    TOSeqGetPoint(1, D_005704F8, &D_0032422C, &D_0032422E);
    TOSeqGetRect(1, D_00570508, &D_00324230, &D_00324232, &D_00324234, &D_00324236);
    TOSeqGetColor(1, D_00570518, &D_0032423C);
    TOSeqGetColor(1, D_00570528, &D_00324240);
    TOSeqGetNum(1, D_00570538, &D_00324238);
    TOSeqGetPoint(1, D_00570548, &D_00324244, &D_00324246);
    TOSeqGetRect(1, D_00570558, &D_00324248, &D_0032424A, &D_0032424C, &dummy);
    TOSeqGetColor(1, D_00570568, &D_00324250);
    TOSeqGetColor(1, D_00570578, &D_00324254);
    TOSeqGetRect(1, D_00570588, &D_0032425C, &D_0032425E, &D_00324260, &dummy);
    TOSeqGetColor(1, D_00570598, &D_00324264);
    TOSeqGetColor(1, D_005705A8, &D_00324268);
    TOSeqGetPoint(1, D_005705B8, &D_0032426C, &D_0032426E);
    TOSeqGetRect(1, D_005705C8, &D_00324270, &D_00324272, &D_00324274, &dummy);
    TOSeqGetColor(1, D_005705E0, &D_00324278);
    TOSeqGetColor(1, D_005705F8, &D_0032427C);
    TOSeqGetRect(1, D_00570610, &D_00324280, &D_00324282, &D_00324284, &dummy);
    TOSeqGetColor(1, D_00570620, &D_00324288);
    TOSeqGetColor(1, D_00570630, &D_0032428C);
    TOSeqGetPoint(1, D_00570640, &D_00324290, &D_00324292);
    TOSeqGetPoint(1, D_00570650, &D_00324294, &D_00324296);
    TOSeqGetColor(1, D_00570660, &D_00324298);
    TOSeqGetColor(1, D_00570660, &D_0032429C);
    TOSeqGetColor(1, D_00570670, &D_003242A0);
    TOSeqGetColor(1, D_00570680, &D_003242A4);
    TOSeqGetColor(1, D_00570690, &D_003242A8);
    TOSeqGetColor(1, D_00570690, &D_003242AC);
    TOSeqGetColor(1, D_005706A0, &D_003242B0);
    TOSeqGetColor(1, D_005706B0, &D_003242B4);
    TOSeqGetColor(1, D_005706C0, &D_003242C0);
    TOSeqGetColor(1, D_005706D0, &D_003242C4);
    TOSeqGetPoint(1, D_005706E0, &D_003242C8, &D_003242CA);
    TOSeqGetRect(1, D_005706F0, &D_003242DC, &D_003242DE, &D_003242E0, &D_003242E2);
    TOSeqGetColor(1, D_00570700, &D_003242E4);
    TOSeqGetColor(1, D_00570710, &D_003242E8);
    TOSeqGetRect(1, D_00570720, &D_003242EC, &D_003242EE, &D_003242F0, &D_003242F2);
    TOSeqGetColor(1, D_00570730, &D_003242F4);
    TOSeqGetColor(1, D_00570740, &D_003242F8);
    TOSeqGetPoint(1, D_00570750, &D_003242FC, &D_003242FE);
    TOSeqGetPoint(2, D_00570760, &D_00324300, &D_00324302);
    TOSeqGetColor(2, D_00570768, &D_00324304);
    TOSeqGetColor(2, D_00570770, &D_00324308);
    TOSeqGetPoint(2, D_00570778, &D_0032430C, &D_0032430E);
    TOSeqGetNum(2, D_00570780, &D_00324310);
    TOSeqGetNum(2, D_00570788, &D_00324312);
    TOSeqGetColor(2, D_00570790, &D_00324314);
    TOSeqGetColor(2, D_00570798, &D_00324318);
    TOSeqGetColor(2, D_005707A0, &D_0032431C);
    TOSeqGetColor(2, D_005707A8, &D_00324320);
    TOSeqGetPoint(2, D_005707B0, &D_00324324, &D_00324326);
    TOSeqGetRect(2, D_005707B8, &D_00324328, &D_0032432A, &D_0032432C, &D_0032432E);
    TOSeqGetColorRGBA(2, D_005707C0, &D_00324330, &D_00324331, &D_00324332, &D_00324333);
    TOSeqGetPoint(2, D_005707C8, &D_00324334, &D_00324336);
    TOSeqGetPoint(2, D_005707D0, &D_00324338, &D_0032433A);
    TOSeqGetPoint(2, D_005707D8, &D_0032433C, &D_0032433E);
    TOSeqGetPoint(2, D_005707E0, &D_00324340, &D_00324342);
    TOSeqGetRect(2, D_005707E8, &D_00324344, &D_00324346, &D_00324348, &D_0032434A);
    TOSeqGetColor(2, D_005707F0, &D_0032434C);
    TOSeqGetRect(2, D_005707F8, &D_00324350, &D_00324352, &D_00324354, &D_00324356);
    TOSeqGetRect(2, D_00570800, &D_00324358, &D_0032435A, &D_0032435C, &D_0032435E);
    TOSeqGetNum(2, D_00570808, &D_00324360);
    TOSeqGetPoint(2, D_00570810, &D_00324362, &D_00324364);
    TOSeqGetPoint(2, D_00570818, &D_00324366, &D_00324368);
    TOSeqGetPoint(2, D_00570820, &D_0032436A, &D_0032436C);
    TOSeqGetPoint(2, D_00570828, &D_0032436E, &D_00324370);
    TOSeqGetNum(2, D_00570830, &D_00324378);
}

void TOSetExeMessageWindowArea(int a)
{
    int i;

    if (a == 0) {
        for (i = 7; i >= 0; i--) {
            D_0068F0A8[i] = &D_0068EEE8[i];
        }
    } else {
        for (i = 7; i >= 0; i--) {
            D_0068F0A8[i] = &D_0068EFC8[i];
        }
    }
    func_0020A7A8(a);
    TOSetExeWindowArea(a);
    TOSetExeMessageArea(a);
}

void func_0020A758(void) {
}

s32 TOGetInternationalBaseDicType(void) {
    /* DEBT(REG): Merge both dictionary type selections in v1. */
    register s32 var_3 __asm__("$3");

    if (TOGetFFXLang() == 0) {
        var_3 = (func_001BD360() == 0) ? 0 : 4;
    } else {
        var_3 = 4;
    }
    return var_3;
}

s32 func_0020A798(void)
{
    return D_0068EEDC;
}

void func_0020A7A8(s32 v)
{
    D_0068EEDC = v;
}

void TOInitSceneMessageWindow(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        R4PT(i)->p10->active = 0;
        R4PT(i)->p14->w00 = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->p10->state = 0;
        R4PT(i)->p14->state = 0;
        R4PT(i)->input->state = 0;
    }
}

void func_0020A818(void) {
}

void TOInitMessageWindow(int i)
{
    func_002EF0D0(D_0068F0A8[i], 0, 0x1C);
    R4PT(i)->p10 = TOGetWindowStructAdrs(i);
    R4PT(i)->p14 = _TOGetMessageStructAdrs(i);
    R4PT(i)->input = _TOGetSelectStructAdrs(i);
    func_002EF0D0(R4PT(i)->p10, 0, 0x5C);
    TOInitMessage(i);
    R4PT(i)->p10->id = i;
    R4PT(i)->p14->id = i;
    D_0068F0A8[i]->w04 = -1;
    R4PT(i)->p14->handlePad = func_00207AA0;
}

int TOOpenMessageWindow(int w)
{
    D_0068F0A8[w]->w00 = 1;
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
    R4PT(i)->p10->active = 0;
    R4PT(i)->p14->w00 = 0;
    R4PT(i)->input->b0 = 0;
    R4PT(i)->p10->state = 0;
    R4PT(i)->p14->state = 0;
    R4PT(i)->input->state = 0;
}

void TOControlMessageWindow(void)
{
    int i;
    int r;

    TOGetPadStatus();
    for (i = 0; i < 8; i++) {
        if (D_0068F0A8[i]->w00 != 0) {
            r = TOControlWindow(i);
            TOControlMessage(i);
            if (r != 0) {
                TOSetMessageFunc(i, R4PT(i)->p10->state);
            }
            if (D_0068F0A8[i]->w06 == 1) {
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
    TOSetPktBuffAdrs(0x01F00000, 0x100000, 0xF0000);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(area);
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOBtlInitGS();
    for (i = 0; i < 8; i++) {
        if ((MsGetSaveMenu()->options.flags >> 9 & 1) || D_0068F0A8[i]->p14->x08 != 2
            || (D_0068F0A8[i]->p14->h1A != 1 && D_0068F0A8[i]->p14->h1A != 3) || D_0068F0A8[i]->p14->h10 == 0x4000
            || D_0068F0A8[i]->p14->h0C != 0 || D_0068EEDC != 0) {
            TODrawWindow(i);
            TODrawMessage(i);
        }
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TODrawBtlWindow();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TODrawNumberQueue();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    if (D_00323958 != 0) {
        TOMkpPadButtonState(0xA, 0x172);
    }
    TOClosePktbuff();
    TODrawKick();
    D_003238D0.pad00[0] = 1;
    TOInitAddPkt();
    TODapsDraw();
}

void TOControlMessageWindowForMenu(void)
{
    int i;
    int r;

    for (i = 0; i < 8; i++) {
        if (D_0068F0A8[i]->w00 != 0) {
            r = TOControlWindow(i);
            TOControlMessage(i);
            if (r != 0) {
                TOSetMessageFunc(i, R4PT(i)->p10->state);
            }
            if (D_0068F0A8[i]->w06 == 1) {
                TOGetControlPadStatus(i);
            }
        }
    }
}

void TODrawMessageWindowForMenu(void)
{
    s16 area[8];
    int i;

    TOSetPktBuffAdrs(0x01F00000, 0x100000, 0xF0000);
    TOOpenPktbuff();
    TOSortMessageWindowPriority(area);
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOBtlInitGS();
    for (i = 0; i < 8; i++) {
        if ((MsGetSaveMenu()->options.flags >> 9 & 1) || D_0068F0A8[i]->p14->x08 != 2
            || (D_0068F0A8[i]->p14->h1A != 1 && D_0068F0A8[i]->p14->h1A != 3) || D_0068F0A8[i]->p14->h10 == 0x4000
            || D_0068F0A8[i]->p14->h0C != 0 || D_0068EEDC != 0) {
            TODrawWindow(i);
            TODrawMessage(i);
        }
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOClosePktbuff();
    TODrawKick();
    D_003238D0.pad00[0] = 1;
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
        R4PT(i)->p10->active = 0;
        R4PT(i)->p14->w00 = 0;
        R4PT(i)->input->b0 = 0;
        R4PT(i)->p10->state = 0;
        R4PT(i)->p14->state = 0;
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

    R4PT(i)->hC = align;
    R4PT(i)->h8 = x;
    R4PT(i)->hA = y;
    R4PT(i)->p14->h18 = align;
    R4PT(i)->p14->h14 = x;
    R4PT(i)->p14->h16 = y;

    k = R4PT(i)->p10->style;
    tw = R4PT(i)->p14->w;
    th = R4PT(i)->p14->h;
    w = D_00323848[k].x + D_00323848[k].w;
    h = D_00323848[k].y + D_00323848[k].h;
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

    w = R4_CLAMP(w, 0, 0x1FF);
    x = R4_CLAMP(x, 0, 0x1FF - w);
    if (TOGetMessageWindowMode() == 1) {
        h = R4_CLAMP(h, 4, 0x7F);
        y = R4_CLAMP(y, 4, 0x7B - h);
    } else {
        h = R4_CLAMP(h, 4, 0x19F);
        y = R4_CLAMP(y, 4, 0x19B - h);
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
    w = R4_CLAMP(w, 0, 0x1FF);
    h = R4_CLAMP(h, 4, 0x19B);
    x = R4_CLAMP(x, 0, 0x1FF - w);
    y = R4_CLAMP(y, 4, 0x19B - h);
    TOPlaceMessageWindow(i, x, y, w, h);
}

int TOGetMessageWindowWH(int font, u8 *text)
{
    s16 size[2];
    int k = R4PT(font)->p10->style;
    s16 x = D_00323848[k].x + D_00323848[k].w;
    s16 y = D_00323848[k].y + D_00323848[k].h;

    _TOGetMessageWH(font, text, &size[0], &size[1], R4PT(font)->p14->h1A, 0);
    x += R4PT(font)->p14->h3C;
    y += R4PT(font)->p14->h3E;
    return (y << 16) | x;
}

void TOPlaceMessageWindow(int id, int x, int y, int w, int h)
{
    TOSetWindowRect(id, x, y, w, h);
    if (TOGetMessageWindowMode() == 1) {
        TOSetMessageArea(id, x, y, w, h);
    } else {
        int k = R4PT(id)->p10->style;
        int dx = (s16)D_00323848[k].x;
        int dy = (s16)D_00323848[k].y;

        TOSetMessageArea(id, x + dx, y + dy, w - (dx + (s16)D_00323848[k].w), h - (dy + (s16)D_00323848[k].h));
    }
}

void TOSetSelectMessageWindow(int i, int a, int b, int c)
{
    R4PT(i)->p14->inputMode = MESSAGE_INPUT_CHOICE;
    R4PT(i)->input->state = 0;
    R4PT(i)->input->cursor = a;
    R4PT(i)->input->cancelCursor = b;
    R4PT(i)->input->choiceCount = 0;
    R4PT(i)->input->requiredChoices = c;
    R4PT(i)->p14->handlePad = TOFuncPadMessageSelect;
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
    R4PT(i)->p14->handlePad = TOFuncPadMessageInputValue;
    R4PT(i)->input->value = v;
}

void TOSetMessageWindowPriority(int i, int v)
{
    D_0068F0A8[i]->w04 = v;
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
        R4Ptrs *p = D_0068F0A8[i];

        if (p->w00 == 1) {
            arr[i].id = i;
            arr[i].pri = p->w04;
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
    func_002EF0D0(out, -1, 0x10);
    for (i = 0; i < 8 && arr[i].id != 0x7FFF; i++) {
        *out++ = arr[i].id;
    }
}

int TOSetMessageWindowFocus(int i)
{
    int j;

    for (j = 0; j < 8; j++) {
        D_0068F0A8[j]->w06 = 0;
    }
    D_0068F0A8[i]->w06 = 1;
}

void TOSetMessageWindowMode(s32 v)
{
    D_0068EEE0 = v;
}

s32 TOGetMessageWindowMode(void)
{
    return D_0068EEE0;
}

void TOInitLanguage(void)
{
    switch (FFXGetLang()) {
    case 0:
        switch (FFXGetAsiaMode()) {
        case 0:
            D_0068F190 = 0;
            D_0068F194 = 1;
            D_0068F198 = 0;
            break;
        case 1:
            D_0068F190 = 0x11;
            D_0068F194 = 1;
            D_0068F198 = 0;
            break;
        case 2:
            D_0068F190 = 0x12;
            D_0068F194 = 1;
            D_0068F198 = 0;
            break;
        }
        break;
    case 1:
        D_0068F190 = 1;
        D_0068F194 = 0;
        D_0068F198 = 0;
        break;
    case 6:
        D_0068F190 = 2;
        D_0068F194 = 0;
        D_0068F198 = 1;
        break;
    case 2:
        D_0068F190 = 3;
        D_0068F194 = 0;
        D_0068F198 = 1;
        break;
    case 3:
        D_0068F190 = 4;
        D_0068F194 = 0;
        D_0068F198 = 1;
        break;
    case 4:
        D_0068F190 = 5;
        D_0068F194 = 0;
        D_0068F198 = 1;
        break;
    case 5:
        D_0068F190 = 6;
        D_0068F194 = 0;
        D_0068F198 = 1;
        break;
    }
}

s32 TOGetFFXLang(void)
{
    return D_0068F190;
}

s32 TOGetFFXLangSwapFlag(void)
{
    return D_0068F194;
}

s32 TOGetFFXVideoMode(void)
{
    return D_0068F198;
}

u8 *TOGetFontImageAdrs(int i)
{
    return D_0066B530[i].pixels;
}

u8 *TOGetFontWidthTblAdrs(int i)
{
    return D_0066B530[i].widths;
}

void *TOGetMenuTexAdrs(void)
{
    return D_0066B590;
}

void *TOGetBtlMenuTexAdrs(void)
{
    return D_0066B594;
}

void *TOGetStrTexAdrs(void)
{
    return D_0066B58C;
}

void *TOGetIconTexAdrs(void)
{
    return D_0066B588;
}

void *TOGetClutPackAdrs(void)
{
    return D_0066B598;
}

void *TOGetSeqSysAdrs(void)
{
    return &D_0066B5A0;
}

void *TOGetSeqMenuAdrs(void)
{
    return &D_0066BDA0;
}

void *TOGetSeqBattleAdrs(void)
{
    return &D_00670DA0;
}

void TOSwapInternationalEnvInit(int a)
{
    MsSetSaveConfigEnglish_void(a);
    D_003238A8 = 0;
    switch (a) {
    case 1:
        D_003238AC = 4;
        break;
    default:
        D_003238AC = 0x12;
        break;
    }
    D_003238B0 = 0;
    D_003238B4 = 0;
    D_003238B8 = 0;
}

s32 TOSwapInternationalEnvExec(void)
{
    D_003238B4 = 1;
    TODVDFileRead(D_003238AC, 0xB, TOGetMenuTexAdrs());
    TODVDFileRead(D_003238AC, 0xA, TOGetBtlMenuTexAdrs());
    TODVDFileRead(D_003238AC, 0xF, TOGetStrTexAdrs());
    TODVDFileRead(D_003238AC, 0xE, TOGetIconTexAdrs());
    TODVDFileRead(D_003238AC, 8, TOGetClutPackAdrs());
    TODVDFileRead(D_003238AC, 6, D_00324140);
    TODVDFileRead(D_003238AC, 5, TOGetFFXToAlbhedTblAdrs());
    TODVDFileRead(D_003238AC, 7, D_00323960);
    TOSeqInitAllScene(2);
    TODVDFileRead(D_003238AC, 0x16, D_00670DA0);
    TkMenuSetSceneDataAdrs(2, D_00670DA0);
    TOSeqInitParam();
    MsBattleReadData();
    D_003238B4 = 0;
    D_003238B0 = 1;
    return 1;
}

s32 TOSwapInternationalEnvExecNonBlock(void)
{
    s32 *st = &D_003238A8;

    switch (*st) {
    case 0:
        D_003238B4 = 1;
        *st = 1;
        break;
    case 1:
        *st = 2;
        break;
    case 2:
        TODVDFileStartRead(D_003238AC, 0xB, TOGetMenuTexAdrs());
        *st = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            *st = 4;
        }
        break;
    case 4:
        TODVDFileStartRead(D_003238AC, 0xA, TOGetBtlMenuTexAdrs());
        *st = 5;
        break;
    case 5:
        if (TODVDFileReadPoll() == 0) {
            *st = 6;
        }
        break;
    case 6:
        TODVDFileStartRead(D_003238AC, 0xF, TOGetStrTexAdrs());
        *st = 7;
        break;
    case 7:
        if (TODVDFileReadPoll() == 0) {
            *st = 8;
        }
        break;
    case 8:
        TODVDFileStartRead(D_003238AC, 0xE, TOGetIconTexAdrs());
        *st = 9;
        break;
    case 9:
        if (TODVDFileReadPoll() == 0) {
            *st = 10;
        }
        break;
    case 10:
        TODVDFileStartRead(D_003238AC, 8, TOGetClutPackAdrs());
        *st = 11;
        break;
    case 11:
        if (TODVDFileReadPoll() == 0) {
            *st = 12;
        }
        break;
    case 12:
        TODVDFileStartRead(D_003238AC, 6, D_00324140);
        *st = 13;
        break;
    case 13:
        if (TODVDFileReadPoll() == 0) {
            *st = 14;
        }
        break;
    case 14:
        TODVDFileStartRead(D_003238AC, 5, TOGetFFXToAlbhedTblAdrs());
        *st = 15;
        break;
    case 15:
        if (TODVDFileReadPoll() == 0) {
            *st = 16;
        }
        break;
    case 16:
        TODVDFileStartRead(D_003238AC, 7, D_00323960);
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
        TODVDFileStartRead(D_003238AC, 0x16, D_00670DA0);
        *st = 20;
        break;
    case 20:
        if (TODVDFileReadPoll() == 0) {
            *st = 21;
        }
        break;
    case 21:
        TkMenuSetSceneDataAdrs(2, D_00670DA0);
        TOSeqInitParam();
        *st = 22;
        break;
    case 22:
        *st = 23;
        D_003238B8 = 0;
        break;
    case 23:
        if (MsBattleReadDataNB(D_003238B8) != 0) {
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
        D_003238B8++;
        break;
    case 26:
        *st = 27;
        break;
    case 27:
        *st = 28;
        break;
    case 28:
        D_003238B0 = 1;
        D_003238B4 = 0;
        break;
    }
    if (D_00323958) {
        TODapsSetPos(0x1E, 0x1E);
        TODapsPrintf(D_005708A0, D_003238A8);
        TODapsPrintf(D_005708B0, D_003238B8);
    }
    return D_003238B0;
}

s32 func_0020BED0(void)
{
    return D_003238B4;
}

int func_0020BEE0(void)
{
    int r = TOGetFFXLangSwapFlag();

    if (r == 1 && func_001BD360() == r) {
        return 4;
    }
    return 0x12;
}

void TOSwapInternationalEnvInitMenu(int a)
{
    MsSetSaveConfigEnglish_void(a);
    D_003238BC = 0;
    switch (a) {
    case 1:
        D_003238C0 = 4;
        break;
    default:
        D_003238C0 = 0x12;
        break;
    }
    D_003238C4 = 0;
}

int TOSwapInternationalEnvExecMenu(void)
{
    s32 *st = &D_003238BC;

    switch (*st) {
    case 0:
        *st = 1;
        break;
    case 1:
        *st = 2;
        break;
    case 2:
        TODVDFileStartRead(D_003238C0, 0xD, (void *)0x1D3EB00);
        *st = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            *st = 6;
        }
        break;
    case 6:
        D_003238C4 = 1;
        break;
    }
    return D_003238C4;
}
