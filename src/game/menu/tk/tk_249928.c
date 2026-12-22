/* tu_272 0x249928-0x24b828: low; ~Tk (config/tu_map.tsv) */
#define SndSepPlaySimple _hdr_SndSepPlaySimple
#define TOMkpValueFontMClutRight _hdr_TOMkpValueFontMClutRight
#include "common.h"
#include "ffx/menu_packet.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_aeon.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"
#undef SndSepPlaySimple
#undef TOMkpValueFontMClutRight
int SndSepPlaySimple(u32 id);
int TOMkpValueFontMClutRight(int a, int b, int c, int d);
int func_00241FB0(int a); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */
int TkMenuGetCurrentPlayer(void);

typedef struct {
    s8 c[2];
} ColonStr;

extern ColonStr D_00573288;
extern char D_00573290[];
extern char D_00573298[];
extern s16 D_0069BE08[];
extern s16 D_0069BE18[];
extern s16 D_0069BE28;
int TkMenuMainGetMenuActiveMask(void);
void MenuMain_DrawOptionRow(int a, int b, int c, int d, int e);

u8 *TkMenuGetCommandHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.help.parts[sel].offset;
    return pos;
}

void func_00249988(int a, int b, int c) {
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;


    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)TOAddPktShapeXY(p + 0x10, c, a, b);
    tkFinishPacket(tag, D_0069BCDC);
}

int TkMenuMainGetCmdSlide(void) {
    return D_0069BCF8;
}

void TkMn2GetMainPos(void)
{
    TkMn2SeqGetRect(D_00573090, D_00326DA8);
    TkMn2SeqGetPos(D_005730A0, &D_00326DA0);
    TkMn2SeqGetPos(D_005730B0, D_0069BE30);
    TkMn2SeqGetRect(D_005730C0, D_0069BE38);
    D_00326D98 = TkMn2SeqGetColor(D_005730D0);
    D_00326DA4 = TkMn2SeqGetColor(D_005730E0);
}

int TkMenuMainOpenOption(void)
{
    int r;

    D_0069BCEC = -1;
    r = TkMenuMainGetOptionMenu();
    switch (r) {
    case 10:
        TkMenuMainActiveMenu(15, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 20:
        TkMenuMainActiveMenu(20, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 4:
        TkMenuMainActiveMenu(6, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 2:
        TkMenuMainActiveMenu(4, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 0:
        TkMenuMainActiveMenu(3, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 5:
        TkMenuMainActiveMenu(7, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 1:
        TkMenuMainActiveMenu(2, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 8:
        TkMenuMainActiveMenu(10, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 15:
        TkMenuMainActiveMenu(21, 0);
        TkMenuMainSleepMenu(1);
        break;
    case 7:
        TkMenuMainActiveMenu(9, 0);
        TkMenuMainSleepMenu(1);
        break;
    }
    return r;
}

int TkMn2SetMainFrameRatioDiff(int a); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */
int TkMenuMainGetOptionEnabled(int i);
int MenuMain_OptionY(int i);
int TkMenuMainGetMaxOptions(void);
extern int TkMenuMainSetIgnoreJoinFlag(int v); /* DEBT(TYPE): the void setter needs v0 reserved after calls in this unit. */
int TkMenuGetPlayerListMax(void);
void TkMenuSetCurrentPlayerPos(int a);
void TkMenuSetPrevPlayer2(void);
void TkMenuSetNextPlayer2(void);
int MsGetSavePlyJoin(int chr);
void TkMsSetSaveParamAll(void);
void TkMenuExchangePlayerPos(int a, int b);
void TkMenuMainFreeWindowGroup(int a);
int TkMenuGetDrawShadeRatio(void);

void TkMenuCtrlMain(Task *o)
{
    s32 *state;
    int st;
    int rep;
    int trg;
    int r;

    TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    D_0069BCE4 += 0xAA;
    if (D_0069BCE4 >= 0x1000) {
        D_0069BCE4 = 0x1000;
    }
    st = o->control.step;
    state = &o->control.step;
again:
    switch (st) {
    case 0:
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(-0x10), state, 1);
        break;
    case 1:
        if (D_0069BCE4 >= 0x1000 && D_0069BE28 == 0) {
            *state = 2;
        }
        break;
    case 2:
    case 3:
        TkMenuMainSetIgnoreJoinFlag(0);
        *state = 4;
        break;
    case 4:
        *state = 5;
    case 5:
        if (trg & 0x20) {
            if (TkMenuMainGetOptionEnabled(D_0069BCE8) != 0) {
                SndSepPlaySimple(0x80000001);
                if (TkMenuMainGetOptionMenu(D_0069BCE8) == 6) {
                    st = 0xA;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (MenuMain_OptionY(D_0069BCE8) == 0) {
                    r = ((int (*)(int))TkMenuMainOpenOption)(D_0069BCE8);
                    if (r == 3) {
                        *state = 0x1B;
                        st = 0x1B;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    if (r == 9) {
                        *state = 0x1F;
                        st = 0x1F;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    *state = 0x19;
                    st = 0x19;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (MenuMain_OptionY(D_0069BCE8) == 2) {
                    TkMenuMainSetIgnoreJoinFlag(1);
                } else {
                    TkMenuMainSetIgnoreJoinFlag(0);
                    if (TkMenuGetCurrentPlayerPos() >= TkMenuGetPlayerListMax()) {
                        TkMenuSetCurrentPlayerPos(TkMenuGetPlayerListMax() - 1);
                    }
                }
                *state = 6;
            } else {
                SndSepPlaySimple(0x80000003);
            }
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            *state = 0x23;
        } else if (rep & 0x1000) {
            SndSepPlaySimple(0x80000001);
            D_0069BCE8--;
            if (D_0069BCE8 < 0) {
                D_0069BCE8 = TkMenuMainGetMaxOptions() - 1;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(D_0069BCE8)));
        } else if (rep & 0x4000) {
            SndSepPlaySimple(0x80000001);
            D_0069BCE8++;
            if (D_0069BCE8 >= TkMenuMainGetMaxOptions()) {
                D_0069BCE8 = 0;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(D_0069BCE8)));
        }
        break;
    case 6:
        D_0069BCEC = TkMenuGetCurrentPlayer();
        *state = 7;
    case 7:
        if (trg & 0x20) {
            if (TkMenuGetCurrentPlayerPos() < TkMenuGetPlayerListMax()) {
                SndSepPlaySimple(0x80000001);
                r = ((int (*)(int))TkMenuMainOpenOption)(D_0069BCE8);
                if (r == 3) {
                    *state = 0x1B;
                    st = 0x1B;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (r == 9) {
                    *state = 0x1F;
                    st = 0x1F;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                *state = 0x19;
                st = 0x19;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            SndSepPlaySimple(0x80000003);
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            *state = 8;
        } else if (TkMenuGetPlayerListMax2() >= 2) {
            if (rep & 0x1000) {
                SndSepPlaySimple(0x80000001);
                TkMenuSetPrevPlayer2();
            } else if (rep & 0x4000) {
                SndSepPlaySimple(0x80000001);
                TkMenuSetNextPlayer2();
            } else {
                break;
            }
            D_0069BCEC = TkMenuGetCurrentPlayer();
        }
        break;
    case 8:
        D_0069BCEC = -1;
        *state = 9;
        goto case9; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10:
        D_0069BD00[0] = TkMenuGetCurrentPlayerPos();
        D_0069BD00[1] = -1;
        *state = 0xC;
        break;
    case 11:
        D_0069BD00[1] = -1;
        *state = 0xC;
        break;
    case 12:
        *state = 0xD;
        break;
    case 13:
        *state = 0xE;
        break;
    case 14:
        if (trg & 0x20) {
            if (MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(D_0069BD00[0])) != 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x11;
            } else {
                SndSepPlaySimple(0x80000003);
            }
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            *state = 0xF;
        } else if (rep & 0x4000) {
            SndSepPlaySimple(0x80000001);
            D_0069BD00[0]++;
            if (D_0069BD00[0] >= TkMenuGetPlayerListMax2()) {
                D_0069BD00[0] = 0;
            }
        } else if (rep & 0x1000) {
            SndSepPlaySimple(0x80000001);
            D_0069BD00[0]--;
            if (D_0069BD00[0] < 0) {
                D_0069BD00[0] = TkMenuGetPlayerListMax2() - 1;
            }
        }
        break;
    case 15:
        D_0069BD00[0] = -1;
        D_0069BD00[1] = -1;
        *state = 0x10;
    case 16:
        TkMsSetSaveParamAll();
        *state = 3;
        break;
    case 17:
        D_0069BD00[1] = D_0069BD00[0];
        *state = 0x12;
    case 18:
        *state = 0x13;
        break;
    case 19:
        *state = 0x14;
    case 20:
        if (trg & 0x20) {
            if (D_0069BD00[0] != D_0069BD00[1] &&
                MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(D_0069BD00[1])) != 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x15;
            } else {
                SndSepPlaySimple(0x80000003);
            }
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            *state = 0x17;
        } else if (rep & 0x1000) {
            SndSepPlaySimple(0x80000001);
            D_0069BD00[1]--;
            if (D_0069BD00[1] < 0) {
                D_0069BD00[1] = TkMenuGetPlayerListMax2() - 1;
            }
        } else if (rep & 0x4000) {
            SndSepPlaySimple(0x80000001);
            D_0069BD00[1]++;
            if (D_0069BD00[1] >= TkMenuGetPlayerListMax2()) {
                D_0069BD00[1] = 0;
            }
        }
        break;
    case 21:
        TkMenuExchangePlayerPos(D_0069BD00[0], D_0069BD00[1]);
        D_0069BD00[0] = D_0069BD00[1];
        D_0069BD00[1] = -1;
        *state = 0x16;
    case 22:
        *state = 0xB;
        break;
    case 23:
        *state = 0x18;
    case 24:
        *state = 0xB;
        break;
    case 25:
        TkMsSetSaveParamAll();
        *state = 0x1A;
        break;
    case 26:
        if (D_0069BCF4 != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            *state = 2;
        }
        break;
    case 27:
        MENU_CALL_AND_SET_STATE(func_00241FB0(0xA), state, 0x1C);
        break;
    case 28:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(0x13, 0);
            TkMenuMainSleepMenu(1);
            *state = 0x1D;
        }
        break;
    case 29:
        if (D_0069BCF4 != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            MENU_CALL_AND_SET_STATE(func_00241FB0(-0xA), state, 0x1E);
        }
        break;
    case 31:
        MENU_CALL_AND_SET_STATE(func_00241FB0(0xA), state, 0x20);
        break;
    case 32:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(0xB, 0);
            TkMenuMainSleepMenu(1);
            *state = 0x21;
        }
        break;
    case 33:
        if (D_0069BCF4 != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            MENU_CALL_AND_SET_STATE(func_00241FB0(-0xA), state, 0x22);
        }
        break;
    case 30:
    case 34:
        if (TkMenuGetDrawShadeRatio() > 0) {
            break;
        }
    case 9:
    case9:
        *state = 2;
        break;
    case 35:
        *state = 0x24;
    case 36:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, 0x25);
        }
        break;
    case 37:
        if (TkMn2GetMainFrameRatio() >= 0x80) {
            *state = 0x26;
        }
        break;
    case 38:
        TkMenuMainRemoveMenu(1);
        break;
    }
}

int TkMenuGetPlayerListMax2(void);
extern s32 D_00324278;
extern s32 D_0032427C;
extern s32 D_00324288;
extern s32 D_0032428C;
extern char D_005731F0[];
extern char D_005731F8[];
extern char D_00573200[];
extern char D_00573210[];
extern char D_00573220[];
extern char D_00573230[];
int Math_CosLookup(int a);
int func_00242870(void);
int MenuPlayer_DamageClass2(int ply);
void TOMkpBaseMesFont(void *a, int b, int c, int d);
int TkMenuGetHP(int ply);
int TkMenuGetMaxHP(int ply);
int TkMenuGetMP(int ply);
int TkMenuGetMaxMP(int ply);
int func_00242468(int ply);
int TkMenuGetFrameCount(void);
int TkMenuGetGil(void);
void TOMenuDrawTimer(u32 val, int x, int y, int c1, int c2);
int func_001BD360(void);

void TkMenuDrawMain(void)
{
    char buf[16];
    /* DEBT(TYPE): TOSeqGetPoint writes the low halfword, but the original
     * caller loads the entire stack word, including its untouched upper half. */
    union { s16 low; s32 word; } x1, y1, x2, y2, x3, y3;
    int base_x;
    int plate_w;
    int max_ply;
    int i;

    max_ply = TkMenuGetPlayerListMax2();
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    base_x = D_00324204;
    plate_w = D_00324208;
    D_0032420A = 0x2C;
    D_00324238 = 0x20;
    for (i = 0; i < max_ply; i++) {
        if (D_0069BE18[i] != 0) {
            int dx = -(Math_CosLookup(D_0069BE18[i]) << 10) / 0x3000;
            int ply = TkMenuGetPlayerFromIndex2(i);
            s16 py = D_00324206 + i * D_0032420A;

            if (i < func_00242870()) {
                func_001F0328(dx + base_x + D_00326DA0.x, py + D_00326DA0.y,
                              D_00326DA8[2], D_00326DA8[3], D_00326D98, D_00326DA4);
            }
            TODrawMenuPlateXYWC2_Rfix(4, 5, dx + base_x, py, plate_w, D_0032420C, D_00324210);
            TOMkpShapeXYWHC2(0x16, dx + base_x + D_0069BE30[0], py + D_0069BE30[1],
                          D_0069BE38[2], 0, 0x80808080, 0x80808080);
            TOMkpBaseMesFont(TOGetSaveChrName(ply), dx + base_x + D_00324214, py + D_00324216,
                          MenuPlayer_DamageClass2(ply));
            TOMkpShapeXY(0x21, dx + base_x + D_00324218, py + D_0032421A);
            func_002F0008(buf, D_005731F0, TkMenuGetHP(ply), TkMenuGetMaxHP(ply));
            TOMkpFont3d80StringColour(buf, dx + base_x + D_0032421C, py + D_0032421E, 0x25);
            TOMkpShapeXY(0x22, dx + base_x + D_00324220, py + D_00324222);
            func_002F0008(buf, D_005731F8, TkMenuGetMP(ply), TkMenuGetMaxMP(ply));
            TOMkpFont3d80StringColour(buf, dx + base_x + D_00324224, py + D_00324226, 0x25);
            TOMkpShapeXY(0x3D, dx + base_x + D_00324228, py + D_0032422A);
            {
                int val = func_00242468(ply);
                int t1 = dx + D_0032422C;
                TOMkpValueFontMClutRight(val,
                              t1 + (D_00324228 + base_x),
                              py + D_0032422A + D_0032422E, 0);
            }
            if (D_0069BCEC == ply) {
                func_001FE7F8(0, dx + base_x + D_00324214, py + D_00324216);
            }
            if (D_0069BD00[0] >= 0 && TkMenuGetPlayerFromIndex2(D_0069BD00[0]) == ply) {
                if (D_0069BD00[1] < 0) {
                    func_001FE7F8(0, dx + base_x + D_00324214, py + D_00324216);
                } else {
                    if ((TkMenuGetFrameCount() / 2) & 1) {
                        func_001FE7F8(0, dx + base_x + D_00324214 - 10, py + D_00324216 - 2);
                    }
                    D_00324206 += 0;
                }
            }
            if (D_0069BD00[1] >= 0 && TkMenuGetPlayerFromIndex2(D_0069BD00[1]) == ply) {
                func_001FE7F8(0, dx + base_x + D_00324214, py + D_00324216);
            }
        }
    }
    TOSeqGetPoint(1, D_00573200, &x1.low, &y1.low);
    TOMkpValueFont3d80(TkMenuGetGil(), x1.word, y1.word, 0x25);
    {
        u32 t = ((u32 (*)(void))TkMenuGetTime)();
        TOSeqGetPoint(1, D_00573210, &x2.low, &y2.low);
        TOMenuDrawTimer(t, x2.word, y2.word, 0x25, (t & 1) ? 0x25 : 1);
    }
    TOSeqGetPoint(1, D_00573220, &x3.low, &y3.low);
    TOSeqGetPoint(1, D_00573230, &x2.low, &y2.low);
    TOMkpShapeXY(0xD5, x3.word, y3.word);
    TOMkpShapeXY(0xD6, x3.word + x2.word, y3.word + y2.word);
    TOMkpShapePair(0xD2, 0xD3, D_00324270, D_00324272, D_00324274, D_00324278, D_0032427C);
    TOMkpShapePair(0xD8, 0xD9, D_00324280, D_00324282, D_00324284, D_00324288, D_0032428C);
    TOMkpShapeXY(0x27, D_00324280 + D_00324290, D_00324282 + D_00324292);
    {
        u8 *dic = AtelGetSaveDicName(AtelGetPlaceId(), func_001BD360());
        TkMenuDraw1612Width(dic);
        TODrawPlainTextDefault(dic, D_00324280 + D_00324294, D_00324282 + D_00324296);
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void TkMenuOptionEnter(void)
{
    TkMenuDrawShadeRatioDiff(0);
    func_00241FB0(0);
    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(0)));
    D_0069BCE4 = 0;
    TkMenuSetScreenX2Flag(0);
}

void TkMenuOptionOpen(void)
{

    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(D_0069BCE8)));
    D_0069BD00[0] = -1;
    D_0069BD00[1] = -1;
    D_0069BCF4 = 1;
    TkMenuMainSetIgnoreJoinFlag(0);
    D_0032643C = 0;
    TOSeqInitScene(1);
    switch (D_0069BE2C) {
    case 6:
        TOSeqStartScene(1, D_00573240);
        break;
    case 7:
        TOSeqStartScene(1, D_00573248);
        break;
    case 8:
        TOSeqStartScene(1, D_00573250);
        break;
    case 9:
        TOSeqStartScene(1, D_00573258);
        break;
    case 10:
        TOSeqStartScene(1, D_00573260);
        break;
    default:
        TOSeqStartScene(1, D_00573268);
        break;
    }
}

void TkMenuOptionClose(void) {
    D_0069BCF4 = 0;
    TOSeqStopExecScene(1);
}

void TkMenuOptionLeave(void) {
    if (D_0069BCE0) {
        D_0069BCE0->closeRequested = 1;
        D_0069BCE0 = 0;
    }
    TkMenuSetScreenX2Flag(0);
}

int TOMenuMainGetSelectChrNum(void) { return TkMenuGetPlayerFromIndex2(TkMenuGetCurrentPlayerPos()); }

void TOMenuDrawTimer(u32 val, int x, int y, int c1, int c2)
{
    char buf1[16];
    ColonStr buf2 = D_00573288;
    u32 mins;
    u32 hrs;

    x -= 0x12;
    mins = (val / 60) % 60;
    hrs = val / 3600;
    hrs = hrs < 1000 ? hrs : 999;
    func_002F0008(buf1, D_00573290, mins);
    TOMkpFont3d80StringColour(buf1, x, y, c1);
    x -= 0xA;
    TOMkpFont3d80StringColour((char *)&buf2, x, y, c2);
    x -= 0x1E;
    func_002F0008(buf1, D_00573298, hrs);
    TOMkpFont3d80StringColour(buf1, x, y, c1);
}

int TkMenuMainGetOptionMenu(int i) {
    return D_0069BD08[i].w0;
}

int TkMenuMainGetOptionEnabled(int i) {
    return D_0069BD08[i].h4;
}

int TkMenuMainGetMaxOptions(void) {
    return D_0069BE2C;
}

int MenuMain_OptionY(int i) {
    return D_0069BD08[i].h6;
}

void MenuMain_UpdateCmdWindow(Task *window)
{
    int i;

    if (D_0069BCF4 != 0) {
        D_0069BCF8 += 0x155;
        if (D_0069BCF8 > 0x1000) {
            D_0069BCF8 = 0x1000;
        }
        D_0069BE28 = 0x1000;
        for (i = 0; i < 8; i++) {
            if (D_0069BE08[i] != 0) {
                D_0069BE08[i]--;
            } else {
                D_0069BE18[i] += 0xE3;
                if (D_0069BE18[i] > 0x1000) {
                    D_0069BE18[i] = 0x1000;
                }
            }
            D_0069BE28 &= D_0069BE18[i];
        }
    } else {
        D_0069BCF8 -= 0x155;
        if (D_0069BCF8 < 0) {
            D_0069BCF8 = 0;
        }
    }
}

extern u8 D_00326D78[];
extern s32 D_0069BCF0;
int AtelGetEffectFlags(void);
int TkMenuSummonEnableMask(void);
Task *TkMenuMainAllocWindow(void);
void TkMenuMainRegistWindow(Task *t);

extern s16 D_00324234;
extern s16 D_00324236;
extern s32 D_0032423C;
extern s32 D_00324240;
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a);
void func_001FF398(int x, int y, int w, int h, u32 c0, u32 c1);
void TOMkpBaseMesFontAlpha(void *a, int b, int c, int d, int e);


static inline int tk_lerp_4096(int a, int b, int t)
{
    return (a * t + b * (0x1000 - t)) / 0x1000;
}

void MenuMain_DrawOptionRow(int idx, int x, int y_unused, int dy_unused, int ratio)
{
    int alpha = ratio / 32;
    int py = tk_lerp_4096(D_00324232 + idx * D_00324238, 3, ratio);
    int id;
    int disabled;

    TOMakePktBoxXYWHRGBA(x + D_00324230 + 4, py + 4, D_00324234, D_00324236, 0, 0, 0, alpha);
    func_001FF398(x + D_00324230, py, D_00324234, D_00324236,
                  (D_0032423C & 0xFFFFFF) | (alpha << 24),
                  (D_00324240 & 0xFFFFFF) | (alpha << 24));
    id = TkMenuMainGetOptionMenu(idx);
    disabled = TkMenuMainGetOptionEnabled(idx) == 0;
    TOMkpBaseMesFontAlpha(TkMenuMainMes(id), x + D_00324230 + 0xF, py + 2, disabled, alpha);
    if (idx == D_0069BCE8 && ratio == 0x1000) {
        func_001FE7F8(0, x + D_00324230 + 0xF, py + 2);
    }
}

void MenuMain_DrawCmdWindow(Task *window)
{
    int i;

    if ((TkMenuMainGetMenuActiveMask() & 0x80800) == 0) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        if (D_0069BCF8 != 0) {
            for (i = 0; i < TkMenuMainGetMaxOptions(); i++) {
                if (i != D_0069BCE8) {
                    MenuMain_DrawOptionRow(i, 0, 0, -0x14, D_0069BCF8);
                }
            }
        }
        MenuMain_DrawOptionRow(D_0069BCE8, 0, 0, -0x14, D_0069BCF8);
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
    }
}

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
} MainCmdEntry;

void TkMenuAppearMainCmdWindow(int flag, int mode)
{
    MainCmdEntry tmp[32];
    int i;
    int count;
    int mask;
    int story;
    Task *t;

    D_0069BCE8 = 0;
    D_0069BCF0 = 0;
    D_0069BCEC = -1;
    switch (mode) {
    case 14:
        D_0069BD08[0].w0 = 0xE;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 24:
        D_0069BD08[0].w0 = 0x37;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 12:
        D_0069BD08[0].w0 = 0xD;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 13:
        D_0069BD08[0].w0 = 0xC;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 15:
        D_0069BD08[0].w0 = 0xA;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 16:
        D_0069BD08[0].w0 = 0xB;
        D_0069BD08[0].h4 = 1;
        D_0069BD08[0].h6 = 0;
        D_0069BE2C = 1;
        D_0069BCF4 = 0;
        break;
    case 1:
    default:
        count = 0;
        story = AtelGetScenarioFlag();
        mask = 0x11;
        if (story == 0 || story >= 0xD2) {
            mask |= 4;
        }
        mask |= 0x8000;
        if (story == 0 || story >= 0x43) {
            mask |= 8;
        }
        if (story == 0 || story >= 0x448) {
            mask |= 0x80;
        }
        mask |= 0x302;
        if (story == 0 || story >= 0xD9) {
            if ((AtelGetEffectFlags() & 0x40) == 0 && TkMenuGetPlayerListMax2() >= 2) {
                mask |= 0x40;
            }
        }
        if (TkMenuSummonEnableMask() != 0 && (story >= 0xD0 || story == 0)) {
            mask |= 0x20;
        }
        func_002EF0D0(tmp, 0, sizeof(tmp));
        for (i = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                tmp[D_00326D78[i]].w0 = i;
                tmp[D_00326D78[i]].h4 = 1;
                switch (i) {
                case 2:
                case 3:
                case 4:
                case 15:
                    tmp[D_00326D78[i]].h6 = 2;
                    break;
                case 1:
                    tmp[D_00326D78[i]].h6 = 1;
                    break;
                default:
                    tmp[D_00326D78[i]].h6 = 0;
                    break;
                }
            }
        }
        for (i = 0; i < 32; i++) {
            if (tmp[i].h4 == 1) {
                *(MainCmdEntry *)&D_0069BD08[count] = tmp[i];
                count++;
            }
        }
        D_0069BE2C = count;
        break;
    }
    TkMenuSetHelpMessage(0);
    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(D_0069BCE8)));
    if (flag != 0) {
        D_0069BCF8 = 0x3000;
    } else {
        D_0069BCF8 = 0;
    }
    for (i = 0; i < 8; i++) {
        D_0069BE08[i] = i * 4;
        D_0069BE18[i] = 0;
    }
    t = TkMenuMainAllocWindow();
    D_0069BCE0 = t;
    t->update = MenuMain_UpdateCmdWindow;
    t->draw = MenuMain_DrawCmdWindow;
    t->group = 2;
    t->layer = 7;
    t->onRegister = 0;
    t->canClose = 0;
    t->close = 0;
    t->control.step = 0;
    for (i = 0; i < TkMenuMainGetMaxOptions(); i++) {
        int w = TkMenuDraw1612Width(TkMenuMainMes(TkMenuMainGetOptionMenu(i)));
        if (D_0069BCF0 < w) {
            D_0069BCF0 = w;
        }
    }
    TkMenuMainRegistWindow(t);
}

void func_0024B620(int a, s32 *b, s32 *c, s32 *d, s32 *e) {
}

void func_0024B628(void) {
}

void func_0024B630(void) {
}

void func_0024B638(void)
{
    int pad[2]; /* DEBT(PADDING): unused frame */
}

void func_0024B648(void) {
}

void func_0024B650(void) {
}

void TkMenuCtrlAbilityMap2(Task *o) {
    s32 *state = &o->control.step;
    int st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = o->control.step;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    switch (st) {
    case 0:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            eiAbmStart();
            *state = 1;
            st = 1;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 1:
        eiAbmCalc();
        break;
    }
}

void TkMenuDrawAbilityMap2(Task *o) {
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    func_001F0328(0, 0, 0x1FF, 0x19F, 0x80000000, 0x80000000);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (o->control.check != 0) {
        func_002659F8();
    }
    TkMenuDrawKick();
    TkMenuDrawEnv();
    TkMenuDrawKick();
}

void TOMenuEndScreenX2(Task *t) {
    t->control.step = 0;
    TkMenuSetScreenX2Flag(0);
    D_00326438 = 1;
}

void TkMenuAbmExit(void) {
    func_002653D8();
    D_00326438 = 0;
}

void func_0024B7E0(void) { eiAbmTerm(); }

void func_0024B7E8(void) { abmap_init_ppp(); }

void TOMenuTermAbilityMap2(void) {
    TkMenuSetScreenX2Flag(0);
    SndSepPlaySimple(0x80000001);
    TkMenuMainSleepMenu(0x13);
    TkMenuMainActiveMenu(1, 0);
}
