/* tu_248 0x220f30-0x224430: medium; ~Tk (config/tu_map.tsv) */
/* The result screen after a battle, menu number 17 in the process table of the menu (tkmenuctrl.c). It counts the won
 * AP into the sphere levels of the party, then it shows the won items and equipment and counts up the gil. If the
 * inventory has no room for the new equipment, a last page lets the player swap it with owned pieces. At the end it
 * adds the items, clears the rewards (btlgetdata) and changes back to the field music or fades the music out. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_sound.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"

/* Steps of the result screens, g_TkBtlEndState */
enum {
    BTLEND_START, /* without the fanfare */
    BTLEND_FANFARE, /* default: fanfare if the event asks for it */
    BTLEND_FANFARE_WAIT,
    BTLEND_FANFARE_CD,
    BTLEND_FANFARE_READ,
    BTLEND_FANFARE_STANDBY,
    BTLEND_END,
    BTLEND_END_MUSIC,
    BTLEND_END_FADE,
    BTLEND_AP_OPEN, /* AP into sphere levels */
    BTLEND_AP_SLIDE_IN,
    BTLEND_AP_COUNT_START,
    BTLEND_AP_COUNT,
    BTLEND_AP_COUNT_END,
    BTLEND_AP_WAIT,
    BTLEND_AP_SLIDE_OUT,
    BTLEND_NO_AP, /* nobody got AP: notice in place of the list */
    BTLEND_NO_AP_FADE_IN,
    BTLEND_NO_AP_NOTICE,
    BTLEND_NO_AP_WAIT,
    BTLEND_GIL_OPEN,
    BTLEND_GIL_NOTICE,
    BTLEND_GIL_FADE_IN,
    BTLEND_GIL_COUNT_START,
    BTLEND_GIL_COUNT,
    BTLEND_GIL_COUNT_END,
    BTLEND_GIL_WAIT,
    BTLEND_GIL_FADE_OUT,
    BTLEND_SPOILS_OPEN, /* no room for the equipment: swap page */
    BTLEND_SPOILS_ONLY, /* opened with the swap page */
    BTLEND_SPOILS_FADE_IN,
    BTLEND_SPOILS_START,
    BTLEND_SPOILS_SELECT,
    BTLEND_SPOILS_SCROLL,
    BTLEND_SPOILS_LEGEND, /* notice: a piece that stays behind is one of those of TkBtlEndCheckLegendWeapon */
    BTLEND_SPOILS_LEGEND_WAIT,
    BTLEND_SWAP_START, /* one side is chosen, the cursor is on the other */
    BTLEND_SWAP_SELECT,
    BTLEND_SWAP_SCROLL,
    BTLEND_SWAP_END,
    BTLEND_SWAP_LEGEND, /* as BTLEND_SPOILS_LEGEND */
    BTLEND_SWAP_LEGEND_WAIT,
    BTLEND_CLOSE,
    BTLEND_CLOSE_WAIT
};

/* Rec0E.state: the row of a character. Rows wait different times, so they slide in and out one after the other. */
enum { ENTRY_WAIT_IN, ENTRY_SLIDE_IN, ENTRY_SHOWN, ENTRY_WAIT_OUT, ENTRY_SLIDE_OUT, ENTRY_GONE };

enum { SPHERE_LEVEL_MAX = 99, BTLEND_FANFARE_MUSIC = 0x8A };

/* Item and equipment counts occupy bytes 0 and 2 at BattleRewards+0xd0.
 * The notice ignores the key item flag between them. */
enum { BTLEND_COUNTS_MASK = 0x00FF00FF, BTLEND_EQUIPMENT_SLOTS = 8 };
enum { BTLEND_OWNED, BTLEND_DROPS };
enum { BTLEND_OWNED_ROWS = 6, BTLEND_TOP_Y = 70, BTLEND_PAGE_HEIGHT = BTLEND_OWNED_ROWS * TK_ROW_HEIGHT };
enum { BTLEND_SCROLL_FULL = 4096, BTLEND_SCROLL_STEP = BTLEND_SCROLL_FULL / 5, BTLEND_PAGE_STEP = BTLEND_SCROLL_FULL / 15 };
enum { BTLEND_FADE_STEP = TK_FADE_FULL / 32, BTLEND_NOTICE_STEP = TK_FADE_FULL / 8, BTLEND_SLIDE_STEP = TK_FADE_FULL / 18 };
enum { BTLEND_COUNT_FRAMES = 189, BTLEND_FLASH_FRAMES = 15, BTLEND_MUSIC_FADE = 120 };

/* Message IDs in MsMenuGetBtlEndText, by where they appear. */
enum {
    BTLEND_HELP_AP = 0x4000, BTLEND_CAPTION_AP = 0x4004, BTLEND_CAPTION_DONE = 0x4005,
    BTLEND_HELP_GIL = 0x4006, BTLEND_HELP_SWAP = 0x4009, BTLEND_CAPTION_SWAP = 0x400A,
    BTLEND_TEXT_NO_AP = 0x4013, BTLEND_TEXT_NO_DROPS = 0x4014,
    BTLEND_TEXT_KEEP_ONE = 0x401B, BTLEND_TEXT_KEEP_MANY = 0x401C
};

int TkBtlEndCheckLegendWeapon(void)
{
    u8 *buf;
    int i;
    u8 *text;
    int count = 0;
    SaveEquipment *equipment;

    for (i = 0; i < BTLEND_EQUIPMENT_SLOTS; i++) {
        equipment = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (equipment->occupied != 0 && ((equipment->flags >> EQUIPMENT_LOCKED) & 1 || equipment->flags & (1 << EQUIPMENT_NO_PRICE) || (equipment->flags >> EQUIPMENT_STORY) & 1)) {
            count++;
            text = MsGetSaveWeaponName(btlgetdata.equipmentIds[i]);
        }
    }
    if (count == 1) {
        TOSetMacroCommandBaseType(7, 0, 0);
        TOSetMacroCommandNumber(7, 0, (sptr)text);
        TOApplyMacroCommandBaseType(7);
        g_BtlEndLegendText = TkBtlEndGetText(BTLEND_TEXT_KEEP_ONE);
    } else {
        g_BtlEndLegendText = TkBtlEndGetText(BTLEND_TEXT_KEEP_MANY);
    }
    return count;
}

void TOSetPair(u8 *previous, u8 *message)
{
    if (previous == 0) {
        g_BtlEndMessagePrev = g_BtlEndMessage;
    } else {
        g_BtlEndMessagePrev = previous;
    }
    g_BtlEndMessage = message;
    if (g_BtlEndMessagePrev == message) {
        g_BtlEndFadeTicker = TK_FADE_FULL;
    } else {
        g_BtlEndFadeTicker = 0;
    }
}

void *TkBtlEndGetText(int textId)
{
    return MsMenuGetBtlEndText(textId, MsGetSaveConfigHiragana());
}

void BtlEnd_SetFlag(void)
{
    g_TkBtlEndDrawFlag = 1;
}

void TOBtlEndSetFlagMark(int chr, int index)
{
    Rec0E *entry;

    BtlEnd_SetFlag();
    entry = g_BtlEndListEntries + index;
    entry->flashFrames = BTLEND_FLASH_FRAMES;
}

int BtlEnd_GetSP(int id)
{
    return MsGetSaveSP(id);
}

s32 BtlEnd_GetApLeft(s32 id)
{
    return btlgetdata.nextAP[id];
}

void BtlEnd_SetApLeft(s32 id, s32 ap)
{
    btlgetdata.nextAP[id] = ap;
}

int BtlEnd_AddSaveAP(int id, int ap)
{
    return MsSaveAddAP(id, ap);
}

int BtlEnd_GetNextAP(int id)
{
    return MsGetNextAP(id);
}

s32 BtlEnd_GetSaveNextAP(int id)
{
    return MsGetSaveNextAP(id);
}

s32 BtlEnd_GetGil(void)
{
    return MsGetGIL();
}

void BtlEnd_AddGil(s32 amount)
{
    MsPayGIL(-amount);
}

u32 BtlEnd_ApStep(int id)
{
    /* As in BtlEnd_InitGilStep, an odd step not divisible by five
     * changes the units digit on every tick, even for small rewards. */
    u32 step = (u32)BtlEnd_GetNextAP(id) / BTLEND_COUNT_FRAMES | 1;

    if (step % 5 == 0) {
        step += 2;
    }
    return step;
}

s32 BtlEnd_GetDataGil(void)
{
    return g_BtlGetDataGil;
}

void BtlEnd_AddAP(s32 id, s32 amount, s32 index)
{
    s32 cur = BtlEnd_GetSaveNextAP(id);
    s32 next = BtlEnd_GetNextAP(id);
    s32 ap;

    ap = cur + amount;
    if (ap >= next) {
        s32 sp = BtlEnd_GetSP(id);

        ap = next - cur;
        __asm__(""); /* DEBT(ORDER): without this, GCC flips the remaining-AP subu and the level-98 xori. */
        if (sp == SPHERE_LEVEL_MAX - 1) {
            amount = ap;
        }
        ap = cur + amount;
        if (ap >= next) {
            TOBtlEndSetFlagMark(id, index);
        }
    }
    BtlEnd_AddSaveAP(id, amount);
}

int BtlEnd_CountApStep(int id, int index)
{
    int more = 1;
    int step = BtlEnd_ApStep(id);
    int left = BtlEnd_GetApLeft(id);

    if (BtlEnd_GetSP(id) >= SPHERE_LEVEL_MAX) {
        BtlEnd_SetApLeft(id, 0);
        return 0;
    }
    if (step >= left) {
        step = left;
        more = 0;
    }
    left -= step;
    BtlEnd_AddAP(id, step, index);
    BtlEnd_SetApLeft(id, left);
    return more;
}

int BtlEnd_CountApSteps(void)
{
    int more = 0;
    int i;

    for (i = 0; i < g_TkBtlEndListCount; i++) {
        more |= BtlEnd_CountApStep(g_BtlEndListEntries[i].chr, i);
    }
    return more;
}

int BtlEnd_StepGil(void)
{
    u32 step = g_TkBtlEndGilStep;
    u32 left = g_BtlEndGilLeft;
    int more = 1;

    if (step >= left) {
        step = left;
        more = 0;
    }
    g_BtlEndGilLeft = left - step;
    BtlEnd_AddGil(step);
    return more;
}

void BtlEnd_SetListState(int state)
{
    int i;
    Rec0E *entry;

    for (i = 0; i < g_TkBtlEndListCount; i++) {
        entry = &g_BtlEndListEntries[i];
        entry->state = state;
        if (state == ENTRY_WAIT_OUT) {
            entry->slide = (g_TkBtlEndListCount - i - 1) * 2;
        }
    }
}

int BtlEnd_StepEntry(int index)
{
    Rec0E *entry = &g_BtlEndListEntries[index];
    int done = 0;

    switch (entry->state) {
    case ENTRY_WAIT_IN:
        entry->slide -= 1;
        if ((s16)entry->slide < 0) {
            entry->slide = 0;
            entry->state = ENTRY_SLIDE_IN;
        }
        return 0;
    case ENTRY_SLIDE_IN:
        entry->slide += BTLEND_SLIDE_STEP;
        if ((s16)entry->slide >= TK_FADE_FULL) {
            entry->slide = TK_FADE_FULL;
            entry->state = ENTRY_SHOWN;
        }
        break;
    case ENTRY_SHOWN:
        entry->slide = TK_FADE_FULL;
        entry->state = ENTRY_SHOWN;
        done = 1;
        break;
    case ENTRY_WAIT_OUT:
        entry->slide -= 1;
        if ((s16)entry->slide < 0) {
            entry->slide = 0;
            entry->state = ENTRY_SLIDE_OUT;
        }
        break;
    case ENTRY_SLIDE_OUT:
        entry->slide += BTLEND_SLIDE_STEP;
        if ((s16)entry->slide >= TK_FADE_FULL) {
            entry->slide = TK_FADE_FULL;
            entry->state = ENTRY_GONE;
        }
        break;
    case ENTRY_GONE:
        done = 1;
        break;
    }
    if (BtlEnd_GetSP(entry->chr) >= SPHERE_LEVEL_MAX) {
        BtlEnd_SetApLeft(entry->chr, 0);
    }
    return done;
}

void MsExchangeSaveWeapon(void)
{
    SwapSaveGear(g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]],
                 btlgetdata.equipmentIds[g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS]]);
}

SaveEquipment *BtlEnd_SelectedWeapon(void)
{
    u8 *pos;
    int sideOrId = g_BtlEndSpoilWeaponSide;

    if (g_BtlEndSwapping != 0) {
        sideOrId = !sideOrId;
    }
    if (sideOrId == BTLEND_OWNED) {
        sideOrId = g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]];
    } else {
        /* g_BtlEndEquipSlot aliases the cursor of the drops column. */
        sideOrId = btlgetdata.equipmentIds[g_BtlEndEquipSlot];
    }
    return MsGetSaveWeapon(sideOrId, &pos);
}

void TOMenuFieldMusic(void)
{
    int cur;

    if (AtelGetKeepPlayStatusNoStopFanfare() == 0) {
        if (AtelGetKeepPlayStatusRecover() != 0) {
            if (AtelGetMusicNumber() >= 0) {
                cur = AtelGetMusicNumber();
                if (cur != SndGetNowPlayMusic()) {
                    SndMusicCrossStart(AtelGetMusicNumber(), BTLEND_MUSIC_FADE);
                }
            } else {
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), BTLEND_MUSIC_FADE);
            }
        } else {
            AtelRegistMusicNumber(-1);
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), BTLEND_MUSIC_FADE);
        }
    }
}

extern s16 g_BtlEndFadeMain;
extern s16 g_TkBtlEndFadeMainStep;
extern s16 g_BtlEndFadeGil;
extern s16 g_BtlEndFadeGilSpeed;
extern s16 g_BtlEndFadeSpoils;
extern s16 g_BtlEndFadeSpoilsSpeed;
extern s16 g_BtlEndFadeNotice;
extern s16 g_TkBtlEndFadeNoticeStep;
extern s32 g_BtlEndTextFrames;
extern s32 D_00693318;
extern s32 g_BtlEndEquipOverflow;
extern s32 g_BtlEndSaveWeaponCount;
extern s32 g_BtlEndSpoilWeaponScroll;
extern s32 g_BtlEndSpoilWeaponTarget;
extern s32 g_BtlEndSpoilWeaponSpeed;
extern u8 g_TkBtlEndHasAp;
extern u32 g_BtlGetDataCounts;
extern char g_TkBtlEndSeqScene4[];
extern char g_TkBtlEndSeqScene5[];
extern char g_TkBtlEndSeqScene6[];
void TODebugClearPrintFlag(void);
int AtelGetKeepPlayStatusFanfare(void);
int AtelGetKeepPlayStatusFadeIn(void);
void Sg_FadeIn(int frames);

/* One step of the result screens. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void TkBtlEnd_Step(s32 *state, int step, int pad, int rep, int trg)
{
    u8 *buf;
    int i;
    int allRowsDone;

    switch (step) {
    case BTLEND_START:
        *state = BTLEND_AP_OPEN;
        TkBtlEnd_Step(state, BTLEND_AP_OPEN, pad, rep, trg);
        return;
    case BTLEND_FANFARE:
        if (AtelGetKeepPlayStatusFanfare() != 0) {
            *state = BTLEND_FANFARE_WAIT;
        } else {
            *state = BTLEND_START;
        }
        break;
    case BTLEND_FANFARE_WAIT:
        *state = BTLEND_FANFARE_CD;
        break;
    case BTLEND_FANFARE_CD: {
        SysVt *cd = GetCD();

        if (TkSndReportStatus() == 0 && cd->sync(1) == 0) {
            *state = BTLEND_FANFARE_READ;
        }
        break;
    }
    case BTLEND_FANFARE_READ:
        if (SndGetNowPlayMusic() != BTLEND_FANFARE_MUSIC) {
            SndMusicRead(BTLEND_FANFARE_MUSIC);
            *state = BTLEND_FANFARE_STANDBY;
        } else {
            *state = BTLEND_START;
        }
        break;
    case BTLEND_FANFARE_STANDBY:
        if (SndSyncMusicStandby(0) == 0) {
            SndMusicStart(BTLEND_FANFARE_MUSIC);
            *state = BTLEND_START;
        }
        break;
    case BTLEND_AP_OPEN:
        TOSeqStartScene(1, g_TkBtlEndSeqScene4);
        if (g_TkBtlEndHasAp == 0) {
            TkBtlEnd_Step(state, BTLEND_NO_AP, pad, rep, trg);
            return;
        }
        *state = BTLEND_AP_SLIDE_IN;
        /* fall through */
    case BTLEND_AP_SLIDE_IN:
        allRowsDone = 1;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            allRowsDone &= BtlEnd_StepEntry(i);
        }
        if (allRowsDone != 0) {
            *state = BTLEND_AP_COUNT_START;
        }
        break;
    case BTLEND_AP_COUNT_START:
        *state = BTLEND_AP_COUNT;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            if (BtlEnd_GetSP(g_BtlEndListEntries[i].chr) < SPHERE_LEVEL_MAX) {
                SndSepPlaySimple(MENU_SE_REWARD_COUNT);
                break;
            }
        }
        /* fall through */
    case BTLEND_AP_COUNT:
        if (BtlEnd_CountApSteps() == 0) {
            *state = BTLEND_AP_COUNT_END;
        }
        if (rep & OP_PAD_CIRCLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            while (BtlEnd_CountApSteps() != 0) {
            }
            *state = BTLEND_AP_COUNT_END;
        }
        break;
    case BTLEND_AP_COUNT_END:
        SndSepStop(MENU_SE_REWARD_COUNT);
        *state = BTLEND_AP_WAIT;
        break;
    case BTLEND_AP_WAIT:
        if (rep & OP_PAD_CIRCLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            BtlEnd_SetListState(ENTRY_WAIT_OUT);
            *state = BTLEND_AP_SLIDE_OUT;
        }
        break;
    case BTLEND_AP_SLIDE_OUT:
        allRowsDone = 1;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            int done = BtlEnd_StepEntry(i);
            if (i == g_TkBtlEndListCount - 1) {
                if (done != 0) {
                    g_BtlEndFadeGilSpeed = BTLEND_FADE_STEP;
                }
            }
            allRowsDone &= done;
        }
        if (allRowsDone != 0) {
            *state = BTLEND_GIL_OPEN;
        }
        break;
    case BTLEND_NO_AP:
        *state = BTLEND_NO_AP_FADE_IN;
        break;
    case BTLEND_NO_AP_FADE_IN:
        if (g_BtlEndFadeMain == TK_FADE_FULL) {
            g_TkBtlEndFadeNoticeStep = BTLEND_NOTICE_STEP;
            *state = BTLEND_NO_AP_NOTICE;
        }
        break;
    case BTLEND_NO_AP_NOTICE:
        if (g_BtlEndFadeNotice == TK_FADE_FULL) {
            *state = BTLEND_NO_AP_WAIT;
        }
        break;
    case BTLEND_NO_AP_WAIT:
        if (rep & OP_PAD_CIRCLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            g_TkBtlEndFadeNoticeStep = -BTLEND_NOTICE_STEP;
            g_BtlEndFadeGilSpeed = BTLEND_FADE_STEP;
            *state = BTLEND_GIL_OPEN;
        }
        break;
    case BTLEND_GIL_OPEN:
        *state = BTLEND_GIL_NOTICE;
        g_BtlEndTextFrames = 0;
        TOSetPair(0, TkBtlEndGetText(BTLEND_HELP_GIL));
        break;
    case BTLEND_GIL_NOTICE:
        TOSeqStartScene(1, g_TkBtlEndSeqScene5);
        if (g_BtlEndFadeNotice == 0) {
            g_BtlEndTextFrames++;
            g_BtlEndLegendText = TkBtlEndGetText(BTLEND_TEXT_NO_DROPS);
            D_00693318 = 0x105;
            if (g_BtlEndTextFrames >= 7) {
                if ((g_BtlGetDataCounts & BTLEND_COUNTS_MASK) == 0) {
                    g_TkBtlEndFadeNoticeStep = BTLEND_NOTICE_STEP;
                }
                *state = BTLEND_GIL_FADE_IN;
            }
        }
        break;
    case BTLEND_GIL_FADE_IN:
        if (g_BtlEndFadeGil == TK_FADE_FULL) {
            *state = BTLEND_GIL_COUNT_START;
        }
        break;
    case BTLEND_GIL_COUNT_START:
        if (g_BtlEndGilLeft != 0) {
            SndSepPlaySimple(MENU_SE_REWARD_COUNT);
        }
        *state = BTLEND_GIL_COUNT;
        /* fall through */
    case BTLEND_GIL_COUNT:
        if (BtlEnd_StepGil() == 0) {
            *state = BTLEND_GIL_COUNT_END;
            TkBtlEnd_Step(state, BTLEND_GIL_COUNT_END, pad, rep, trg);
            return;
        }
        if (rep & OP_PAD_CIRCLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            while (BtlEnd_StepGil() != 0) {
            }
            *state = BTLEND_GIL_COUNT_END;
        }
        break;
    case BTLEND_GIL_COUNT_END:
        SndSepStop(MENU_SE_REWARD_COUNT);
        if (g_BtlEndEquipOverflow == 0) {
            g_BtlEndCaptionText = TkBtlEndGetText(BTLEND_CAPTION_DONE);
        }
        *state = BTLEND_GIL_WAIT;
        break;
    case BTLEND_GIL_WAIT:
        if (rep & OP_PAD_CIRCLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            g_TkBtlEndFadeNoticeStep = -BTLEND_NOTICE_STEP;
            g_BtlEndFadeGilSpeed = -BTLEND_FADE_STEP;
            if (g_BtlEndEquipOverflow == 0) {
                *state = BTLEND_GIL_FADE_OUT;
                g_TkBtlEndFadeMainStep = -BTLEND_FADE_STEP;
            } else {
                *state = BTLEND_SPOILS_OPEN;
            }
        }
        break;
    case BTLEND_GIL_FADE_OUT:
        if (g_BtlEndFadeGil == 0) {
            *state = BTLEND_END;
        }
        break;
    case BTLEND_SPOILS_OPEN:
        TOSeqStartScene(1, g_TkBtlEndSeqScene6);
        g_BtlEndFadeSpoilsSpeed = BTLEND_FADE_STEP;
        TOSetPair(0, TkBtlEndGetText(BTLEND_HELP_SWAP));
        *state = BTLEND_SPOILS_FADE_IN;
        break;
    case BTLEND_SPOILS_ONLY:
#ifndef FFX_TARGET_JP
        TOSeqStartScene(1, g_TkBtlEndSeqScene5);
#endif
        TOSeqStartScene(1, g_TkBtlEndSeqScene6);
        g_BtlEndFadeSpoilsSpeed = BTLEND_FADE_STEP;
        TOSetPair(TkBtlEndGetText(BTLEND_HELP_SWAP), TkBtlEndGetText(BTLEND_HELP_SWAP));
        *state = BTLEND_SPOILS_FADE_IN;
        break;
    case BTLEND_SPOILS_FADE_IN:
        if (g_BtlEndFadeSpoils == TK_FADE_FULL) {
            *state = BTLEND_SPOILS_START;
        }
        break;
    case BTLEND_SPOILS_START:
        g_BtlEndCaptionText = TkBtlEndGetText(BTLEND_CAPTION_SWAP);
        *state = BTLEND_SPOILS_SELECT;
        break;
    case BTLEND_SPOILS_SELECT:
        if (trg & OP_PAD_SELECT) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                *state = BTLEND_CLOSE;
                TkBtlEnd_Step(state, BTLEND_CLOSE, pad, rep, trg);
                return;
            }
            SndSepPlaySimple(MENU_SE_ERROR);
            *state = BTLEND_SPOILS_LEGEND;
            TkBtlEnd_Step(state, BTLEND_SPOILS_LEGEND, pad, rep, trg);
            return;
        }
        if (trg & OP_PAD_CIRCLE) {
            if (BtlEnd_SelectedWeapon()->equippedBy != SLOT_EMPTY) {
                SndSepPlaySimple(MENU_SE_ERROR);
            } else {
                SndSepPlaySimple(MENU_SE_CURSOR);
                *state = BTLEND_SWAP_START;
            }
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_ERROR);
        } else if (rep & OP_PAD_UP) {
            if (g_BtlEndSpoilWeaponSide == BTLEND_OWNED) {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]--;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] >= 0) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = 0;
                    if (g_BtlEndSpoilWeaponTop > 0) {
                        g_BtlEndSpoilWeaponTop--;
                        g_BtlEndSpoilWeaponScroll = -BTLEND_SCROLL_FULL;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = BTLEND_SCROLL_STEP;
                        SndSepPlaySimple(MENU_SE_CURSOR);
                        *state = BTLEND_SPOILS_SCROLL;
                        TkBtlEnd_Step(state, BTLEND_SPOILS_SCROLL, pad, rep, trg);
                        return;
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide]--;
                if (g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] >= 0) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] = 0;
                }
            }
        } else if (rep & OP_PAD_DOWN) {
            if (g_BtlEndSpoilWeaponSide == BTLEND_OWNED) {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]++;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] < BTLEND_OWNED_ROWS) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = BTLEND_OWNED_ROWS - 1;
                    if (g_BtlEndSpoilWeaponTop <= g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS - 1) {
                        g_BtlEndSpoilWeaponTop++;
                        g_BtlEndSpoilWeaponScroll = BTLEND_SCROLL_FULL;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = BTLEND_SCROLL_STEP;
                        SndSepPlaySimple(MENU_SE_CURSOR);
                        *state = BTLEND_SPOILS_SCROLL;
                        TkBtlEnd_Step(state, BTLEND_SPOILS_SCROLL, pad, rep, trg);
                        return;
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide]++;
                if (g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] < BTLEND_EQUIPMENT_SLOTS) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] = BTLEND_EQUIPMENT_SLOTS - 1;
                }
            }
        } else if (trg & OP_PAD_LEFT) {
            if (g_BtlEndSpoilWeaponSide == BTLEND_DROPS) {
                g_BtlEndSpoilWeaponSide = BTLEND_OWNED;
                SndSepPlaySimple(MENU_SE_CURSOR);
            }
        } else if (trg & OP_PAD_RIGHT) {
            if (g_BtlEndSpoilWeaponSide == BTLEND_OWNED) {
                g_BtlEndSpoilWeaponSide = BTLEND_DROPS;
                SndSepPlaySimple(MENU_SE_CURSOR);
            }
        } else {
            if ((rep & OP_PAD_L2) && pad == OP_PAD_L2 && g_BtlEndSpoilWeaponSide == BTLEND_OWNED) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop - BTLEND_OWNED_ROWS;
                if (g_BtlEndSpoilWeaponTarget < 0) {
                    g_BtlEndSpoilWeaponTarget = 0;
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    g_BtlEndSpoilWeaponScroll = -BTLEND_SCROLL_FULL;
                    g_BtlEndSpoilWeaponSpeed = BTLEND_PAGE_STEP;
                    *state = BTLEND_SPOILS_SCROLL;
                    TkBtlEnd_Step(state, BTLEND_SPOILS_SCROLL, pad, rep, trg);
                    return;
                }
            }
            if (rep & OP_PAD_R2) {
                if (pad != OP_PAD_R2) {
                    break;
                }
                if (g_BtlEndSpoilWeaponSide != BTLEND_OWNED) {
                    break;
                }
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop + BTLEND_OWNED_ROWS;
                if (g_BtlEndSpoilWeaponTarget >= g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS) {
                    g_BtlEndSpoilWeaponTarget = g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS;
                    if (g_BtlEndSpoilWeaponTarget < 0) {
                        g_BtlEndSpoilWeaponTarget = 0;
                    }
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    g_BtlEndSpoilWeaponSpeed = BTLEND_PAGE_STEP;
                    g_BtlEndSpoilWeaponScroll = BTLEND_SCROLL_FULL;
                    *state = BTLEND_SPOILS_SCROLL;
                    TkBtlEnd_Step(state, BTLEND_SPOILS_SCROLL, pad, rep, trg);
                    return;
                }
            }
        }
        break;
    case BTLEND_SPOILS_SCROLL:
        if (g_BtlEndSpoilWeaponScroll > 0) {
            g_BtlEndSpoilWeaponScroll -= g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll <= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = BTLEND_SPOILS_SELECT;
                TkBtlEnd_Step(state, BTLEND_SPOILS_SELECT, pad, rep, trg);
                return;
            }
        } else {
            g_BtlEndSpoilWeaponScroll += g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll >= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = BTLEND_SPOILS_SELECT;
                TkBtlEnd_Step(state, BTLEND_SPOILS_SELECT, pad, rep, trg);
                return;
            }
        }
        break;
    case BTLEND_SPOILS_LEGEND:
        g_TkBtlEndFadeNoticeStep = BTLEND_NOTICE_STEP;
        *state = BTLEND_SPOILS_LEGEND_WAIT;
        break;
    case BTLEND_SPOILS_LEGEND_WAIT:
        if (trg != 0 && g_BtlEndFadeNotice == TK_FADE_FULL) {
            g_TkBtlEndFadeNoticeStep = -BTLEND_NOTICE_STEP;
            g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
            *state = BTLEND_SPOILS_SELECT;
        }
        break;
    case BTLEND_SWAP_START:
        g_BtlEndSwapping = 1;
        *state = BTLEND_SWAP_SELECT;
        /* fall through */
    case BTLEND_SWAP_SELECT:
        /* The first cursor stays on its selection. Input now moves
         * the other column, while g_BtlEndSpoilWeaponSide stays put. */
        if (trg & OP_PAD_SELECT) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                *state = BTLEND_CLOSE;
                TkBtlEnd_Step(state, BTLEND_CLOSE, pad, rep, trg);
                return;
            }
            SndSepPlaySimple(MENU_SE_ERROR);
            *state = BTLEND_SWAP_LEGEND;
            TkBtlEnd_Step(state, BTLEND_SWAP_LEGEND, pad, rep, trg);
            return;
        }
        if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkBtlEnd_Step(state, BTLEND_SWAP_END, pad, rep, trg);
            return;
        }
        if (trg & OP_PAD_CIRCLE) {
            SaveEquipment *weapon = MsGetSaveWeapon(g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]], &buf);
            if (weapon->equippedBy == SLOT_EMPTY || !weapon->occupied) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                MsExchangeSaveWeapon();
                TkBtlEnd_Step(state, BTLEND_SWAP_END, pad, rep, trg);
                return;
            }
            SndSepPlaySimple(MENU_SE_ERROR);
        } else if (rep & OP_PAD_UP) {
            if (g_BtlEndSpoilWeaponSide != BTLEND_OWNED) {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]--;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] >= 0) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = 0;
                    if (g_BtlEndSpoilWeaponTop > 0) {
                        SndSepPlaySimple(MENU_SE_CURSOR);
                        g_BtlEndSpoilWeaponTop--;
                        g_BtlEndSpoilWeaponScroll = -BTLEND_SCROLL_FULL;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = BTLEND_SCROLL_STEP;
                        *state = BTLEND_SWAP_SCROLL;
                        TkBtlEnd_Step(state, BTLEND_SWAP_SCROLL, pad, rep, trg);
                        return;
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS]--;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS] >= 0) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS] = 0;
                }
            }
        } else if (rep & OP_PAD_DOWN) {
            if (g_BtlEndSpoilWeaponSide != BTLEND_OWNED) {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]++;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] < BTLEND_OWNED_ROWS) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = BTLEND_OWNED_ROWS - 1;
                    if (g_BtlEndSpoilWeaponTop <= g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS - 1) {
                        g_BtlEndSpoilWeaponTop++;
                        g_BtlEndSpoilWeaponScroll = BTLEND_SCROLL_FULL;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = BTLEND_SCROLL_STEP;
                        SndSepPlaySimple(MENU_SE_CURSOR);
                        *state = BTLEND_SWAP_SCROLL;
                        TkBtlEnd_Step(state, BTLEND_SWAP_SCROLL, pad, rep, trg);
                        return;
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS]++;
                if (g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS] >= BTLEND_EQUIPMENT_SLOTS) {
                    g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS] = BTLEND_EQUIPMENT_SLOTS - 1;
                } else {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                }
            }
        } else {
            if ((rep & OP_PAD_L2) && g_BtlEndSpoilWeaponSide != BTLEND_OWNED) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop - BTLEND_OWNED_ROWS;
                if (g_BtlEndSpoilWeaponTarget < 0) {
                    g_BtlEndSpoilWeaponTarget = 0;
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    g_BtlEndSpoilWeaponScroll = -BTLEND_SCROLL_FULL;
                    g_BtlEndSpoilWeaponSpeed = BTLEND_PAGE_STEP;
                    *state = BTLEND_SWAP_SCROLL;
                    TkBtlEnd_Step(state, BTLEND_SWAP_SCROLL, pad, rep, trg);
                    return;
                }
            }
            if ((rep & OP_PAD_R2) && g_BtlEndSpoilWeaponSide != BTLEND_OWNED) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop + BTLEND_OWNED_ROWS;
                if (g_BtlEndSpoilWeaponTarget >= g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS) {
                    g_BtlEndSpoilWeaponTarget = g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS;
                    if (g_BtlEndSpoilWeaponTarget < 0) {
                        g_BtlEndSpoilWeaponTarget = 0;
                    }
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    g_BtlEndSpoilWeaponSpeed = BTLEND_PAGE_STEP;
                    g_BtlEndSpoilWeaponScroll = BTLEND_SCROLL_FULL;
                    *state = BTLEND_SWAP_SCROLL;
                    TkBtlEnd_Step(state, BTLEND_SWAP_SCROLL, pad, rep, trg);
                    return;
                }
            }
        }
        break;
    case BTLEND_SWAP_SCROLL:
        if (g_BtlEndSpoilWeaponScroll > 0) {
            g_BtlEndSpoilWeaponScroll -= g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll <= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = BTLEND_SWAP_SELECT;
                TkBtlEnd_Step(state, BTLEND_SWAP_SELECT, pad, rep, trg);
                return;
            }
        } else {
            g_BtlEndSpoilWeaponScroll += g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll >= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = BTLEND_SWAP_SELECT;
                TkBtlEnd_Step(state, BTLEND_SWAP_SELECT, pad, rep, trg);
                return;
            }
        }
        break;
    case BTLEND_SWAP_END:
        *state = BTLEND_SPOILS_SELECT;
        g_BtlEndSwapping = 0;
        break;
    case BTLEND_SWAP_LEGEND:
        g_TkBtlEndFadeNoticeStep = BTLEND_NOTICE_STEP;
        *state = BTLEND_SWAP_LEGEND_WAIT;
        break;
    case BTLEND_SWAP_LEGEND_WAIT:
        if (trg != 0 && g_BtlEndFadeNotice == TK_FADE_FULL) {
            g_TkBtlEndFadeNoticeStep = -BTLEND_NOTICE_STEP;
            *state = BTLEND_SWAP_SELECT;
        }
        break;
    case BTLEND_CLOSE:
        g_TkBtlEndFadeMainStep = -BTLEND_FADE_STEP;
        g_BtlEndFadeSpoilsSpeed = -BTLEND_FADE_STEP;
        *state = BTLEND_CLOSE_WAIT;
        break;
    case BTLEND_CLOSE_WAIT:
        if (g_BtlEndFadeSpoils == 0) {
            *state = BTLEND_END;
        }
        break;
    case BTLEND_END:
        *state = BTLEND_END_MUSIC;
        /* fall through */
    case BTLEND_END_MUSIC:
        if (AtelCheckMenuOtakaraFlag() == 0) {
            TOMenuFieldMusic();
            *state = BTLEND_END_FADE;
        }
        break;
    case BTLEND_END_FADE:
        if (g_BtlEndFadeMain == 0) {
            g_TkBtlEndFinished = 1;
            if (AtelGetKeepPlayStatusFadeIn() != 0) {
                Sg_FadeIn(0xF);
            }
        }
        break;
    }
}

void TkBtlEndCtrl(void)
{
    int pad;
    int rep;
    int trg;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();

    g_BtlEndFadeMain += g_TkBtlEndFadeMainStep;
    if (g_BtlEndFadeMain > TK_FADE_FULL) {
        g_BtlEndFadeMain = TK_FADE_FULL;
    }
    if (g_BtlEndFadeMain < 0) {
        g_BtlEndFadeMain = 0;
    }

    g_BtlEndFadeGil += g_BtlEndFadeGilSpeed;
    if (g_BtlEndFadeGil > TK_FADE_FULL) {
        g_BtlEndFadeGil = TK_FADE_FULL;
    }
    if (g_BtlEndFadeGil < 0) {
        g_BtlEndFadeGil = 0;
    }

    g_BtlEndFadeSpoils += g_BtlEndFadeSpoilsSpeed;
    if (g_BtlEndFadeSpoils > TK_FADE_FULL) {
        g_BtlEndFadeSpoils = TK_FADE_FULL;
    }
    if (g_BtlEndFadeSpoils < 0) {
        g_BtlEndFadeSpoils = 0;
    }

    g_BtlEndFadeTicker += TK_FADE_FULL / 16;
    if (g_BtlEndFadeTicker > TK_FADE_FULL) {
        g_BtlEndFadeTicker = TK_FADE_FULL;
    }

    g_BtlEndFadeNotice += g_TkBtlEndFadeNoticeStep;
    if (g_BtlEndFadeNotice > TK_FADE_FULL) {
        g_BtlEndFadeNotice = TK_FADE_FULL;
    }
    if (g_BtlEndFadeNotice < 0) {
        g_BtlEndFadeNotice = 0;
    }

    if (trg == OP_PAD_SELECT) {
        TODebugClearPrintFlag();
    }

    TkBtlEnd_Step(&g_TkBtlEndState, g_TkBtlEndState, pad, rep, trg);
}
void TkBtlEndBGRect(void)
{
    TkMenuDrawRect(0, 0, MENU_SCREEN_W, MENU_SCREEN_H, 0x80BA8C00, 0x80832400);
}

void BtlEnd_TakeSpoils(void)
{
    int i;

    for (i = 0; i < btlgetdata.itemCount; i++) {
        MsSaveItemUse(btlgetdata.itemIds[i], btlgetdata.quantities[i]);
    }
}

void Math_SemicircleTable(s16 *out, int count, int scale);
int MsGetSaveWeaponAmount(int *out);
extern s32 D_00693344;
extern s32 D_00693348;
extern s32 D_0069334C;
extern s32 D_00693350;
extern s32 D_00693354;
extern s32 D_00693358;
extern s32 D_0069335C;
extern s16 g_TkBtlEndSemicircleTable21[21];
extern s16 g_TkBtlEndSemicircleTable121[121];
extern s16 g_TkBtlEndSemicircleTable44[44];
extern s16 g_TkBtlEndSemicircleTable34[34];

void TkMenuDrawIconSpriteTriple(int x, int y);
void TkMenuDrawBaseMesClutNonEmpty(char *text, int x, int y, int clut);

void BtlEnd_DrawChrSpRow(Rec0E *entry, int x)
{
    int frame;
    int px;
    int flashY;
    int py;
    int valueX;
    u16 y;

    px = 0xD8;
    valueX = x + px;
    flashY = entry->y;
    y = entry->y;
    if (entry->flashFrames > 0) {
        frame = BTLEND_FLASH_FRAMES - entry->flashFrames;
        if (frame >= 3) {
            frame = 2;
        }
        if (frame < 0) {
            frame = 0;
        }
        TkMenuDrawSp3(x + 0xE0, flashY + 3, 0x10 + frame);
        entry->flashFrames--;
        y = entry->y;
    }
    TkMenuDrawIconSpriteTriple(x + 0xB2, (s16)y - 2);
    px = x + 0x26;
    py = entry->y + 4;
    TkMenuDrawBaseMesClutNonEmpty((char *)TOGetSaveChrName(entry->chr), px, py, entry->damageColor);
    px = valueX;
    py = entry->y + 6;
    TkMenuDrawValueFontSRight(MsGetSaveSP(entry->chr), px, py, 0);
}

void BtlEnd_DrawChrApValues(Rec0E *entry, int slideX)
{
    int px;
    int py;

    px = slideX + 0x1C6;
    py = entry->y + 6;
    TkMenuDrawValueFontSRight(BtlEnd_GetApLeft(entry->chr), px, py, 0);
    px = slideX + 0x14A;
    py = entry->y + 6;
    TkMenuDrawValueFontSRight(abs(MsGetNextAP(entry->chr) - MsGetSaveNextAP(entry->chr)), px, py, 0);
}

void TkBtlEndDrawEntry(int index)
{
    Rec0E *entry;
    int slideX;
    int apX;
    int plateX;
    int frame;

    entry = &g_BtlEndListEntries[index];
    plateX = 0;
    apX = 0;
    switch (entry->state) {
    case ENTRY_WAIT_IN:
    case ENTRY_GONE:
        return;
    case ENTRY_SLIDE_IN:
        slideX = -(Math_ExpEaseLookupReverse((s16)entry->slide) << 9) / TK_FADE_FULL;
        plateX = slideX * 2 / 3;
        apX = slideX;
        break;
    case ENTRY_SHOWN:
    case ENTRY_WAIT_OUT:
        plateX = 0;
        apX = 0;
        break;
    case ENTRY_SLIDE_OUT:
        slideX = TK_FADE_FULL - Math_ExpEaseLookup(TK_FADE_FULL - (s16)entry->slide);
        slideX = -(slideX << 9) / TK_FADE_FULL;
        plateX = slideX * 2 / 3;
        apX = slideX;
        break;
    }
    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE), MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_BAR),
                             plateX, entry->y, g_TOChrPlateWidth, g_TOChrPlateColor0, g_TOChrPlateColor1);
    TOMkpBaseMesFontPlain(TOGetSaveChrName(entry->chr), plateX + g_TOChrPlateNameX, entry->y + g_TOChrPlateNameY);
    TOMkpShapeXY(0xEB, plateX + 0x111, entry->y + 0xB);
    TOMkpValueFont3d80(BtlEnd_GetApLeft(entry->chr), plateX + 0x10C, entry->y + 0xC, 0x25);
    TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), 0, entry->y, MENU_SCREEN_W, 0, 0x80808080, 0x80808080);
    TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_SPHERE_LEVEL), apX + g_TOChrPlateApBaseX + 0x68, entry->y + g_TOChrPlateApBaseY);
    TOMkpValueFontMClutRight(TkMenuGetSP(entry->chr), apX + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, entry->y + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
    if (BtlEnd_GetSP(entry->chr) >= SPHERE_LEVEL_MAX) {
        TOMkpFont3d80StringColour(g_TkBtlEndMaxSLvApStr, apX + g_TOChrPlateApBaseX + 0x59, entry->y + g_TOChrPlateApBaseY - 13, 0x25);
    } else {
        int nextAp = MsGetNextAP(entry->chr);

        TOMkpValueFont3d80(nextAp - MsGetSaveNextAP(entry->chr), apX + g_TOChrPlateApBaseX + 0x8B, entry->y + g_TOChrPlateApBaseY - 13, 0x25);
    }
    if (entry->flashFrames > 0) {
        frame = BTLEND_FLASH_FRAMES - entry->flashFrames;
        if (frame >= 3) {
            frame = 2;
        }
        if (frame < 0) {
            frame = 0;
        }
        TOMkpShapeXY(0xFA + frame, plateX + (g_TOChrPlateSLvValueDX + g_TOChrPlateApBaseX) + 3, entry->y + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY - 2);
        entry->flashFrames--;
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawThreePartBarW480(int barY)
{
    TkMenuDrawThreePartBarH14(0x10, barY, 0x1E0);
}

void BtlEnd_DrawCursor(void)
{
    Rec0E *entry;

    entry = g_BtlEndListEntries;
    switch (entry->state) {
    case ENTRY_WAIT_IN:
    case ENTRY_GONE:
        return;
    case ENTRY_SLIDE_IN:
        Math_ExpEaseLookupReverse((s16)entry->slide);
        break;
    case ENTRY_SHOWN:
    case ENTRY_WAIT_OUT:
        break;
    case ENTRY_SLIDE_OUT:
        Math_ExpEaseLookup(TK_FADE_FULL - (s16)entry->slide);
        break;
    }
    BtlEnd_DrawSheetCellPlate(10, 0x94, 0x2D);
}

void TOMkpMenuIconWeaponName(int id, int x, int y, int clut);

void BtlEnd_DrawItemPage(s32 slideX)
{
    int px = slideX + 0x1E;
    int py = BTLEND_TOP_Y;
    int i;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xB, slideX + 0x1C, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < btlgetdata.itemCount; i++) {
        TOMkpShapeByKind(px, py, 0xA);
        TOMkpMenuIconItemName(btlgetdata.itemIds[i], px, py, 0);
        TOMkpValueFontMClutRight(btlgetdata.quantities[i], slideX + 0xF1, py + 6, 0);
        py += TK_ROW_HEIGHT;
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponPage(int slideX)
{
    u8 *buf[4];
    int i;
    int px = slideX + 0x118;
    int py = BTLEND_TOP_Y;
#ifdef FFX_TARGET_JP
    /* JP lists six pieces here, but the swap page still draws all eight. */
    const int slots = 6;
#else
    const int slots = BTLEND_EQUIPMENT_SLOTS;
#endif
    SaveEquipment *equipment;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(6, slideX + 0x115, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < slots; i++, py += TK_ROW_HEIGHT) {
        equipment = MsGetSaveWeapon(btlgetdata.equipmentIds[i], buf);
        if (equipment->occupied != 0) {
            TOMkpShapeByKind(px, py, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, py, 0);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPage(int slideX)
{
#ifndef FFX_MSG_LEGACY
    /* The EE reads a full word after TOSeqGetPoint writes the low half.
     * The sprite only uses the low coordinate bits. */
    union { s16 low; s32 word; } iconX, iconY;
#endif

    BtlEnd_DrawSheetCellPlate(12, slideX + 0x1C, 0x14A);
    TOMenuOpenPktBuffTmp();
#ifdef FFX_MSG_LEGACY
    TOMkpShapeXY(0xD, slideX + 0xB8, 0x163);
    TOMkpShapeXY(0xE, slideX + 0xB8, 0x163);
#else
    TOSeqGetPoint(1, g_TkBtlEndSeqPosGilshape2, &iconX.low, &iconY.low);
    TOMkpShapeXY(TK_SHAPE_GIL_BASE, slideX + 0xB8, 0x163);
    TOMkpShapeXY(TK_SHAPE_GIL_OVERLAY, slideX + iconX.word + 0xB8, 0x163);
#endif
    TOMkpValueFont3d80(g_BtlEndGilLeft, slideX + 0xB8, 0x167, 0x25);
#ifdef FFX_MSG_LEGACY
    TOMkpShapeXY(0xD, slideX + 0xB8, 0x175);
    TOMkpShapeXY(0xE, slideX + 0xB8, 0x175);
#else
    TOMkpShapeXY(TK_SHAPE_GIL_BASE, slideX + 0xB8, 0x175);
    TOMkpShapeXY(TK_SHAPE_GIL_OVERLAY, slideX + iconX.word + 0xB8, 0x175);
#endif
    TOMkpValueFont3d80(BtlEnd_GetGil(), slideX + 0xB8, 0x179, 0x25);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPages(void)
{
    int slide;
    int slideX;

    if (g_BtlEndFadeGil != 0) {
        if (g_BtlEndFadeGil != TK_FADE_FULL) {
            if (g_BtlEndFadeGilSpeed > 0) {
                slide = Math_ExpEaseLookupReverse(g_BtlEndFadeGil);
            } else {
                slide = TK_FADE_FULL - Math_ExpEaseLookup(g_BtlEndFadeGil);
                slide = (slide * 5) / 4;
            }
        } else {
            slide = 0;
        }
        slideX = slide / 8;
        BtlEnd_DrawItemPage(-slideX);
        BtlEnd_DrawWeaponPage(slideX);
        BtlEnd_DrawGilPage(-slideX);
    }
}

void BtlEnd_DrawWeaponPlate(s32 index, s32 x, s32 y, s32 fixed)
{
    u8 *buf[4];
    u16 id;
    SaveEquipment *weapon;

    if (index < g_BtlEndSaveWeaponCount && index >= 0) {
        id = g_BtlEndSaveWeaponList[index];
        if (fixed == 0) {
            y += g_BtlEndSpoilWeaponScroll / (BTLEND_SCROLL_FULL / TK_ROW_HEIGHT);
        }
        weapon = MsGetSaveWeapon(id, buf);
        if (weapon->occupied != 0) {
            TOMkpShapeByKind(x, y, 1);
            if (weapon->equippedBy != SLOT_EMPTY) {
                TOMkpMenuIconWeaponName(id, x, y, 1);
                return;
            }
            TOMkpMenuIconWeaponName(id, x, y, 0);
        }
    }
}


void BtlEnd_DrawSpoilListPage(int slideX)
{
    int px = slideX + 0x1E;
    int i;
    int py;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xD, px, 0x2D);
    TOMenuOpenPktBuffTmp();
    if (g_BtlEndSpoilWeaponSide == BTLEND_OWNED) {
        if (g_BtlEndSwapping == 0 || ((TkMenuGetFrameCount() / 2) & 1) != 0) {
            TOMakePktShapeCursor(0, px, g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] * TK_ROW_HEIGHT + BTLEND_TOP_Y);
        }
    } else {
        if (g_BtlEndSwapping != 0) {
            TOMakePktShapeCursor(0, px, g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] * TK_ROW_HEIGHT + BTLEND_TOP_Y);
        }
    }
    TODrawScissorXYWH(0x1E, BTLEND_TOP_Y, 0xDB, BTLEND_PAGE_HEIGHT);
    py = BTLEND_TOP_Y - TK_ROW_HEIGHT;
    if (g_BtlEndSpoilWeaponTop == g_BtlEndSpoilWeaponTarget) {
        /* A one-row scroll needs an extra row above and below. */
        for (i = -1; i < BTLEND_OWNED_ROWS + 1; i++, py += TK_ROW_HEIGHT) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTop + i, px, py, 0);
        }
    } else {
        py = BTLEND_TOP_Y;
        for (i = 0; i < BTLEND_OWNED_ROWS; i++, py += TK_ROW_HEIGHT) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTop + i, px, py, 2);
        }
        py = (g_BtlEndSpoilWeaponScroll * BTLEND_PAGE_HEIGHT) / BTLEND_SCROLL_FULL + BTLEND_TOP_Y;
        for (i = 0; i < BTLEND_OWNED_ROWS; i++, py += TK_ROW_HEIGHT) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTarget + i, px, py, 1);
        }
    }
    if (slideX == 0) {
        TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        TODrawScrollBar(0x100, 0x36, 0xA, 0xD0, g_BtlEndSpoilWeaponTop, BTLEND_OWNED_ROWS, g_BtlEndSaveWeaponCount);
    }
    TOMenuDrawKickTmp();
}

void TOMkpMenuIconAbilityName(int id, int x, int y, int clut);

void BtlEnd_DrawExchangePage(int slideX)
{
    int px;
    int y;
    int i;
    u8 *buf;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xE, slideX + 0x117, 0x2D);
    px = slideX + 0x118;
    y = BTLEND_TOP_Y;
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    if (g_BtlEndSpoilWeaponSide == BTLEND_DROPS) {
        if (g_BtlEndSwapping == 0) {
            TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * TK_ROW_HEIGHT + BTLEND_TOP_Y);
        } else if ((TkMenuGetFrameCount() / 2) & 1) {
            TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * TK_ROW_HEIGHT + BTLEND_TOP_Y);
        }
    } else if (g_BtlEndSwapping != 0) {
        TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * TK_ROW_HEIGHT + BTLEND_TOP_Y);
    }
    for (i = 0; i < BTLEND_EQUIPMENT_SLOTS; i++, y += TK_ROW_HEIGHT) {
        SaveEquipment *weapon = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (weapon->occupied != 0) {
            int dim = 0;
            if (((weapon->flags >> EQUIPMENT_LOCKED) & 1) || (weapon->flags & (1 << EQUIPMENT_NO_PRICE)) || ((weapon->flags >> EQUIPMENT_STORY) & 1)) {
                dim = 1;
            }
            TOMkpShapeByKind(px, y, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, y, dim);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponAbilities(int slideX)
{
    int i;
    int y;
    int px;
    int sideOrId;
    SaveEquipment *weapon;
    u8 *buf;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(7, slideX + 0x1C, 0x10A);
    px = slideX + 0x1E;
    y = 0x123;
    TOMenuOpenPktBuffTmp();
    sideOrId = g_BtlEndSpoilWeaponSide;
    if (g_BtlEndSwapping != 0) {
        sideOrId = !sideOrId;
    }
    if (sideOrId == BTLEND_OWNED) {
        sideOrId = g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED]];
    } else {
        sideOrId = btlgetdata.equipmentIds[g_BtlEndEquipSlot];
    }
    weapon = MsGetSaveWeapon(sideOrId, &buf);
    if (weapon->occupied != 0) {
        for (i = 0; i < weapon->slots; i++) {
            u16 ability = weapon->abilities[i];
            if (ability == 0 || ability == SLOT_EMPTY) {
                TOMkpShapeByKind(px, y, 0x11);
            } else {
                TOMkpShapeByKind(px, y, 0x11);
                TOMkpMenuIconAbilityName(ability, px, y, 0);
            }
            y += TK_ROW_HEIGHT;
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawSpoilPages(void)
{
    int slide;
    int slideX;

    if (g_BtlEndFadeSpoils != 0) {
        if (g_BtlEndFadeSpoils != TK_FADE_FULL) {
            if (g_BtlEndFadeSpoilsSpeed > 0) {
                slide = Math_ExpEaseLookupReverse(g_BtlEndFadeSpoils);
            } else {
                slide = TK_FADE_FULL - Math_ExpEaseLookup(g_BtlEndFadeSpoils);
                slide = (slide * 5) / 4;
            }
        } else {
            slide = 0;
        }
        slideX = slide / 8;
        BtlEnd_DrawSpoilListPage(-slideX);
        BtlEnd_DrawExchangePage(slideX);
        BtlEnd_DrawWeaponAbilities(-slideX);
    }
}

void BtlEnd_DrawCaptionFixed(void)
{
    TOMenuOpenPktBuffTmp();
    TOMkpWindowPlain(0x10B, 0xC4, 0xE8, 0x16);
    if (g_BtlEndCaptionText != 0) {
        TOMkpBaseMesFontPlain(g_BtlEndCaptionText, 0x11F, 0xC8);
    }
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawCaption(void)
{
    s16 w;
    s16 h;
    int top;

    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(7, g_BtlEndCaptionText, &w, &h, 0, 0);
    w = 0xE8;
    h += 0x10;
    top = 0x198 - h;
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMkpWindowPlain(0x118, top, w, h);
    if (g_BtlEndCaptionText != 0) {
        TOMkpBaseMesFontPlain(g_BtlEndCaptionText, 0x128, top + 8);
    }
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOMenuDrawKickTmp();
}

void TOMkpBaseMesFontL(int font, u8 *text, int x, int y);

void TkBtlEndDrawLegendNotice(void)
{
    s16 size[2];
    int textX, y, x;
    if (g_BtlEndFadeNotice && g_BtlEndLegendText) {
        TOMenuOpenPktBuffTmp();
        size[0] = 0;
        size[1] = 0;
        _TOGetMessageWH(7, g_BtlEndLegendText, &size[0], &size[1], 0, 0);
        size[0] += 36;
        size[1] += 10;
        textX = (MENU_SCREEN_W - size[0]) / 2;
        y = (MENU_SCREEN_H - size[1]) / 2;
        /* Expand the clip around the center without moving the text. */
        size[0] = size[0] * g_BtlEndFadeNotice / TK_FADE_FULL;
        x = (MENU_SCREEN_W - size[0]) / 2;
        TOMkpWindowPlain(x, y, size[0], size[1]);
        TODrawScissorXYWH(x, y, size[0], size[1]);
        TOMkpBaseMesFontL(7, g_BtlEndLegendText, textX + 18, y + 5);
        TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        TOMenuDrawKickTmp();
    }
}

void BtlEnd_DrawFrame(void)
{
    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_WINDOW, MENU_SHAPE_HELP_WINDOW_BAR, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_PLATE, MENU_SHAPE_HELP_PLATE_BAR, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, g_TOHelpPlateColor0, g_TOHelpPlateColor1);
    TOMkpShapeXY(MENU_SHAPE_HELP_LABEL, g_TOHelpWinX + 0x50, g_TOHelpWinY);
    if (g_BtlEndMessage != 0) {
        TOMkpBaseMesFontPlain(g_BtlEndMessage, g_TOHelpPlateX + g_TOHelpTextOfsX, g_TOHelpPlateY + g_TOHelpTextOfsY);
    }
    TOMenuDrawKickTmp();
}


void TkBtlEndDraw(void)
{
    TkVU1SyncPath();
    TkMenuDrawScissorClear();
    switch (g_TkBtlEndDrawState) {
    case 0:
        g_TkBtlEndDrawState = 1;
        /* fall through */
    case 1: {
        int i;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            TkBtlEndDrawEntry(i);
        }
        if (g_TkBtlEndListCount != 0) {
            BtlEnd_DrawCursor();
        }
        BtlEnd_DrawGilPages();
        BtlEnd_DrawSpoilPages();
        break;
    }
    }
    if (g_TkBtlEndDrawFlag != 0) {
        SndSepStop(MENU_SE_SPHERE_LEVEL);
        SndSepPlaySimple(MENU_SE_SPHERE_LEVEL);
    }
    g_TkBtlEndDrawFlag = 0;
    BtlEnd_DrawCaption();
    TkBtlEndDrawLegendNotice();
    BtlEnd_DrawFrame();
    if (g_BtlEndFadeMain != TK_FADE_FULL) {
        u32 color = (TK_FADE_FULL - g_BtlEndFadeMain) / 32;
        color <<= 24;
        if (AtelGetKeepPlayStatusWhiteInOut() != 0) {
            color |= 0xFFFFFF;
        }
        TkMenuDrawRect(0, 0, MENU_SCREEN_W, MENU_SCREEN_H, color, color);
    }
    TkMenuDrawScissorClear();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (g_TkBtlEndFinished != 0) {
        TOMenuToggleOpenParamHigh(TK_MENU_MODE_BTL_END);
        BtlEnd_TakeSpoils();
        MsBtlGetInit();
        TkMenuMainRemoveMenu(TK_MENU_BTL_END);
    }
}

int BtlEnd_InParty(int id) {
    int members[3];
    int i;

    MsGetSavePartyMember(&members[0], &members[1], &members[2]);
    for (i = 0; i < 3; i++) {
        if (id == members[i] && id != SLOT_EMPTY) {
            return 1;
        }
    }
    return 0;
}

int TkMenuGetPlayerDamegedColor(int id) { return MenuPlayer_DamageClass(id); }

int BtlEnd_RowPosPitch20(int row, int count) {
    return ((140 - count * 20) >> 1) + (row * 20 + 46);
}

int BtlEnd_RowX(int row, int count) {
    return ((308 - count * 44) >> 1) + (row * 44 + 76);
}

void BtlEnd_BuildList(void)
{
    int total = 0;
    int i;
    int row;
    Rec0E *entry;
    g_TkBtlEndHasAp = 0;
    for (i = 0; i < BTL_VALEFOR; i++) {
        if (btlgetdata.present[i] != 0) {
            if (btlgetdata.nextAP[i] != 0) {
                g_TkBtlEndHasAp = 1;
            }
            total++;
        }
    }
    row = 0;
    for (i = 0; i < BTL_VALEFOR; i++) {
        if (btlgetdata.present[i] != 0) {
            entry = &g_BtlEndListEntries[row];
            entry->slide = row * 6;
            entry->state = ENTRY_WAIT_IN;
            entry->chr = i;
            entry->damageColor = TkMenuGetPlayerDamegedColor(i);
            entry->inParty = BtlEnd_InParty(i);
            entry->y = BtlEnd_RowX(row, total);
            entry->flashFrames = 0;
            row++;
        }
    }
    g_TkBtlEndListCount = total;
}

void BtlEnd_InitState(int kind)
{
    switch ((u8)kind) {
    default:
        AtelSetBattleEndKeepRecoverType(kind);
        g_TkBtlEndState = BTLEND_FANFARE;
        break;
    case 1:
        g_TkBtlEndState = BTLEND_SPOILS_ONLY;
        break;
    case 2:
        g_TkBtlEndState = BTLEND_START;
        break;
    }
    g_TkBtlEndDrawState = 0;
    g_TkBtlEndDrawFlag = 0;
    g_TkBtlEndFinished = 0;
    BtlEnd_BuildList();
}

void BtlEnd_InitGilStep(void)
{
    g_BtlEndGilLeft = BtlEnd_GetDataGil();
    g_TkBtlEndGilStep = (g_BtlEndGilLeft / BTLEND_COUNT_FRAMES) | 1;
    if (g_TkBtlEndGilStep % 5 == 0) {
        g_TkBtlEndGilStep += 2;
    }
}

void TkBtlEndInit(V5Proc *proc, int kind)
{
    u8 *name;
    s32 freeCount;
    u8 *clearedName;
    u8 *addedName;
    int i;
    int freeIndex = 0;
    int top;

    g_BtlEndCaptionText = TkBtlEndGetText(BTLEND_CAPTION_AP);
    g_BtlEndLegendText = TkBtlEndGetText(BTLEND_TEXT_NO_AP);
    D_00693318 = 0xD0;
    g_BtlEndSpoilWeaponSide = BTLEND_OWNED;
    g_TkBtlEndSpoilWeaponCursor[BTLEND_DROPS] = 0;
    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = 0;
    D_00693344 = 0;
    D_00693348 = 0;
    D_0069334C = 0;
    D_00693350 = 0;
    D_00693354 = 0;
    D_00693358 = 0;
    D_0069335C = 0;
    BtlEnd_InitState(kind);
    BtlEnd_InitGilStep();
    g_BtlEndFadeMain = 0;
    g_TkBtlEndFadeMainStep = BTLEND_FADE_STEP;
    g_BtlEndFadeGil = 0;
    g_BtlEndFadeGilSpeed = 0;
    g_BtlEndFadeSpoils = 0;
    g_BtlEndFadeSpoilsSpeed = 0;
    g_BtlEndFadeNotice = 0;
    g_TkBtlEndFadeNoticeStep = 0;
    g_BtlEndSpoilWeaponScroll = 0;
    g_BtlEndSwapping = 0;
    g_BtlEndSaveWeaponList = MsGetSaveWeaponList(-1, -1, 0, &g_BtlEndSaveWeaponCount);
    top = 0;
    for (i = 0; i < g_BtlEndSaveWeaponCount; i++) {
        if (MsGetSaveWeapon(g_BtlEndSaveWeaponList[i], &name)->occupied == 0) {
            freeIndex = i;
            top = freeIndex - BTLEND_OWNED_ROWS / 2;
            break;
        }
    }
    if (top + BTLEND_OWNED_ROWS >= g_BtlEndSaveWeaponCount) {
        top = g_BtlEndSaveWeaponCount - BTLEND_OWNED_ROWS - 1;
    }
    if (top < 0) {
        top = 0;
    }
    g_BtlEndSpoilWeaponTop = top;
    g_BtlEndSpoilWeaponTarget = top;
    g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = freeIndex - top;
    if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] < 0) {
        g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = 0;
    }
    if (g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] >= BTLEND_OWNED_ROWS) {
        g_TkBtlEndSpoilWeaponCursor[BTLEND_OWNED] = BTLEND_OWNED_ROWS - 1;
    }
    MsGetSaveWeaponAmount(&freeCount);
    for (i = btlgetdata.equipmentCount; i < BTLEND_EQUIPMENT_SLOTS; i++) {
        MsGetSaveWeapon(btlgetdata.equipmentIds[i], &clearedName)->occupied = 0;
    }
    if (freeCount < btlgetdata.equipmentCount) {
        g_BtlEndEquipOverflow = 1;
    } else {
        g_BtlEndEquipOverflow = 0;
        for (i = 0; i < btlgetdata.equipmentCount; i++) {
            MsAddEquipment(MsGetSaveWeapon(btlgetdata.equipmentIds[i], &addedName));
        }
    }
    TOSetPair(TkBtlEndGetText(BTLEND_HELP_AP), TkBtlEndGetText(BTLEND_HELP_AP));
    Math_SemicircleTable(g_TkBtlEndSemicircleTable21, 21, 12);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable121, 121, 12);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable44, 44, 12);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable34, 34, 12);
}

void BtlEnd_DrawSheetCellPlate(int cell, int x, int y) {
    TOMenuOpenPktBuffTmp();
    TOMkpShapePair(TK_SHAPE_ROW_LEFT, TK_SHAPE_ROW_BAR, x, y, 0xD5, 0x80000000, 0x80000000);
    TOMkpMenuSheetCell(cell, x + 0x15, y + 5);
    TOMenuDrawKickTmp();
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuBtlEndProcs PAL_DATA("tk_btl_end") = {
    .update = (int (*)())TkBtlEndCtrl,
    .draw = (int (*)())TkBtlEndDraw,
    .onRegister = TkBtlEndInit,
};
#endif
