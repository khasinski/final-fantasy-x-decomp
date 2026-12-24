/* tu_248 0x220f30-0x224430: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ui_ext.h"

int TkBtlEndCheckLegendWeapon(void)
{
    u8 *buf;
    int i;
    u8 *text;
    int count = 0;
    SaveEquipment *equipment;

    for (i = 0; i < 8; i++) {
        equipment = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (equipment->occupied != 0 && ((equipment->flags >> 2) & 1 || equipment->flags & 1 || (equipment->flags >> 3) & 1)) {
            count++;
            text = MsGetSaveWeaponName(btlgetdata.equipmentIds[i]);
        }
    }
    if (count == 1) {
        TOSetMacroCommandBaseType(7, 0, 0);
        TOSetMacroCommandNumber(7, 0, (sptr)text);
        TOApplyMacroCommandBaseType(7);
        g_BtlEndLegendText = TkBtlEndGetText(0x401B);
    } else {
        g_BtlEndLegendText = TkBtlEndGetText(0x401C);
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
        g_BtlEndFadeTicker = 0x1000;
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
    entry->flashFrames = 0xF;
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
    u32 step = (u32)BtlEnd_GetNextAP(id) / 0xBD | 1;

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
        __asm__(""); /* DEBT(ORDER): keep the remainder before the test */
        if (sp == 0x62) {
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

    if (BtlEnd_GetSP(id) >= 0x63) {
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
        if (state == 3) {
            entry->slide = (g_TkBtlEndListCount - i - 1) * 2;
        }
    }
}

int BtlEnd_StepEntry(int index)
{
    Rec0E *entry = &g_BtlEndListEntries[index];
    int done = 0;

    switch (entry->state) {
    case 0:
        entry->slide -= 1;
        if ((s16)entry->slide < 0) {
            entry->slide = 0;
            entry->state = 1;
        }
        return 0;
    case 1:
        entry->slide += 0xE3;
        if ((s16)entry->slide >= 0x1000) {
            entry->slide = 0x1000;
            entry->state = 2;
        }
        break;
    case 2:
        entry->slide = 0x1000;
        entry->state = 2;
        done = 1;
        break;
    case 3:
        entry->slide -= 1;
        if ((s16)entry->slide < 0) {
            entry->slide = 0;
            entry->state = 4;
        }
        break;
    case 4:
        entry->slide += 0xE3;
        if ((s16)entry->slide >= 0x1000) {
            entry->slide = 0x1000;
            entry->state = 5;
        }
        break;
    case 5:
        done = 1;
        break;
    }
    if (BtlEnd_GetSP(entry->chr) >= 0x63) {
        BtlEnd_SetApLeft(entry->chr, 0);
    }
    return done;
}

void MsExchangeSaveWeapon(void)
{
    SwapSaveGear(g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[0]], btlgetdata.equipmentIds[g_TkBtlEndSpoilWeaponCursor[1]]);
}

SaveEquipment *BtlEnd_SelectedWeapon(void)
{
    u8 *pos;
    int id = g_BtlEndSpoilWeaponSide;

    if (g_BtlEndSwapping != 0) {
        id = !id;
    }
    if (id == 0) {
        id = g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[0]];
    } else {
        id = btlgetdata.equipmentIds[g_BtlEndEquipSlot];
    }
    return MsGetSaveWeapon(id, &pos);
}

void TOMenuFieldMusic(void)
{
    int cur;

    if (AtelGetKeepPlayStatusNoStopFanfare() == 0) {
        if (AtelGetKeepPlayStatusRecover() != 0) {
            if (AtelGetMusicNumber() >= 0) {
                cur = AtelGetMusicNumber();
                if (cur != SndGetNowPlayMusic()) {
                    SndMusicCrossStart(AtelGetMusicNumber(), 0x78);
                }
            } else {
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
            }
        } else {
            AtelRegistMusicNumber(-1);
            SndMusicVolumeFadeOut(SndGetNowPlayMusic(), 0x78);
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
extern s32 g_BtlEndSpoilWeaponCount;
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
int TkSndReportStatus(void);
int SndSyncMusicStandby(int a);
int AtelGetKeepPlayStatusFadeIn(void);
void Sg_FadeIn(int a);

void TkBtlEndCtrl(void)
{
    u8 *buf;
    int pad;
    int rep;
    int trg;
    s32 *state;
    int st;
    int i;
    int ok;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();

    g_BtlEndFadeMain += g_TkBtlEndFadeMainStep;
    if (g_BtlEndFadeMain > 0x1000) {
        g_BtlEndFadeMain = 0x1000;
    }
    if (g_BtlEndFadeMain < 0) {
        g_BtlEndFadeMain = 0;
    }

    g_BtlEndFadeGil += g_BtlEndFadeGilSpeed;
    if (g_BtlEndFadeGil > 0x1000) {
        g_BtlEndFadeGil = 0x1000;
    }
    if (g_BtlEndFadeGil < 0) {
        g_BtlEndFadeGil = 0;
    }

    g_BtlEndFadeSpoils += g_BtlEndFadeSpoilsSpeed;
    if (g_BtlEndFadeSpoils > 0x1000) {
        g_BtlEndFadeSpoils = 0x1000;
    }
    if (g_BtlEndFadeSpoils < 0) {
        g_BtlEndFadeSpoils = 0;
    }

    g_BtlEndFadeTicker += 0x100;
    if (g_BtlEndFadeTicker > 0x1000) {
        g_BtlEndFadeTicker = 0x1000;
    }

    g_BtlEndFadeNotice += g_TkBtlEndFadeNoticeStep;
    if (g_BtlEndFadeNotice > 0x1000) {
        g_BtlEndFadeNotice = 0x1000;
    }
    if (g_BtlEndFadeNotice < 0) {
        g_BtlEndFadeNotice = 0;
    }

    if (trg == 0x100) {
        TODebugClearPrintFlag();
    }

    st = g_TkBtlEndState;
    state = &g_TkBtlEndState;
again:
    switch (st) {
    case 0:
        *state = 9;
        st = 9;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 1:
        if (AtelGetKeepPlayStatusFanfare() != 0) {
            *state = 2;
        } else {
            *state = 0;
        }
        break;
    case 2:
        *state = 3;
        break;
    case 3: {
        SysVt *cd = GetCD();

        if (TkSndReportStatus() == 0 && cd->f8(1) == 0) {
            *state = 4;
        }
        break;
    }
    case 4:
        if (SndGetNowPlayMusic() != 0x8A) {
            SndMusicRead(0x8A);
            *state = 5;
        } else {
            *state = 0;
        }
        break;
    case 5:
        if (SndSyncMusicStandby(0) == 0) {
            SndMusicStart(0x8A);
            *state = 0;
        }
        break;
    case 9:
        TOSeqStartScene(1, g_TkBtlEndSeqScene4);
        if (g_TkBtlEndHasAp == 0) {
            st = 0x10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        *state = 0xA;
    case 10:
        ok = 1;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            ok &= BtlEnd_StepEntry(i);
        }
        if (ok != 0) {
            *state = 0xB;
        }
        break;
    case 11:
        *state = 0xC;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            if (BtlEnd_GetSP(g_BtlEndListEntries[i].chr) < 0x63) {
                SndSepPlaySimple(0x80000018);
                break;
            }
        }
    case 12:
        if (BtlEnd_CountApSteps() == 0) {
            *state = 0xD;
        }
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            while (BtlEnd_CountApSteps() != 0) {
            }
            *state = 0xD;
        }
        break;
    case 13:
        SndSepStop(0x80000018);
        *state = 0xE;
        break;
    case 14:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            BtlEnd_SetListState(3);
            *state = 0xF;
        }
        break;
    case 15:
        ok = 1;
        for (i = 0; i < g_TkBtlEndListCount; i++) {
            int done = BtlEnd_StepEntry(i);
            if (i == g_TkBtlEndListCount - 1) {
                if (done != 0) {
                    g_BtlEndFadeGilSpeed = 0x80;
                }
            }
            ok &= done;
        }
        if (ok != 0) {
            *state = 0x14;
        }
        break;
    case 16:
        *state = 0x11;
        break;
    case 17:
        if (g_BtlEndFadeMain == 0x1000) {
            g_TkBtlEndFadeNoticeStep = 0x200;
            *state = 0x12;
        }
        break;
    case 18:
        if (g_BtlEndFadeNotice == 0x1000) {
            *state = 0x13;
        }
        break;
    case 19:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            g_TkBtlEndFadeNoticeStep = -0x200;
            g_BtlEndFadeGilSpeed = 0x80;
            *state = 0x14;
        }
        break;
    case 20:
        *state = 0x15;
        g_BtlEndTextFrames = 0;
        TOSetPair(0, TkBtlEndGetText(0x4006));
        break;
    case 21:
        TOSeqStartScene(1, g_TkBtlEndSeqScene5);
        if (g_BtlEndFadeNotice == 0) {
            g_BtlEndTextFrames++;
            g_BtlEndLegendText = TkBtlEndGetText(0x4014);
            D_00693318 = 0x105;
            if (g_BtlEndTextFrames >= 7) {
                if ((g_BtlGetDataCounts & 0xFF00FF) == 0) {
                    g_TkBtlEndFadeNoticeStep = 0x200;
                }
                *state = 0x16;
            }
        }
        break;
    case 22:
        if (g_BtlEndFadeGil == 0x1000) {
            *state = 0x17;
        }
        break;
    case 23:
        if (g_BtlEndGilLeft != 0) {
            SndSepPlaySimple(0x80000018);
        }
        *state = 0x18;
    case 24:
        if (BtlEnd_StepGil() == 0) {
            *state = 0x19;
            st = 0x19;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            while (BtlEnd_StepGil() != 0) {
            }
            *state = 0x19;
        }
        break;
    case 25:
        SndSepStop(0x80000018);
        if (g_BtlEndEquipOverflow == 0) {
            g_BtlEndCaptionText = TkBtlEndGetText(0x4005);
        }
        *state = 0x1A;
        break;
    case 26:
        if (rep & 0x20) {
            SndSepPlaySimple(0x80000001);
            g_TkBtlEndFadeNoticeStep = -0x200;
            g_BtlEndFadeGilSpeed = -0x80;
            if (g_BtlEndEquipOverflow == 0) {
                *state = 0x1B;
                g_TkBtlEndFadeMainStep = -0x80;
            } else {
                *state = 0x1C;
            }
        }
        break;
    case 27:
        if (g_BtlEndFadeGil == 0) {
            *state = 6;
        }
        break;
    case 28:
        TOSeqStartScene(1, g_TkBtlEndSeqScene6);
        g_BtlEndFadeSpoilsSpeed = 0x80;
        TOSetPair(0, TkBtlEndGetText(0x4009));
        *state = 0x1E;
        break;
    case 29:
        TOSeqStartScene(1, g_TkBtlEndSeqScene5);
        TOSeqStartScene(1, g_TkBtlEndSeqScene6);
        g_BtlEndFadeSpoilsSpeed = 0x80;
        TOSetPair(TkBtlEndGetText(0x4009), TkBtlEndGetText(0x4009));
        *state = 0x1E;
        break;
    case 30:
        if (g_BtlEndFadeSpoils == 0x1000) {
            *state = 0x1F;
        }
        break;
    case 31:
        g_BtlEndCaptionText = TkBtlEndGetText(0x400A);
        *state = 0x20;
        break;
    case 32:
        if (trg & 0x100) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x2A;
                st = 0x2A;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SndSepPlaySimple(0x80000003);
            *state = 0x22;
            st = 0x22;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (trg & 0x20) {
            if (BtlEnd_SelectedWeapon()->equippedBy != 0xFF) {
                SndSepPlaySimple(0x80000003);
            } else {
                SndSepPlaySimple(0x80000001);
                *state = 0x24;
            }
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000003);
        } else if (rep & 0x1000) {
            if (g_BtlEndSpoilWeaponSide == 0) {
                g_TkBtlEndSpoilWeaponCursor[0]--;
                if (g_TkBtlEndSpoilWeaponCursor[0] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[0] = 0;
                    if (g_BtlEndSpoilWeaponTop > 0) {
                        g_BtlEndSpoilWeaponTop--;
                        g_BtlEndSpoilWeaponScroll = -0x1000;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x21;
                        st = 0x21;
                        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide]--;
                if (g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] = 0;
                }
            }
        } else if (rep & 0x4000) {
            if (g_BtlEndSpoilWeaponSide == 0) {
                g_TkBtlEndSpoilWeaponCursor[0]++;
                if (g_TkBtlEndSpoilWeaponCursor[0] < 6) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[0] = 5;
                    if (g_BtlEndSpoilWeaponTop <= g_BtlEndSpoilWeaponCount - 7) {
                        g_BtlEndSpoilWeaponTop++;
                        g_BtlEndSpoilWeaponScroll = 0x1000;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x21;
                        st = 0x21;
                        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide]++;
                if (g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] < 8) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[g_BtlEndSpoilWeaponSide] = 7;
                }
            }
        } else if (trg & 0x8000) {
            if (g_BtlEndSpoilWeaponSide == 1) {
                g_BtlEndSpoilWeaponSide = 0;
                SndSepPlaySimple(0x80000001);
            }
        } else if (trg & 0x2000) {
            if (g_BtlEndSpoilWeaponSide == 0) {
                g_BtlEndSpoilWeaponSide = 1;
                SndSepPlaySimple(0x80000001);
            }
        } else {
            if ((rep & 1) && pad == 1 && g_BtlEndSpoilWeaponSide == 0) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop - 6;
                if (g_BtlEndSpoilWeaponTarget < 0) {
                    g_BtlEndSpoilWeaponTarget = 0;
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(0x80000001);
                    g_BtlEndSpoilWeaponScroll = -0x1000;
                    g_BtlEndSpoilWeaponSpeed = 0x111;
                    *state = 0x21;
                    st = 0x21;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
            if (rep & 2) {
                if (pad != 2) {
                    break;
                }
                if (g_BtlEndSpoilWeaponSide != 0) {
                    break;
                }
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop + 6;
                if (g_BtlEndSpoilWeaponTarget >= g_BtlEndSpoilWeaponCount - 6) {
                    g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponCount - 6;
                    if (g_BtlEndSpoilWeaponTarget < 0) {
                        g_BtlEndSpoilWeaponTarget = 0;
                    }
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(0x80000001);
                    g_BtlEndSpoilWeaponSpeed = 0x111;
                    g_BtlEndSpoilWeaponScroll = 0x1000;
                    *state = 0x21;
                    st = 0x21;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
        }
        break;
    case 33:
        if (g_BtlEndSpoilWeaponScroll > 0) {
            g_BtlEndSpoilWeaponScroll -= g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll <= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = 0x20;
                st = 0x20;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        } else {
            g_BtlEndSpoilWeaponScroll += g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll >= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = 0x20;
                st = 0x20;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 34:
        g_TkBtlEndFadeNoticeStep = 0x200;
        *state = 0x23;
        break;
    case 35:
        if (trg != 0 && g_BtlEndFadeNotice == 0x1000) {
            g_TkBtlEndFadeNoticeStep = -0x200;
            g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
            *state = 0x20;
        }
        break;
    case 36:
        g_BtlEndSwapping = 1;
        *state = 0x25;
    case 37:
        if (trg & 0x100) {
            if (TkBtlEndCheckLegendWeapon() == 0) {
                SndSepPlaySimple(0x80000001);
                *state = 0x2A;
                st = 0x2A;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SndSepPlaySimple(0x80000003);
            *state = 0x28;
            st = 0x28;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            st = 0x27;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (trg & 0x20) {
            SaveEquipment *weapon = MsGetSaveWeapon(g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[0]], &buf);
            if (weapon->equippedBy == 0xFF || !weapon->occupied) {
                SndSepPlaySimple(0x80000001);
                MsExchangeSaveWeapon();
                st = 0x27;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            SndSepPlaySimple(0x80000003);
        } else if (rep & 0x1000) {
            if (g_BtlEndSpoilWeaponSide != 0) {
                g_TkBtlEndSpoilWeaponCursor[0]--;
                if (g_TkBtlEndSpoilWeaponCursor[0] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[0] = 0;
                    if (g_BtlEndSpoilWeaponTop > 0) {
                        SndSepPlaySimple(0x80000001);
                        g_BtlEndSpoilWeaponTop--;
                        g_BtlEndSpoilWeaponScroll = -0x1000;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = 0x333;
                        *state = 0x26;
                        st = 0x26;
                        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[1]--;
                if (g_TkBtlEndSpoilWeaponCursor[1] >= 0) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[1] = 0;
                }
            }
        } else if (rep & 0x4000) {
            if (g_BtlEndSpoilWeaponSide != 0) {
                g_TkBtlEndSpoilWeaponCursor[0]++;
                if (g_TkBtlEndSpoilWeaponCursor[0] < 6) {
                    SndSepPlaySimple(0x80000001);
                } else {
                    g_TkBtlEndSpoilWeaponCursor[0] = 5;
                    if (g_BtlEndSpoilWeaponTop <= g_BtlEndSpoilWeaponCount - 7) {
                        g_BtlEndSpoilWeaponTop++;
                        g_BtlEndSpoilWeaponScroll = 0x1000;
                        g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop;
                        g_BtlEndSpoilWeaponSpeed = 0x333;
                        SndSepPlaySimple(0x80000001);
                        *state = 0x26;
                        st = 0x26;
                        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                    }
                }
            } else {
                g_TkBtlEndSpoilWeaponCursor[1]++;
                if (g_TkBtlEndSpoilWeaponCursor[1] >= 8) {
                    g_TkBtlEndSpoilWeaponCursor[1] = 7;
                } else {
                    SndSepPlaySimple(0x80000001);
                }
            }
        } else {
            if ((rep & 1) && g_BtlEndSpoilWeaponSide != 0) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop - 6;
                if (g_BtlEndSpoilWeaponTarget < 0) {
                    g_BtlEndSpoilWeaponTarget = 0;
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(0x80000001);
                    g_BtlEndSpoilWeaponScroll = -0x1000;
                    g_BtlEndSpoilWeaponSpeed = 0x111;
                    *state = 0x26;
                    st = 0x26;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
            if ((rep & 2) && g_BtlEndSpoilWeaponSide != 0) {
                g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponTop + 6;
                if (g_BtlEndSpoilWeaponTarget >= g_BtlEndSpoilWeaponCount - 6) {
                    g_BtlEndSpoilWeaponTarget = g_BtlEndSpoilWeaponCount - 6;
                    if (g_BtlEndSpoilWeaponTarget < 0) {
                        g_BtlEndSpoilWeaponTarget = 0;
                    }
                }
                if (g_BtlEndSpoilWeaponTarget != g_BtlEndSpoilWeaponTop) {
                    SndSepPlaySimple(0x80000001);
                    g_BtlEndSpoilWeaponSpeed = 0x111;
                    g_BtlEndSpoilWeaponScroll = 0x1000;
                    *state = 0x26;
                    st = 0x26;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
        }
        break;
    case 38:
        if (g_BtlEndSpoilWeaponScroll > 0) {
            g_BtlEndSpoilWeaponScroll -= g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll <= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = 0x25;
                st = 0x25;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        } else {
            g_BtlEndSpoilWeaponScroll += g_BtlEndSpoilWeaponSpeed;
            if (g_BtlEndSpoilWeaponScroll >= 0) {
                g_BtlEndSpoilWeaponScroll = 0;
                g_BtlEndSpoilWeaponTop = g_BtlEndSpoilWeaponTarget;
                *state = 0x25;
                st = 0x25;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 39:
        *state = 0x20;
        g_BtlEndSwapping = 0;
        break;
    case 40:
        g_TkBtlEndFadeNoticeStep = 0x200;
        *state = 0x29;
        break;
    case 41:
        if (trg != 0 && g_BtlEndFadeNotice == 0x1000) {
            g_TkBtlEndFadeNoticeStep = -0x200;
            *state = 0x25;
        }
        break;
    case 42:
        g_TkBtlEndFadeMainStep = -0x80;
        g_BtlEndFadeSpoilsSpeed = -0x80;
        *state = 0x2B;
        break;
    case 43:
        if (g_BtlEndFadeSpoils == 0) {
            *state = 6;
        }
        break;
    case 6:
        *state = 7;
    case 7:
        if (AtelCheckMenuOtakaraFlag() == 0) {
            TOMenuFieldMusic();
            *state = 8;
        }
        break;
    case 8:
        if (g_BtlEndFadeMain == 0) {
            g_TkBtlEndFinished = 1;
            if (AtelGetKeepPlayStatusFadeIn() != 0) {
                Sg_FadeIn(0xF);
            }
        }
        break;
    }
}

void TkBtlEndBGRect(void)
{
    TkMenuDrawRect(0, 0, 0x200, 0x1A0, 0x80BA8C00, 0x80832400);
}

void BtlEnd_TakeSpoils(void)
{
    int i;

    for (i = 0; i < btlgetdata.itemCount; i++) {
        MsSaveItemUse(btlgetdata.itemIds[i], btlgetdata.quantities[i]);
    }
}

void Math_SemicircleTable(void *a, int b, int c);
int MsGetSaveWeaponAmount(s32 *a);
extern s32 D_00693344;
extern s32 D_00693348;
extern s32 D_0069334C;
extern s32 D_00693350;
extern s32 D_00693354;
extern s32 D_00693358;
extern s32 D_0069335C;
extern u8 g_TkBtlEndSemicircleTable21[];
extern u8 g_TkBtlEndSemicircleTable121[];
extern u8 g_TkBtlEndSemicircleTable44[];
extern u8 g_TkBtlEndSemicircleTable34[];

void TkMenuDrawSp3(int x, int y, int id);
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
        frame = 15 - entry->flashFrames;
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
    TkMenuDrawBaseMesClutNonEmpty((char *)TOGetSaveChrName(entry->chr), px, py, (s8)entry->pad8[0]);
    px = valueX;
    py = entry->y + 6;
    TkMenuDrawValueFontSRight(MsGetSaveSP(entry->chr), px, py, 0);
}

void BtlEnd_DrawChrApValues(Rec0E *entry, int x)
{
    int px;
    int py;

    px = x + 0x1C6;
    py = entry->y + 6;
    TkMenuDrawValueFontSRight(BtlEnd_GetApLeft(entry->chr), px, py, 0);
    px = x + 0x14A;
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
    case 0:
    case 5:
        return;
    case 1:
        slideX = -(Math_ExpEaseLookupReverse((s16)entry->slide) << 9) / 4096;
        plateX = slideX * 2 / 3;
        apX = slideX;
        break;
    case 2:
    case 3:
        plateX = 0;
        apX = 0;
        break;
    case 4:
        slideX = 0x1000 - Math_ExpEaseLookup(0x1000 - (s16)entry->slide);
        slideX = -(slideX << 9) / 4096;
        plateX = slideX * 2 / 3;
        apX = slideX;
        break;
    }
    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, plateX, entry->y, g_TOChrPlateWidth, g_TOChrPlateColor0, g_TOChrPlateColor1);
    TOMkpBaseMesFontPlain(TOGetSaveChrName(entry->chr), plateX + g_TOChrPlateNameX, entry->y + g_TOChrPlateNameY);
    TOMkpShapeXY(0xEB, plateX + 0x111, entry->y + 0xB);
    TOMkpValueFont3d80(BtlEnd_GetApLeft(entry->chr), plateX + 0x10C, entry->y + 0xC, 0x25);
    TOMkpShapeXYWHC2(0xE7, 0, entry->y, 0x200, 0, 0x80808080, 0x80808080);
    TOMkpShapeXY(0x107, apX + g_TOChrPlateApBaseX + 0x68, entry->y + g_TOChrPlateApBaseY);
    TOMkpValueFontMClutRight(TkMenuGetSP(entry->chr), apX + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, entry->y + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
    if (BtlEnd_GetSP(entry->chr) >= 99) {
        TOMkpFont3d80StringColour(g_TkBtlEndMaxSLvApStr, apX + g_TOChrPlateApBaseX + 0x59, entry->y + g_TOChrPlateApBaseY - 13, 0x25);
    } else {
        int nextAp = MsGetNextAP(entry->chr);

        TOMkpValueFont3d80(nextAp - MsGetSaveNextAP(entry->chr), apX + g_TOChrPlateApBaseX + 0x8B, entry->y + g_TOChrPlateApBaseY - 13, 0x25);
    }
    if (entry->flashFrames > 0) {
        frame = 15 - entry->flashFrames;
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

void BtlEnd_DrawThreePartBarW480(int y)
{
    TkMenuDrawThreePartBarH14(0x10, y, 0x1E0);
}

void BtlEnd_DrawCursor(void)
{
    Rec0E *entry;

    entry = g_BtlEndListEntries;
    switch (entry->state) {
    case 0:
    case 5:
        return;
    case 1:
        Math_ExpEaseLookupReverse((s16)entry->slide);
        break;
    case 2:
    case 3:
        break;
    case 4:
        Math_ExpEaseLookup(0x1000 - (s16)entry->slide);
        break;
    }
    BtlEnd_DrawSheetCellPlate(10, 0x94, 0x2D);
}

void TOMkpMenuIconWeaponName(int id, int x, int y, int d);

void BtlEnd_DrawItemPage(s32 x)
{
    int px = x + 0x1E;
    int py = 0x46;
    int i;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xB, x + 0x1C, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < btlgetdata.itemCount; i++) {
        TOMkpShapeByKind(px, py, 0xA);
        TOMkpMenuIconItemName(btlgetdata.itemIds[i], px, py, 0);
        TOMkpValueFontMClutRight(btlgetdata.quantities[i], x + 0xF1, py + 6, 0);
        py += 0x20;
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponPage(int x)
{
    u8 *buf[4];
    int i;
    int px = x + 0x118;
    int py = 0x46;
    SaveEquipment *equipment;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(6, x + 0x115, 0x2D);
    TOMenuOpenPktBuffTmp();
    for (i = 0; i < 8; i++, py += 0x20) {
        equipment = MsGetSaveWeapon(btlgetdata.equipmentIds[i], buf);
        if (equipment->occupied != 0) {
            TOMkpShapeByKind(px, py, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, py, 0);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPage(int x)
{
    union { s16 low; s32 word; } iconX, iconY;

    BtlEnd_DrawSheetCellPlate(12, x + 0x1C, 0x14A);
    TOMenuOpenPktBuffTmp();
    TOSeqGetPoint(1, g_TkBtlEndSeqPosGilshape2, &iconX.low, &iconY.low);
    TOMkpShapeXY(0xD5, x + 0xB8, 0x163);
    TOMkpShapeXY(0xD6, x + iconX.word + 0xB8, 0x163);
    TOMkpValueFont3d80(g_BtlEndGilLeft, x + 0xB8, 0x167, 0x25);
    TOMkpShapeXY(0xD5, x + 0xB8, 0x175);
    TOMkpShapeXY(0xD6, x + iconX.word + 0xB8, 0x175);
    TOMkpValueFont3d80(BtlEnd_GetGil(), x + 0xB8, 0x179, 0x25);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawGilPages(void)
{
    int slide;
    int x;

    if (g_BtlEndFadeGil != 0) {
        if (g_BtlEndFadeGil != 0x1000) {
            if (g_BtlEndFadeGilSpeed > 0) {
                slide = Math_ExpEaseLookupReverse(g_BtlEndFadeGil);
            } else {
                slide = 0x1000 - Math_ExpEaseLookup(g_BtlEndFadeGil);
                slide = (slide * 5) / 4;
            }
        } else {
            slide = 0;
        }
        x = slide / 8;
        BtlEnd_DrawItemPage(-x);
        BtlEnd_DrawWeaponPage(x);
        BtlEnd_DrawGilPage(-x);
    }
}

void BtlEnd_DrawWeaponPlate(s32 index, s32 x, s32 y, s32 fixed)
{
    u8 *buf[4];
    u16 id;
    SaveEquipment *weapon;

    if (index < g_BtlEndSpoilWeaponCount && index >= 0) {
        id = g_BtlEndSaveWeaponList[index];
        if (fixed == 0) {
            y += g_BtlEndSpoilWeaponScroll / 128;
        }
        weapon = MsGetSaveWeapon(id, buf);
        if (weapon->occupied != 0) {
            TOMkpShapeByKind(x, y, 1);
            if (weapon->equippedBy != 0xFF) {
                TOMkpMenuIconWeaponName(id, x, y, 1);
                return;
            }
            TOMkpMenuIconWeaponName(id, x, y, 0);
        }
    }
}


void BtlEnd_DrawSpoilListPage(int x)
{
    int px = x + 0x1E;
    int i;
    int py;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xD, px, 0x2D);
    TOMenuOpenPktBuffTmp();
    if (g_BtlEndSpoilWeaponSide == 0) {
        if (g_BtlEndSwapping == 0 || ((TkMenuGetFrameCount() / 2) & 1) != 0) {
            TOMakePktShapeCursor(0, px, g_TkBtlEndSpoilWeaponCursor[0] * 32 + 0x46);
        }
    } else {
        if (g_BtlEndSwapping != 0) {
            TOMakePktShapeCursor(0, px, g_TkBtlEndSpoilWeaponCursor[0] * 32 + 0x46);
        }
    }
    TODrawScissorXYWH(0x1E, 0x46, 0xDB, 0xC0);
    py = 0x26;
    if (g_BtlEndSpoilWeaponTop == g_BtlEndSpoilWeaponTarget) {
        for (i = -1; i < 7; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTop + i, px, py, 0);
        }
    } else {
        py = 0x46;
        for (i = 0; i < 6; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTop + i, px, py, 2);
        }
        py = (g_BtlEndSpoilWeaponScroll * 0xC0) / 0x1000 + 0x46;
        for (i = 0; i < 6; i++, py += 0x20) {
            BtlEnd_DrawWeaponPlate(g_BtlEndSpoilWeaponTarget + i, px, py, 1);
        }
    }
    if (x == 0) {
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        TODrawScrollBar(0x100, 0x36, 0xA, 0xD0, g_BtlEndSpoilWeaponTop, 6, g_BtlEndSpoilWeaponCount);
    }
    TOMenuDrawKickTmp();
}

void TOMkpMenuIconAbilityName(int, int, int, int);
int TkMenuGetFrameCount(void);
void BtlEnd_DrawSheetCellPlate(int cell, int x, int y);

void BtlEnd_DrawExchangePage(int x)
{
    int px;
    int y;
    int i;
    u8 *buf;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(0xE, x + 0x117, 0x2D);
    px = x + 0x118;
    y = 0x46;
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    if (g_BtlEndSpoilWeaponSide == 1) {
        if (g_BtlEndSwapping == 0) {
            TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * 32 + 0x46);
        } else if ((TkMenuGetFrameCount() / 2) & 1) {
            TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * 32 + 0x46);
        }
    } else if (g_BtlEndSwapping != 0) {
        TOMakePktShapeCursor(0, px, g_BtlEndEquipSlot * 32 + 0x46);
    }
    for (i = 0; i < 8; i++, y += 0x20) {
        SaveEquipment *weapon = MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf);
        if (weapon->occupied != 0) {
            int dim = 0;
            if (((weapon->flags >> 2) & 1) || (weapon->flags & 1) || ((weapon->flags >> 3) & 1)) {
                dim = 1;
            }
            TOMkpShapeByKind(px, y, 1);
            TOMkpMenuIconWeaponName(btlgetdata.equipmentIds[i], px, y, dim);
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawWeaponAbilities(int x)
{
    int i;
    int y;
    int px;
    int side;
    int id;
    SaveEquipment *weapon;
    u8 *buf;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
    BtlEnd_DrawSheetCellPlate(7, x + 0x1C, 0x10A);
    px = x + 0x1E;
    y = 0x123;
    TOMenuOpenPktBuffTmp();
    side = g_BtlEndSpoilWeaponSide;
    if (g_BtlEndSwapping != 0) {
        side = !side;
    }
    if (side == 0) {
        side = g_BtlEndSaveWeaponList[g_BtlEndSpoilWeaponTop + g_TkBtlEndSpoilWeaponCursor[0]];
    } else {
        side = btlgetdata.equipmentIds[g_BtlEndEquipSlot];
    }
    weapon = MsGetSaveWeapon(side, &buf);
    if (weapon->occupied != 0) {
        for (i = 0; i < weapon->slots; i++) {
            u16 ability = weapon->abilities[i];
            if (ability == 0 || ability == 0xFF) {
                TOMkpShapeByKind(px, y, 0x11);
            } else {
                TOMkpShapeByKind(px, y, 0x11);
                TOMkpMenuIconAbilityName(ability, px, y, 0);
            }
            y += 0x20;
        }
    }
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawSpoilPages(void)
{
    int slide;
    int x;

    if (g_BtlEndFadeSpoils != 0) {
        if (g_BtlEndFadeSpoils != 0x1000) {
            if (g_BtlEndFadeSpoilsSpeed > 0) {
                slide = Math_ExpEaseLookupReverse(g_BtlEndFadeSpoils);
            } else {
                slide = 0x1000 - Math_ExpEaseLookup(g_BtlEndFadeSpoils);
                slide = (slide * 5) / 4;
            }
        } else {
            slide = 0;
        }
        x = slide / 8;
        BtlEnd_DrawSpoilListPage(-x);
        BtlEnd_DrawExchangePage(x);
        BtlEnd_DrawWeaponAbilities(-x);
    }
}

void BtlEnd_DrawCaptionFixed(void)
{
    TOMenuOpenPktBuffTmp();
    TOMkpWindowPlain(0x10B, 0xC4, 0xE8, 0x16);
    if (g_BtlEndCaptionText != 0) {
        TOMkpBaseMesFontPlain(g_BtlEndCaptionText, 0x11F, 0xC8);
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
}

void BtlEnd_DrawCaption(void)
{
    s16 w;
    s16 h;
    int y;

    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(7, g_BtlEndCaptionText, &w, &h, 0, 0);
    w = 0xE8;
    h += 0x10;
    y = 0x198 - h;
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMkpWindowPlain(0x118, y, w, h);
    if (g_BtlEndCaptionText != 0) {
        TOMkpBaseMesFontPlain(g_BtlEndCaptionText, 0x128, y + 8);
    }
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOMenuDrawKickTmp();
}

void TOMkpBaseMesFontL(int font, u8 *text, int x, int y);

void TkBtlEndDrawLegendNotice(void)
{
    s16 size[2];
    int textx, y, x;
    if(g_BtlEndFadeNotice && g_BtlEndLegendText) {
        TOMenuOpenPktBuffTmp();
        size[0]=0;
        size[1]=0;
        _TOGetMessageWH(7,g_BtlEndLegendText,&size[0],&size[1],0,0);
        size[0]+=36;
        size[1]+=10;
        textx=(512-size[0])/2;
        y=(416-size[1])/2;
        size[0]=size[0]*g_BtlEndFadeNotice/4096;
        x=(512-size[0])/2;
        TOMkpWindowPlain(x,y,size[0],size[1]);
        TODrawScissorXYWH(x,y,size[0],size[1]);
        TOMkpBaseMesFontL(7,g_BtlEndLegendText,textx+18,y+5);
        TODrawScissorXYWH(0,0,511,415);
        TOMenuDrawKickTmp();
    }
}

void BtlEnd_DrawFrame(void)
{
    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(0x45, 0x46, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
    TODrawMenuPlateXYWC2_Rfix(6, 7, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, g_TOHelpPlateColor0, g_TOHelpPlateColor1);
    TOMkpShapeXY(0x3E, g_TOHelpWinX + 0x50, g_TOHelpWinY);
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
        SndSepStop(0x80000017);
        SndSepPlaySimple(0x80000017);
    }
    g_TkBtlEndDrawFlag = 0;
    BtlEnd_DrawCaption();
    TkBtlEndDrawLegendNotice();
    BtlEnd_DrawFrame();
    if (g_BtlEndFadeMain != 0x1000) {
        u32 color = (0x1000 - g_BtlEndFadeMain) / 32;
        color <<= 24;
        if (AtelGetKeepPlayStatusWhiteInOut() != 0) {
            color |= 0xFFFFFF;
        }
        TkMenuDrawRect(0, 0, 0x200, 0x1A0, color, color);
    }
    TkMenuDrawScissorClear();
    TkMenuDrawKick();
    TkMenuDrawKick();
    if (g_TkBtlEndFinished != 0) {
        TOMenuToggleOpenParamHigh(0x10000);
        BtlEnd_TakeSpoils();
        MsBtlGetInit();
        TkMenuMainRemoveMenu(0x11);
    }
}

int BtlEnd_InParty(int id) {
    int members[3];
    int i;

    MsGetSavePartyMember(&members[0], &members[1], &members[2]);
    for (i = 0; i < 3; i++) {
        if (id == members[i] && id != 0xFF) {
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
    for (i = 0; i < 8; i++) {
        if (btlgetdata.present[i] != 0) {
            if (btlgetdata.nextAP[i] != 0) {
                g_TkBtlEndHasAp = 1;
            }
            total++;
        }
    }
    row = 0;
    for (i = 0; i < 8; i++) {
        if (btlgetdata.present[i] != 0) {
            entry = &g_BtlEndListEntries[row];
            entry->slide = row * 6;
            entry->state = 0;
            entry->chr = i;
            entry->pad8[0] = TkMenuGetPlayerDamegedColor(i);
            entry->pad8[1] = BtlEnd_InParty(i);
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
        EE_PROTO(int (*)(s32), AtelSetBattleEndKeepRecoverType)(kind);
        g_TkBtlEndState = 1;
        break;
    case 1:
        g_TkBtlEndState = 0x1D;
        break;
    case 2:
        g_TkBtlEndState = 0;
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
    g_TkBtlEndGilStep = (g_BtlEndGilLeft / 189) | 1;
    if (g_TkBtlEndGilStep % 5 == 0) {
        g_TkBtlEndGilStep += 2;
    }
}

void TkBtlEndInit(int unused, int kind)
{
    u8 *buf0;
    s32 freeCount;
    u8 *buf1;
    u8 *buf2;
    int i;
    int freeIndex = 0;
    int top;

    g_BtlEndCaptionText = TkBtlEndGetText(0x4004);
    g_BtlEndLegendText = TkBtlEndGetText(0x4013);
    D_00693318 = 0xD0;
    g_BtlEndSpoilWeaponSide = 0;
    g_TkBtlEndSpoilWeaponCursor[1] = 0;
    g_TkBtlEndSpoilWeaponCursor[0] = 0;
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
    g_TkBtlEndFadeMainStep = 0x80;
    g_BtlEndFadeGil = 0;
    g_BtlEndFadeGilSpeed = 0;
    g_BtlEndFadeSpoils = 0;
    g_BtlEndFadeSpoilsSpeed = 0;
    g_BtlEndFadeNotice = 0;
    g_TkBtlEndFadeNoticeStep = 0;
    g_BtlEndSpoilWeaponScroll = 0;
    g_BtlEndSwapping = 0;
    g_BtlEndSaveWeaponList = MsGetSaveWeaponList(-1, -1, 0, &g_BtlEndSpoilWeaponCount);
    top = 0;
    for (i = 0; i < g_BtlEndSpoilWeaponCount; i++) {
        if (MsGetSaveWeapon(g_BtlEndSaveWeaponList[i], &buf0)->occupied == 0) {
            freeIndex = i;
            top = freeIndex - 3;
            break;
        }
    }
    if (top + 6 >= g_BtlEndSpoilWeaponCount) {
        top = g_BtlEndSpoilWeaponCount - 7;
    }
    if (top < 0) {
        top = 0;
    }
    g_BtlEndSpoilWeaponTop = top;
    g_BtlEndSpoilWeaponTarget = top;
    g_TkBtlEndSpoilWeaponCursor[0] = freeIndex - top;
    if (g_TkBtlEndSpoilWeaponCursor[0] < 0) {
        g_TkBtlEndSpoilWeaponCursor[0] = 0;
    }
    if (g_TkBtlEndSpoilWeaponCursor[0] >= 6) {
        g_TkBtlEndSpoilWeaponCursor[0] = 5;
    }
    MsGetSaveWeaponAmount(&freeCount);
    for (i = btlgetdata.equipmentCount; i < 8; i++) {
        MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf1)->occupied = 0;
    }
    if (freeCount < btlgetdata.equipmentCount) {
        g_BtlEndEquipOverflow = 1;
    } else {
        g_BtlEndEquipOverflow = 0;
        for (i = 0; i < btlgetdata.equipmentCount; i++) {
            MsAddEquipment(MsGetSaveWeapon(btlgetdata.equipmentIds[i], &buf2));
        }
    }
    TOSetPair(TkBtlEndGetText(0x4000), TkBtlEndGetText(0x4000));
    Math_SemicircleTable(g_TkBtlEndSemicircleTable21, 0x15, 0xC);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable121, 0x79, 0xC);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable44, 0x2C, 0xC);
    Math_SemicircleTable(g_TkBtlEndSemicircleTable34, 0x22, 0xC);
}

void BtlEnd_DrawSheetCellPlate(int cell, int x, int y) {
    TOMenuOpenPktBuffTmp();
    TOMkpShapePair(0xDA, 0xDB, x, y, 0xD5, 0x80000000, 0x80000000);
    TOMkpMenuSheetCell(cell, x + 0x15, y + 5);
    TOMenuDrawKickTmp();
}
