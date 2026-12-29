/* tu_272 0x249928-0x24b828: low; ~Tk (config/tu_map.tsv) */
/* Main menu screen: party list with HP, MP and sphere level, gil, play time and place name, and the option window.
 * The controller moves the option cursor, lets the player pick or swap characters and opens the chosen screen; which
 * options are listed depends on story progress. For shops, naming, load and save the option window shows only one
 * title. The end of the file runs the Sphere Grid screen of the menu. */
#include "common.h"
#include "ffx/menu_packet.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_screens.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_aeon.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"
#include "ffx/op_pad.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_layout.h"

typedef struct {
    char text[2];
} ColonStr;

extern ColonStr g_TOMenuTimerColonStr;
extern char g_TOMenuTimerMinutesFmt[];
extern char g_TOMenuTimerHoursFmt[];
extern s16 g_TkMenuMainRowDelay[];
extern s16 g_TkMenuMainRowSlide[];
extern s16 g_TkMenuMainRowSlideDone;
void MenuMain_DrawOptionRow(int index, int x, int unusedY, int unusedStep, int ratio);

u8 *TkMenuGetCommandHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &pos);

    pos += command->action.help.parts[hiragana].offset;
    return pos;
}

void TkMenuDrawShapeXY(int x, int y, int shape) {
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktShapeXY(packet + 1, shape, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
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

int TkMenuMainOpenOption(int option)
{
    int menu;

    g_TkMenuMainCursorPlayer = -1;
    menu = TkMenuMainGetOptionMenu(option);
    switch (menu) {
    case TK_OPTION_SAVE:
        TkMenuMainActiveMenu(TK_MENU_SAVE, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_HDD:
        TkMenuMainActiveMenu(TK_MENU_HDD, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_STATUS:
        TkMenuMainActiveMenu(TK_MENU_STATUS, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_EQUIP:
        TkMenuMainActiveMenu(TK_MENU_EQUIP, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_ITEM:
        TkMenuMainActiveMenu(TK_MENU_ITEM, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_SUMMON:
        TkMenuMainActiveMenu(TK_MENU_SUMMON, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_ABILITY:
        TkMenuMainActiveMenu(TK_MENU_ABILITY, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_CONFIG:
        TkMenuMainActiveMenu(TK_MENU_CONFIG, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_LIMIT:
        TkMenuMainActiveMenu(TK_MENU_LIMIT, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    case TK_OPTION_KAIZOU:
        TkMenuMainActiveMenu(TK_MENU_KAIZOU, 0);
        TkMenuMainSleepMenu(TK_MENU_MAIN);
        break;
    }
    return menu;
}

int TkMenuMainGetOptionEnabled(int option);
int MenuMain_OptionPlayerSelect(int option);
int TkMenuMainGetMaxOptions(void);
void TkMenuSetCurrentPlayerPos(int pos);
void TkMenuSetPrevPlayer2(void);
void TkMenuSetNextPlayer2(void);
void TkMenuExchangePlayerPos(int first, int target);
int TkMenuGetDrawShadeRatio(void);

/* Options requesting a player can include the characters currently outside the party. */
enum { MAIN_NO_PLAYER, MAIN_JOINED_PLAYER, MAIN_ANY_PLAYER };
enum {
    MAIN_START, MAIN_WAIT_OPEN, MAIN_RESET_SELECTION, MAIN_AFTER_FORMATION, MAIN_ENABLE, MAIN_CHOOSE_OPTION,
    MAIN_SHOW_PLAYER, MAIN_CHOOSE_PLAYER, MAIN_HIDE_PLAYER, MAIN_CANCEL_PLAYER,
    MAIN_ENTER_FORMATION, MAIN_RESET_SWAP, MAIN_PREPARE_FIRST, MAIN_ENABLE_FIRST, MAIN_CHOOSE_FIRST,
    MAIN_EXIT_FORMATION, MAIN_REFRESH_PARTY,
    MAIN_START_SECOND, MAIN_PREPARE_SECOND, MAIN_ENABLE_SECOND, MAIN_CHOOSE_SECOND,
    MAIN_EXCHANGE, MAIN_AFTER_EXCHANGE, MAIN_CANCEL_SECOND, MAIN_AFTER_CANCEL,
    MAIN_OPEN_SUBMENU, MAIN_WAIT_SUBMENU,
    MAIN_SHADE_GRID, MAIN_OPEN_GRID, MAIN_WAIT_GRID, MAIN_REVEAL_AFTER_GRID,
    MAIN_SHADE_HELP, MAIN_OPEN_HELP, MAIN_WAIT_HELP, MAIN_REVEAL_AFTER_HELP,
    MAIN_EXIT, MAIN_WAIT_FIRST_READ, MAIN_WAIT_CLOSE, MAIN_REMOVE
};

/* Opens the menu of the selected main menu entry, stores the matching state and returns it. */
static inline int TkMenuMainOpenSelected(s32 *state)
{
    int menu = TkMenuMainOpenOption(g_TkMenuMainOptionCursor);

    if (menu == TK_OPTION_ABILITY_MAP) {
        *state = MAIN_SHADE_GRID;
        return MAIN_SHADE_GRID;
    }
    if (menu == TK_OPTION_HELP) {
        *state = MAIN_SHADE_HELP;
        return MAIN_SHADE_HELP;
    }
    *state = MAIN_OPEN_SUBMENU;
    return MAIN_OPEN_SUBMENU;
}

#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define TK_MENU_MAIN_DEBUG
extern const char g_TkMenuDebugFullDaiji[];
extern const char g_TkMenuDebugAddItem[];
void MsDebugAddItem(int count);
#endif

void TkMenuCtrlMain(Task *task)
{
    s32 *state;
    int st;
#ifdef TK_MENU_MAIN_DEBUG
    u16 rep;
    u16 trg;
    int held = TOMenuGetControlPad();
#else
    int rep;
    int trg;

    TOMenuGetControlPad();
#endif
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    g_TkMenuMainFade += TK_FADE_FULL / 24;
#ifdef TK_MENU_MAIN_DEBUG
    /* SELECT and START modify the debug shortcuts for party data. */
    if (TkIsDebug()) {
        int i;
        int count;
        int id;

        if (held & OP_PAD_SELECT) {
            if (trg & OP_PAD_L2) {
                count = TkMenuGetPlayerListMax2();
                for (i = 0; i < count; i++) {
                    id = TkMenuGetPlayerFromIndex2(i);
                    TkMenuSetHP(id, TkMenuGetHP(id) / 2);
                    TkMenuSetMP(id, TkMenuGetMP(id) / 2);
                }
                count = TkMenuGetSummonListMax();
                for (i = 0; i < count; i++) {
                    id = TkMenuGetSummonFromIndex(i);
                    TkMenuSetHP(id, TkMenuGetHP(id) / 2);
                    TkMenuSetMP(id, TkMenuGetMP(id) / 2);
                }
            }
            if (trg & OP_PAD_R2) {
                printf(g_TkMenuDebugFullDaiji);
                TkMenuFullDaiji();
            }
            if (trg & OP_PAD_R1) {
                printf(g_TkMenuDebugAddItem);
                MsDebugAddItem(9);
            }
            if (trg & OP_PAD_L1) {
                count = TkMenuGetSummonListMax();
                for (i = 0; i < count; i++) {
                    id = TkMenuGetSummonFromIndex(i);
                    TkMenuSetHP(id, 1);
                    TkMenuSetMP(id, 1);
                }
                count = TkMenuGetPlayerListMax2();
                for (i = 0; i < count; i++) {
                    id = TkMenuGetPlayerFromIndex2(i);
                    TkMenuSetHP(id, 1);
                    TkMenuSetMP(id, 1);
                }
            }
            if (trg & OP_PAD_L3) {
                MsDebugFullCommand();
            }
            if (trg & OP_PAD_R3) {
                MsDebugFullItem();
            }
        }
        if (held & OP_PAD_START) {
            if (trg & OP_PAD_R3) {
                MsDebugFullMember();
            }
            if (trg & OP_PAD_L3) {
                for (i = 0; i < 8; i++) {
                    TkMenuSetSP(i, 99);
                }
            }
        }
    }
#endif
    if (g_TkMenuMainFade >= TK_FADE_FULL) {
        g_TkMenuMainFade = TK_FADE_FULL;
    }
    st = task->control.step;
    state = &task->control.step;
again:
    switch (st) {
    case MAIN_START:
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(-0x10), state, MAIN_WAIT_OPEN);
        break;
    case MAIN_WAIT_OPEN:
        if (g_TkMenuMainFade >= TK_FADE_FULL && g_TkMenuMainRowSlideDone == 0) {
            *state = MAIN_RESET_SELECTION;
        }
        break;
    case MAIN_RESET_SELECTION:
    case MAIN_AFTER_FORMATION:
        TkMenuMainSetIgnoreJoinFlag(0);
        *state = MAIN_ENABLE;
        break;
    case MAIN_ENABLE:
        *state = MAIN_CHOOSE_OPTION;
        /* fallthrough */
    case MAIN_CHOOSE_OPTION:
        if (trg & OP_PAD_CIRCLE) {
            if (TkMenuMainGetOptionEnabled(g_TkMenuMainOptionCursor) != 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                if (TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor) == TK_OPTION_FORMATION) {
                    st = MAIN_ENTER_FORMATION;
                } else if (MenuMain_OptionPlayerSelect(g_TkMenuMainOptionCursor) == MAIN_NO_PLAYER) {
                    st = TkMenuMainOpenSelected(state);
                } else {
                    if (MenuMain_OptionPlayerSelect(g_TkMenuMainOptionCursor) == MAIN_ANY_PLAYER) {
                        TkMenuMainSetIgnoreJoinFlag(1);
                    } else {
                        TkMenuMainSetIgnoreJoinFlag(0);
                        if (TkMenuGetCurrentPlayerPos() >= TkMenuGetPlayerListMax()) {
                            TkMenuSetCurrentPlayerPos(TkMenuGetPlayerListMax() - 1);
                        }
                    }
                    *state = MAIN_SHOW_PLAYER;
                    break;
                }
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            } else {
                SndSepPlaySimple(MENU_SE_ERROR);
            }
        } else if (trg & OP_PAD_CROSS) {
            /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CANCEL);
            *state = MAIN_EXIT;
        } else if (rep & OP_PAD_UP) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            g_TkMenuMainOptionCursor--;
            if (g_TkMenuMainOptionCursor < 0) {
                g_TkMenuMainOptionCursor = TkMenuMainGetMaxOptions() - 1;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
        } else if (rep & OP_PAD_DOWN) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            g_TkMenuMainOptionCursor++;
            if (g_TkMenuMainOptionCursor >= TkMenuMainGetMaxOptions()) {
                g_TkMenuMainOptionCursor = 0;
            }
            TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
        }
        break;
    case MAIN_SHOW_PLAYER:
        g_TkMenuMainCursorPlayer = TkMenuGetCurrentPlayer();
        *state = MAIN_CHOOSE_PLAYER;
        /* fallthrough */
    case MAIN_CHOOSE_PLAYER:
        if (trg & OP_PAD_CIRCLE) {
            if (TkMenuGetCurrentPlayerPos() < TkMenuGetPlayerListMax()) {
                EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
                st = TkMenuMainOpenSelected(state);
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SndSepPlaySimple(MENU_SE_ERROR);
        } else if (trg & OP_PAD_CROSS) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CANCEL);
            *state = MAIN_HIDE_PLAYER;
        } else if (TkMenuGetPlayerListMax2() >= 2) {
            if (rep & OP_PAD_UP) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                TkMenuSetPrevPlayer2();
            } else if (rep & OP_PAD_DOWN) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                TkMenuSetNextPlayer2();
            } else {
                break;
            }
            g_TkMenuMainCursorPlayer = TkMenuGetCurrentPlayer();
        }
        break;
    case MAIN_HIDE_PLAYER:
        g_TkMenuMainCursorPlayer = -1;
        *state = MAIN_CANCEL_PLAYER;
        /* fallthrough */
    case MAIN_CANCEL_PLAYER:
        *state = MAIN_RESET_SELECTION;
        break;
    case MAIN_ENTER_FORMATION:
        g_TkMenuMainSwapRows[0] = TkMenuGetCurrentPlayerPos();
        g_TkMenuMainSwapRows[1] = -1;
        *state = MAIN_PREPARE_FIRST;
        break;
    case MAIN_RESET_SWAP:
        g_TkMenuMainSwapRows[1] = -1;
        *state = MAIN_PREPARE_FIRST;
        break;
    case MAIN_PREPARE_FIRST:
        *state = MAIN_ENABLE_FIRST;
        break;
    case MAIN_ENABLE_FIRST:
        *state = MAIN_CHOOSE_FIRST;
        break;
    case MAIN_CHOOSE_FIRST:
        if (trg & OP_PAD_CIRCLE) {
            if (MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[0])) != 0) {
                EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
                *state = MAIN_START_SECOND;
            } else {
                SndSepPlaySimple(MENU_SE_ERROR);
            }
        } else if (trg & OP_PAD_CROSS) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CANCEL);
            *state = MAIN_EXIT_FORMATION;
        } else if (rep & OP_PAD_DOWN) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            g_TkMenuMainSwapRows[0]++;
            if (g_TkMenuMainSwapRows[0] >= TkMenuGetPlayerListMax2()) {
                g_TkMenuMainSwapRows[0] = 0;
            }
        } else if (rep & OP_PAD_UP) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            g_TkMenuMainSwapRows[0]--;
            if (g_TkMenuMainSwapRows[0] < 0) {
                g_TkMenuMainSwapRows[0] = TkMenuGetPlayerListMax2() - 1;
            }
        }
        break;
    case MAIN_EXIT_FORMATION:
        g_TkMenuMainSwapRows[0] = -1;
        g_TkMenuMainSwapRows[1] = -1;
        *state = MAIN_REFRESH_PARTY;
        /* fallthrough */
    case MAIN_REFRESH_PARTY:
        TkMsSetSaveParamAll();
        *state = MAIN_AFTER_FORMATION;
        break;
    case MAIN_START_SECOND:
        g_TkMenuMainSwapRows[1] = g_TkMenuMainSwapRows[0];
        *state = MAIN_PREPARE_SECOND;
        /* fallthrough */
    case MAIN_PREPARE_SECOND:
        *state = MAIN_ENABLE_SECOND;
        break;
    case MAIN_ENABLE_SECOND:
        *state = MAIN_CHOOSE_SECOND;
        /* fallthrough */
    case MAIN_CHOOSE_SECOND:
        if (trg & OP_PAD_CIRCLE) {
            if (g_TkMenuMainSwapRows[0] != g_TkMenuMainSwapRows[1] &&
                MsGetSavePlyJoin(TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[1])) != 0) {
                EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
                *state = MAIN_EXCHANGE;
            } else {
                SndSepPlaySimple(MENU_SE_ERROR);
            }
        } else if (trg & OP_PAD_CROSS) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CANCEL);
            *state = MAIN_CANCEL_SECOND;
        } else if (rep & OP_PAD_UP) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            g_TkMenuMainSwapRows[1]--;
            if (g_TkMenuMainSwapRows[1] < 0) {
                g_TkMenuMainSwapRows[1] = TkMenuGetPlayerListMax2() - 1;
            }
        } else if (rep & OP_PAD_DOWN) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            g_TkMenuMainSwapRows[1]++;
            if (g_TkMenuMainSwapRows[1] >= TkMenuGetPlayerListMax2()) {
                g_TkMenuMainSwapRows[1] = 0;
            }
        }
        break;
    case MAIN_EXCHANGE:
        TkMenuExchangePlayerPos(g_TkMenuMainSwapRows[0], g_TkMenuMainSwapRows[1]);
        g_TkMenuMainSwapRows[0] = g_TkMenuMainSwapRows[1];
        g_TkMenuMainSwapRows[1] = -1;
        *state = MAIN_AFTER_EXCHANGE;
        /* fallthrough */
    case MAIN_AFTER_EXCHANGE:
        *state = MAIN_RESET_SWAP;
        break;
    case MAIN_CANCEL_SECOND:
        *state = MAIN_AFTER_CANCEL;
        /* fallthrough */
    case MAIN_AFTER_CANCEL:
        *state = MAIN_RESET_SWAP;
        break;
    case MAIN_OPEN_SUBMENU:
        TkMsSetSaveParamAll();
        *state = MAIN_WAIT_SUBMENU;
        break;
    case MAIN_WAIT_SUBMENU:
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(TK_GROUP_DEFAULT);
            TkMenuMainFreeWindowGroup(TK_GROUP_SUBMENU);
            *state = MAIN_RESET_SELECTION;
        }
        break;
    case MAIN_SHADE_GRID:
        MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(0xA), state, MAIN_OPEN_GRID);
        break;
    case MAIN_OPEN_GRID:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(TK_MENU_ABILITY_MAP, 0);
            TkMenuMainSleepMenu(TK_MENU_MAIN);
            *state = MAIN_WAIT_GRID;
        }
        break;
    case MAIN_WAIT_GRID:
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(TK_GROUP_DEFAULT);
            TkMenuMainFreeWindowGroup(TK_GROUP_SUBMENU);
            MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(-0xA), state, MAIN_REVEAL_AFTER_GRID);
        }
        break;
    case MAIN_SHADE_HELP:
        MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(0xA), state, MAIN_OPEN_HELP);
        break;
    case MAIN_OPEN_HELP:
        if (TkMenuGetDrawShadeRatio() >= 0x80) {
            TkMenuMainActiveMenu(TK_MENU_HELP, 0);
            TkMenuMainSleepMenu(TK_MENU_MAIN);
            *state = MAIN_WAIT_HELP;
        }
        break;
    case MAIN_WAIT_HELP:
        if (g_TkMenuMainCmdDone != 0) {
            TkMenuMainFreeWindowGroup(TK_GROUP_DEFAULT);
            TkMenuMainFreeWindowGroup(TK_GROUP_SUBMENU);
            MENU_CALL_AND_SET_STATE(TkMenuSetDrawShadeRatioStep(-0xA), state, MAIN_REVEAL_AFTER_HELP);
        }
        break;
    case MAIN_REVEAL_AFTER_GRID:
    case MAIN_REVEAL_AFTER_HELP:
        if (TkMenuGetDrawShadeRatio() > 0) {
            break;
        }
        *state = MAIN_RESET_SELECTION;
        break;
    case MAIN_EXIT:
        *state = MAIN_WAIT_FIRST_READ;
        /* fallthrough */
    case MAIN_WAIT_FIRST_READ:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, MAIN_WAIT_CLOSE);
        }
        break;
    case MAIN_WAIT_CLOSE:
        if (TkMn2GetMainFrameRatio() >= 0x80) {
            *state = MAIN_REMOVE;
        }
        break;
    case MAIN_REMOVE:
        TkMenuMainRemoveMenu(TK_MENU_MAIN);
        break;
    }
}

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
int TkMenuGetInPartyCount(void);
int MenuPlayer_DamageClass2(int id);
int TkMenuGetFrameCount(void);

#ifdef FFX_TARGET_JP
/* The original caller reserves the return register after these text draws. */
#define TOMkpBaseMesFont EE_PROTO(int (*)(void *, int, int, int), TOMkpBaseMesFont)
#define TOMkpFont3d80StringColour EE_PROTO(int (*)(char *, int, int, int), TOMkpFont3d80StringColour)
#endif

void TkMenuDrawMain(void)
{
    char buf[16];
    /* DEBT(TYPE): TOSeqGetPoint writes the low halfword, but the original
     * caller loads the entire stack word, including its untouched upper half.
     * Plain int variables whose addresses go to a call without a prototype give the same code; s16 variables do not. */
    union { s16 low; s32 word; } x1, y1, x2, y2, x3, y3;
    int baseX;
    int plateWidth;
    int playerCount;
    int i;

    playerCount = TkMenuGetPlayerListMax2();
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    baseX = g_TkMenuMainBaseX;
    plateWidth = g_TOChrPlateWidth;
    g_TkMenuMainRowStep = 0x2C;
    g_MenuMainOptionRowStep = TK_ROW_HEIGHT;
    for (i = 0; i < playerCount; i++) {
        if (g_TkMenuMainRowSlide[i] != 0) {
            int dx = -(Math_ExpEaseLookupReverse(g_TkMenuMainRowSlide[i]) << 10) / 0x3000;
            int chr = TkMenuGetPlayerFromIndex2(i);
            s16 py = g_TkMenuMainBaseY + i * g_TkMenuMainRowStep;

            if (i < TkMenuGetInPartyCount()) {
                TODrawBoxXYWHC2(dx + baseX + g_TkMn2MainPlatePos.x, py + g_TkMn2MainPlatePos.y,
                              g_TkMn2MainPlateRect[2], g_TkMn2MainPlateRect[3], g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
            }
            TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_CHR_PLATE, MENU_SHAPE_CHR_PLATE_BAR, dx + baseX, py, plateWidth, g_TOChrPlateColor0, g_TOChrPlateColor1);
            TOMkpShapeXYWHC2(0x16, dx + baseX + g_TkMn2MainPos[0], py + g_TkMn2MainPos[1],
                          g_TkMn2MainRect[2], 0, 0x80808080, 0x80808080);
            TOMkpBaseMesFont(TOGetSaveChrName(chr), dx + baseX + g_TOChrPlateNameX, py + g_TOChrPlateNameY,
                          MenuPlayer_DamageClass2(chr));
            TOMkpShapeXY(MENU_SHAPE_HP, dx + baseX + g_TOChrPlateHpIconX, py + g_TOChrPlateHpIconY);
            sprintf(buf, g_TkMenuMainHpFmt, TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
            TOMkpFont3d80StringColour(buf, dx + baseX + g_TOChrPlateHpX, py + g_TOChrPlateHpY, 0x25);
            TOMkpShapeXY(MENU_SHAPE_MP, dx + baseX + g_TOChrPlateMpIconX, py + g_TOChrPlateMpIconY);
            sprintf(buf, g_TkMenuMainMpFmt, TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
            TOMkpFont3d80StringColour(buf, dx + baseX + g_TOChrPlateMpX, py + g_TOChrPlateMpY, 0x25);
            TOMkpShapeXY(0x3D, dx + baseX + g_TOChrPlateApBaseX, py + g_TOChrPlateApBaseY);
            {
                int level = TkMenuGetSP(chr);
                TOMkpValueFontMClutRight(level,
                              dx + baseX + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX,
                              py + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
            }
            if (g_TkMenuMainCursorPlayer == chr) {
                TOMakePktShapeCursor(0, dx + baseX + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
            }
            if (g_TkMenuMainSwapRows[0] >= 0 && TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[0]) == chr) {
                if (g_TkMenuMainSwapRows[1] < 0) {
                    TOMakePktShapeCursor(0, dx + baseX + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
                } else {
                    if ((TkMenuGetFrameCount() / 2) & 1) {
                        TOMakePktShapeCursor(0, dx + baseX + g_TOChrPlateNameX - 10, py + g_TOChrPlateNameY - 2);
                    }
                    g_TkMenuMainBaseY += 0; /* DEBT(FAKE): no effect; without it the reloaded addresses of the whole function get other registers */
                }
            }
            if (g_TkMenuMainSwapRows[1] >= 0 && TkMenuGetPlayerFromIndex2(g_TkMenuMainSwapRows[1]) == chr) {
                TOMakePktShapeCursor(0, dx + baseX + g_TOChrPlateNameX, py + g_TOChrPlateNameY);
            }
        }
    }
    TOSeqGetPoint(TO_SEQ_MENU, g_TkMenuMainSeqPosGilStr, &x1.low, &y1.low);
    TOMkpValueFont3d80(TkMenuGetGil(), x1.word, y1.word, 0x25);
    {
        u32 time = TkMenuGetTime();
        TOSeqGetPoint(TO_SEQ_MENU, g_TkMenuMainSeqPosTimeStr, &x2.low, &y2.low);
#ifdef FFX_TARGET_JP
        /* JP passes only the blinking colon color in the fourth argument. */
        EE_PROTO(void (*)(u32, int, int, int), TOMenuDrawTimer)(
            time, x2.word, y2.word, (time & 1) ? 0x25 : 1 HOST_ONLY(, 0x25));
#else
        TOMenuDrawTimer(time, x2.word, y2.word, 0x25, (time & 1) ? 0x25 : 1);
#endif
    }
    TOSeqGetPoint(TO_SEQ_MENU, g_TkMenuMainSeqPosGilShape, &x3.low, &y3.low);
#ifndef FFX_MSG_LEGACY
    TOSeqGetPoint(TO_SEQ_MENU, g_TkMenuMainSeqPosGilShape2, &x2.low, &y2.low);
    TOMkpShapeXY(TK_SHAPE_GIL_BASE, x3.word, y3.word);
    TOMkpShapeXY(TK_SHAPE_GIL_OVERLAY, x3.word + x2.word, y3.word + y2.word);
#else
    TOMkpShapeXY(TK_SHAPE_GIL_BASE, x3.word, y3.word);
    TOMkpShapeXY(TK_SHAPE_GIL_OVERLAY, x3.word, y3.word);
#endif
    TOMkpShapePair(MENU_SHAPE_PLACE_SUB_PLATE_A2, MENU_SHAPE_PLACE_SUB_PLATE_BAR_A2,
                   g_TkMenuMainPlateAX, g_TkMenuMainPlateAY, g_TkMenuMainPlateAW, g_TkMenuMainPlateAColor0, g_TkMenuMainPlateAColor1);
    TOMkpShapePair(MENU_SHAPE_PLACE_PLATE_A2, MENU_SHAPE_PLACE_PLATE_BAR_A2,
                   g_TkMenuMainPlateBX, g_TkMenuMainPlateBY, g_TkMenuMainPlateBW, g_TkMenuMainPlateBColor0, g_TkMenuMainPlateBColor1);
    TOMkpShapeXY(0x27, g_TkMenuMainPlateBX + g_TkMenuMainPlateBIconOfsX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBIconOfsY);
    {
#ifndef FFX_MSG_EARLY
        u8 *placeName = AtelGetSaveDicName(AtelGetPlaceId(), MsGetSaveConfigEnglish());
#else
        u8 *placeName = EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(AtelGetPlaceId() HOST_ONLY(, 0));
#endif
        TkMenuDraw1612Width(placeName);
        TODrawPlainTextDefault(placeName, g_TkMenuMainPlateBX + g_TkMenuMainPlateBTextOfsX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBTextOfsY);
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

#ifdef FFX_TARGET_JP
#undef TOMkpBaseMesFont
#undef TOMkpFont3d80StringColour
#endif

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
    TOSeqInitScene(TO_SEQ_MENU);
    switch (g_TkMenuMainMaxOptions) {
    case 6:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene25);
        break;
    case 7:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene26);
        break;
    case 8:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene27);
        break;
    case 9:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene28);
        break;
    case 10:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene29);
        break;
    default:
        TOSeqStartScene(TO_SEQ_MENU, g_TkMenuOptionSeqScene1);
        break;
    }
}

void TkMenuOptionClose(void) {
    g_TkMenuMainCmdDone = 0;
    TOSeqStopExecScene(TO_SEQ_MENU);
}

void TkMenuOptionLeave(void) {
    if (g_TkMenuMainCmdWindow) {
        g_TkMenuMainCmdWindow->closeRequested = 1;
        g_TkMenuMainCmdWindow = 0;
    }
    TkMenuSetScreenX2Flag(0);
}

int TOMenuMainGetSelectChrNum(void) { return TkMenuGetPlayerFromIndex2(TkMenuGetCurrentPlayerPos()); }

void TOMenuDrawTimer(u32 seconds, int x, int y, int digitColor, int colonColor)
{
    char text[16];
    ColonStr colon = g_TOMenuTimerColonStr;
    u32 minutes;
    u32 hours;

#ifdef FFX_TARGET_JP
    colonColor = digitColor;
    digitColor = 0x25;
#endif
    x -= 0x12;
    minutes = (seconds / 60) % 60;
    hours = seconds / 3600;
    hours = hours < 1000 ? hours : 999;
    sprintf(text, g_TOMenuTimerMinutesFmt, minutes);
    TOMkpFont3d80StringColour(text, x, y, digitColor);
    x -= 0xA;
    TOMkpFont3d80StringColour(colon.text, x, y, colonColor);
    x -= 0x1E;
    sprintf(text, g_TOMenuTimerHoursFmt, hours);
    TOMkpFont3d80StringColour(text, x, y, digitColor);
}

int TkMenuMainGetOptionMenu(int option) {
    return g_TkMenuMainOptionTable[option].menu;
}

int TkMenuMainGetOptionEnabled(int option) {
    return g_TkMenuMainOptionTable[option].enabled;
}

int TkMenuMainGetMaxOptions(void) {
    return g_TkMenuMainMaxOptions;
}

int MenuMain_OptionPlayerSelect(int option) {
    return g_TkMenuMainOptionTable[option].playerSelect;
}

/* Each successive character plate starts four frames later, independently of the options. */
void MenuMain_UpdateCmdWindow(Task *window)
{
    int i;

    if (g_TkMenuMainCmdDone != 0) {
        g_TkMenuMainCmdSlide += TK_FADE_FULL / 12;
        if (g_TkMenuMainCmdSlide > TK_FADE_FULL) {
            g_TkMenuMainCmdSlide = TK_FADE_FULL;
        }
        g_TkMenuMainRowSlideDone = TK_FADE_FULL;
        for (i = 0; i < 8; i++) {
            if (g_TkMenuMainRowDelay[i] != 0) {
                g_TkMenuMainRowDelay[i]--;
            } else {
                g_TkMenuMainRowSlide[i] += TK_FADE_FULL / 18;
                if (g_TkMenuMainRowSlide[i] > TK_FADE_FULL) {
                    g_TkMenuMainRowSlide[i] = TK_FADE_FULL;
                }
            }
            g_TkMenuMainRowSlideDone &= g_TkMenuMainRowSlide[i];
        }
    } else {
        g_TkMenuMainCmdSlide -= TK_FADE_FULL / 12;
        if (g_TkMenuMainCmdSlide < 0) {
            g_TkMenuMainCmdSlide = 0;
        }
    }
}

extern u8 g_TkMenuMainCmdRowOrder[];
extern s32 g_TkMenuMainCmdWidth;
int AtelGetEffectFlags(void);
int TkMenuSummonEnableMask(void);

extern s16 g_TOMesBoxW;
extern s16 g_TOMesBoxH;
extern s32 g_TOMesBoxColor0;
extern s32 g_TOMesBoxColor1;
void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a);
void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1);
void TOMkpBaseMesFontAlpha(void *text, int x, int y, int clut, int alpha);


static inline int tk_lerp_4096(int end, int start, int ratio)
{
    return (end * ratio + start * (TK_FADE_FULL - ratio)) / TK_FADE_FULL;
}

void MenuMain_DrawOptionRow(int index, int x, int unusedY, int unusedStep, int ratio)
{
    int alpha;
    int py;
    int menu;
    int disabled;

#ifdef FFX_MSG_US
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        alpha = 0x80;
    } else {
        alpha = ratio / 32;
    }
#elif defined(FFX_TARGET_JP)
    alpha = 0x80;
#elif defined(FFX_MSG_EARLY)
    alpha = FFXGetLang() == 0 ? 0x80 : ratio / 32;
#else
    alpha = ratio / 32;
#endif
    py = tk_lerp_4096(g_MenuMainCmdWindowY + index * g_MenuMainOptionRowStep, 3, ratio);
    TOMakePktBoxXYWHRGBA(x + g_MenuMainCmdWindowX + 4, py + 4, g_TOMesBoxW, g_TOMesBoxH, 0, 0, 0, alpha);
    TOMkpSheetABoxXYWHC2(x + g_MenuMainCmdWindowX, py, g_TOMesBoxW, g_TOMesBoxH,
#ifdef FFX_TARGET_JP
                  g_TOMesBoxColor0, g_TOMesBoxColor1);
#else
                  (g_TOMesBoxColor0 & 0xFFFFFF) | (alpha << 24),
                  (g_TOMesBoxColor1 & 0xFFFFFF) | (alpha << 24));
#endif
    menu = TkMenuMainGetOptionMenu(index);
    disabled = TkMenuMainGetOptionEnabled(index) == 0;
#ifdef FFX_TARGET_JP
    EE_PROTO(int (*)(void *, int, int, int), TOMkpBaseMesFont)(TkMenuMainMes(menu), x + g_MenuMainCmdWindowX + 0xF, py + 2, disabled);
#else
    TOMkpBaseMesFontAlpha(TkMenuMainMes(menu), x + g_MenuMainCmdWindowX + 0xF, py + 2, disabled, alpha);
#endif
    if (index == g_TkMenuMainOptionCursor && ratio == TK_FADE_FULL) {
        TOMakePktShapeCursor(0, x + g_MenuMainCmdWindowX + 0xF, py + 2);
    }
}

void MenuMain_DrawCmdWindow(Task *window)
{
    int i;

    if ((TkMenuMainGetMenuActiveMask() & (1 << TK_MENU_ABILITY_MAP | 1 << TK_MENU_HELP)) == 0) {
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

/* A menu that is opened on its own shows one entry. How this was divided in the original is not known, the six texts are the same. */
static inline void TkMenuMainSetOneOption(int menu)
{
    g_TkMenuMainOptionTable[0].menu = menu;
    g_TkMenuMainOptionTable[0].enabled = 1;
    g_TkMenuMainOptionTable[0].playerSelect = MAIN_NO_PLAYER;
    g_TkMenuMainMaxOptions = 1;
    g_TkMenuMainCmdDone = 0;
}

/* A zero scenario flag bypasses the story thresholds. Formation also requires two players
 * and permission from the event, and Summon requires an available aeon. */
void TkMenuAppearMainCmdWindow(int alreadyOpen, int mode)
{
    TkMenuMainOption options[32];
    int i;
    int count;
    int mask;
    int story;
    Task *window;

    g_TkMenuMainOptionCursor = 0;
    g_TkMenuMainCmdWidth = 0;
    g_TkMenuMainCursorPlayer = -1;
    switch (mode) {
    case TK_MENU_NAME_ENTRY:
        TkMenuMainSetOneOption(TK_OPTION_NAME_ENTRY);
        break;
    case TK_TITLE_WORD_ENTRY:
        TkMenuMainSetOneOption(TK_OPTION_WORD_ENTRY);
        break;
    case TK_MENU_WEAPON_SHOP:
        TkMenuMainSetOneOption(TK_OPTION_WEAPON_SHOP);
        break;
    case TK_MENU_ITEM_SHOP:
        TkMenuMainSetOneOption(TK_OPTION_ITEM_SHOP);
        break;
    case TK_MENU_SAVE:
        TkMenuMainSetOneOption(TK_OPTION_SAVE);
        break;
    case TK_MENU_LOAD:
        TkMenuMainSetOneOption(TK_OPTION_LOAD);
        break;
    case TK_MENU_MAIN:
    default:
        count = 0;
        story = AtelGetScenarioFlag();
        mask = 1 << TK_OPTION_ITEM | 1 << TK_OPTION_STATUS;
        if (story == 0 || story >= 0xD2) {
            mask |= 1 << TK_OPTION_EQUIP;
        }
        mask |= 1 << TK_OPTION_LIMIT;
        if (story == 0 || story >= 0x43) {
            mask |= 1 << TK_OPTION_ABILITY_MAP;
        }
        if (story == 0 || story >= 0x448) {
            mask |= 1 << TK_OPTION_KAIZOU;
        }
#ifdef TK_MENU_MAIN_DEBUG
        mask |= 1 << TK_OPTION_ABILITY;
        if (g_FFXPcFlag != 0) {
            mask |= 1 << TK_OPTION_SAVE;
        }
        mask |= 1 << TK_OPTION_HDD;
        mask |= 1 << TK_OPTION_CONFIG | 1 << TK_OPTION_HELP;
#else
        mask |= 1 << TK_OPTION_ABILITY | 1 << TK_OPTION_CONFIG | 1 << TK_OPTION_HELP;
#endif
        if (story == 0 || story >= 0xD9) {
            if ((AtelGetEffectFlags() & 0x40) == 0 && TkMenuGetPlayerListMax2() >= 2) {
                mask |= 1 << TK_OPTION_FORMATION;
            }
        }
        if (TkMenuSummonEnableMask() != 0 && (story >= 0xD0 || story == 0)) {
            mask |= 1 << TK_OPTION_SUMMON;
        }
        memset(options, 0, sizeof(options));
        for (i = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                options[g_TkMenuMainCmdRowOrder[i]].menu = i;
                options[g_TkMenuMainCmdRowOrder[i]].enabled = 1;
                switch (i) {
                case TK_OPTION_EQUIP:
                case TK_OPTION_ABILITY_MAP:
                case TK_OPTION_STATUS:
                case TK_OPTION_LIMIT:
                    options[g_TkMenuMainCmdRowOrder[i]].playerSelect = MAIN_ANY_PLAYER;
                    break;
                case TK_OPTION_ABILITY:
                    options[g_TkMenuMainCmdRowOrder[i]].playerSelect = MAIN_JOINED_PLAYER;
                    break;
                default:
                    options[g_TkMenuMainCmdRowOrder[i]].playerSelect = MAIN_NO_PLAYER;
                    break;
                }
            }
        }
        for (i = 0; i < 32; i++) {
            if (options[i].enabled == 1) {
                g_TkMenuMainOptionTable[count] = options[i];
                count++;
            }
        }
        g_TkMenuMainMaxOptions = count;
        break;
    }
    TkMenuSetHelpMessage(0);
    TkMenuSetHelpMessage(TkMenuMainHelp(TkMenuMainGetOptionMenu(g_TkMenuMainOptionCursor)));
    if (alreadyOpen != 0) {
        g_TkMenuMainCmdSlide = 0x3000;
    } else {
        g_TkMenuMainCmdSlide = 0;
    }
    for (i = 0; i < 8; i++) {
        g_TkMenuMainRowDelay[i] = i * 4;
        g_TkMenuMainRowSlide[i] = 0;
    }
    window = TkMenuMainAllocWindow();
    g_TkMenuMainCmdWindow = window;
    window->update = MenuMain_UpdateCmdWindow;
    window->draw = MenuMain_DrawCmdWindow;
    window->group = TK_GROUP_COMMAND;
    window->layer = 7;
    window->onRegister = 0;
    window->canClose = 0;
    window->close = 0;
    window->control.step = 0;
    for (i = 0; i < TkMenuMainGetMaxOptions(); i++) {
        int width = TkMenuDraw1612Width(TkMenuMainMes(TkMenuMainGetOptionMenu(i)));
        if (g_TkMenuMainCmdWidth < width) {
            g_TkMenuMainCmdWidth = width;
        }
    }
    TkMenuMainRegistWindow(window);
}

void TkMenuFaceSlideUpdateNop(int summon, s32 *ratio, s32 *from, s32 *to, s32 *current) {
}

/* Five stubs with no known callers. The middle one reserves a stack frame. */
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

enum { GRID_WAIT_READ, GRID_ACTIVE };

void TkMenuCtrlAbilityMap2(Task *task) {
    s32 *state = &task->control.step;
    int st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = task->control.step;
again:
    switch (st) {
    case GRID_WAIT_READ:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            eiAbmStart();
            *state = GRID_ACTIVE;
            st = GRID_ACTIVE;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case GRID_ACTIVE:
        eiAbmCalc();
        break;
    }
}

void TkMenuDrawAbilityMap2(Task *task) {
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TODrawBoxXYWHC2(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1, 0x80000000, 0x80000000);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (task->control.step != GRID_WAIT_READ) {
        eiAbmDraw();
    }
    TkMenuDrawKick();
    TkMenuDrawEnv();
    TkMenuDrawKick();
}

void TOMenuEndScreenX2(Task *task) {
    task->control.step = GRID_WAIT_READ;
    TkMenuSetScreenX2Flag(0);
    g_TkMenuAbmActive = 1;
}

void TkMenuAbmExit(void) {
    eiAbmExitNop();
    g_TkMenuAbmActive = 0;
}

void TkMenuAbmTerm(void) { eiAbmTerm(); }

void TkMenuAbmInit(void) { abmap_init_ppp(); }

void TOMenuTermAbilityMap2(void) {
    TkMenuSetScreenX2Flag(0);
    SndSepPlaySimple(MENU_SE_CURSOR);
    TkMenuMainSleepMenu(TK_MENU_ABILITY_MAP);
    TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuMainProcs PAL_DATA("tk_main") = {
    .update = (int (*)())TkMenuCtrlMain,
    .draw = (int (*)())TkMenuDrawMain,
    .onRegister = (void (*)(V5Proc *, int))TkMenuOptionEnter,
    .activate = (void (*)(V5Proc *, int))TkMenuOptionOpen,
    .sleep = (void (*)(V5Proc *))TkMenuOptionClose,
    .remove = (void (*)(V5Proc *))TkMenuOptionLeave,
};

V5Proc g_TkMenuAbilityMap2Procs PAL_DATA("tk_ability_map2") = {
    .update = (int (*)())TkMenuCtrlAbilityMap2,
    .draw = (int (*)())TkMenuDrawAbilityMap2,
    .onRegister = (void (*)(V5Proc *, int))TkMenuAbmInit,
    .activate = (void (*)(V5Proc *, int))TOMenuEndScreenX2,
    .sleep = (void (*)(V5Proc *))TkMenuAbmExit,
    .remove = (void (*)(V5Proc *))TkMenuAbmTerm,
};
#endif

#ifndef FFX_PARTIAL_EE
/* The option mask has 32 bits. Each enabled bit picks the row into which
 * the main menu writes the command before compacting the enabled rows. */
u8 g_TkMenuMainCmdRowOrder[32] PAL_DATA("main_cmd_order") = {
    [TK_OPTION_ITEM] = 1,
    [TK_OPTION_ABILITY] = 2,
    [TK_OPTION_EQUIP] = 4,
    [TK_OPTION_ABILITY_MAP] = 0,
    [TK_OPTION_STATUS] = 5,
    [TK_OPTION_SUMMON] = 6,
    [TK_OPTION_FORMATION] = 7,
    [TK_OPTION_KAIZOU] = 8,
    [TK_OPTION_CONFIG] = 9,
    [TK_OPTION_HELP] = 10,
    [TK_OPTION_SAVE] = 20,
    [TK_OPTION_LOAD] = 21,
    [TK_OPTION_ITEM_SHOP] = 22,
    [TK_OPTION_WEAPON_SHOP] = 23,
    [TK_OPTION_NAME_ENTRY] = 24,
    [TK_OPTION_LIMIT] = 3,
    [16] = 30, [17] = 31, [18] = 32, [19] = 33,
    [TK_OPTION_HDD] = 11
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkMn2GetMainPos reads the position, rectangle and both colours of the inactive bar. */
int g_TkMn2MainPlateColor0 PAL_DATA("main_plate_color0") = 0;
MenuPos g_TkMn2MainPlatePos PAL_DATA("main_plate_pos") = { 0 };
int g_TkMn2MainPlateColor1 PAL_DATA("main_plate_color1") = 0;
s16 g_TkMn2MainPlateRect[4] PAL_DATA("main_plate_rect") = { 0 };
#endif
