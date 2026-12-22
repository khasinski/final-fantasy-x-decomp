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
int TkMenuSetDrawShadeRatioStep(int a); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */
int TkMenuGetCurrentPlayer(void);

typedef struct {
    s8 c[2];
} ColonStr;

extern ColonStr g_TOMenuTimerColonStr;
extern char g_TOMenuTimerMinutesFmt[];
extern char g_TOMenuTimerHoursFmt[];
extern s16 g_TkMenuMainRowDelay[];
extern s16 g_TkMenuMainRowSlide[];
extern s16 g_TkMenuMainRowSlideDone;
int TkMenuMainGetMenuActiveMask(void);
void MenuMain_DrawOptionRow(int a, int b, int c, int d, int e);

u8 *TkMenuGetCommandHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.help.parts[sel].offset;
    return pos;
}

void TkMenuDrawShapeXY(int a, int b, int c) {
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;


    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktShapeXY(p + 0x10, c, a, b);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

int TkMenuMainGetCmdSlide(void) {
    return g_TkMenuMainCmdSlide;
}

void TkMn2GetMainPos(void)
{
    TkMn2SeqGetRect(g_TkMn2SeqRectNoActive, g_TkMn2MainPlateRect);
    TkMn2SeqGetPos(g_TkMn2SeqPosNoActive, &g_TkMn2MainPlatePos);
    TkMn2SeqGetPos(g_TkMn2SeqPosNmBlkLine, g_TkMn2MainPos);
    TkMn2SeqGetRect(g_TkMn2SeqRectNmBlkLine, g_TkMn2MainRect);
    g_TkMn2MainPlateColor0 = TkMn2SeqGetColor(g_TkMn2SeqColNoActive0);
    g_TkMn2MainPlateColor1 = TkMn2SeqGetColor(g_TkMn2SeqColNoActive1);
}

int TkMenuMainOpenOption(void)
{
    int r;

    g_TkMenuMainCursorPlayer = -1;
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
    g_TkMenuMainFade += 0xAA;
    if (g_TkMenuMainFade >= 0x1000) {
        g_TkMenuMainFade = 0x1000;
    }
    st = o->control.step;
    state = &o->control.step;
again:
    switch (st) {
    case 0:
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(-0x10), state, 1);
        break;
    case 1:
        if (g_TkMenuMainFade >= 0x1000 && g_TkMenuMainRowSlideDone == 0) {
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
            if (TkMenuMainGetOptionEnabled(g_TkMenuMainOptionCursor) != 0) {
                SndSepPlaySimple(0x80000001);
                if (TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor) == 6) {
                    st = 0xA;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (MenuMain_OptionY(g_TkMenuMainOptionCursor) == 0) {
                    r = ((int (*)(int))TkMenuMainOpenOption)(g_TkMenuMainOptionCursor);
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
                if (MenuMain_OptionY(g_TkMenuMainOptionCursor) == 2) {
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
            g_TkMenuMainOptionCursor--;
            if (g_TkMenuMainOptionCursor < 0) {
                g_TkMenuMainOptionCursor = TkMenuMainGetMaxOptions() - 1;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
        } else if (rep & 0x4000) {
            SndSepPlaySimple(0x80000001);
            g_TkMenuMainOptionCursor++;
            if (g_TkMenuMainOptionCursor >= TkMenuMainGetMaxOptions()) {
                g_TkMenuMainOptionCursor = 0;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
        }
        break;
    case 6:
        g_TkMenuMainCursorPlayer = TkMenuGetCurrentPlayer();
        *state = 7;
    case 7:
        if (trg & 0x20) {
            if (TkMenuGetCurrentPlayerPos() < TkMenuGetPlayerListMax()) {
                SndSepPlaySimple(0x80000001);
                r = ((int (*)(int))TkMenuMainOpenOption)(g_TkMenuMainOptionCursor);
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
            g_TkMenuMainCursorPlayer = TkMenuGetCurrentPlayer();
        }
        break;
    case 8:
        g_TkMenuMainCursorPlayer = -1;
        *state = 9;
        goto case9; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10:
        g_TkMenuMainSwapRows[0] = TkMenuGetCurrentPlayerPos();
        g_TkMenuMainSwapRows[1] = -1;
        *state = 0xC;
        break;
    case 11:
        g_TkMenuMainSwapRows[1] = -1;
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
            if (MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[0])) != 0) {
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
            g_TkMenuMainSwapRows[0]++;
            if (g_TkMenuMainSwapRows[0] >= TkMenuGetPlayerListMax2()) {
                g_TkMenuMainSwapRows[0] = 0;
            }
        } else if (rep & 0x1000) {
            SndSepPlaySimple(0x80000001);
            g_TkMenuMainSwapRows[0]--;
            if (g_TkMenuMainSwapRows[0] < 0) {
                g_TkMenuMainSwapRows[0] = TkMenuGetPlayerListMax2() - 1;
            }
        }
        break;
    case 15:
        g_TkMenuMainSwapRows[0] = -1;
        g_TkMenuMainSwapRows[1] = -1;
        *state = 0x10;
    case 16:
        TkMsSetSaveParamAll();
        *state = 3;
        break;
    case 17:
        g_TkMenuMainSwapRows[1] = g_TkMenuMainSwapRows[0];
        *state = 0x12;
    case 18:
        *state = 0x13;
        break;
    case 19:
        *state = 0x14;
    case 20:
        if (trg & 0x20) {
            if (g_TkMenuMainSwapRows[0] != g_TkMenuMainSwapRows[1] &&
                MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[1])) != 0) {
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
            g_TkMenuMainSwapRows[1]--;
            if (g_TkMenuMainSwapRows[1] < 0) {
                g_TkMenuMainSwapRows[1] = TkMenuGetPlayerListMax2() - 1;
            }
        } else if (rep & 0x4000) {
            SndSepPlaySimple(0x80000001);
            g_TkMenuMainSwapRows[1]++;
            if (g_TkMenuMainSwapRows[1] >= TkMenuGetPlayerListMax2()) {
                g_TkMenuMainSwapRows[1] = 0;
            }
        }
        break;
    case 21:
        TkMenuExchangePlayerPos(g_TkMenuMainSwapRows[0], g_TkMenuMainSwapRows[1]);
        g_TkMenuMainSwapRows[0] = g_TkMenuMainSwapRows[1];
        g_TkMenuMainSwapRows[1] = -1;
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
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            *state = 2;
        }
        break;
    case 27:
        MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(0xA), state, 0x1C);
        break;
    case 28:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(0x13, 0);
            TkMenuMainSleepMenu(1);
            *state = 0x1D;
        }
        break;
    case 29:
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(-0xA), state, 0x1E);
        }
        break;
    case 31:
        MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(0xA), state, 0x20);
        break;
    case 32:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(0xB, 0);
            TkMenuMainSleepMenu(1);
            *state = 0x21;
        }
        break;
    case 33:
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(0);
            TkMenuMainFreeWindowGroup(3);
            MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(-0xA), state, 0x22);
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
extern s32 g_TkMenuMainPlateAColor0;
extern s32 g_TkMenuMainPlateAColor1;
extern s32 g_TkMenuMainPlateBColor0;
extern s32 g_TkMenuMainPlateBColor1;
extern char g_TkMenuMainHpFmt[];
extern char g_TkMenuMainMpFmt[];
extern char g_TkMenuMainSeqPosGilStr[];
extern char g_TkMenuMainSeqPosTimeStr[];
extern char g_TkMenuMainSeqPosGilShape[];
extern char g_TkMenuMainSeqPosGilShape2[];
int Math_ExpEaseLookupReverse(int a);
int TkMenuGetInPartyCount(void);
int MenuPlayer_DamageClass2(int ply);
void TOMkpBaseMesFont(void *a, int b, int c, int d);
int TkMenuGetHP(int ply);
int TkMenuGetMaxHP(int ply);
int TkMenuGetMP(int ply);
int TkMenuGetMaxMP(int ply);
int TkMenuGetSP(int ply);
int TkMenuGetFrameCount(void);
int TkMenuGetGil(void);
void TOMenuDrawTimer(u32 val, int x, int y, int c1, int c2);
int MsGetSaveConfigEnglish(void);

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
    base_x = g_TkMenuMainBaseX;
    plate_w = g_TOChrPlateWidth;
    g_TkMenuMainRowStep = 0x2C;
    g_MenuMainOptionRowStep = 0x20;
    for (i = 0; i < max_ply; i++) {
        if (g_TkMenuMainRowSlide[i] != 0) {
            int dx = -(Math_ExpEaseLookupReverse(g_TkMenuMainRowSlide[i]) << 10) / 0x3000;
            int ply = TkMenuGetPlayerFromIndex2(i);
            s16 py = g_TkMenuMainBaseY + i * g_TkMenuMainRowStep;

            if (i < TkMenuGetInPartyCount()) {
                TODrawBoxXYWHC2(dx + base_x + g_TkMn2MainPlatePos.x, py + g_TkMn2MainPlatePos.y,
                              g_TkMn2MainPlateRect[2], g_TkMn2MainPlateRect[3], g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
            }
            TODrawMenuPlateXYWC2_Rfix(4, 5, dx + base_x, py, plate_w, g_TOChrPlateColor0, g_TOChrPlateColor1);
            TOMkpShapeXYWHC2(0x16, dx + base_x + g_TkMn2MainPos[0], py + g_TkMn2MainPos[1],
                          g_TkMn2MainRect[2], 0, 0x80808080, 0x80808080);
            TOMkpBaseMesFont(TOGetSaveChrName(ply), dx + base_x + g_TOChrPlateNameX, py + g_TOChrPlateNameY,
                          MenuPlayer_DamageClass2(ply));
            TOMkpShapeXY(0x21, dx + base_x + g_TOChrPlateHpIconX, py + g_TOChrPlateHpIconY);
            func_002F0008(buf, g_TkMenuMainHpFmt, TkMenuGetHP(ply), TkMenuGetMaxHP(ply));
            TOMkpFont3d80StringColour(buf, dx + base_x + g_TOChrPlateHpX, py + g_TOChrPlateHpY, 0x25);
            TOMkpShapeXY(0x22, dx + base_x + g_TOChrPlateMpIconX, py + g_TOChrPlateMpIconY);
            func_002F0008(buf, g_TkMenuMainMpFmt, TkMenuGetMP(ply), TkMenuGetMaxMP(ply));
            TOMkpFont3d80StringColour(buf, dx + base_x + g_TOChrPlateMpX, py + g_TOChrPlateMpY, 0x25);
            TOMkpShapeXY(0x3D, dx + base_x + g_TOChrPlateApBaseX, py + g_TOChrPlateApBaseY);
            {
                int val = TkMenuGetSP(ply);
                int t1 = dx + g_TOChrPlateSLvValueDX;
                TOMkpValueFontMClutRight(val,
                              t1 + (g_TOChrPlateApBaseX + base_x),
                              py + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
            }
            if (g_TkMenuMainCursorPlayer == ply) {
                TOMakePktShapeCursor(0, dx + base_x + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
            }
            if (g_TkMenuMainSwapRows[0] >= 0 && TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[0]) == ply) {
                if (g_TkMenuMainSwapRows[1] < 0) {
                    TOMakePktShapeCursor(0, dx + base_x + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
                } else {
                    if ((TkMenuGetFrameCount() / 2) & 1) {
                        TOMakePktShapeCursor(0, dx + base_x + g_TOChrPlateNameX - 10, py + g_TOChrPlateNameY - 2);
                    }
                    g_TkMenuMainBaseY += 0;
                }
            }
            if (g_TkMenuMainSwapRows[1] >= 0 && TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[1]) == ply) {
                TOMakePktShapeCursor(0, dx + base_x + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
            }
        }
    }
    TOSeqGetPoint(1, g_TkMenuMainSeqPosGilStr, &x1.low, &y1.low);
    TOMkpValueFont3d80(TkMenuGetGil(), x1.word, y1.word, 0x25);
    {
        u32 t = ((u32 (*)(void))TkMenuGetTime)();
        TOSeqGetPoint(1, g_TkMenuMainSeqPosTimeStr, &x2.low, &y2.low);
        TOMenuDrawTimer(t, x2.word, y2.word, 0x25, (t & 1) ? 0x25 : 1);
    }
    TOSeqGetPoint(1, g_TkMenuMainSeqPosGilShape, &x3.low, &y3.low);
    TOSeqGetPoint(1, g_TkMenuMainSeqPosGilShape2, &x2.low, &y2.low);
    TOMkpShapeXY(0xD5, x3.word, y3.word);
    TOMkpShapeXY(0xD6, x3.word + x2.word, y3.word + y2.word);
    TOMkpShapePair(0xD2, 0xD3, g_TkMenuMainPlateAX, g_TkMenuMainPlateAY, g_TkMenuMainPlateAW, g_TkMenuMainPlateAColor0, g_TkMenuMainPlateAColor1);
    TOMkpShapePair(0xD8, 0xD9, g_TkMenuMainPlateBX, g_TkMenuMainPlateBY, g_TkMenuMainPlateBW, g_TkMenuMainPlateBColor0, g_TkMenuMainPlateBColor1);
    TOMkpShapeXY(0x27, g_TkMenuMainPlateBX + g_TkMenuMainPlateBIconOfsX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBIconOfsY);
    {
        u8 *dic = AtelGetSaveDicName(AtelGetPlaceId(), MsGetSaveConfigEnglish());
        TkMenuDraw1612Width(dic);
        TODrawPlainTextDefault(dic, g_TkMenuMainPlateBX + g_TkMenuMainPlateBTextOfsX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBTextOfsY);
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void TkMenuOptionEnter(void)
{
    TkMenuDrawShadeRatioDiff(0);
    TkMenuSetDrawShadeRatioStep(0);
    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(0)));
    g_TkMenuMainFade = 0;
    TkMenuSetScreenX2Flag(0);
}

void TkMenuOptionOpen(void)
{

    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
    g_TkMenuMainSwapRows[0] = -1;
    g_TkMenuMainSwapRows[1] = -1;
    g_TkMenuMainCmdDone = 1;
    TkMenuMainSetIgnoreJoinFlag(0);
    g_TkMenuSkipUpperLayersFlag = 0;
    TOSeqInitScene(1);
    switch (g_TkMenuMainMaxOptions) {
    case 6:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene25);
        break;
    case 7:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene26);
        break;
    case 8:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene27);
        break;
    case 9:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene28);
        break;
    case 10:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene29);
        break;
    default:
        TOSeqStartScene(1, g_TkMenuOptionSeqScene1);
        break;
    }
}

void TkMenuOptionClose(void) {
    g_TkMenuMainCmdDone = 0;
    TOSeqStopExecScene(1);
}

void TkMenuOptionLeave(void) {
    if (g_TkMenuMainCmdWindow) {
        g_TkMenuMainCmdWindow->closeRequested = 1;
        g_TkMenuMainCmdWindow = 0;
    }
    TkMenuSetScreenX2Flag(0);
}

int TOMenuMainGetSelectChrNum(void) { return TkMenuGetPlayerFromIndex2(TkMenuGetCurrentPlayerPos()); }

void TOMenuDrawTimer(u32 val, int x, int y, int c1, int c2)
{
    char buf1[16];
    ColonStr buf2 = g_TOMenuTimerColonStr;
    u32 mins;
    u32 hrs;

    x -= 0x12;
    mins = (val / 60) % 60;
    hrs = val / 3600;
    hrs = hrs < 1000 ? hrs : 999;
    func_002F0008(buf1, g_TOMenuTimerMinutesFmt, mins);
    TOMkpFont3d80StringColour(buf1, x, y, c1);
    x -= 0xA;
    TOMkpFont3d80StringColour((char *)&buf2, x, y, c2);
    x -= 0x1E;
    func_002F0008(buf1, g_TOMenuTimerHoursFmt, hrs);
    TOMkpFont3d80StringColour(buf1, x, y, c1);
}

int TkMenuMainGetOptionMenu(int i) {
    return g_TkMenuMainOptionTable[i].w0;
}

int TkMenuMainGetOptionEnabled(int i) {
    return g_TkMenuMainOptionTable[i].h4;
}

int TkMenuMainGetMaxOptions(void) {
    return g_TkMenuMainMaxOptions;
}

int MenuMain_OptionY(int i) {
    return g_TkMenuMainOptionTable[i].h6;
}

void MenuMain_UpdateCmdWindow(Task *window)
{
    int i;

    if (g_TkMenuMainCmdDone != 0) {
        g_TkMenuMainCmdSlide += 0x155;
        if (g_TkMenuMainCmdSlide > 0x1000) {
            g_TkMenuMainCmdSlide = 0x1000;
        }
        g_TkMenuMainRowSlideDone = 0x1000;
        for (i = 0; i < 8; i++) {
            if (g_TkMenuMainRowDelay[i] != 0) {
                g_TkMenuMainRowDelay[i]--;
            } else {
                g_TkMenuMainRowSlide[i] += 0xE3;
                if (g_TkMenuMainRowSlide[i] > 0x1000) {
                    g_TkMenuMainRowSlide[i] = 0x1000;
                }
            }
            g_TkMenuMainRowSlideDone &= g_TkMenuMainRowSlide[i];
        }
    } else {
        g_TkMenuMainCmdSlide -= 0x155;
        if (g_TkMenuMainCmdSlide < 0) {
            g_TkMenuMainCmdSlide = 0;
        }
    }
}

extern u8 g_TkMenuMainCmdRowOrder[];
extern s32 g_TkMenuMainCmdWidth;
int AtelGetEffectFlags(void);
int TkMenuSummonEnableMask(void);
Task *TkMenuMainAllocWindow(void);
void TkMenuMainRegistWindow(Task *t);

extern s16 g_TOMesBoxW;
extern s16 g_TOMesBoxH;
extern s32 g_TOMesBoxColor0;
extern s32 g_TOMesBoxColor1;
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a);
void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1);
void TOMkpBaseMesFontAlpha(void *a, int b, int c, int d, int e);


static inline int tk_lerp_4096(int a, int b, int t)
{
    return (a * t + b * (0x1000 - t)) / 0x1000;
}

void MenuMain_DrawOptionRow(int idx, int x, int y_unused, int dy_unused, int ratio)
{
    int alpha = ratio / 32;
    int py = tk_lerp_4096(g_MenuMainCmdWindowY + idx * g_MenuMainOptionRowStep, 3, ratio);
    int id;
    int disabled;

    TOMakePktBoxXYWHRGBA(x + g_MenuMainCmdWindowX + 4, py + 4, g_TOMesBoxW, g_TOMesBoxH, 0, 0, 0, alpha);
    TOMkpSheetABoxXYWHC2(x + g_MenuMainCmdWindowX, py, g_TOMesBoxW, g_TOMesBoxH,
                  (g_TOMesBoxColor0 & 0xFFFFFF) | (alpha << 24),
                  (g_TOMesBoxColor1 & 0xFFFFFF) | (alpha << 24));
    id = TkMenuMainGetOptionMenu(idx);
    disabled = TkMenuMainGetOptionEnabled(idx) == 0;
    TOMkpBaseMesFontAlpha(TkMenuMainMes(id), x + g_MenuMainCmdWindowX + 0xF, py + 2, disabled, alpha);
    if (idx == g_TkMenuMainOptionCursor && ratio == 0x1000) {
        TOMakePktShapeCursor(0, x + g_MenuMainCmdWindowX + 0xF, py + 2);
    }
}

void MenuMain_DrawCmdWindow(Task *window)
{
    int i;

    if ((TkMenuMainGetMenuActiveMask() & 0x80800) == 0) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        if (g_TkMenuMainCmdSlide != 0) {
            for (i = 0; i < TkMenuMainGetMaxOptions(); i++) {
                if (i != g_TkMenuMainOptionCursor) {
                    MenuMain_DrawOptionRow(i, 0, 0, -0x14, g_TkMenuMainCmdSlide);
                }
            }
        }
        MenuMain_DrawOptionRow(g_TkMenuMainOptionCursor, 0, 0, -0x14, g_TkMenuMainCmdSlide);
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

    g_TkMenuMainOptionCursor = 0;
    g_TkMenuMainCmdWidth = 0;
    g_TkMenuMainCursorPlayer = -1;
    switch (mode) {
    case 14:
        g_TkMenuMainOptionTable[0].w0 = 0xE;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
        break;
    case 24:
        g_TkMenuMainOptionTable[0].w0 = 0x37;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
        break;
    case 12:
        g_TkMenuMainOptionTable[0].w0 = 0xD;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
        break;
    case 13:
        g_TkMenuMainOptionTable[0].w0 = 0xC;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
        break;
    case 15:
        g_TkMenuMainOptionTable[0].w0 = 0xA;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
        break;
    case 16:
        g_TkMenuMainOptionTable[0].w0 = 0xB;
        g_TkMenuMainOptionTable[0].h4 = 1;
        g_TkMenuMainOptionTable[0].h6 = 0;
        g_TkMenuMainMaxOptions = 1;
        g_TkMenuMainCmdDone = 0;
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
                tmp[g_TkMenuMainCmdRowOrder[i]].w0 = i;
                tmp[g_TkMenuMainCmdRowOrder[i]].h4 = 1;
                switch (i) {
                case 2:
                case 3:
                case 4:
                case 15:
                    tmp[g_TkMenuMainCmdRowOrder[i]].h6 = 2;
                    break;
                case 1:
                    tmp[g_TkMenuMainCmdRowOrder[i]].h6 = 1;
                    break;
                default:
                    tmp[g_TkMenuMainCmdRowOrder[i]].h6 = 0;
                    break;
                }
            }
        }
        for (i = 0; i < 32; i++) {
            if (tmp[i].h4 == 1) {
                *(MainCmdEntry *)&g_TkMenuMainOptionTable[count] = tmp[i];
                count++;
            }
        }
        g_TkMenuMainMaxOptions = count;
        break;
    }
    TkMenuSetHelpMessage(0);
    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
    if (flag != 0) {
        g_TkMenuMainCmdSlide = 0x3000;
    } else {
        g_TkMenuMainCmdSlide = 0;
    }
    for (i = 0; i < 8; i++) {
        g_TkMenuMainRowDelay[i] = i * 4;
        g_TkMenuMainRowSlide[i] = 0;
    }
    t = TkMenuMainAllocWindow();
    g_TkMenuMainCmdWindow = t;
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
        if (g_TkMenuMainCmdWidth < w) {
            g_TkMenuMainCmdWidth = w;
        }
    }
    TkMenuMainRegistWindow(t);
}

void TkMenuFaceSlideUpdateNop(int a, s32 *b, s32 *c, s32 *d, s32 *e) {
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
    TODrawBoxXYWHC2(0, 0, 0x1FF, 0x19F, 0x80000000, 0x80000000);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (o->control.check != 0) {
        eiAbmDraw();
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
    eiAbmExitNop();
    D_00326438 = 0;
}

void TkMenuAbmTerm(void) { eiAbmTerm(); }

void TkMenuAbmInit(void) { abmap_init_ppp(); }

void TOMenuTermAbilityMap2(void) {
    TkMenuSetScreenX2Flag(0);
    SndSepPlaySimple(0x80000001);
    TkMenuMainSleepMenu(0x13);
    TkMenuMainActiveMenu(1, 0);
}
