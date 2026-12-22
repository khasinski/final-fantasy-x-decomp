/* tu_250 0x224930-0x226bf0: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_draw.h"

sptr TkMn2GetDrawEndMax(void)
{
    return g_TkMn2DrawEndMax;
}

s32 TkMn2GetDrawUsedMax(void)
{
    return g_TkMn2DrawUsedMax;
}

int Menu_RowSlideOffset(int a0, int a1) { return ((a0 << 1) * (a1 + 2)) / 4; }

int Menu_Scale32(int a0, int a1) { return a0 + a0 * a1 / 32; }

s32 TkMn2GetListMax(void)
{
    return g_TkMn2ListMax;
}

s32 TkMn2GetListCount(void)
{
    return g_TkMn2ListCount;
}

int TkMn2IsLastAbilitySlotFree(SaveEquipment *equipment)
{
    u16 value = equipment->abilities[equipment->slots - 1];
    int result = 0;

    /* DEBT(ORDER): accumulate the zero-entry flag before the 0xFF sentinel check. */
    if (value == 0) {
        result |= 1;
    }
    if (value == 0xFF) {
        result = 1;
    }
    return result;
}



extern u8 g_TkMn2OverDriveTypeOrder[];
u16 *MsSaveItemTypeBuffer(s32 *count);
u8 *MsSaveItemNumBuffer(s32 *count);
int TkMenuSummonEnableMask(void);
int TkMenuGetCurrentSummon(void);
int MsGetSaveCommandMenuPanel(int id);
int MsImportantGet(int id);

void TkMn2BuildItemList(int mode, sptr arg1)
{
    int groups[4];
    u32 ranks[4];
    int variants[4];
    u8 *buf30;
    s32 n34;
    u8 *buf38;
    s32 n3C;
    u8 *buf40;
    s32 n44;
    u8 *buf48;
    s32 n4C;
    u8 *buf50;
    u8 *buf54;
    u8 *buf58;
    int i;
    SysEntry *p;
    SysEntry *end;
    u16 *p2;
    MenuCommandEntry *statusTbl;
    int chr;
    int flag;

    p = SYS_TBL;
    p2 = (u16 *)0x1D56F00;
    statusTbl = MsMenuStatusNum(0, &buf30);
    chr = TkMenuGetCurrentPlayer();
    for (i = 0; i < 512; i++, p++, p2++) {
        p->h0 = 0;
        p->b2 = 0;
        p->b3 = 0;
        *p2 = 0;
    }
    p = SYS_TBL;
    g_TkMn2ListMax = 0;
    flag = 0;
    end = SYS_TBL;

    switch (mode) {
    case 21: {
        u16 *list = MsGetSaveWeaponList(-1, -1, 0, &n34);

        for (i = 0; i < n34; i++, p++) {
            u16 id = list[i];
            SaveEquipment *w = MsGetSaveWeapon(id, &buf38);

            if (id != 0) {
                if (w->occupied == 0 || ((w->flags >> 1) & 1)) {
                    p->h0 = id;
                    p->b3 = 0;
                    p->b2 = 0;
                } else {
                    p->h0 = id;
                    if (((w->flags >> 2) & 1) || ((w->flags >> 3) & 1) || (w->flags & 1)) {
                        p->b3 = 0;
                    } else if (((u8 *)w)[6] != 0xFF) {
                        p->b3 = 0;
                    } else {
                        p->b3 = 1;
                    }
                    p->b2 = 1;
                }
            }
        }
        for (i = n34 - 1; i >= 0; i--) {
            if (MsGetSaveWeapon(list[i], &buf38)->occupied != 0) {
                i++;
                break;
            }
        }
        if (i <= 0) {
            i = 1;
            SYS_TBL[0].h0 = 0;
            SYS_TBL[0].b3 = 0;
            SYS_TBL[0].b2 = 0;
        }
        end = &SYS_TBL[i];
        break;
    }
    case 19: {
        u16 *list = MsGetSaveWeaponList(-1, -1, 0, &n3C);

        for (i = 0; i < n3C; i++, p++) {
            u16 id = list[i];
            SaveEquipment *w = MsGetSaveWeapon(id, &buf40);

            if (id != 0) {
                if (w->occupied == 0 || ((w->flags >> 1) & 1)) {
                    p->h0 = 0;
                    p->b3 = 0;
                    p->b2 = 0;
                } else {
                    p->h0 = id;
                    if (((w->flags >> 2) & 1) || ((w->flags >> 3) & 1) || (w->flags & 1)) {
                        p->b3 = 0;
                    } else if (((u8 *)w)[6] != 0xFF) {
                        p->b3 = 0;
                    } else {
                        p->b3 = 1;
                    }
                    p->b2 = 1;
                }
            }
        }
        for (i = n3C - 1; i >= 0; i--) {
            if (MsGetSaveWeapon(list[i], &buf40)->occupied != 0) {
                i++;
                break;
            }
        }
        if (i <= 0) {
            i = 1;
            SYS_TBL[0].h0 = 0;
            SYS_TBL[0].b3 = 0;
            SYS_TBL[0].b2 = 0;
        }
        end = &SYS_TBL[i];
        break;
    }
    case 6:
    case 7: {
        u16 *types = MsSaveItemTypeBuffer(&n44);
        u8 *nums = MsSaveItemNumBuffer(&n44);

        for (i = 0; i < n44; i++, p++) {
            u16 id = *types++;
            u8 num = *nums++;
            BattleItemData *item = TkMsGetRomItem(id, &buf48);

            if (num != 0) {
                int ok;

                if (item->action.flags & 1) {
                    if ((item->action.menuTargetFlags >> 7) == 0 || ((item->action.menuTargetFlags >> 6) & 1) || TkMenuSummonEnableMask() != 0) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                } else {
                    ok = 0;
                }
                if (mode == 7) {
                    ok = 1;
                }
                if (num == 0) {
                    ok = 0;
                }
                p->h0 = id;
                p->b2 = 0x12;
                p->b3 = ok;
            }
        }
        end = p;
        break;
    }
    case 2:
        flag = 1;
        chr = TkMenuGetCurrentSummon();
    case 0: {
        int max;
        int ofs;

        switch (chr) {
        case 0:
            flag = 1;
            break;
        case 1: {
            int mask = TkMenuSummonEnableMask();

            for (i = 8; i < 16; i++) {
                if ((mask >> i) & 1) {
                    p->h0 = i;
                    p->b2 = 2;
                    p->b3 = 1;
                    p++;
                }
            }
            goto done_p; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        case 2:
            flag = 1;
            break;
        case 4:
            flag = 1;
            break;
        }
        TOGetSaveGilAddress();
        max = TkMenuGetCommandMax(statusTbl, 5, chr, 0);
        ofs = TkMenuGetCommandOffset(statusTbl, 5, chr, 0);
        for (i = 0; i < max; i++, p++) {
            u16 cmd = (statusTbl + ofs)[i].id;

            if (MsGetSaveCommand(chr, cmd) != 0) {
                p->h0 = cmd;
                p->b2 = 1;
                p->b3 = 1;
            } else if (flag != 0) {
                p--;
            } else if (MsGetSaveCommandMenuPanel(cmd) == 0) {
                p--;
            }
        }
    done_p:
        end = p;
        break;
    }
    case 3: {
        int imp = MsImportantGet(0xA022);
        int max;
        BattleUpgrade *g;

        chr = TkMenuGetCurrentSummon();
        max = TkMn2GetSummonGrowMax();
        g = TkMn2GetSummonGrow();
        for (i = 0; i < max; i++, p++, g++) {
            u16 cmd = g->resultId;

            p->b3 = 0xFF;
            if (MsGetSaveCommand(chr, cmd) != 0) {
                p->h0 = cmd;
                p->b2 = 5;
                p->b3 = i;
            } else {
                int have = MsGetSaveItemNum(g->materialId);

                if (have != 0) {
                    p->h0 = cmd;
                    if (have >= g->amount) {
                        if ((((g->targetMask >> (chr - 8)) & 1) == 0) && imp == 0) {
                            p->b3 = i;
                            p->b2 = 6;
                        } else {
                            p->b3 = i;
                            p->b2 = 4;
                        }
                    } else {
                        p->b2 = 7;
                        p->b3 = i;
                    }
                } else {
                    p--;
                }
            }
        }
        end = p;
        break;
    }
    case 1: {
        int mask = TkMn2GetOverDriveType(chr);

        for (i = 0; i < 20; i++) {
            chr = g_TkMn2OverDriveTypeOrder[i];

            if ((mask >> chr) & 1) {
                p->h0 = chr;
                p->b2 = 3;
                p->b3 = 1;
                p++;
            }
        }
        end = p;
        break;
    }
    case 20: {
        int k;
        u16 *list = MsGetSaveWeaponList(TkMenuGetCurrentPlayer(), arg1, 0, &n4C);

        for (k = 0; k < n4C; k++) {
            u16 id = list[k];

            if (MsGetSaveWeapon(id, &buf50)->occupied != 0) {
                p->h0 = id;
                p->b3 = 1;
                p->b2 = 1;
                p++;
            }
        }
        if (arg1 == 1) {
            p->b3 = 1;
            p->h0 = 0;
            p->b2 = 0;
            p++;
        }
        end = p;
        break;
    }
    case 5: {
        BattleUpgrade *g = TkMn2GetKaizou();
        int max = TkMn2GetKaizouMax();
        int nslot;
        int mask = 1;
        int hasVariantFF = 0;
        int hidden;
        SaveEquipment *equipment = (SaveEquipment *)arg1;
        u16 *slots = equipment->abilities;
        int j;

        if (equipment->kind != 0) {
            mask = 2;
        }
        for (i = 0; i < 4; i++) {
            groups[i] = 0;
            ranks[i] = 0xFFFFFFFFU;
        }
        nslot = 0;
        for (i = 0; i < 4; i++) {
            u16 ab = slots[i];

            if (ab != 0 && ab != 0xFF) {
                BattleAutoAbility *rom = MsGetRomAbility(ab, &buf54);

                groups[nslot] = rom->group;
                ranks[nslot] = rom->rank;
                variants[nslot] = rom->variant;
                nslot++;
                if (rom->variant == 0xFF) {
                    hasVariantFF = 1;
                }
            }
        }
        hidden = 0;
        for (i = 0; i < max; i++, g++) {
            if (g->targetMask & mask) {
                u16 ab = g->resultId;
                BattleAutoAbility *rom = MsGetRomAbility(ab, &buf58);
                int have = MsGetSaveItemNum(g->materialId);

                if (have != 0) {
                    int st = 0xB;

                    for (j = 0; j < nslot; j++) {
                        if (groups[j] == rom->group) {
                            if ((u32)rom->rank < (u32)ranks[j]) {
                                st = 0xF;
                            }
                            if (ranks[j] == rom->rank) {
                                st = (variants[j] == rom->variant) ? 0xC : 0xF;
                            }
                        }
                        if (hasVariantFF != 0 && rom->variant == 0xFE) {
                            st = 0xF;
                        }
                    }
                    if (st == 0xB && have < g->amount) {
                        st = 0xE;
                    }
                    if (TkMn2IsLastAbilitySlotFree(equipment) == 0) {
                        st = 0x10;
                    }
                    p->h0 = ab;
                    p->b3 = i;
                    p->b2 = st;
                    p++;
                } else {
                    hidden++;
                }
            }
        }
        end = p;
        while (hidden > 0) {
            p->h0 = 0;
            p->b3 = 0xFF;
            p->b2 = 0x11;
            p++;
            hidden--;
        }
        break;
    }
    }
    g_TkMn2ListMax = ((uptr)p - (uptr)SYS_TBL) >> 2;
    g_TkMn2ListCount = ((uptr)end - (uptr)SYS_TBL) >> 2;
    if (g_TkMn2ListCount == 0) {
        g_TkMn2ListCount = 1;
    }
}

void TkMn2RefreshList(int a0) { TkMn2BuildItemList(a0, 0); }

void TkMn2BuildItemList_thunk(int a0, sptr a1) { TkMn2BuildItemList(a0, a1); }

void TkMn2SetFontShade(s32 a, s32 b, s32 c, s32 d)
{
    g_TkMn2FontShade0[0] = a;
    g_TkMn2FontShade1[0] = b;
    g_TkMn2FontShade2[0] = c;
    g_TkMn2FontShade3[0] = d;
}

void TkMn2SaveFontShade(void)
{
    int i;

    for (i = 1; i > 0; i--) {
        g_TkMn2FontShade0[i] = g_TkMn2FontShade0[i - 1];
        g_TkMn2FontShade1[i] = g_TkMn2FontShade1[i - 1];
        g_TkMn2FontShade2[i] = g_TkMn2FontShade2[i - 1];
        g_TkMn2FontShade3[i] = g_TkMn2FontShade3[i - 1];
    }
}

void TkMn2RestoreFontShade(void)
{
    int i;

    for (i = 0; i < 1; i++) {
        g_TkMn2FontShade0[i] = g_TkMn2FontShade0[i + 1];
        g_TkMn2FontShade1[i] = g_TkMn2FontShade1[i + 1];
        g_TkMn2FontShade2[i] = g_TkMn2FontShade2[i + 1];
        g_TkMn2FontShade3[i] = g_TkMn2FontShade3[i + 1];
    }
}

void Menu_CursorEase(int a, s32 *b, s32 *c, s32 *d, s32 *e)
{
    int pos;
    int old;

    if (a == 1) {
        pos = TkMenuGetCurrentSummonPos();
    } else {
        pos = TkMenuGetCurrentPlayerPos();
    }
    old = *e;
    if (*b > 0) {
        *b -= 0x199;
        if (*b <= 0) {
            *b = 0;
            *c = pos;
            *d = pos;
        }
    } else if (*b != 0) {
        *b += 0x199;
        if (*b >= 0) {
            *b = 0;
            *c = pos;
            *d = pos;
        }
    }
    if (old != pos) {
        int v;

        if (a == 1) {
            v = TkMenuGetSummonStep() << 12;
        } else {
            v = TkMenuGetPlayerStep() << 12;
        }
        *b = v;
        *c = old;
        *d = pos;
        *e = pos;
    }
}

u8 TkMn2GetOverDriveId(int idx) { return MsGetSavePlayerPtr(idx)->overdriveMode; }

void TkMn2SetOverDriveId(int idx, int v) { MsGetSavePlayerPtr(idx)->overdriveMode = v; }

s32 TkMn2GetOverDriveType(int idx) { return MsGetSavePlayerPtr(idx)->learnedModeMask; }

void TkMn2DrawHLine(int x, int y, int w, u32 c0, u32 c1)
{
    u8 *p = (u8 *)g_TkMn2DrawCursor;
    CmdRec *tag = (CmdRec *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);
    int x0 = (x << 4) + 0x7000;
    int y0 = (y << 4) + 0x7300;
    int x1 = x0 + (w << 4);
    int n;

    q[0].data = 0x6400000000008001UL;
    q[0].reg = 0xF51510UL;
    q[1].data = 0x1C9;
    q[1].reg = c0;
    q[2].data = x0 | ((u64)y0 << 16);
    q[2].reg = c1;
    q[3].data = x1 | ((u64)y0 << 16);
    q[3].reg = 0;
    q += 4;
    n = (u32)((u8 *)q - p + 15) / 16 - 1;
    {
        u32 wC = 0x50000000;
        tag->b3 = 0x10;
        tag->b2 = 0;
        tag->w0 = n;
        tag->w4 = 0;
        tag->w8 = 0;
        tag->wC = n | wC;
        g_TkMn2DrawCursor = (CmdRec *)q;
    }
}

int TkMn2DrawRect(int x, int y, int w, int h, int c0, int c1) /* DEBT(TYPE): declared int in funcs.h, no value returned */
{
    u8 *p = (u8 *)g_TkMn2DrawCursor;
    CmdRec *tag = (CmdRec *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);
    int x0 = (x + 0x700) << 4;
    int y0 = (y + 0x730) << 4;
    int x1 = (x + w + 0x700) << 4;
    int y1 = (y + h + 0x730) << 4;
    int n;

    q[0].data = 0xA400000000008001UL;
    q[0].reg = 0xF515151510UL;
    q[1].data = 0x14C;
    q[1].reg = (u32)c0;
    q[2].data = x0 | ((u64)y0 << 16);
    q[2].reg = (u32)c1;
    q[3].data = x1 | ((u64)y0 << 16);
    q[3].reg = (u32)c0;
    q[4].data = x0 | ((u64)y1 << 16);
    q[4].reg = (u32)c1;
    q[5].data = x1 | ((u64)y1 << 16);
    q[5].reg = 0;
    q += 6;
    n = (u32)((u8 *)q - p + 15) / 16 - 1;
    {
        u32 wC = 0x50000000;
        tag->b3 = 0x10;
        tag->b2 = 0;
        tag->w0 = n;
        tag->w4 = 0;
        tag->w8 = 0;
        tag->wC = n | wC;
        g_TkMn2DrawCursor = (CmdRec *)q;
    }
}

int TkMn2DrawScissorRect(int x, int y, int w, int h) /* DEBT(TYPE): declared int in funcs.h, no value returned */
{
    u8 *p;
    CmdRec *tag;
    GsAdPacket *q;
    int dx, dy;
    int x0, x1, y0, y1;
    int n;

    dx = w + x;
    dy = h + y;
    if (x >= 0) {
        x0 = x < 0x200 ? x : 0x1FF;
    } else {
        x0 = 0;
    }
    if (dx >= 0) {
        x1 = dx < 0x200 ? dx : 0x1FF;
    } else {
        x1 = 0;
    }
    if (y >= 0) {
        y0 = y < 0x1A0 ? y : 0x19F;
    } else {
        y0 = 0;
    }
    if (dy >= 0) {
        if (dy >= 0x1A0) {
            y1 = 0x19F;
        } else {
            y1 = dy;
        }
    } else {
        y1 = 0;
    }
    p = (u8 *)g_TkMn2DrawCursor;
    tag = (CmdRec *)p;
    q = (GsAdPacket *)(p + 0x10);
    q[0].data = 0x2000000000008001UL;
    q[0].reg = 0xEE;
    q[1].data = ((u64)x0) | ((u64)x1 << 16) | ((u64)y0 << 32) | ((u64)y1 << 48);
    q[1].reg = 0x40;
    q[2].data = 0x3000C;
    q[2].reg = 0x47;
    q += 3;
    n = (u32)((u8 *)q - p + 15) / 16 - 1;
    {
        u32 wC = 0x50000000;
        tag->b3 = 0x10;
        tag->b2 = 0;
        tag->w0 = n;
        tag->w4 = 0;
        tag->w8 = 0;
        tag->wC = n | wC;
        g_TkMn2DrawCursor = (CmdRec *)q;
    }
}

void TkMn2DrawScissorClear(void) { TkMn2DrawScissorRect(0, 0, 0x1FF, 0x19F); }

void TkMn2DrawInitPacket(void)
{
    uptr base = TOMenuGetPacketBuffAdrs();
    s32 size = TOMenuGetPacketBuffSize();
    s32 half = size / 128 << 6; /* second half of the double-buffered command area */

    if (g_TkMn2DrawBase == (CmdRec *)base) {
        g_TkMn2DrawCursor = (CmdRec *)(base + half);
    } else {
        g_TkMn2DrawCursor = (CmdRec *)base;
    }
    g_TkMn2FontShade0[0] = 0x80;
    g_TkMn2FontShade1[0] = 0x80;
    g_TkMn2FontShade2[0] = 0x80;
    g_TkMn2FontShade3[0] = 0x80;
    g_TkMn2DrawBase = g_TkMn2DrawCursor;
}

void TkMn2DrawEndTag(void)
{
    CmdRec *p = g_TkMn2DrawCursor;

    p->b3 = 0x70;
    g_TkMn2DrawCursor = p + 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0;
    p->w0 = 0;
}

void TkMn2SendDmaVif1(const void *chain) {
    DmaChannel *p = sceDmaGetChan(1);

    DMA_ENABLE_TAG_TRANSFER(p);
    FlushCache(0);
    sceDmaSend(p, chain);
}

void TkVU1SyncPath_thunk(void) { TkVU1SyncPath(); }

void TkMn2DrawKickPacketBody(int a)
{
    u32 used = (uptr)g_TkMn2DrawCursor - (uptr)g_TkMn2DrawBase; /* DEBT(TYPE): high-water marks kept as addresses */
    uptr cur;

    if ((u32)g_TkMn2DrawUsedMax < used) {
        g_TkMn2DrawUsedMax = used;
    }
    cur = (uptr)g_TkMn2DrawCursor;
    if ((uptr)g_TkMn2DrawEndMax < cur) {
        g_TkMn2DrawEndMax = cur;
    }
    if (a != 0) {
        TkMn2DrawScissorClear();
    }
    TkMn2DrawEndTag();
    TkVU1SyncPath_thunk();
    if ((uptr)g_TkMn2DrawCursor < 0x2000000) {
        TkMn2SendDmaVif1(g_TkMn2DrawBase);
    } else {
        func_002EF240(g_TkMn2PacketOverMsg);
    }
    TkMn2DrawInitPacket();
}

void TkMn2DrawKickPacket(void) { TkMn2DrawKickPacketBody(1); }

void TkMn2DrawKickSyncPacket(void) {
    TkMn2DrawKickPacketBody(1);
    TkVU1SyncPath_thunk();
}

void TkMn2DrawKickSyncPacket2(void) {
    TkMn2DrawKickPacketBody(0);
    TkVU1SyncPath_thunk();
}

void TkMn2DrawCharFace(int a, int b, int c)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpFacePlySmnSprite(p + 1, c, a, b, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawEntryBar(int a, int x, int y, int v)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    TOMoveEntry(a, x, y, v);
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktWindowEntryBar(a, p + 1);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawWindowEntryBar(int a, int x, int y, int v)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    TOMoveWindowEntry(a, x, y, v);
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktWindowEntryBar(a, p + 1);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

static inline GsAdPacket *_tk_PutTexAlpha(GsAdPacket *cur, u64 tex, u32 col)
{
    cur[0].data = 0x1000000000000001UL;
    cur[0].reg = 0xE;
    cur[1].data = 1;
    cur[1].reg = 0x14;
    cur += 2;
    cur[0].data = 0x2400000000008001UL;
    cur[0].reg = 0x16;
    cur[1].data = tex;
    cur[1].reg = col;
    cur += 2;
    return cur;
}

GsAdPacket *TkMn2AddPktScreenStrip(GsAdPacket *cur, int x, int y, int alpha, int gray)
{
    u32 col;

    gray |= (gray << 16) | (gray << 8);
    col = gray | (alpha << 24);
    x += 0x7000;
    y += 0x7300;
    cur = _tk_PutTexAlpha(cur, 0x1E4901A00UL, col);
    cur[0].data = 0x6400000000008001UL;
    cur[0].reg = 0xF53530UL;
    cur[1].data = 0x156;
    cur[1].reg = 0;
    cur[2].data = x | ((u64)y << 16);
    cur[2].reg = 0x2002000;
    cur[3].data = (x + 0x2000) | ((u64)(y + 0x200) << 16);
    return cur + 4;
}

void TkMn2DrawScreenStrip(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TkMn2AddPktScreenStrip((GsAdPacket *)(p + 1), a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2TransFaceTex(int a0) {
    if (a0 != 0) {
        TOMenuTransFaceSmnTex();
    } else {
        TOMenuTransFacePlyTex();
    }
}

void *TOAdpScrollBar(void *pkt, int x, int y, int w, int h, int pos, int page, int total);

void TkMn2DrawVertBar(int x, int y, int w, int h, int top, int visible, int count)
{
    CmdRec *tag;
    u32 n;

    if (visible < count) {
        tag = g_TkMn2DrawCursor;
        g_TkMn2DrawCursor = tag + 1;
        g_TkMn2DrawCursor = TOAdpScrollBar(tag + 1, x, y, w, h, top, visible, count);
        n = (((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)tag) + 15) >> 4) - 1;
        tag->b2 = 0;
        tag->w0 = n;
        tag->wC = n | 0x50000000;
        tag->w4 = 0;
        tag->w8 = 0;
        tag->b3 = 0x10;
    }
}

void TkMn2DrawChrStatusPlate(int x, int y, int k)
{
    CmdRec *p;
    u32 n;

    if ((TkMenuGetPartyBits() >> k) & 1) {
        TkMn2DrawRect(x + ((s16 *)&g_TkMn2MainPlatePos)[0], y + ((s16 *)&g_TkMn2MainPlatePos)[1], /* DEBT(CAST): S6Pt is not visible here */
                      0x200, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
    }
    p = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOMenuDrawChrStatusPlate(p + 1, k, x, y);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

int TkMn2DrawChrSmallPlate(int x, int y, int k) /* DEBT(TYPE): declared int in u4.h, no value returned */
{
    CmdRec *p;
    u32 n;

    if ((TkMenuGetPartyBits() >> k) & 1) {
        TkMn2DrawRect(x + ((s16 *)&g_TkMn2MainPlatePos)[0], y + ((s16 *)&g_TkMn2MainPlatePos)[1], /* DEBT(CAST): S6Pt is not visible here */
                      0x200, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
    }
    p = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOMenuDrawChrSmallPlate(p + 1, k, x, y);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawChrHpMpPlate(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrHpMpPlate(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawChrNamePlate(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrNamePlate(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawSheetCellPlate(int a, int b, int c)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktSheetCellPlate(p + 1, c, a, b);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawSheetCellPlateShade(int a, int b, int c)
{
    CmdRec *p;
    u32 col = g_TkMn2FontShade0[0] | (g_TkMn2FontShade1[0] << 8) | (g_TkMn2FontShade2[0] << 16) | (g_TkMn2FontShade3[0] << 24);
    u32 n;

    p = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAddPktSheetCellPlateRGBA(p + 1, c, a, b, col, col);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMesL(int a, int b, u8 *c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontRGBA(p + 1, c, a, b, d, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMesExtL(int a, int b, u8 *c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontLClutRGBA(p + 1, 0, c, a, b, d, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2SetMacroParam(int a0, int a1, MenuMacroValue a2) {
    TOMenuSetMacroCommandType(0, a0, a1);
    TOMenuSetMacroCommandValue(0, a0, a2);
}

void TkMn2DrawMesM(int a, int b, u8 *c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpStrFontMCode(p + 1, c, a, b, d, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMesMR(int x, int y, u8 *text, int d)
{
    int w = TOTextWidth12(text);
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpStrFontMCode(p + 1, text, x - w, y, d, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void MenuDrawChrNameOrCommand(int id, int x, int y, int z)
{
    CmdRec *p;
    u32 n;

    if (id == 100) {
        TkMn2DrawMesL(x, y, TkMn2GetCommandName(0x30FF), z);
        return;
    }
    p = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAddPktChrNameIcon(p + 1, id, x, y, z);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMenuDrawMenuCommand(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAddPktCommandIconName(p + 1, a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMenuDrawMenuAbility(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpMenuIconAbilityName(p + 1, a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMenuItem(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpMenuIconItemAbmap(p + 1, a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMenuImportant(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpMenuIconImportantName(p + 1, a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMenuWeapon(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpMenuIconWeaponName(p + 1, a, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawMenuWeapon2(SaveEquipment *equipment, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconWeaponName2(p + 1, equipment, b, c, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

u16 TkMn2StringWidth(u8 *text) { return TOGetMessageSizePacked(text); }

int TkMn2StringWidthHeight(u8 *text) { return TOGetMessageSizePacked(text); }

void TkMn2DrawMesLR(int x, int y, u8 *text, int d)
{
    int w = TkMn2StringWidth(text);
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontRGBA(p + 1, text, x - w, y, d, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}
