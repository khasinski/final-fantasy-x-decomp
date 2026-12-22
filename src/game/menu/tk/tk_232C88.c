/* tu_258 0x232c88-0x234910: low; ~Tk (config/tu_map.tsv) */
#define func_00225E70 _hdr_func_00225E70
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#undef func_00225E70

extern U4Id4 D_00325BA8;
extern U4Id4 D_00325BB0;

U4Id4 *MenuItem_CellTable(void)
{
    if (D_00693E20 < 0) {
        if (TOGetFFXLang() == 0) {
            if (func_001BD360() == 0) {
                return &D_00325BA8;
            }
            return &D_00325BB0;
        }
        return &D_00325BB0;
    }
    if (TOGetFFXLang() == 0) {
        if (func_001BD360() == 0) {
            return &D_00325B18[D_00693E20];
        }
        return &D_00325B18[D_00693E20];
    }
    return &D_00325B60[D_00693E20];
}

Pt16 *MenuItem_CursorTable(void)
{
    if (TOGetFFXLang() == 0) {
        if (func_001BD360() == 0) {
            if (D_00693E20 < 0) {
                return D_00325C20;
            }
            return D_00325BF0;
        }
        if (D_00693E20 < 0) {
            return D_00325C38;
        }
        return D_00325BD8;
    }
    if (D_00693E20 < 0) {
        return D_00325C38;
    }
    return D_00325BD8;
}

void MenuNameEntry_LoadLayout(void)
{
    TkMn2GetCommonPlate(&D_00693F18, D_00572080, D_00572090, D_00572090, 0xDA, 0xDB);
    TkMn2GetCommonPlate(&D_00693F30, D_005720A0, D_005720B0, D_005720C0, 0, 0);
    TkMn2GetCommonPlate(&D_00693F48, D_005720D0, D_005720E0, D_005720E0, 0, 0);
    D_00693ED4 = V5_TkMn2SeqGetNum_int(D_005720F0);
    D_00693EEC = V5_TkMn2SeqGetNum_int(D_00572100);
    D_00693EF0 = V5_TkMn2SeqGetNum_int(D_00572110);
    D_00693EE4 = TkMn2SeqGetColor(D_00572120);
    TkMn2SeqGetPos(D_00572130, D_00693EC8);
    TkMn2SeqGetPos(D_00572140, &D_00693ED0);
    TkMn2SeqGetPos(D_00572150, D_00693EE0);
    TkMn2SeqGetPos(D_00572160, D_00693EE8);
    TkMn2SeqGetPos(D_00572170, D_00693EF8);
    TkMn2SeqGetPos(D_00572180, D_00693F00);
    TkMn2SeqGetPos(D_00572190, D_00693F08);
    TkMn2SeqGetPos(D_005721A0, D_00693F10);
    TkMn2SeqGetRect(D_005721A8, D_00693ED8);
}

void MenuNameEntry_Commit(void)
{
    u8 buf[4];
    u8 *p;
    u8 c;
    int i;

    if (D_00693E20 >= 0) {
        p = (u8 *)MsGetSaveChrName(D_00693E20);
    } else {
        p = (u8 *)TkGetSaveEventAddress() + 0xEC;
    }
    i = 0;
    for (c = D_00693E48[0].on; c != 0; c = D_00693E48[i].on) {
        if (D_00693E20 >= 0 && TOGetFFXLang() == 0 && func_001BD360() == 0) {
            *(s32 *)buf = 0;
            Atel_NameToLang1((u8 *)&D_00693E48[i], buf);
            i++;
            *p++ = buf[0];
        } else {
            *p++ = c;
            if (c >= 6 && c <= 47) {
                *p++ = D_00693E48[i].b1;
            }
            i++;
        }
    }
    *p = 0;
}

void Menu_ParseItemKeys(u8 *s)
{
    int i = 0;
    int c;

    for (c = *s++; c != 0; c = *s++, i++) {
        if (c >= 6 && c <= 46) {
            D_00693E48[i].on = c;
            D_00693E48[i].b1 = *s++;
            D_00693E48[i].b2 = 0;
        } else {
            D_00693E48[i].on = c;
            D_00693E48[i].b1 = 0;
        }
    }
    for (; i < 32; i++) {
        D_00693E48[i].on = 0;
    }
}

void MenuItem_LoadTargetKeys(int i)
{
    if (i >= 0) {
        if (TOGetFFXLang() == 0) {
            Menu_ParseItemKeys(TOMenuGetNameMes(D_00325B18[i].id));
        } else {
            Menu_ParseItemKeys(TOMenuGetNameMes(D_00325B60[i].id));
        }
    }
}

void func_00233198(Task *window) {
}

void func_002331A0(Task *window) {
}

void MenuItem_DrawTargetFace(Task *window)
{
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    ((void (*)(void))TkMn2DrawInitPacket)();
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 4);
    if (D_00693E20 >= 0) {
        if (D_00693E20 < 8) {
            func_00225E70(0);
            MenuPlayer_DrawFaceSlide(D_00693EC8[0], D_00693EC8[1], D_003258C8, D_003258CC, D_003258D0);
        } else {
            func_00225E70(1);
            MenuNameEntry_DrawCharFaceSlide(D_00693EC8[0], D_00693EC8[1], D_003258C8, D_003258CC, D_003258D0);
        }
    }
    func_00225B00();
}

int func_00233278(Task *window) { return 1; }

Task *MenuNameEntry_OpenCharWindow(int a)
{
    Task *t = TkMenuMainAllocWindow();

    t->onRegister = func_00233198;
    t->update = func_002331A0;
    t->draw = MenuItem_DrawTargetFace;
    t->canClose = func_00233278;
    t->layer = 3;
    MENU_RAW(t)->words[0] = a;
    TkMenuMainRegistWindow(t);
    D_003258CC = a;
    D_003258D0 = a;
    D_003258D4 = a;
    D_003258C8 = 0;
    return t;
}

void func_00233318(Task *window) {
}

void func_00233320(Task *window) {
}

void MenuItem_DrawCellCursor(Task *a, int x, int y) {
    if (D_00693E38 == 1) {
        x += D_00693F18.rect[0];
        y += D_00693F18.rect[1];
        func_002270F8(x + D_00693ED0.x, y + D_00693ED0.y + D_00693E34 * D_00693ED4, 0);
    }
}

extern s32 D_00693E24;
extern s32 D_00693E28;
extern s32 D_00693E2C;
extern u8 *D_00693E3C;

void TkMn2DrawCommonPlateL(void *);

void MenuItem_DrawTargetNames(Task *a)
{
    FlagRec box;
    int x;
    int y;
    Pt16 *p;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    ((void (*)(void))TkMn2DrawInitPacket)();
    x = D_00693F18.rect[0];
    y = D_00693F18.rect[1];
    box = D_00693F18;
    p = MenuItem_CursorTable();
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
            Pt16s *off = &D_00693ED0;
            tx = x + D_00693ED0.x;
            ty = y + (s16)off->y;
            msg = TOMenuGetNameMes((u16)p->x);
        }
        w = TkMn2StringWidth(msg);
        TkMn2DrawMesL(tx, ty, msg, 0);
        if ((u16)p->y == D_00693E28) {
            func_00225BE8(0, tx, ty, w);
        }
        y += D_00693ED4;
        p++;
    }
    MenuItem_DrawCellCursor(a, 0, 0);
    func_00225B00();
}

int func_00233518(Task *window) { return 1; }

int MenuItem_IsUsable2(Task *window, int a1, int action)
{
    if (a1 == 4) {
        return D_00693E48[0].on != 0;
    } else if (a1 == 3) {
        if (D_00693E20 < 0) {
            return 1;
        }
        return D_00693E48[0].on != 0;
    }
    return 1;
}

Task *MenuNameEntry_RegistWindow(void) {
    Task *t = TkMenuMainAllocWindow();

    t->onRegister = func_00233318;
    t->update = func_00233320;
    t->draw = MenuItem_DrawTargetNames;
    t->canClose = func_00233518;
    t->control.check = MenuItem_IsUsable2;
    t->layer = 3;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_002335D8(Task *window) {
}

/* zero-terminated id lists (three u16 per entry) */
extern u16 D_00325C98[], D_00325CC0[], D_00325D00[];
extern u16 *D_00325D28[];

s32 MenuItem_KeyRowCount(void)
{
    u16 *p;
    s32 n;

    if (TOGetFFXLang() == 0) {
        if (func_001BD360() == 0) {
            if (D_00693E20 < 0) {
                p = D_00325D28[D_00693E24];
            } else {
                p = D_00325C98;
            }
        } else {
            p = D_00325D00;
        }
    } else {
        p = D_00325CC0;
    }
    for (n = 0; *p != 0; p++) {
        n++;
    }
    return n / 3;
}

int MenuItem_CursorCount(void) {
    Pt16 *p = MenuItem_CursorTable();
    int n;

    for (n = 0; p->x != 0; p++) {
        n++;
    }
    return n;
}

void MenuItem_SetCell(int a, int b) {
    D_00693E30 = a + b * 15;
}

void MenuItem_TypeKey(void)
{
    U4Id4 *info = MenuItem_CellTable();
    u16 *tbl;
    u8 *s;
    int col;
    int len;
    int c;

    if (TOGetFFXLang() == 0) {
        if (func_001BD360() == 0) {
            if (D_00693E20 < 0) {
                tbl = D_00325D28[D_00693E24];
            } else {
                tbl = D_00325C98;
            }
        } else {
            tbl = D_00325D00;
        }
    } else {
        tbl = D_00325CC0;
    }
    col = D_00693E30 % 5;
    s = TOMenuGetNameMes(tbl[D_00693E30 / 5]);
    while (col > 0) {
        c = *s++;
        if ((u8)(c - 6) < 0x2A) {
            s++;
        }
        col--;
    }
    len = 0;
    do {
        if (D_00693E48[len].on == 0) {
            break;
        }
        len++;
    } while (1);
    if (len >= *(u16 *)((u8 *)info + 2)) {
        len = *(u16 *)((u8 *)info + 2) - 1;
    }
    c = *s++;
    D_00693E48[len].on = c;
    if (c >= 6 && c <= 0x2F) {
        D_00693E48[len].b1 = *s;
        D_00693E48[len].b2 = 0;
    } else {
        D_00693E48[len].b1 = 0;
    }
    D_00693E48[len + 1].on = 0;
}

void MenuNameEntry_DeleteKey(void)
{
    int i = 0;

    do {
        if (D_00693E48[i].on == 0) {
            break;
        }
        i++;
    } while (1);
    if (i != 0) {
        i--;
        D_00693E48[i].on = 0;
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
    rows = MenuItem_KeyRowCount();
    menuCnt = MenuItem_CursorCount();
    while (D_00693E30 >= rows * 15) {
        D_00693E30 -= 15;
    }
    state = &t->state;
    switch (*state) {
    case 0:
        TkMenuSetHelpMessage(D_00693E3C);
        *state = 1;
    case 1:
        TkMenuSetHelpMessage(D_00693E3C);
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
        if (TOGetFFXLang() == 0 && func_001BD360() == 0 && D_00693E20 < 0) {
            if (trg & 4) {
                goto dec_tab; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (trg & 1) {
            dec_tab:
                PLAY_SE(0x80000004);
                D_00693E24--;
                if (D_00693E24 < 0) {
                    D_00693E24 = 2;
                }
                D_00693E34 = D_00693E24;
                D_00693E28 = D_00693E24;
                rows = MenuItem_KeyRowCount();
                break;
            } else if (trg & 0xA) {
                PLAY_SE(0x80000004);
                D_00693E24++;
                if (D_00693E24 >= 3) {
                    D_00693E24 = 0;
                }
                D_00693E34 = D_00693E24;
                D_00693E28 = D_00693E24;
                rows = MenuItem_KeyRowCount();
                break;
            }
        }
        if (trg & 0x800) {
            MenuItem_CursorTable();
            PLAY_SE(0x80000001);
            if (D_00693E38 != 1) {
                D_00693E38 = 1;
                D_00693E2C = 1;
                if (TOGetFFXLang() == 0) {
                    if (func_001BD360() == 0) {
                        if (D_00693E20 < 0) {
                            D_00693E34 = 3;
                        } else {
                            D_00693E34 = 1;
                        }
                    } else {
                        if (D_00693E20 < 0) {
                            D_00693E34 = 1;
                        } else {
                            D_00693E34 = 1;
                        }
                    }
                } else {
                    D_00693E34 = 1;
                }
            } else {
                D_00693E38 = 0;
                D_00693E2C = 1;
            }
            break;
        }
        if (trg & 0x100) {
            MenuItem_CursorTable();
            PLAY_SE(0x80000001);
            if (D_00693E38 != 1) {
                D_00693E38 = 1;
                D_00693E2C = 1;
            } else {
                D_00693E38 = 0;
                D_00693E2C = 1;
            }
            break;
        }
        if (D_00693E38 != 0) {
            if (trg & 0x20) {
                u16 id = MenuItem_CursorTable()[D_00693E34].y;

                switch (id) {
                case 0:
                case 1:
                case 2:
                    MenuItem_SetCell(0, D_00693E30 / 15);
                    D_00693E38 = 0;
                    PLAY_SE(0x80000001);
                    D_00693E24 = id;
                    D_00693E28 = id;
                    break;
                case 3:
                    D_00693E28 = id;
                    if (D_00693E20 < 0) {
                        PLAY_SE(0x80000001);
                        *state = 5;
                    } else if (D_00693E48[0].on != 0) {
                        PLAY_SE(0x80000001);
                        *state = 7;
                        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                    } else {
                        PLAY_SE(0x80000003);
                    }
                    break;
                case 5:
                    D_00693E28 = id;
                    PLAY_SE(0x80000001);
                    MenuItem_LoadTargetKeys(D_00693E20);
                    break;
                case 4:
                    D_00693E28 = id;
                    if (D_00693E48[0].on != 0) {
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
                D_00693E34--;
                if (D_00693E34 < 0) {
                    D_00693E34 = menuCnt - 1;
                }
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x4000) {
                D_00693E34++;
                if (D_00693E34 >= menuCnt) {
                    D_00693E34 = 0;
                }
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x2000) {
                D_00693E34 = D_00693E24;
                D_00693E28 = D_00693E24;
                if (D_00693E2C == 0) {
                    MenuItem_SetCell(0, D_00693E30 / 15);
                }
                D_00693E38 = 0;
                SndSepPlaySimple(0x80000001);
            } else if (rep & 0x8000) {
                D_00693E34 = D_00693E24;
                D_00693E28 = D_00693E24;
                if (D_00693E2C == 0) {
                    MenuItem_SetCell(14, D_00693E30 / 15);
                }
                D_00693E38 = 0;
                SndSepPlaySimple(0x80000001);
            }
        } else {
            int col = D_00693E30 % 15;
            int row = D_00693E30 / 15;

            if (trg & 0x20) {
                PLAY_SE(0x80000001);
                MenuItem_TypeKey();
            } else if (trg & 0x40) {
                if (D_00693E48[0].on != 0) {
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
                MenuItem_SetCell(col, r);
            } else if (rep & 0x4000) {
                int r = row + 1;

                if (r >= rows) {
                    r = 0;
                }
                PLAY_SE(0x80000001);
                MenuItem_SetCell(col, r);
            } else if (rep & 0x8000) {
                if (col == 0) {
                    D_00693E2C = 0;
                    D_00693E38 = 1;
                } else {
                    col--;
                }
                PLAY_SE(0x80000001);
                MenuItem_SetCell(col, row);
            } else if (rep & 0x2000) {
                if (col < 14) {
                    col++;
                } else {
                    D_00693E2C = 0;
                    D_00693E38 = 1;
                }
                PLAY_SE(0x80000001);
                MenuItem_SetCell(col, row);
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
    while (D_00693E30 >= rows * 15) {
        D_00693E30 -= 15;
    }
}

extern s32 D_00693EEC;
extern s32 D_00693EF0;
extern s16 D_00693EF8[];
extern s16 D_00693F00[];
extern s16 D_00693F08[];

void MenuItem_DrawKeyCursor(Task *unused, int a1, int a2)
{
    int idx = D_00693E30;
    int col = idx % 15;
    int x = a1 + (col % 5) * D_00693EEC;
    int y = a2 + (idx / 15) * D_00693EF0;
    int flag;

    switch (col / 5) {
    case 0:
        x += D_00693EF8[0];
        y += D_00693EF8[1];
        break;
    case 1:
        x += D_00693F00[0];
        y += D_00693F00[1];
        break;
    case 2:
        x += D_00693F08[0];
        y += D_00693F08[1];
        break;
    }
    flag = (D_00693E38 != 0);
    if (flag == 0) {
        func_002270F8(x, y, flag);
    }
}

void MenuItem_DrawKeyUseCells(Task *unused)
{
    FlagRec box;
    u16 *info;
    int off;
    int x;
    int y;
    int y2;
    int i;

    info = (u16 *)MenuItem_CellTable();
    box = D_00693F48;
    __asm__("" : "+m"(box) : "r"(off));
    TkMn2DrawCommonWindow(&box);
    off = ((10 - info[1]) * D_00693EEC) / 2;
    x = off + (D_00693EE8[0] + box.rect[0]);
    y = box.rect[1] + D_00693EE8[1];
    for (i = 0; i < info[1]; i++) {
        char *s = (char *)&D_00693E48[i];
        if (*s == 0) {
            break;
        }
        TkMn2DrawMesL(x, y, s, 0);
        x += D_00693EEC;
    }
    x = off + (D_00693EE0[0] + box.rect[0]);
    y = box.rect[1] + D_00693EE0[1];
    y2 = box.rect[1] + D_00693EE8[1];
    for (i = 0; i < info[1]; i++) {
        TkMn2DrawRect(x, y, D_00693ED8[2], D_00693ED8[3], D_00693EE4, D_00693EE4);
        if (D_00693E48[i].on != 0 && D_00693E48[i + 1].on == 0) {
            func_00225C70(1, x, y2, D_00693ED8[2]);
        }
        x += D_00693EEC;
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
        if (func_001BD360() == 0) {
            if (D_00693E20 < 0) {
                tbl = D_00325D28[D_00693E24];
            } else {
                tbl = D_00325C98;
            }
        } else {
            tbl = D_00325D00;
        }
    } else {
        tbl = D_00325CC0;
    }
    idx = 0;
    while (1) {
        u16 id;
        u8 *s;
        int sx;
        u8 c;

        switch (idx % 3) {
        case 0:
            x = D_00693EF8[0];
            y = D_00693EF8[1];
            break;
        case 1:
            x = D_00693F00[0];
            y = D_00693F00[1];
            break;
        case 2:
            x = D_00693F08[0];
            y = D_00693F08[1];
            break;
        }
        y += D_00693EF0 * (idx / 3);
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
            sx += D_00693EEC;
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
    box = D_00693F30;
    TkMn2DrawCommonWindow(&box);
    MenuItem_DrawKeyUseCells(a);
    MenuNameEntry_DrawKeys(a);
    MenuItem_DrawKeyCursor(a, 0, 0);
    func_00225B00();
}

int func_002346D0(Task *window) { return 1; }

extern char D_00572210[];
int TkMn2GetMenuMode(void);
void TkMn2InitStatusBG(void);

Task *TkMenuOpenNameEntryWindow(int a0, int a1)
{
    Task *t;

    if ((u32)a1 >= 0x12) {
        a1 = -1;
        a0 = 1;
    }
    D_00693E3C = 0;
    if (a1 < 0) {
        D_00693E3C = TOMenuGetNameMes(0x200C);
    } else if ((TkMn2GetMenuMode() & 0x80000) != 0 && a1 >= 8) {
        D_00693E3C = TOMenuGetNameMes(0x204E);
    } else {
        D_00693E3C = TOMenuGetNameMes(0x200B);
    }
    TkMn2InitStatusBG();
    SET_ANGLE_I(0x155);
    t = TkMenuMainAllocWindow();
    t->data.status.mode = a0;
    t->data.status.color = a1;
    t->onRegister = func_002335D8;
    t->update = MenuNameEntry_WindowCtrl;
    t->draw = MenuNameEntry_Draw;
    t->canClose = func_002346D0;
    t->layer = 4;
    TkMenuMainRegistWindow(t);
    D_00693E20 = a1;
    if (TOGetFFXLang() == 0 && func_001BD360() == 0 && D_00693E20 >= 0) {
        D_00693E24 = 2;
    } else {
        D_00693E24 = 0;
    }
    D_00693E28 = D_00693E24;
    D_00693E30 = 0;
    if (a0 == 0) {
        t->data.status.background = MenuNameEntry_OpenCharWindow(a1);
        D_00693E38 = 1;
        if (TOGetFFXLang() == 0) {
            if (func_001BD360() == 0) {
                if (D_00693E20 < 0) {
                    D_00693E34 = 0;
                } else {
                    D_00693E34 = 1;
                }
            } else {
                D_00693E34 = 1;
            }
        } else {
            D_00693E34 = 1;
        }
    } else {
        t->data.status.background = 0;
        D_00693E38 = 0;
        D_00693E34 = 0;
    }
    MenuNameEntry_LoadLayout();
    TkMn2GetStatusPos();
    t->data.status.panel = MenuNameEntry_RegistWindow();
    if (a1 >= 0) {
        Menu_ParseItemKeys(TOGetSaveChrName(a1));
    } else {
        TkGetSaveEventAddress();
        Menu_ParseItemKeys((u8 *)D_00572210);
    }
    D_00693E40 = (R5A *)t;
    return t;
}

void MenuNameEntry_SleepWhenDone(void)
{
    if (D_00693E40->h30 != 0) {
        TkMenuMainSleepMenu(0xE);
        TOClearAllEntries();
    }
}
