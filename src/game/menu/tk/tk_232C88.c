/* tu_258 0x232c88-0x234910: low; ~Tk (config/tu_map.tsv) */
#define TkMn2TransFaceTex _hdr_TkMn2TransFaceTex
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#undef TkMn2TransFaceTex

extern U4Id4 g_TkMenuNameEntryNoCharInfoJp;
extern U4Id4 g_TkMenuNameEntryNoCharInfoIntl;

U4Id4 *MenuNameEntry_GetCharInfo(void)
{
    if (g_TkMenuNameEntryChrId < 0) {
        if (TOGetFFXLang() == 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                return &g_TkMenuNameEntryNoCharInfoJp;
            }
            return &g_TkMenuNameEntryNoCharInfoIntl;
        }
        return &g_TkMenuNameEntryNoCharInfoIntl;
    }
    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            return &g_TkMenuNameEntryCharInfoJp[g_TkMenuNameEntryChrId];
        }
        return &g_TkMenuNameEntryCharInfoJp[g_TkMenuNameEntryChrId];
    }
    return &g_TkMenuNameEntryCharInfoIntl[g_TkMenuNameEntryChrId];
}

Pt16 *MenuNameEntry_CursorTable(void)
{
    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                return g_TkMenuNameEntryCursorTableNoCharJp;
            }
            return g_TkMenuNameEntryCursorTableJp;
        }
        if (g_TkMenuNameEntryChrId < 0) {
            return g_TkMenuNameEntryCursorTableNoCharIntl;
        }
        return g_TkMenuNameEntryCursorTableIntl;
    }
    if (g_TkMenuNameEntryChrId < 0) {
        return g_TkMenuNameEntryCursorTableNoCharIntl;
    }
    return g_TkMenuNameEntryCursorTableIntl;
}

void MenuNameEntry_LoadLayout(void)
{
    TkMn2GetCommonPlate(&g_TkMenuNameEntrySidePlate, g_TkMenuNameEntrySeqRectFchplt, g_TkMenuNameEntrySeqColFchplt, g_TkMenuNameEntrySeqColFchplt, 0xDA, 0xDB);
    TkMn2GetCommonPlate(&g_TkMenuNameEntryFramePlate, g_TkMenuNameEntrySeqRectNmfwnd, g_TkMenuNameEntrySeqColNmfwnd0, g_TkMenuNameEntrySeqColNmfwnd1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMenuNameEntryKeyUsePlate, g_TkMenuNameEntrySeqRectNmnplt, g_TkMenuNameEntrySeqColNmnplt, g_TkMenuNameEntrySeqColNmnplt, 0, 0);
    g_TkMenuNameEntrySideNameStepY = V5_TkMn2SeqGetNum_int(g_TkMenuNameEntrySeqNumFchplt);
    g_TkMenuNameEntryKeyColWidth = V5_TkMn2SeqGetNum_int(g_TkMenuNameEntrySeqNumName1);
    g_TkMenuNameEntryKeyRowHeight = V5_TkMn2SeqGetNum_int(g_TkMenuNameEntrySeqNumName2);
    g_TkMenuNameEntryKeyUseColor = TkMn2SeqGetColor(g_TkMenuNameEntrySeqColNmline);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosNface, g_TkMenuNameEntryFacePos);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosFchfont, &g_TkMenuNameEntrySideNamePos);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosNmline, g_TkMenuNameEntryKeyUsePosA);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosName, g_TkMenuNameEntryKeyUsePosB);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanaa, g_TkMenuNameEntryKeyBlockPos0);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanama, g_TkMenuNameEntryKeyBlockPos1);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosKanaga, g_TkMenuNameEntryKeyBlockPos2);
    TkMn2SeqGetPos(g_TkMenuNameEntrySeqPosAce, g_TkMenuNameEntryAcePos);
    TkMn2SeqGetRect(g_TkMenuNameEntrySeqRectNmline, g_TkMenuNameEntryKeyUseCellRect);
}

void MenuNameEntry_Commit(void)
{
    u8 buf[4];
    u8 *p;
    u8 c;
    int i;

    if (g_TkMenuNameEntryChrId >= 0) {
        p = (u8 *)MsGetSaveChrName(g_TkMenuNameEntryChrId);
    } else {
        p = (u8 *)TkGetSaveEventAddress() + 0xEC;
    }
    i = 0;
    for (c = g_TkMenuNameEntryChars[0].on; c != 0; c = g_TkMenuNameEntryChars[i].on) {
        if (g_TkMenuNameEntryChrId >= 0 && TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            *(s32 *)buf = 0;
            Atel_NameToLang1((u8 *)&g_TkMenuNameEntryChars[i], buf);
            i++;
            *p++ = buf[0];
        } else {
            *p++ = c;
            if (c >= 6 && c <= 47) {
                *p++ = g_TkMenuNameEntryChars[i].b1;
            }
            i++;
        }
    }
    *p = 0;
}

void MenuNameEntry_ParseName(u8 *s)
{
    int i = 0;
    int c;

    for (c = *s++; c != 0; c = *s++, i++) {
        if (c >= 6 && c <= 46) {
            g_TkMenuNameEntryChars[i].on = c;
            g_TkMenuNameEntryChars[i].b1 = *s++;
            g_TkMenuNameEntryChars[i].b2 = 0;
        } else {
            g_TkMenuNameEntryChars[i].on = c;
            g_TkMenuNameEntryChars[i].b1 = 0;
        }
    }
    for (; i < 32; i++) {
        g_TkMenuNameEntryChars[i].on = 0;
    }
}

void MenuNameEntry_LoadDefaultName(int i)
{
    if (i >= 0) {
        if (TOGetFFXLang() == 0) {
            MenuNameEntry_ParseName(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[i].id));
        } else {
            MenuNameEntry_ParseName(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoIntl[i].id));
        }
    }
}

void MenuNameEntry_CharWindowInitNop(Task *window) {
}

void MenuNameEntry_CharWindowCtrlNop(Task *window) {
}

void MenuNameEntry_DrawTargetFace(Task *window)
{
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    ((void (*)(void))TkMn2DrawInitPacket)();
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 4);
    if (g_TkMenuNameEntryChrId >= 0) {
        if (g_TkMenuNameEntryChrId < 8) {
            TkMn2TransFaceTex(0);
            MenuPlayer_DrawFaceSlide(g_TkMenuNameEntryFacePos[0], g_TkMenuNameEntryFacePos[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
        } else {
            TkMn2TransFaceTex(1);
            MenuNameEntry_DrawSummonFaceSlide(g_TkMenuNameEntryFacePos[0], g_TkMenuNameEntryFacePos[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
        }
    }
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_CharWindowCanClose(Task *window) { return 1; }

Task *MenuNameEntry_OpenCharWindow(int a)
{
    Task *t = TkMenuMainAllocWindow();

    t->onRegister = MenuNameEntry_CharWindowInitNop;
    t->update = MenuNameEntry_CharWindowCtrlNop;
    t->draw = MenuNameEntry_DrawTargetFace;
    t->canClose = MenuNameEntry_CharWindowCanClose;
    t->layer = 3;
    MENU_RAW(t)->words[0] = a;
    TkMenuMainRegistWindow(t);
    g_TkMenuFaceSlideFromPos = a;
    g_TkMenuFaceSlideToPos = a;
    g_TkMenuFacePlayerPos = a;
    g_TkMenuFaceSlideRatio = 0;
    return t;
}

void MenuNameEntry_SideWindowInitNop(Task *window) {
}

void MenuNameEntry_SideWindowCtrlNop(Task *window) {
}

void MenuNameEntry_DrawSideCursor(Task *a, int x, int y) {
    if (g_TkMenuNameEntryInSide == 1) {
        x += g_TkMenuNameEntrySidePlate.rect[0];
        y += g_TkMenuNameEntrySidePlate.rect[1];
        TkMn2DrawHandCursor(x + g_TkMenuNameEntrySideNamePos.x, y + g_TkMenuNameEntrySideNamePos.y + g_TkMenuNameEntrySideCursor * g_TkMenuNameEntrySideNameStepY, 0);
    }
}

extern s32 g_TkMenuNameEntryPage;
extern s32 g_TkMenuNameEntryLastSide;
extern s32 g_TkMenuNameEntrySideFlag;
extern u8 *g_TkMenuNameEntryHelp;

void TkMn2DrawCommonPlateL(void *);

void MenuNameEntry_DrawSideNames(Task *a)
{
    FlagRec box;
    int x;
    int y;
    Pt16 *p;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    ((void (*)(void))TkMn2DrawInitPacket)();
    x = g_TkMenuNameEntrySidePlate.rect[0];
    y = g_TkMenuNameEntrySidePlate.rect[1];
    box = g_TkMenuNameEntrySidePlate;
    p = MenuNameEntry_CursorTable();
    while ((u16)p->x != 0) {
        int tx;
        int ty;
        int ox;
        int oy;
        u8 *msg;
        int w;

        box.rect[0] = x;
        box.rect[1] = y;
        TkMn2DrawCommonPlateL(&box);
        {
            Pt16s *off = &g_TkMenuNameEntrySideNamePos;
            tx = x + g_TkMenuNameEntrySideNamePos.x;
            ty = y + (s16)off->y;
            msg = TOMenuGetNameMes((u16)p->x);
        }
        w = TkMn2StringWidth(msg);
        TkMn2DrawMesL(tx, ty, msg, 0);
        if ((u16)p->y == g_TkMenuNameEntryLastSide) {
            TkMn2DrawEntryBar(0, tx, ty, w);
        }
        y += g_TkMenuNameEntrySideNameStepY;
        p++;
    }
    MenuNameEntry_DrawSideCursor(a, 0, 0);
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_SideWindowCanClose(Task *window) { return 1; }

int MenuNameEntry_SideSelectionCheck(Task *window, int a1, int action)
{
    if (a1 == 4) {
        return g_TkMenuNameEntryChars[0].on != 0;
    } else if (a1 == 3) {
        if (g_TkMenuNameEntryChrId < 0) {
            return 1;
        }
        return g_TkMenuNameEntryChars[0].on != 0;
    }
    return 1;
}

Task *MenuNameEntry_RegistWindow(void) {
    Task *t = TkMenuMainAllocWindow();

    t->onRegister = MenuNameEntry_SideWindowInitNop;
    t->update = MenuNameEntry_SideWindowCtrlNop;
    t->draw = MenuNameEntry_DrawSideNames;
    t->canClose = MenuNameEntry_SideWindowCanClose;
    t->control.check = MenuNameEntry_SideSelectionCheck;
    t->layer = 3;
    TkMenuMainRegistWindow(t);
    return t;
}

void MenuNameEntry_WindowInitNop(Task *window) {
}

/* zero-terminated id lists (three u16 per entry) */
extern u16 g_TkMenuNameEntryKeyPage2[], g_TkMenuNameEntryKeysIntl[], g_TkMenuNameEntryKeysJpEnglish[];
extern u16 *g_TkMenuNameEntryKeyPageTable[];

s32 MenuNameEntry_KeyRowCount(void)
{
    u16 *p;
    s32 n;

    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                p = g_TkMenuNameEntryKeyPageTable[g_TkMenuNameEntryPage];
            } else {
                p = g_TkMenuNameEntryKeyPage2;
            }
        } else {
            p = g_TkMenuNameEntryKeysJpEnglish;
        }
    } else {
        p = g_TkMenuNameEntryKeysIntl;
    }
    for (n = 0; *p != 0; p++) {
        n++;
    }
    return n / 3;
}

int MenuNameEntry_CursorCount(void) {
    Pt16 *p = MenuNameEntry_CursorTable();
    int n;

    for (n = 0; p->x != 0; p++) {
        n++;
    }
    return n;
}

void MenuNameEntry_SetCell(int a, int b) {
    g_TkMenuNameEntryKeyCell = a + b * 15;
}

void MenuNameEntry_TypeKey(void)
{
    U4Id4 *info = MenuNameEntry_GetCharInfo();
    u16 *tbl;
    u8 *s;
    int col;
    int len;
    int c;

    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                tbl = g_TkMenuNameEntryKeyPageTable[g_TkMenuNameEntryPage];
            } else {
                tbl = g_TkMenuNameEntryKeyPage2;
            }
        } else {
            tbl = g_TkMenuNameEntryKeysJpEnglish;
        }
    } else {
        tbl = g_TkMenuNameEntryKeysIntl;
    }
    col = g_TkMenuNameEntryKeyCell % 5;
    s = TOMenuGetNameMes(tbl[g_TkMenuNameEntryKeyCell / 5]);
    while (col > 0) {
        c = *s++;
        if ((u8)(c - 6) < 0x2A) {
            s++;
        }
        col--;
    }
    len = 0;
    do {
        if (g_TkMenuNameEntryChars[len].on == 0) {
            break;
        }
        len++;
    } while (1);
    if (len >= *(u16 *)((u8 *)info + 2)) {
        len = *(u16 *)((u8 *)info + 2) - 1;
    }
    c = *s++;
    g_TkMenuNameEntryChars[len].on = c;
    if (c >= 6 && c <= 0x2F) {
        g_TkMenuNameEntryChars[len].b1 = *s;
        g_TkMenuNameEntryChars[len].b2 = 0;
    } else {
        g_TkMenuNameEntryChars[len].b1 = 0;
    }
    g_TkMenuNameEntryChars[len + 1].on = 0;
}

void MenuNameEntry_DeleteKey(void)
{
    int i = 0;

    do {
        if (g_TkMenuNameEntryChars[i].on == 0) {
            break;
        }
        i++;
    } while (1);
    if (i != 0) {
        i--;
        g_TkMenuNameEntryChars[i].on = 0;
    }
}

void MenuNameEntry_WindowCtrl(Task *t)
{
    u32 rep;
    u32 trg;
    int rows;
    int menuCnt;
    s32 *state;

    TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    TkMn2CalcStatusBGRatio();
    rows = MenuNameEntry_KeyRowCount();
    menuCnt = MenuNameEntry_CursorCount();
    while (g_TkMenuNameEntryKeyCell >= rows * 15) {
        g_TkMenuNameEntryKeyCell -= 15;
    }
    state = &t->state;
    switch (*state) {
    case 0:
        TkMenuSetHelpMessage(g_TkMenuNameEntryHelp);
        *state = 1;
    case 1:
        TkMenuSetHelpMessage(g_TkMenuNameEntryHelp);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *state = 2;
        }
        break;
    case 2:
        TkMn2SetMainFrameRatioDiff(-0x10);
        *state = 4;
    case 3:
        *state = 4;
    case 4:
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && g_TkMenuNameEntryChrId < 0) {
            if (trg & 4) {
                goto dec_tab; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (trg & 1) {
            dec_tab:
                PLAY_SE(0x80000004);
                g_TkMenuNameEntryPage--;
                if (g_TkMenuNameEntryPage < 0) {
                    g_TkMenuNameEntryPage = 2;
                }
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
                rows = MenuNameEntry_KeyRowCount();
                break;
            } else if (trg & 0xA) {
                PLAY_SE(0x80000004);
                g_TkMenuNameEntryPage++;
                if (g_TkMenuNameEntryPage >= 3) {
                    g_TkMenuNameEntryPage = 0;
                }
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
                rows = MenuNameEntry_KeyRowCount();
                break;
            }
        }
        if (trg & 0x800) {
            MenuNameEntry_CursorTable();
            PLAY_SE(0x80000001);
            if (g_TkMenuNameEntryInSide != 1) {
                g_TkMenuNameEntryInSide = 1;
                g_TkMenuNameEntrySideFlag = 1;
                if (TOGetFFXLang() == 0) {
                    if (MsGetSaveConfigEnglish() == 0) {
                        if (g_TkMenuNameEntryChrId < 0) {
                            g_TkMenuNameEntrySideCursor = 3;
                        } else {
                            g_TkMenuNameEntrySideCursor = 1;
                        }
                    } else {
                        if (g_TkMenuNameEntryChrId < 0) {
                            g_TkMenuNameEntrySideCursor = 1;
                        } else {
                            g_TkMenuNameEntrySideCursor = 1;
                        }
                    }
                } else {
                    g_TkMenuNameEntrySideCursor = 1;
                }
            } else {
                g_TkMenuNameEntryInSide = 0;
                g_TkMenuNameEntrySideFlag = 1;
            }
            break;
        }
        if (trg & 0x100) {
            MenuNameEntry_CursorTable();
            PLAY_SE(0x80000001);
            if (g_TkMenuNameEntryInSide != 1) {
                g_TkMenuNameEntryInSide = 1;
                g_TkMenuNameEntrySideFlag = 1;
            } else {
                g_TkMenuNameEntryInSide = 0;
                g_TkMenuNameEntrySideFlag = 1;
            }
            break;
        }
        if (g_TkMenuNameEntryInSide != 0) {
            if (trg & 0x20) {
                u16 id = MenuNameEntry_CursorTable()[g_TkMenuNameEntrySideCursor].y;

                switch (id) {
                case 0:
                case 1:
                case 2:
                    MenuNameEntry_SetCell(0, g_TkMenuNameEntryKeyCell / 15);
                    g_TkMenuNameEntryInSide = 0;
                    PLAY_SE(0x80000001);
                    g_TkMenuNameEntryPage = id;
                    g_TkMenuNameEntryLastSide = id;
                    break;
                case 3:
                    g_TkMenuNameEntryLastSide = id;
                    if (g_TkMenuNameEntryChrId < 0) {
                        PLAY_SE(0x80000001);
                        *state = 5;
                    } else if (g_TkMenuNameEntryChars[0].on != 0) {
                        PLAY_SE(0x80000001);
                        *state = 7;
                        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                    } else {
                        PLAY_SE(0x80000003);
                    }
                    break;
                case 5:
                    g_TkMenuNameEntryLastSide = id;
                    PLAY_SE(0x80000001);
                    MenuNameEntry_LoadDefaultName(g_TkMenuNameEntryChrId);
                    break;
                case 4:
                    g_TkMenuNameEntryLastSide = id;
                    if (g_TkMenuNameEntryChars[0].on != 0) {
                        PLAY_SE(0x80000004);
                        MenuNameEntry_DeleteKey();
                    } else {
                        PLAY_SE(0x80000003);
                    }
                    break;
                case 6:
                    break;
                }
            }
            if (rep & 0x1000) {
                g_TkMenuNameEntrySideCursor--;
                if (g_TkMenuNameEntrySideCursor < 0) {
                    g_TkMenuNameEntrySideCursor = menuCnt - 1;
                }
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x4000) {
                g_TkMenuNameEntrySideCursor++;
                if (g_TkMenuNameEntrySideCursor >= menuCnt) {
                    g_TkMenuNameEntrySideCursor = 0;
                }
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x2000) {
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
                if (g_TkMenuNameEntrySideFlag == 0) {
                    MenuNameEntry_SetCell(0, g_TkMenuNameEntryKeyCell / 15);
                }
                g_TkMenuNameEntryInSide = 0;
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x8000) {
                g_TkMenuNameEntrySideCursor = g_TkMenuNameEntryPage;
                g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
                if (g_TkMenuNameEntrySideFlag == 0) {
                    MenuNameEntry_SetCell(14, g_TkMenuNameEntryKeyCell / 15);
                }
                g_TkMenuNameEntryInSide = 0;
                SndSepPlaySimple(0x80000001);
            }
        } else {
            int col = g_TkMenuNameEntryKeyCell % 15;
            int row = g_TkMenuNameEntryKeyCell / 15;

            if (trg & 0x20) {
                PLAY_SE(0x80000001);
                MenuNameEntry_TypeKey();
            } else if (trg & 0x40) {
                if (g_TkMenuNameEntryChars[0].on != 0) {
                    PLAY_SE(0x80000004);
                    MenuNameEntry_DeleteKey();
                } else {
                    PLAY_SE(0x80000003);
                }
            } else if (rep & 0x1000) {
                int r = row - 1;

                if (r < 0) {
                    r = rows - 1;
                }
                PLAY_SE(0x80000001);
                MenuNameEntry_SetCell(col, r);
            } else if (rep & 0x4000) {
                int r = row + 1;

                if (r >= rows) {
                    r = 0;
                }
                PLAY_SE(0x80000001);
                MenuNameEntry_SetCell(col, r);
            } else if (rep & 0x8000) {
                if (col == 0) {
                    g_TkMenuNameEntrySideFlag = 0;
                    g_TkMenuNameEntryInSide = 1;
                } else {
                    col--;
                }
                PLAY_SE(0x80000001);
                MenuNameEntry_SetCell(col, row);
            } else if (rep & 0x2000) {
                if (col < 14) {
                    col++;
                } else {
                    g_TkMenuNameEntrySideFlag = 0;
                    g_TkMenuNameEntryInSide = 1;
                }
                PLAY_SE(0x80000001);
                MenuNameEntry_SetCell(col, row);
            }
        }
        break;
    case 7: {
        u8 *m0 = TOMenuGetNameMes(0x2008);
        u8 *m1 = TOMenuGetNameMes(0x2009);
        u8 *m2 = TOMenuGetNameMes(0x200A);

        TkMenuOpenSubCmdWindow(m0, m1, m2);
        TOMenuGetYesNoWindow()->layer = 5;
        *state = 8;
        break;
    }
    case 8: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0) {
            if (yn->selectionStep < 0) {
                ((int (*)(void))TOMenuCloseYesNoWindow)();
                *state = 3;
            } else if (yn->selectionStep != 0) {
                int sel = yn->selection;

                ((int (*)(void))TOMenuCloseYesNoWindow)();
                switch (sel) {
                case 0:
                    *state = 5;
                    break;
                case 1:
                    *state = 3;
                    break;
                }
            }
        }
        break;
    }
    case 5:
        MenuNameEntry_Commit();
        *state = 6;
        break;
    case 6:
        *state = 9;
        break;
    case 9:
        if ((TkMenuMainGetMenuActiveMask() & 8) == 0) {
            TkMn2SetMainFrameRatioDiff(0x10);
        }
        *state = 10;
    case 10:
        if ((TkMenuMainGetMenuActiveMask() & 8) != 0 || TkMn2GetMainFrameRatio() >= 0x80) {
            if (t->data.status.background != 0) {
                t->data.status.background->closeRequested = 1;
            }
            t->data.status.panel->closeRequested = 1;
            t->itemCount = 1;
            *state = 11;
        }
        break;
    case 11:
        break;
    }
done:
    while (g_TkMenuNameEntryKeyCell >= rows * 15) {
        g_TkMenuNameEntryKeyCell -= 15;
    }
}

extern s32 g_TkMenuNameEntryKeyColWidth;
extern s32 g_TkMenuNameEntryKeyRowHeight;
extern s16 g_TkMenuNameEntryKeyBlockPos0[];
extern s16 g_TkMenuNameEntryKeyBlockPos1[];
extern s16 g_TkMenuNameEntryKeyBlockPos2[];

void MenuNameEntry_DrawKeyCursor(Task *unused, int a1, int a2)
{
    int idx = g_TkMenuNameEntryKeyCell;
    int col = idx % 15;
    int x = a1 + (col % 5) * g_TkMenuNameEntryKeyColWidth;
    int y = a2 + (idx / 15) * g_TkMenuNameEntryKeyRowHeight;
    int flag;

    switch (col / 5) {
    case 0:
        x += g_TkMenuNameEntryKeyBlockPos0[0];
        y += g_TkMenuNameEntryKeyBlockPos0[1];
        break;
    case 1:
        x += g_TkMenuNameEntryKeyBlockPos1[0];
        y += g_TkMenuNameEntryKeyBlockPos1[1];
        break;
    case 2:
        x += g_TkMenuNameEntryKeyBlockPos2[0];
        y += g_TkMenuNameEntryKeyBlockPos2[1];
        break;
    }
    flag = (g_TkMenuNameEntryInSide != 0);
    if (flag == 0) {
        TkMn2DrawHandCursor(x, y, flag);
    }
}

void MenuNameEntry_DrawTypedName(Task *unused)
{
    FlagRec box;
    u16 *info;
    int off;
    int x;
    int y;
    int y2;
    int i;

    info = (u16 *)MenuNameEntry_GetCharInfo();
    box = g_TkMenuNameEntryKeyUsePlate;
    __asm__("" : "+m"(box) : "r"(off));
    TkMn2DrawCommonWindow(&box);
    off = ((10 - info[1]) * g_TkMenuNameEntryKeyColWidth) / 2;
    x = off + (g_TkMenuNameEntryKeyUsePosB[0] + box.rect[0]);
    y = box.rect[1] + g_TkMenuNameEntryKeyUsePosB[1];
    for (i = 0; i < info[1]; i++) {
        char *s = (char *)&g_TkMenuNameEntryChars[i];
        if (*s == 0) {
            break;
        }
        TkMn2DrawMesL(x, y, s, 0);
        x += g_TkMenuNameEntryKeyColWidth;
    }
    x = off + (g_TkMenuNameEntryKeyUsePosA[0] + box.rect[0]);
    y = box.rect[1] + g_TkMenuNameEntryKeyUsePosA[1];
    y2 = box.rect[1] + g_TkMenuNameEntryKeyUsePosB[1];
    for (i = 0; i < info[1]; i++) {
        TkMn2DrawRect(x, y, g_TkMenuNameEntryKeyUseCellRect[2], g_TkMenuNameEntryKeyUseCellRect[3], g_TkMenuNameEntryKeyUseColor, g_TkMenuNameEntryKeyUseColor);
        if (g_TkMenuNameEntryChars[i].on != 0 && g_TkMenuNameEntryChars[i + 1].on == 0) {
            TkMn2DrawWindowEntryBar(1, x, y2, g_TkMenuNameEntryKeyUseCellRect[2]);
        }
        x += g_TkMenuNameEntryKeyColWidth;
    }
}

void MenuNameEntry_DrawKeys(Task *unused)
{
    u8 ch[4];
    u16 *tbl;
    int x = 0;
    int y = 0;
    int idx;

    if (TOGetFFXLang() == 0) {
        if (MsGetSaveConfigEnglish() == 0) {
            if (g_TkMenuNameEntryChrId < 0) {
                tbl = g_TkMenuNameEntryKeyPageTable[g_TkMenuNameEntryPage];
            } else {
                tbl = g_TkMenuNameEntryKeyPage2;
            }
        } else {
            tbl = g_TkMenuNameEntryKeysJpEnglish;
        }
    } else {
        tbl = g_TkMenuNameEntryKeysIntl;
    }
    idx = 0;
    while (1) {
        u16 id;
        u8 *s;
        int sx;
        u8 c;

        switch (idx % 3) {
        case 0:
            x = g_TkMenuNameEntryKeyBlockPos0[0];
            y = g_TkMenuNameEntryKeyBlockPos0[1];
            break;
        case 1:
            x = g_TkMenuNameEntryKeyBlockPos1[0];
            y = g_TkMenuNameEntryKeyBlockPos1[1];
            break;
        case 2:
            x = g_TkMenuNameEntryKeyBlockPos2[0];
            y = g_TkMenuNameEntryKeyBlockPos2[1];
            break;
        }
        y += g_TkMenuNameEntryKeyRowHeight * (idx / 3);
        id = *tbl++;
        if (id == 0) {
            break;
        }
        s = TOMenuGetNameMes(id);
        sx = x;
        while ((c = *s++) != 0) {
            if (c >= 6 && c <= 0x2F) {
                ch[0] = c;
                ch[1] = *s++;
                ch[2] = 0;
            } else {
                ch[0] = c;
                ch[1] = 0;
            }
            TkMn2DrawMesL(sx, y, ch, 0);
            sx += g_TkMenuNameEntryKeyColWidth;
        }
        idx++;
    }
}

void MenuNameEntry_Draw(Task *a)
{
    FlagRec box;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    ((void (*)(void))TkMn2DrawInitPacket)(); /* DEBT(CAST): the original call site sees a void declaration */
    box = g_TkMenuNameEntryFramePlate;
    TkMn2DrawCommonWindow(&box);
    MenuNameEntry_DrawTypedName(a);
    MenuNameEntry_DrawKeys(a);
    MenuNameEntry_DrawKeyCursor(a, 0, 0);
    TkMn2DrawKickSyncPacket();
}

int MenuNameEntry_WindowCanClose(Task *window) { return 1; }

extern char g_TkMenuNameEntryEmptyName[];
int TkMn2GetMenuMode(void);
void TkMn2InitStatusBG(void);

Task *TkMenuOpenNameEntryWindow(int a0, int a1)
{
    Task *t;

    if ((u32)a1 >= 0x12) {
        a1 = -1;
        a0 = 1;
    }
    g_TkMenuNameEntryHelp = 0;
    if (a1 < 0) {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(0x200C);
    } else if ((TkMn2GetMenuMode() & 0x80000) != 0 && a1 >= 8) {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(0x204E);
    } else {
        g_TkMenuNameEntryHelp = TOMenuGetNameMes(0x200B);
    }
    TkMn2InitStatusBG();
    SET_ANGLE_I(0x155);
    t = TkMenuMainAllocWindow();
    t->data.status.mode = a0;
    t->data.status.color = a1;
    t->onRegister = MenuNameEntry_WindowInitNop;
    t->update = MenuNameEntry_WindowCtrl;
    t->draw = MenuNameEntry_Draw;
    t->canClose = MenuNameEntry_WindowCanClose;
    t->layer = 4;
    TkMenuMainRegistWindow(t);
    g_TkMenuNameEntryChrId = a1;
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && g_TkMenuNameEntryChrId >= 0) {
        g_TkMenuNameEntryPage = 2;
    } else {
        g_TkMenuNameEntryPage = 0;
    }
    g_TkMenuNameEntryLastSide = g_TkMenuNameEntryPage;
    g_TkMenuNameEntryKeyCell = 0;
    if (a0 == 0) {
        t->data.status.background = MenuNameEntry_OpenCharWindow(a1);
        g_TkMenuNameEntryInSide = 1;
        if (TOGetFFXLang() == 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                if (g_TkMenuNameEntryChrId < 0) {
                    g_TkMenuNameEntrySideCursor = 0;
                } else {
                    g_TkMenuNameEntrySideCursor = 1;
                }
            } else {
                g_TkMenuNameEntrySideCursor = 1;
            }
        } else {
            g_TkMenuNameEntrySideCursor = 1;
        }
    } else {
        t->data.status.background = 0;
        g_TkMenuNameEntryInSide = 0;
        g_TkMenuNameEntrySideCursor = 0;
    }
    MenuNameEntry_LoadLayout();
    TkMn2GetStatusPos();
    t->data.status.panel = MenuNameEntry_RegistWindow();
    if (a1 >= 0) {
        MenuNameEntry_ParseName(TOGetSaveChrName(a1));
    } else {
        TkGetSaveEventAddress();
        MenuNameEntry_ParseName((u8 *)g_TkMenuNameEntryEmptyName);
    }
    g_TkMenuNameEntryWindow = (R5A *)t;
    return t;
}

void MenuNameEntry_SleepWhenDone(void)
{
    if (g_TkMenuNameEntryWindow->h30 != 0) {
        TkMenuMainSleepMenu(0xE);
        TOClearAllEntries();
    }
}
