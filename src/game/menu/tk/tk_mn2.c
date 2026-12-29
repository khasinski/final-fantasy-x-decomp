/* tu_250 0x224930-0x226bf0: low; ~Tk (config/tu_map.tsv) */
/* Base of the TkMn2 menu screens. One part builds the list a screen shows, by a mode number: items, commands,
 * overdrive modes, equipment, the abilities an aeon can learn or the abilities for Customize, each row with its
 * state. The other part writes the draw packet of these screens, double-buffered and sent by DMA: rectangles,
 * clipping, faces, character plates, scroll bars, texts and names with icon. Most menu screens of tk/ draw with it. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/menu_packet.h"
#include "ffx/gs_values.h"
#include "ffx/menu_vram.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_draw.h"
#include "ffx/menu_screens.h"

void *TkMn2GetDrawEndMax(void)
{
    return g_TkMn2DrawEndMax;
}

u32 TkMn2GetDrawUsedMax(void)
{
    return g_TkMn2DrawUsedMax;
}

int Menu_RowSlideOffset(int slide, int row) { return ((slide << 1) * (row + 2)) / 4; }

int Menu_Scale32(int value, int amount) { return value + value * amount / 32; }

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
int MsGetSaveCommandMenuPanel(int cmd);

void TkMn2BuildItemList(int mode, sptr arg)
{
    int groups[4];
    u32 ranks[4];
#ifndef FFX_MSG_EARLY
    int variants[4];
#endif
    u8 *commandText;
    int i;
    MenuListRow *row;
    MenuListRow *end;
    u16 *itemCount;
    MenuCommandEntry *commandTable;
    int chr;
    int hideUnlearned;

    row = SYS_TBL;
    itemCount = SYS_TBL2;
    commandTable = MsMenuStatusNum(0, &commandText);
    chr = TkMenuGetCurrentPlayer();
    for (i = 0; i < 512; i++, row++, itemCount++) {
        row->id = 0;
        row->b2 = 0;
        row->b3 = 0;
        *itemCount = 0;
    }
    row = SYS_TBL;
    g_TkMn2ListMax = 0;
    hideUnlearned = 0;
    end = SYS_TBL;

    switch (mode) {
    case TK_LIST_WEAPON_SELL_2: {
        s32 count;
        u8 *name;
        u16 *list = MsGetSaveWeaponList(-1, -1, 0, &count);

        for (i = 0; i < count; i++, row++) {
            u16 id = list[i];
            SaveEquipment *weapon = MsGetSaveWeapon(id, &name);

            if (id != 0) {
                if (weapon->occupied == 0 || ((weapon->flags >> EQUIPMENT_HIDDEN) & 1)) {
                    row->id = id;
                    row->b3 = 0;
                    row->b2 = TK_ROW_EMPTY;
                } else {
                    row->id = id;
                    if (((weapon->flags >> EQUIPMENT_LOCKED) & 1) || ((weapon->flags >> EQUIPMENT_STORY) & 1) || (weapon->flags & (1 << EQUIPMENT_NO_PRICE))) {
                        row->b3 = 0;
                    } else if (weapon->equippedBy != 0xFF) {
                        row->b3 = 0;
                    } else {
                        row->b3 = 1;
                    }
                    row->b2 = TK_ROW_NORMAL;
                }
            }
        }
        for (i = count - 1; i >= 0; i--) {
            if (MsGetSaveWeapon(list[i], &name)->occupied != 0) {
                i++;
                break;
            }
        }
        if (i <= 0) {
            i = 1;
            SYS_TBL[0].id = 0;
            SYS_TBL[0].b3 = 0;
            SYS_TBL[0].b2 = TK_ROW_EMPTY;
        }
        end = &SYS_TBL[i];
        break;
    }
    case TK_LIST_WEAPON_SELL: {
        s32 count;
        u8 *name;
        u16 *list = MsGetSaveWeaponList(-1, -1, 0, &count);

        for (i = 0; i < count; i++, row++) {
            u16 id = list[i];
            SaveEquipment *weapon = MsGetSaveWeapon(id, &name);

            if (id != 0) {
                if (weapon->occupied == 0 || ((weapon->flags >> EQUIPMENT_HIDDEN) & 1)) {
                    row->id = 0;
                    row->b3 = 0;
                    row->b2 = TK_ROW_EMPTY;
                } else {
                    row->id = id;
                    if (((weapon->flags >> EQUIPMENT_LOCKED) & 1) || ((weapon->flags >> EQUIPMENT_STORY) & 1) || (weapon->flags & (1 << EQUIPMENT_NO_PRICE))) {
                        row->b3 = 0;
                    } else if (weapon->equippedBy != 0xFF) {
                        row->b3 = 0;
                    } else {
                        row->b3 = 1;
                    }
                    row->b2 = TK_ROW_NORMAL;
                }
            }
        }
        for (i = count - 1; i >= 0; i--) {
            if (MsGetSaveWeapon(list[i], &name)->occupied != 0) {
                i++;
                break;
            }
        }
        if (i <= 0) {
            i = 1;
            SYS_TBL[0].id = 0;
            SYS_TBL[0].b3 = 0;
            SYS_TBL[0].b2 = TK_ROW_EMPTY;
        }
        end = &SYS_TBL[i];
        break;
    }
    case TK_LIST_ITEM:
    case TK_LIST_ITEM_SELL: {
        s32 count;
        u8 *text;
        u16 *types = MsSaveItemTypeBuffer(&count);
        u8 *nums = MsSaveItemNumBuffer(&count);

        for (i = 0; i < count; i++, row++) {
            u16 id = *types++;
            u8 num = *nums++;
            BattleItemData *item = TkMsGetRomItem(id, &text);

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
                if (mode == TK_LIST_ITEM_SELL) {
                    ok = 1;
                }
                if (num == 0) {
                    ok = 0;
                }
                row->id = id;
                row->b2 = TK_ROW_ITEM;
                row->b3 = ok;
            }
        }
        end = row;
        break;
    }
    case TK_LIST_SUMMON_COMMAND:
        hideUnlearned = 1;
        chr = TkMenuGetCurrentSummon();
    case TK_LIST_COMMAND: {
        int count;
        int offset;

        switch (chr) {
        case 1: {
            int mask = TkMenuSummonEnableMask();

            for (i = 8; i < 16; i++) {
                if ((mask >> i) & 1) {
                    row->id = i;
                    row->b2 = TK_ROW_SUMMON;
                    row->b3 = 1;
                    row++;
                }
            }
            break;
        }
        case 0:
        case 2:
        case 4:
            hideUnlearned = 1;
        default:
            TOGetSaveGilAddress();
            count = TkMenuGetCommandMax(commandTable, 5, chr, 0);
            offset = TkMenuGetCommandOffset(commandTable, 5, chr, 0);
            for (i = 0; i < count; i++, row++) {
                u16 command = (commandTable + offset)[i].id;

                if (MsGetSaveCommand(chr, command) != 0) {
                    row->id = command;
                    row->b2 = TK_ROW_NORMAL;
                    row->b3 = 1;
                } else if (hideUnlearned != 0) {
                    row--;
                } else if (MsGetSaveCommandMenuPanel(command) == 0) {
                    row--;
                }
            }
            break;
        }
        end = row;
        break;
    }
    case TK_LIST_SUMMON_GROW: {
        int hasKeyItem = MsImportantGet(0xA022);
        int count;
        BattleUpgrade *upgrade;

        chr = TkMenuGetCurrentSummon();
        count = TkMn2GetSummonGrowMax();
        upgrade = TkMn2GetSummonGrow();
        for (i = 0; i < count; i++, row++, upgrade++) {
            u16 command = upgrade->resultId;

            row->b3 = 0xFF;
            if (MsGetSaveCommand(chr, command) != 0) {
                row->id = command;
                row->b2 = TK_ROW_GROW_LEARNED;
                row->b3 = i;
            } else {
                int have = MsGetSaveItemNum(upgrade->materialId);

                if (have != 0) {
                    row->id = command;
                    if (have >= upgrade->amount) {
                        if ((((upgrade->targetMask >> (chr - 8)) & 1) == 0) && hasKeyItem == 0) {
                            row->b3 = i;
                            row->b2 = TK_ROW_GROW_LOCKED;
                        } else {
                            row->b3 = i;
                            row->b2 = TK_ROW_GROW;
                        }
                    } else {
                        row->b2 = TK_ROW_GROW_TOO_FEW;
                        row->b3 = i;
                    }
                } else {
                    row--;
                }
            }
        }
        end = row;
        break;
    }
    case TK_LIST_OVERDRIVE_MODE: {
        int mask = TkMn2GetOverDriveType(chr);

        for (i = 0; i < 20; i++) {
            chr = g_TkMn2OverDriveTypeOrder[i];

            if ((mask >> chr) & 1) {
                row->id = chr;
                row->b2 = TK_ROW_OVERDRIVE_MODE;
                row->b3 = 1;
                row++;
            }
        }
        end = row;
        break;
    }
    case TK_LIST_EQUIP: {
        int index;
        s32 count;
        u8 *name;
        u16 *list = MsGetSaveWeaponList(TkMenuGetCurrentPlayer(), arg, 0, &count);

        for (index = 0; index < count; index++) {
            u16 id = list[index];

            if (MsGetSaveWeapon(id, &name)->occupied != 0) {
                row->id = id;
                row->b3 = 1;
                row->b2 = TK_ROW_NORMAL;
                row++;
            }
        }
        if (arg == 1) {
            row->b3 = 1;
            row->id = 0;
            row->b2 = TK_ROW_EMPTY;
            row++;
        }
        end = row;
        break;
    }
    case TK_LIST_KAIZOU: {
        BattleUpgrade *upgrade = TkMn2GetKaizou();
        int count = TkMn2GetKaizouMax();
        int slotCount;
        int kindMask = 1;
#ifndef FFX_MSG_LEGACY
        int hasFinalVariant = 0;
#endif
        int hidden;
        SaveEquipment *equipment = (SaveEquipment *)arg;
        u16 *slots = equipment->abilities;
        int j;

        if (equipment->kind != 0) {
            kindMask = 2;
        }
        for (i = 0; i < 4; i++) {
            groups[i] = 0;
            ranks[i] = 0xFFFFFFFFU;
        }
        slotCount = 0;
        for (i = 0; i < 4; i++) {
            u16 ability = slots[i];

            if (ability != 0 && ability != 0xFF) {
                u8 *text;
                BattleAutoAbility *data = MsGetRomAbility(ability, &text);

                groups[slotCount] = data->group;
                ranks[slotCount] = data->rank;
#ifndef FFX_MSG_EARLY
                variants[slotCount] = data->variant;
#endif
                slotCount++;
#ifndef FFX_MSG_LEGACY
                if (data->variant == 0xFF) {
                    hasFinalVariant = 1;
                }
#endif
            }
        }
        hidden = 0;
        for (i = 0; i < count; i++, upgrade++) {
            if (upgrade->targetMask & kindMask) {
                u16 ability = upgrade->resultId;
                u8 *text;
                BattleAutoAbility *data = MsGetRomAbility(ability, &text);
                int have = MsGetSaveItemNum(upgrade->materialId);

                if (have != 0) {
                    int state = TK_ROW_KAIZOU;

                    for (j = 0; j < slotCount; j++) {
                        if (groups[j] == data->group) {
                            if ((u32)data->rank < (u32)ranks[j]) {
                                state = TK_ROW_KAIZOU_WEAKER;
                            }
                            if (ranks[j] == data->rank) {
#ifndef FFX_MSG_EARLY
                                state = (variants[j] == data->variant) ? TK_ROW_KAIZOU_PRESENT : TK_ROW_KAIZOU_WEAKER;
#else
                                state = TK_ROW_KAIZOU_PRESENT;
#endif
                            }
                        }
#ifndef FFX_MSG_LEGACY
                        if (hasFinalVariant != 0 && data->variant == 0xFE) {
                            state = TK_ROW_KAIZOU_WEAKER;
                        }
#endif
                    }
                    if (state == TK_ROW_KAIZOU && have < upgrade->amount) {
                        state = TK_ROW_KAIZOU_TOO_FEW;
                    }
                    if (TkMn2IsLastAbilitySlotFree(equipment) == 0) {
                        state = TK_ROW_KAIZOU_NO_SLOT;
                    }
                    row->id = ability;
                    row->b3 = i;
                    row->b2 = state;
                    row++;
                } else {
                    hidden++;
                }
            }
        }
        end = row;
        while (hidden > 0) {
            row->id = 0;
            row->b3 = 0xFF;
            row->b2 = TK_ROW_KAIZOU_UNKNOWN;
            row++;
            hidden--;
        }
        break;
    }
    }
    g_TkMn2ListMax = ((uptr)row - (uptr)SYS_TBL) >> 2;
    g_TkMn2ListCount = ((uptr)end - (uptr)SYS_TBL) >> 2;
    if (g_TkMn2ListCount == 0) {
        g_TkMn2ListCount = 1;
    }
}

void TkMn2RefreshList(int mode) { TkMn2BuildItemList(mode, 0); }

void TkMn2BuildItemList_thunk(int mode, sptr arg) { TkMn2BuildItemList(mode, arg); }

int TkMn2SetFontShade(s32 red, s32 green, s32 blue, s32 alpha)
{
    g_TkMn2FontShade0[0] = red;
    g_TkMn2FontShade1[0] = green;
    g_TkMn2FontShade2[0] = blue;
    g_TkMn2FontShade3[0] = alpha;
    NO_RESULT;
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

void Menu_CursorEase(int summon, s32 *ratio, s32 *from, s32 *to, s32 *current)
{
    int pos;
    int old;

    if (summon == 1) {
        pos = TkMenuGetCurrentSummonPos();
    } else {
        pos = TkMenuGetCurrentPlayerPos();
    }
    old = *current;
    if (*ratio > 0) {
        *ratio -= 0x199;
        if (*ratio <= 0) {
            *ratio = 0;
            *from = pos;
            *to = pos;
        }
    } else if (*ratio != 0) {
        *ratio += 0x199;
        if (*ratio >= 0) {
            *ratio = 0;
            *from = pos;
            *to = pos;
        }
    }
    if (old != pos) {
        int step;

        if (summon == 1) {
            step = TkMenuGetSummonStep() << 12;
        } else {
            step = TkMenuGetPlayerStep() << 12;
        }
        *ratio = step;
        *from = old;
        *to = pos;
        *current = pos;
    }
}

u8 TkMn2GetOverDriveId(int chr) { return MsGetSavePlayerPtr(chr)->overdriveMode; }

void TkMn2SetOverDriveId(int chr, int mode) { MsGetSavePlayerPtr(chr)->overdriveMode = mode; }

s32 TkMn2GetOverDriveType(int chr) { return MsGetSavePlayerPtr(chr)->learnedModeMask; }

void TkMn2DrawHLine(int x, int y, int w, u32 colorLeft, u32 colorRight)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;
    GsAdPacket *cur = packet + 1;
    int x0 = (x << 4) + MENU_ORIGIN_X * 16;
    int y0 = (y << 4) + MENU_ORIGIN_Y * 16;
    int x1 = x0 + (w << 4);

    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
    cur[0].reg = MENU_REGS_LINE;
    cur[1].data = GS_PRIM_LINE | GS_PRIM_GOURAUD | GS_PRIM_BLEND | 0x80 | GS_PRIM_UV; /* 0x80: antialiased */
    cur[1].reg = colorLeft;
    cur[2].data = x0 | ((u64)y0 << 16);
    cur[2].reg = colorRight;
    cur[3].data = x1 | ((u64)y0 << 16);
    cur[3].reg = 0;
    cur += 4;
    tkFinishPacket(packet, cur);
    g_TkMn2DrawCursor = cur;
}

void TkMn2DrawRect(int x, int y, int w, int h, int colorLeft, int colorRight)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;
    GsAdPacket *cur = packet + 1;
    int x0 = (x + MENU_ORIGIN_X) << 4;
    int y0 = (y + MENU_ORIGIN_Y) << 4;
    int x1 = (x + w + MENU_ORIGIN_X) << 4;
    int y1 = (y + h + MENU_ORIGIN_Y) << 4;

    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 10);
    cur[0].reg = MENU_REGS_QUAD;
    cur[1].data = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV;
    cur[1].reg = (u32)colorLeft;
    cur[2].data = x0 | ((u64)y0 << 16);
    cur[2].reg = (u32)colorRight;
    cur[3].data = x1 | ((u64)y0 << 16);
    cur[3].reg = (u32)colorLeft;
    cur[4].data = x0 | ((u64)y1 << 16);
    cur[4].reg = (u32)colorRight;
    cur[5].data = x1 | ((u64)y1 << 16);
    cur[5].reg = 0;
    cur += 6;
    tkFinishPacket(packet, cur);
    g_TkMn2DrawCursor = cur;
}

void TkMn2DrawScissorRect(int x, int y, int w, int h)
{
    GsAdPacket *packet;
    GsAdPacket *cur;
    int right, bottom;
    int x0, x1, y0, y1;

    right = w + x;
    bottom = h + y;
    if (x >= 0) {
        x0 = x < MENU_SCREEN_W ? x : MENU_SCREEN_W - 1;
    } else {
        x0 = 0;
    }
    if (right >= 0) {
        x1 = right < MENU_SCREEN_W ? right : MENU_SCREEN_W - 1;
    } else {
        x1 = 0;
    }
    if (y >= 0) {
        y0 = y < MENU_SCREEN_H ? y : MENU_SCREEN_H - 1;
    } else {
        y0 = 0;
    }
    if (bottom >= 0) {
        if (bottom >= MENU_SCREEN_H) {
            y1 = MENU_SCREEN_H - 1;
        } else {
            y1 = bottom;
        }
    } else {
        y1 = 0;
    }
    packet = g_TkMn2DrawCursor;
    cur = packet + 1;
    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    cur[0].reg = GIF_REGS2(GIF_REG_AD, GIF_REG_AD);
    cur[1].data = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    cur[1].reg = GS_REG_SCISSOR_1;
    cur[2].data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 1);
    cur[2].reg = GS_REG_TEST_1;
    cur += 3;
    tkFinishPacket(packet, cur);
    g_TkMn2DrawCursor = cur;
}

void TkMn2DrawScissorClear(void) { TkMn2DrawScissorRect(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1); }

void TkMn2DrawInitPacket(void)
{
    uptr base = TOMenuGetPacketBuffAdrs();
    s32 size = TOMenuGetPacketBuffSize();
    s32 half = size / 128 << 6; /* second half of the double-buffered command area */

    if (g_TkMn2DrawBase == (GsAdPacket *)base) {
        g_TkMn2DrawCursor = (GsAdPacket *)(base + half);
    } else {
        g_TkMn2DrawCursor = (GsAdPacket *)base;
    }
    g_TkMn2FontShade0[0] = 0x80;
    g_TkMn2FontShade1[0] = 0x80;
    g_TkMn2FontShade2[0] = 0x80;
    g_TkMn2FontShade3[0] = 0x80;
    g_TkMn2DrawBase = g_TkMn2DrawCursor;
}

void TkMn2DrawEndTag(void)
{
    TkDmaTag *tag = (TkDmaTag *)g_TkMn2DrawCursor;

#ifdef FFX_TARGET_JP
    /* JP ends the chain with a quadword of VIF NOPs. */
    u32 *padding;

    tag->control = 0x70;
    tag->vifNop = 0;
    tag->vifDirect = 0;
    padding = (u32 *)(tag + 1);
    padding[0] = 0;
    padding[1] = 0;
    padding[2] = 0;
    padding[3] = 0;
    padding += 4;
    g_TkMn2DrawCursor = (GsAdPacket *)padding;
    tag->qwc = 1;
    tag->address = 0;
#else
    tag->control = 0x70;
    g_TkMn2DrawCursor = (GsAdPacket *)(tag + 1);
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0;
    tag->qwc = 0;
#endif
}

void TkMn2SendDmaVif1(const void *chain) {
    DmaChannel *channel = sceDmaGetChan(1);

    DMA_ENABLE_TAG_TRANSFER(channel);
    FlushCache(0);
    sceDmaSend(channel, chain);
}

void TkVU1SyncPath_thunk(void) { TkVU1SyncPath(); }

void TkMn2DrawKickPacketBody(int clearScissor)
{
    u32 used = (u8 *)g_TkMn2DrawCursor - (u8 *)g_TkMn2DrawBase;

    if (g_TkMn2DrawUsedMax < used) {
        g_TkMn2DrawUsedMax = used;
    }
    if (g_TkMn2DrawEndMax < g_TkMn2DrawCursor) {
        g_TkMn2DrawEndMax = g_TkMn2DrawCursor;
    }
    if (clearScissor != 0) {
        TkMn2DrawScissorClear();
    }
    TkMn2DrawEndTag();
    TkVU1SyncPath_thunk();
    if ((uptr)g_TkMn2DrawCursor < 0x2000000) {
        TkMn2SendDmaVif1(g_TkMn2DrawBase);
    } else {
        printf(g_TkMn2PacketOverMsg);
    }
    TkMn2DrawInitPacket();
}

void TkMn2DrawKickPacket(void) { TkMn2DrawKickPacketBody(1); }

void TkMn2DrawKickSyncPacket(void) {
    TkMn2DrawKickPacketBody(1);
    TkVU1SyncPath_thunk();
}

int TkMn2DrawKickSyncPacket2(void) {
    TkMn2DrawKickPacketBody(0);
    TkVU1SyncPath_thunk();
    NO_RESULT;
}

void TkMn2DrawCharFace(int x, int y, int chr)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpFacePlySmnSprite(packet + 1, chr, x, y, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawEntryBar(int entry, int x, int y, int width)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    TOMoveEntry(entry, x, y, width);
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktWindowEntryBar(entry, packet + 1);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawWindowEntryBar(int entry, int x, int y, int width)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    TOMoveWindowEntry(entry, x, y, width);
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktWindowEntryBar(entry, packet + 1);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

GsAdPacket *TkMn2AddPktScreenStrip(GsAdPacket *cur, int x, int y, int alpha, int gray)
{
    u32 color;

    gray |= (gray << 16) | (gray << 8);
    color = gray | (alpha << 24);
    x += MENU_ORIGIN_X * 16;
    y += MENU_ORIGIN_Y * 16;
    /* 0x1A00: where TkMn2DrawScreenStrips puts the strip. Width 0 and format 9 as in the original. */
    cur = tkPutTex0(cur, SCE_GS_SET_TEX0(0x1A00, 0, 9, 9, 7, 0, 0, 0, 0, 0, 0, 0), color);
    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
    cur[0].reg = MENU_REGS_SPRITE;
    cur[1].data = MENU_PRIM_SPRITE;
    cur[1].reg = 0;
    cur[2].data = x | ((u64)y << 16);
    cur[2].reg = 0x2002000;
    cur[3].data = (x + 0x2000) | ((u64)(y + 0x200) << 16);
    return cur + 4;
}

void TkMn2DrawScreenStrip(int x, int y, int alpha, int gray)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TkMn2AddPktScreenStrip(packet + 1, x, y, alpha, gray);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

int TkMn2TransFaceTex(int summon) {
    if (summon != 0) {
        TOMenuTransFaceSmnTex();
    } else {
        TOMenuTransFacePlyTex();
    }
    NO_RESULT;
}

void *TOAdpScrollBar(void *pkt, int x, int y, int w, int h, int pos, int page, int total);

void TkMn2DrawVertBar(int x, int y, int w, int h, int top, int visible, int count)
{
    GsAdPacket *packet;

    if (visible < count) {
        packet = g_TkMn2DrawCursor;
        g_TkMn2DrawCursor = packet + 1;
        g_TkMn2DrawCursor = TOAdpScrollBar(packet + 1, x, y, w, h, top, visible, count);
        tkFinishPacket(packet, g_TkMn2DrawCursor);
    }
}

void TkMn2DrawChrStatusPlate(int x, int y, int chr)
{
    GsAdPacket *packet;

    if ((TkMenuGetPartyBits() >> chr) & 1) {
        TkMn2DrawRect(x + g_TkMn2MainPlatePos.x, y + g_TkMn2MainPlatePos.y,
                      0x200, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
    }
    packet = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrStatusPlate(packet + 1, chr, x, y);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

int TkMn2DrawChrSmallPlate(int x, int y, int chr)
{
    GsAdPacket *packet;

    if ((TkMenuGetPartyBits() >> chr) & 1) {
        TkMn2DrawRect(x + g_TkMn2MainPlatePos.x, y + g_TkMn2MainPlatePos.y,
                      0x200, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
    }
    packet = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrSmallPlate(packet + 1, chr, x, y);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
    NO_RESULT;
}

void TkMn2DrawChrHpMpPlate(int x, int y, int chr, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrHpMpPlate(packet + 1, chr, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawChrNamePlate(int x, int y, int chr, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOMenuDrawChrNamePlate(packet + 1, chr, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawSheetCellPlate(int x, int y, int cell)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktSheetCellPlate(packet + 1, cell, x, y);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

int TkMn2DrawSheetCellPlateShade(int x, int y, int cell)
{
    GsAdPacket *packet;
    u32 color = g_TkMn2FontShade0[0] | (g_TkMn2FontShade1[0] << 8) | (g_TkMn2FontShade2[0] << 16) | (g_TkMn2FontShade3[0] << 24);

    packet = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktSheetCellPlateRGBA(packet + 1, cell, x, y, color, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
    NO_RESULT;
}

void TkMn2DrawMesL(int x, int y, u8 *text, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontRGBA(packet + 1, text, x, y, color, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMesExtL(int x, int y, u8 *text, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontLClutRGBA(packet + 1, 0, text, x, y, color, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

int TkMn2SetMacroParam(int slot, int type, MenuMacroValue value) {
    TOMenuSetMacroCommandType(0, slot, type);
    TOMenuSetMacroCommandValue(0, slot, value);
    NO_RESULT;
}

void TkMn2DrawMesM(int x, int y, u8 *text, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpStrFontMCode(packet + 1, text, x, y, color, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMesMR(int x, int y, u8 *text, int color)
{
    int width = TOTextWidth12(text);
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpStrFontMCode(packet + 1, text, x - width, y, color, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void MenuDrawChrNameOrCommand(int id, int x, int y, int color)
{
    GsAdPacket *packet;

    if (id == 100) {
        TkMn2DrawMesL(x, y, TkMn2GetCommandName(0x30FF), color);
        return;
    }
    packet = g_TkMn2DrawCursor;
    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktChrNameIcon(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMenuDrawMenuCommand(int id, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktCommandIconName(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMenuDrawMenuAbility(int id, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconAbilityName(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMenuItem(int id, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconItemAbmap(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMenuImportant(int id, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconImportantName(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMenuWeapon(int id, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconWeaponName(packet + 1, id, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawMenuWeapon2(SaveEquipment *equipment, int x, int y, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconWeaponName2(packet + 1, equipment, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

u16 TkMn2StringWidth(u8 *text) { return TOGetMessageSizePacked(text); }

int TkMn2StringWidthHeight(u8 *text) { return TOGetMessageSizePacked(text); }

void TkMn2DrawMesLR(int x, int y, u8 *text, int color)
{
    int width = TkMn2StringWidth(text);
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktBaseMesFontRGBA(packet + 1, text, x - width, y, color, g_TkMn2FontShade0[0], g_TkMn2FontShade1[0], g_TkMn2FontShade2[0], g_TkMn2FontShade3[0]);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

#ifndef FFX_PARTIAL_EE
/* Order of the 20 unlock bits tested by TkMn2BuildItemList for Overdrive modes. */
u8 g_TkMn2OverDriveTypeOrder[20] PAL_DATA("overdrive_order") = {
    2, 0, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkMn2SaveFontShade and TkMn2RestoreFontShade copy between the current
 * component in slot 0 and its saved value in slot 1. */
s32 g_TkMn2FontShade0[2] PAL_DATA("font_shade_red") = { 0 };
s32 g_TkMn2FontShade1[2] PAL_DATA("font_shade_green") = { 0 };
s32 g_TkMn2FontShade2[2] PAL_DATA("font_shade_blue") = { 0 };
s32 g_TkMn2FontShade3[2] PAL_DATA("font_shade_alpha") = { 0 };
#endif
