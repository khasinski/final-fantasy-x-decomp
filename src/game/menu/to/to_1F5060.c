/* tu_221 0x1f5060-0x1f8418: low; ~TOAdpMenuIconWeaponName2 (config/tu_map.tsv) */
/* Text drawing for menu and battle packets. The first group draws an icon followed by the name of a command, item,
 * weapon, ability, key item or character; the next groups draw strings and numbers in the medium font, two smaller
 * ASCII fonts, the small font and the large font with control codes. It also draws two styles of stretched window
 * frame. Most functions append to a given packet and return its new end. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"

void *TOAddPktCommandIconName(void *list, int id, int x, int y, int clut)
{
    u8 *base;
    BattleActionData *t = MsGetComData(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, clut);
}

void *TOAdpMenuIconItemAbmap(void *list, int id, int x, int y, int clut)
{
    u8 *base;
    BattleItemData *t = MsGetRomItem(id, &base);
    u8 *text = base + t->action.name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->action.icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, clut);
}

void *TOAdpMenuIconWeaponName2(void *list, SaveEquipment *it, int x, int y, int clut)
{
    u8 *text = MsWeaponName(it->nameId, it->owner, MsGetSaveConfigHiragana(), 0);
    list = TOAddPktMenuIcon(list, x + 0xC, y + 1, it->kind + it->owner * 2 + 1);
    list = TOAddPktBaseMesFont(list, text, x + 0x1D, y + 1, clut);
    if (it->owner == it->equippedBy) {
        list = TOAddPktMenuIcon(list, x + 0xC, y + 1, 0x31);
    }
    return list;
}

void *TOAdpMenuIconWeaponName(void *list, int id, int x, int y, int clut)
{
    u8 *buf;
    SaveEquipment *it = MsGetSaveWeapon(id, &buf);
    int rowY = y + 1;
    u8 *text = MsGetSaveWeaponName(id);

    list = TOAddPktMenuIcon(list, x + 0xC, rowY, (it->kind + it->owner * 2 + 1) & 0xFF);
    list = TOAddPktBaseMesFont(list, text, x + 0x1D, rowY, clut);
    if (it->owner == it->equippedBy) {
        list = TOAddPktMenuIcon(list, x + 0xC, rowY, 0x31);
    }
    return list;
}

void *TOAdpMenuIconAbilityName(void *list, int id, int x, int y, int clut)
{
    u8 *base;
    BattleAutoAbility *t = MsGetRomAbility(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, clut);
}

void *TOAdpMenuIconImportantName(void *list, int id, int x, int y, int clut)
{
    u8 *base;
    KeyItemData *t = MsImportantPtr(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, clut);
}

void *TOAdpMenuIconChrName(void *list, int id, int x, int y, int clut)
{
    u8 *text = TOGetSaveChrName(id);

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, 0x13);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, clut);
}

void TOMkpMenuIconCommandName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktCommandIconName(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

int TOMkpMenuIconItemName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpMenuIconItemAbmap(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
    NO_RESULT;
}

void TOMkpMenuIconWeaponName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpMenuIconWeaponName(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

void TOMkpMenuIconAbilityName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpMenuIconAbilityName(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

void TOMkpMenuIconImportantName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpMenuIconImportantName(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

void TOMkpMenuIconChrName(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpMenuIconChrName(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

void TOMkpSetEnvSubFont(void)
{
    g_TOPktCursor = TOAdpSetEnvSubFont(g_TOPktCursor);
    TOCtrlPkt();
}

void *TOAdpSetEnvSubFont(void *list)
{
    Qword *p = (Qword *)list;

    GIFP_AD_TAG(p, 5);
    GIFP_AD(p, 0, GS_REG_TEXFLUSH);
    GIFP_AD(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIFP_AD(p, SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIFP_AD(p, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), GS_REG_TEX1_1);
    GIFP_AD(p, SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), GS_REG_CLAMP_1);
    return p;
}

void TOMkpStrFontMCode(u8 *text, int x, int y)
{
    g_TOPktCursor = TOAdpStrFontMCode(g_TOPktCursor, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpStrFontMCodeColour(u8 *text, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpStrFontMCode(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpStrFontMCodeAlpha(u8 *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TOAdpStrFontMCode(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMkpStrFontMCodeRGBA(u8 *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TOAdpStrFontMCode(g_TOPktCursor, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void *TOAdpStrFontMCode(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int a)
{
    list = TOAdpSetEnvSubFont(list);
    while (*text != 0) {
        list = TOAdpFontMCode(list, text, x, y, clut, r, g, b, a);
        x += 12;
        text = TOSkipCode(text);
    }
    return list;
}

void *TOAdpFontMCode(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch;
    int u0;
    int v0;
    int csa0;
    int csa1;

    if (*text < 0x30) {
        ch = text[1] + 0xA0;
    } else {
        ch = *text - 0x30;
    }
    u0 = ((ch % 24) / 2) * 10;
    v0 = (ch / 24) * 12;
    csa0 = (clut & 0xF) * 2 + (ch & 1);
    csa1 = ((clut >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 14);
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 11, y + 13);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 10, y + 12);
    return p;
}

void TOMkpEasyStrFontM(char *text, int x, int y)
{
    g_TOPktCursor = TOAdpStrFontM(g_TOPktCursor, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpStrFontM(char *text, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpStrFontM(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpStrFontMAlpha(char *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TOAdpStrFontM(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMkpStrFontMRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TOAdpStrFontM(g_TOPktCursor, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void TOMkpValueFontM(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFontM(g_TOPktCursor, value, x, y, clut);
}

int TOMkpValueFontMClutRight(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFontMClutRight(g_TOPktCursor, value, x, y, clut);
    NO_RESULT;
}

void *TOAdpValueFontM(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    sprintf(buf, g_TOFmtDecimal, value);
    return TOAdpStrFontM(list, buf, x, y, clut, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpValueFontMClutRight(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    sprintf(buf, g_TOFmtDecimal, value);
    x += 2;
    return TOAdpStrFontM(list, buf, x - strlen(buf) * 12, y, clut, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpStrFontM(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a)
{

    list = TOAdpSetEnvSubFont(list);
    while (*text != 0) {
        list = TOAdpFontM_ASCII(list, text, x, y, clut, r, g, b, a);
        text++;
        x += 12;
    }
    return list;
}

void TOMkpFontM_ASCII(char *text, int x, int y)
{
    g_TOPktCursor = TOAdpFontM_ASCII(g_TOPktCursor, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void *TOAdpFontM_ASCII(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *text - 0x20;
    int u0 = ((ch % 24) / 2) * 10;
    int v0 = (ch / 24) * 12 + 0x90;
    int csa0 = (clut & 0xF) * 2 + (ch & 1);
    int csa1 = ((clut >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 14);
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 11, y + 13);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 10, y + 12);
    return p;
}

void TOMkpValueFont3d80(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFont3d80(g_TOPktCursor, value, x, y, clut);
}

void *TOAdpValueFont3d80(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    sprintf(buf, g_TOFmtDecimal, value);
    x += 2;
    return TODrawFont3d80String(list, buf, x - strlen(buf) * 10, y, clut, 0x80, 0x80, 0x80, 0x80);
}

void TOMkpFont3d80String(char *text, int x, int y)
{
    g_TOPktCursor = TODrawFont3d80String(g_TOPktCursor, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpFont3d80StringColour(char *text, int x, int y, int clut)
{
    g_TOPktCursor = TODrawFont3d80String(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpFont3d80StringAlpha(char *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TODrawFont3d80String(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMkpFont3d80StringRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TODrawFont3d80String(g_TOPktCursor, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void *TODrawFont3d80String(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a)
{

    list = TOAdpSetEnvSubFont(list);
    while (*text != 0) {
        list = TODrawFont3d80Glyph(list, text, x, y, clut, r, g, b, a);
        text++;
        x += 10;
    }
    return list;
}

void *TODrawFont3d80Glyph(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *text - 0x20;
    int u0 = ((ch % 32) / 2) * 8;
    int v0 = (ch / 32) * 10 + 0xC0;
    int csa0 = (clut & 0xF) * 2 + (ch & 1);
    int csa1 = ((clut >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 14);
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 10);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 9, y + 11);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 10);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 8, y + 10);
    return p;
}

void TOMkpFont3d80SmallString(char *text, int x, int y)
{
    g_TOPktCursor = TODrawFont3d80SmallString(g_TOPktCursor, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpFont3d80SmallStringColour(char *text, int x, int y, int clut)
{
    g_TOPktCursor = TODrawFont3d80SmallString(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void TOMkpFont3d80SmallStringAlpha(char *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TODrawFont3d80SmallString(g_TOPktCursor, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMkpFont3d80SmallStringRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TODrawFont3d80SmallString(g_TOPktCursor, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void *TODrawFont3d80SmallString(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a)
{

    list = TOAdpSetEnvSubFont(list);
    while (*text != 0) {
        list = TODrawFont3d80SmallGlyph(list, text, x, y, clut, r, g, b, a);
        text++;
        x += 10;
    }
    return list;
}

void *TODrawFont3d80SmallGlyph(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *text - 0x20;
    int u0 = ((ch % 32) / 2) * 8;
    int v0 = (ch / 32) * 8 + 0xF0;
    int csa0 = (clut & 0xF) * 2 + (ch & 1);
    int csa1 = ((clut >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 14);
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 8);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 9, y + 9);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT8, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, TO_VRAM_ASCII_FONT, 2, SCE_GS_PSMT4, 7, 8, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 8);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 8, y + 8);
    return p;
}

void TOInitAddPkt(void)
{
    g_TOAddPktEnabled = 0;
}

void TOSetAddPkt(void)
{
    g_TOAddPktEnabled = 1;
}

u64 TOGetGsRegWord(void)
{
    return SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1);
}

s32 func_001F6EC0(void)
{
    return 0x2EDC;
}

void *TOAdpSetEnvScreenScissor(void *list)
{
    g_TOPktCursor = list;
    GIF_AD_TAG(5);
    TOGsTEXFLUSH();
    GIF_AD(SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    return g_TOPktCursor;
}

void *TOAdpWindowFrameSheet3E00(void *list, int x0, int y0, int x1, int y1)
{
    int middleW;
    int middleH;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(9, 1, 1, MENU_PRIM_SPRITE, 0, 5);
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    middleW = (x1 - x0) - 0x22;
    middleH = (y1 - y0) - 0x14;

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x88, 0);
    TOGsXYZ2Offset(x0, y0);
    TOGsXY2(0x99, 0xA);
    TOGsXYZ2Offset(x0 + 0x11, y0 + 0xA);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x99, 0);
    TOGsXYZ2Offset(x0 + 0x11, y0);
    TOGsXY2(0x9C, 0xA);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0 + 0xA);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9D, 0);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0);
    TOGsXY2(0xAE, 0xA);
    TOGsXYZ2Offset(x0 + 0x11 + middleW + 0x11, y0 + 0xA);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x88, 0xA);
    TOGsXYZ2Offset(x0, y0 + 0xA);
    TOGsXY2(0x99, 0xD);
    TOGsXYZ2Offset(x0 + 0x11, y0 + 0xA + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x99, 0xA);
    TOGsXYZ2Offset(x0 + 0x11, y0 + 0xA);
    TOGsXY2(0x9C, 0xD);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0 + 0xA + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9D, 0xA);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0 + 0xA);
    TOGsXY2(0xAE, 0xD);
    TOGsXYZ2Offset(x0 + 0x11 + middleW + 0x11, y0 + 0xA + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x88, 0xE);
    TOGsXYZ2Offset(x0, y0 + 0xA + middleH);
    TOGsXY2(0x99, 0x18);
    TOGsXYZ2Offset(x0 + 0x11, y0 + 0xA + middleH + 0xA);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x99, 0xE);
    TOGsXYZ2Offset(x0 + 0x11, y0 + 0xA + middleH);
    TOGsXY2(0x9C, 0x18);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0 + 0xA + middleH + 0xA);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9D, 0xE);
    TOGsXYZ2Offset(x0 + 0x11 + middleW, y0 + 0xA + middleH);
    TOGsXY2(0xAE, 0x18);
    TOGsXYZ2Offset(x0 + 0x11 + middleW + 0x11, y0 + 0xA + middleH + 0xA);

    return g_TOPktCursor;
}

void *TOAdpWindowFrameSheet3F00(void *list, int x0, int y0, int x1, int y1)
{
    int middleW;
    int middleH;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(9, 1, 1, MENU_PRIM_SPRITE, 0, 5);
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    middleW = (x1 - x0) - 0x11;
    middleH = (y1 - y0) - 0x11;

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x93, 0x98);
    TOGsXYZ2Offset(x0, y0);
    TOGsXY2(0x9B, 0xA0);
    TOGsXYZ2Offset(x0 + 8, y0 + 8);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9B, 0x98);
    TOGsXYZ2Offset(x0 + 8, y0);
    TOGsXY2(0xA0, 0xA0);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0 + 8);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xA0, 0x98);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0);
    TOGsXY2(0xA9, 0xA0);
    TOGsXYZ2Offset(x0 + 8 + middleW + 9, y0 + 8);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x93, 0xA0);
    TOGsXYZ2Offset(x0, y0 + 8);
    TOGsXY2(0x9B, 0xA3);
    TOGsXYZ2Offset(x0 + 8, y0 + 8 + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9B, 0xA0);
    TOGsXYZ2Offset(x0 + 8, y0 + 8);
    TOGsXY2(0xA0, 0xA3);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0 + 8 + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xA0, 0xA0);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0 + 8);
    TOGsXY2(0xA9, 0xA3);
    TOGsXYZ2Offset(x0 + 8 + middleW + 9, y0 + 8 + middleH);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x93, 0xA3);
    TOGsXYZ2Offset(x0, y0 + 8 + middleH);
    TOGsXY2(0x9B, 0xAC);
    TOGsXYZ2Offset(x0 + 8, y0 + 8 + middleH + 9);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x9B, 0xA3);
    TOGsXYZ2Offset(x0 + 8, y0 + 8 + middleH);
    TOGsXY2(0xA0, 0xAC);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0 + 8 + middleH + 9);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xA0, 0xA3);
    TOGsXYZ2Offset(x0 + 8 + middleW, y0 + 8 + middleH);
    TOGsXY2(0xA9, 0xAC);
    TOGsXYZ2Offset(x0 + 8 + middleW + 9, y0 + 8 + middleH + 9);

    return g_TOPktCursor;
}

extern TOGlyphInfo g_TOGlyphInfo;
extern TextItem g_TOTextItem;

void *TOAddPktMesFontLChar(void *list, u8 *text, int x, int y)
{
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    TextItem *it;

    memset(glyph, 0, 0x20);
    memset(&g_TOTextItem, 0, 0x14);
    g_TOPktCursor = list;
    it = &g_TOTextItem;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->clut = 0;
    it->fontMode = 0;
    TOGetFontInfo(text, glyph);
    _TOMakePktFont1612Shadow(it, glyph);
    _TOMakePktFont1612Font(it, glyph);
    it->box.x0 += glyph->width + 2;
    return g_TOPktCursor;
}

void *TOAddPktMesFontL(void *list, u8 *text, int x, int y)
{
    return TOAddPktMesFontLRGBA(list, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesFontLStyle(void *list, void *text, int x, int y, int clut)
{
    return TOAddPktMesFontLRGBA(list, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesFontLStyleAlpha(void *list, u8 *text, int x, int y, int clut, int alpha)
{
    return TOAddPktMesFontLRGBA(list, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
}

void *TOAddPktMesFontLRGBA(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int a)
{
    int rx = x;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    TextItem *it = &g_TOTextItem;

    memset(glyph, 0, 0x20);
    memset(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = rx;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->fontMode = 0;
    it->clut = clut;
    while (*text != 0) {
        switch (TOGetGroup(*text)) {
        case 4:
            TOGetFontInfo(text, glyph);
            _TOMakePktFont1612Shadow(it, glyph);
            _TOMakePktFont1612Font(it, glyph);
            it->box.x0 += glyph->width + 2;
            break;
        case 2:
            if (*text == 10) {
                if ((text[1] & 0xF) != 0) {
                    it->clut = (it->clut & 0xF0) | ((text[1] & 0xF) - 1);
                }
                if ((text[1] & 0xF0) >= 0x40) {
                    it->clut = (it->clut & 0xF) | ((text[1] & 0xF0) - 0x40);
                }
            }
            if (*text == 11) {
                list = TOAdpButtonIcon(g_TOPktCursor, text[1], it->box.x0, it->box.y0);
                g_TOPktCursor = list;
                it->box.x0 += 0x16;
            }
            break;
        }
        text = TOSkipCode(text);
    }
    return g_TOPktCursor;
}

void *TOAddPktMesFontLKey(void *list, int id, u8 *text, int x, int y)
{
    return TOAddPktMesFontLKeyRGBA(list, id, text, x, y, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesFontLKeyStyle(void *list, int id, u8 *text, int x, int y, int clut)
{
    return TOAddPktMesFontLKeyRGBA(list, id, text, x, y, clut, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesFontLKeyStyleAlpha(void *list, int id, u8 *text, int x, int y, int clut, int alpha)
{
    return TOAddPktMesFontLKeyRGBA(list, id, text, x, y, clut, 0x80, 0x80, 0x80, alpha);
}

void *TOAddPktChangeMacro(int id, u8 *s, TextItem *it);

void *TOAddPktMesFontLKeyRGBA(void *list, int id, u8 *text, int x, int y, int clut, int r, int g, int b, int a)
{
    TextItem *it = &g_TOTextItem;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;

    memset(glyph, 0, 0x20);
    memset(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->fontMode = 0;
    it->clut = clut;
    while (*text != 0) {
        switch (TOGetGroup(*text)) {
        case 4:
            TOGetFontInfo(text, glyph);
            _TOMakePktFont1612Shadow(it, glyph);
            _TOMakePktFont1612Font(it, glyph);
            it->box.x0 += glyph->width + 2;
            break;
        case 1:
            it->box.x0 = x;
            it->box.y0 += 0x14;
            break;
        case 2:
            if (*text == 0x10 && (u32)(text[1] - 0x50) < 8) {
                TOAddPktChangeMacro(id, text, it);
                break;
            }
            if (*text == 10) {
                if ((text[1] & 0xF) != 0) {
                    it->clut = (it->clut & 0xF0) | ((text[1] & 0xF) - 1);
                }
                if ((text[1] & 0xF0) >= 0x40) {
                    it->clut = (it->clut & 0xF) | ((text[1] & 0xF0) - 0x40);
                }
            } else if (*text == 11) {
                g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, text[1], it->box.x0, it->box.y0);
                it->box.x0 += 0x16;
            }
            break;
        case 3:
            TOAddPktChangeMacro(id, text, it);
            break;
        }
        text = TOSkipCode(text);
    }
    return g_TOPktCursor;
}

void *TOAddPktChangeMacro(int id, u8 *text, TextItem *it)
{
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    u8 code;

    memset(glyph, 0, 0x20);
    text = TOGetChangeMacroAddress(id, text);
    if (text == 0) {
        return g_TOPktCursor;
    }
    while ((code = *text) != 0) {
        if (code == 7) {
            if ((u8)(text[1] + 0x20) < 0x10) {
                it->box.x0 += (text[1] + 0xFF20);
            }
            text = TOSkipCode(text);
        } else if ((u32)(code - 0x12) < 0x11) {
            TOAddPktChangeMacro(id, text, it);
            text = TOSkipCode(text);
        } else {
            text = TOGetFontInfo(text, glyph);
            if (it->fontMode == 1) {
                _TOMakePktFont1612Edge(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->width + 4;
            } else {
                _TOMakePktFont1612Shadow(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->width + 2;
            }
        }
    }
    return g_TOPktCursor;
}

void *TOAdpStrFontS(void *list, u8 *text, int x, int y, int clut)
{
    TextItem *it = &g_TOTextItem;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;

    memset(glyph, 0, 32);
    memset(it, 0, 20);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->fontMode = 0;
    it->clut = clut;
    for (; *text; text = TOSkipCode(text)) {
        TOFontGlyphSprite(text, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return g_TOPktCursor;
}

void *TOAdpNumStrFontS(void *list, const char *text, int x, int y, int clut)
{
    char buf[64];

    TONumberFontString(text, buf);
    return TOAdpStrFontS(list, buf, x, y, clut);
}

void *TOAdpValueFontS(void *list, int value, int x, int y, int clut)
{
    char buf[32];
    u8 *digit;
    TextItem *it;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    memset(glyph, 0, 32);
    memset(&g_TOTextItem, 0, 20);
    g_TOPktCursor = list;
    sprintf(buf, g_TOFmtDecimal, value);
    it = &g_TOTextItem;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->fontMode = 0;
    it->clut = clut;
    for (digit = (u8 *)buf; *digit; digit = TOSkipCode(digit)) {
        TOFontGlyphSprite(digit, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return g_TOPktCursor;
}

void *TOAdpValueFontSRight(void *list, int value, int x, int y, int clut)
{
    char buf[32];
    u8 *digit;
    TextItem *it;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    memset(glyph, 0, 32);
    memset(&g_TOTextItem, 0, 20);
    g_TOPktCursor = list;
    sprintf(buf, g_TOFmtDecimal, value);
    x -= strlen(buf) * 11;
    it = &g_TOTextItem;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->fontMode = 0;
    it->clut = clut;
    for (digit = (u8 *)buf; *digit; digit = TOSkipCode(digit)) {
        TOFontGlyphSprite(digit, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return g_TOPktCursor;
}

void *TOAdpValueFontLRight(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    sprintf(buf, g_TOFmtDecimal, value);
    return TOAddPktMesFontLStyle(list, buf, x - strlen(buf) * 12, y, clut);
}
