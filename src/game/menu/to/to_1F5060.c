/* tu_221 0x1f5060-0x1f8418: low; ~TOAdpMenuIconWeaponName2 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"

void *func_001F5060(void *list, int id, int x, int y, int d)
{
    u8 *base;
    BattleActionData *t = MsGetComData(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, d);
}

void *TOAdpMenuIconItemAbmap(void *list, int id, int x, int y, int d)
{
    u8 *base;
    BattleItemData *t = MsGetRomItem(id, &base);
    u8 *text = base + t->action.name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->action.icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, d);
}

void *TOAdpMenuIconWeaponName2(void *list, SaveEquipment *it, int x, int y, int d)
{
    u8 *text = MsWeaponName(it->nameId, it->owner, MsGetSaveConfigHiragana(), 0);
    list = TOAddPktMenuIcon(list, x + 0xC, y + 1, it->kind + it->owner * 2 + 1);
    list = TOAddPktBaseMesFont(list, text, x + 0x1D, y + 1, d);
    if (it->owner == it->equippedBy) {
        list = TOAddPktMenuIcon(list, x + 0xC, y + 1, 0x31);
    }
    return list;
}

void *func_001F5290(void *list, int id, int x, int y, int d)
{
    int buf;
    SaveEquipment *it = MsGetSaveWeapon(id, &buf);
    int y1 = y + 1;
    u8 *text = MsGetSaveWeaponName(id);

    list = TOAddPktMenuIcon(list, x + 0xC, y1, (it->kind + it->owner * 2 + 1) & 0xFF);
    list = TOAddPktBaseMesFont(list, text, x + 0x1D, y1, d);
    if (it->owner == it->equippedBy) {
        list = TOAddPktMenuIcon(list, x + 0xC, y1, 0x31);
    }
    return list;
}

void *func_001F5380(void *list, int id, int x, int y, int d)
{
    u8 *base;
    BattleAutoAbility *t = MsGetRomAbility(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, d);
}

void *TOAdpMenuIconImportantName(void *list, int id, int x, int y, int d)
{
    u8 *base;
    KeyItemData *t = MsImportantPtr(id, &base);
    u8 *text = base + t->name.parts[0].offset;

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, t->icon);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, d);
}

void *func_001F54B0(void *list, int id, int x, int y, int d)
{
    u8 *text = TOGetSaveChrName(id);

    y++;
    list = TOAddPktMenuIcon(list, x + 0xC, y, 0x13);
    return TOAddPktBaseMesFont(list, text, x + 0x1D, y, d);
}

void func_001F5538(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F5060(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F5580(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAdpMenuIconItemAbmap(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F55C8(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F5290(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F5610(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F5380(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F5658(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAdpMenuIconImportantName(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F56A0(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F54B0(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpSetEnvSubFont(void)
{
    InvokedFromSelectCursor = func_001F5718(InvokedFromSelectCursor);
    TOCtrlPkt();
}

void *func_001F5718(void *list)
{
    Qword *p = (Qword *)list;

    GIFP_AD_TAG(p, 5);
    GIFP_AD(p, 0, 0x3F);
    GIFP_AD(p, 0x8000000044UL, 0x42);
    GIFP_AD(p, 0xF, 0x47);
    GIFP_AD(p, 0x60, 0x14);
    GIFP_AD(p, 5, 8);
    return p;
}

void func_001F5790(u8 *a, int b, int c)
{
    InvokedFromSelectCursor = func_001F5918(InvokedFromSelectCursor, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F57E8(u8 *a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F5918(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F5848(u8 *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F5918(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, e);
    TOCtrlPkt();
}

void func_001F58A8(u8 *a, int b, int c, int d, int e, int f, int g, int h)
{
    InvokedFromSelectCursor = func_001F5918(InvokedFromSelectCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void *func_001F5918(void *list, u8 *s, int x, int y, int a, int b, int c, int d, int e)
{
    list = func_001F5718(list);
    while (*s != 0) {
        list = func_001F59F0(list, s, x, y, a, b, c, d, e);
        x += 12;
        s = TOSkipCode(s);
    }
    return list;
}

void *func_001F59F0(void *list, u8 *s, int x, int y, int a, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch;
    int u0;
    int v0;
    int csa0;
    int csa1;

    if (*s < 0x30) {
        ch = s[1] + 0xA0;
    } else {
        ch = *s - 0x30;
    }
    u0 = ((ch % 24) / 2) * 10;
    v0 = (ch / 24) * 12;
    csa0 = (a & 0xF) * 2 + (ch & 1);
    csa1 = ((a >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = 0xE0AB400000008001UL;
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EBC, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EBC, 0, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 11, y + 13);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EB8, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EB8, 0, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 10, y + 12);
    return p;
}

void TOMkpEasyStrFontM(char *a, int b, int c)
{
    InvokedFromSelectCursor = TOAdpStrFontM(InvokedFromSelectCursor, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F5D08(char *a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAdpStrFontM(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F5D68(char *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = TOAdpStrFontM(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, e);
    TOCtrlPkt();
}

void func_001F5DC8(char *a, int b, int c, int d, int e, int f, int g, int h)
{
    InvokedFromSelectCursor = TOAdpStrFontM(InvokedFromSelectCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void func_001F5E38(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F5EC8(InvokedFromSelectCursor, a, b, c, d);
}

void TOMkpValueFontMClutRight(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAdpValueFontMClutRight(InvokedFromSelectCursor, a, b, c, d);
}

void *func_001F5EC8(void *list, int n, int x, int y, int d)
{
    char buf[32];

    func_002F0008(buf, D_0056FF90, n);
    return TOAdpStrFontM(list, buf, x, y, d, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpValueFontMClutRight(void *list, int n, int x, int y, int d)
{
    char buf[32];

    func_002F0008(buf, D_0056FF90, n);
    x += 2;
    return TOAdpStrFontM(list, buf, x - func_002F0840(buf) * 12, y, d, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpStrFontM(void *list, char *s, int x, int y, int a, int b, int c, int d, int e)
{

    list = func_001F5718(list);
    while (*s != 0) {
        list = TOAdpFontM_ASCII(list, s, x, y, a, b, c, d, e);
        s++;
        x += 12;
    }
    return list;
}

void func_001F60B0(char *a, int b, int c)
{
    InvokedFromSelectCursor = TOAdpFontM_ASCII(InvokedFromSelectCursor, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void *TOAdpFontM_ASCII(void *list, char *s, int x, int y, int a, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *s - 0x20;
    int u0 = ((ch % 24) / 2) * 10;
    int v0 = (ch / 24) * 12 + 0x90;
    int csa0 = (a & 0xF) * 2 + (ch & 1);
    int csa1 = ((a >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = 0xE0AB400000008001UL;
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EBC, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EBC, 0, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 11, y + 13);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EB8, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EB8, 0, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 10, v0 + 12);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 10, y + 12);
    return p;
}

void func_001F63B8(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAdpValueFont3d80(InvokedFromSelectCursor, a, b, c, d);
}

void *TOAdpValueFont3d80(void *list, int n, int x, int y, int d)
{
    char buf[32];

    func_002F0008(buf, D_0056FF90, n);
    x += 2;
    return TODrawFont3d80String(list, buf, x - func_002F0840(buf) * 10, y, d, 0x80, 0x80, 0x80, 0x80);
}

void func_001F64A0(char *a, int b, int c)
{
    InvokedFromSelectCursor = TODrawFont3d80String(InvokedFromSelectCursor, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F64F8(char *a, int b, int c, int d)
{
    InvokedFromSelectCursor = TODrawFont3d80String(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F6558(char *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = TODrawFont3d80String(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, e);
    TOCtrlPkt();
}

void func_001F65B8(char *a, int b, int c, int d, int e, int f, int g, int h)
{
    InvokedFromSelectCursor = TODrawFont3d80String(InvokedFromSelectCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void *TODrawFont3d80String(void *list, char *s, int x, int y, int a, int b, int c, int d, int e)
{

    list = func_001F5718(list);
    while (*s != 0) {
        list = TODrawFont3d80Glyph(list, s, x, y, a, b, c, d, e);
        s++;
        x += 10;
    }
    return list;
}

void *TODrawFont3d80Glyph(void *list, char *s, int x, int y, int a, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *s - 0x20;
    int u0 = ((ch % 32) / 2) * 8;
    int v0 = (ch / 32) * 10 + 0xC0;
    int csa0 = (a & 0xF) * 2 + (ch & 1);
    int csa1 = ((a >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = 0xE0AB400000008001UL;
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EBC, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EBC, 0, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 10);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 9, y + 11);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EB8, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EB8, 0, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 10);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 8, y + 10);
    return p;
}

void func_001F6990(char *a, int b, int c)
{
    InvokedFromSelectCursor = func_001F6B18(InvokedFromSelectCursor, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F69E8(char *a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F6B18(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, 0x80);
    TOCtrlPkt();
}

void func_001F6A48(char *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F6B18(InvokedFromSelectCursor, a, b, c, d, 0x80, 0x80, 0x80, e);
    TOCtrlPkt();
}

void func_001F6AA8(char *a, int b, int c, int d, int e, int f, int g, int h)
{
    InvokedFromSelectCursor = func_001F6B18(InvokedFromSelectCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void *func_001F6B18(void *list, char *s, int b, int c, int d, int e, int f, int g, int h)
{

    list = func_001F5718(list);
    while (*s != 0) {
        list = func_001F6BD8(list, s, b, c, d, e, f, g, h);
        s++;
        b += 10;
    }
    return list;
}

void *func_001F6BD8(void *list, char *s, int x, int y, int a, int r, int g, int b, int alpha)
{
    Qword *p = (Qword *)list;
    int ch = *s - 0x20;
    int u0 = ((ch % 32) / 2) * 8;
    int v0 = (ch / 32) * 8 + 0xF0;
    int csa0 = (a & 0xF) * 2 + (ch & 1);
    int csa1 = ((a >> 4) & 0xF) * 2 + (ch & 1);

    p->ul64[0] = 0xE0AB400000008001UL;
    p->ul64[1] = 0x43431EE43431EEUL;
    p++;
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EBC, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EBC, 0, 0, csa1, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 1, y + 1);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 8);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 9, y + 9);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x13, 7, 8, 1, 0, 0x2EB8, 0, 0, 0, 1);
    p = (Qword *)TOAdpTEX0((GsAdPacket *)p, 0x3D80, 2, 0x14, 7, 8, 1, 0, 0x2EB8, 0, 0, csa0, 0);
    p = (Qword *)TOAdpWords4((Quad32 *)p, r, g, b, alpha);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0, v0);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (Qword *)TOAdpXY2((Quad32 *)p, u0 + 8, v0 + 8);
    p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x + 8, y + 8);
    return p;
}

void TOInitAddPkt(void)
{
    D_0032363C = 0;
}

void TOSetAddPkt(void)
{
    D_0032363C = 1;
}

u64 TOGetGsRegWord(void)
{
    return 0x2005D40621313E00UL;
}

s32 func_001F6EC0(void)
{
    return 0x2EDC;
}

void *func_001F6EC8(void *list)
{
    InvokedFromSelectCursor = list;
    GIF_CUR()->ul64[0] = 0x1000000000008005UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    func_001FB290();
    GIF_AD(0x019F000001FF0000UL, 0x40);
    GIF_AD(0, 0x08);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    return InvokedFromSelectCursor;
}

void *func_001F6F88(void *list, int x0, int y0, int x1, int y1)
{
    int ww;
    int hh;

    InvokedFromSelectCursor = list;
    GIF_CUR()->ul64[0] = 0x1000000000000006UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    func_001FB290();
    GIF_AD(0x019F000001FF0000UL, 0x40);
    GIF_AD(0, 8);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x4005D40621313E00UL, 6);
    GIF_CUR()->ul64[0] = 0x50AB400000008009UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    ww = (x1 - x0) - 0x22;
    hh = (y1 - y0) - 0x14;

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x88, 0);
    func_001FB678(x0, y0);
    func_001FB550(0x99, 0xA);
    func_001FB678(x0 + 0x11, y0 + 0xA);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x99, 0);
    func_001FB678(x0 + 0x11, y0);
    func_001FB550(0x9C, 0xA);
    func_001FB678(x0 + 0x11 + ww, y0 + 0xA);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9D, 0);
    func_001FB678(x0 + 0x11 + ww, y0);
    func_001FB550(0xAE, 0xA);
    func_001FB678(x0 + 0x11 + ww + 0x11, y0 + 0xA);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x88, 0xA);
    func_001FB678(x0, y0 + 0xA);
    func_001FB550(0x99, 0xD);
    func_001FB678(x0 + 0x11, y0 + 0xA + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x99, 0xA);
    func_001FB678(x0 + 0x11, y0 + 0xA);
    func_001FB550(0x9C, 0xD);
    func_001FB678(x0 + 0x11 + ww, y0 + 0xA + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9D, 0xA);
    func_001FB678(x0 + 0x11 + ww, y0 + 0xA);
    func_001FB550(0xAE, 0xD);
    func_001FB678(x0 + 0x11 + ww + 0x11, y0 + 0xA + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x88, 0xE);
    func_001FB678(x0, y0 + 0xA + hh);
    func_001FB550(0x99, 0x18);
    func_001FB678(x0 + 0x11, y0 + 0xA + hh + 0xA);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x99, 0xE);
    func_001FB678(x0 + 0x11, y0 + 0xA + hh);
    func_001FB550(0x9C, 0x18);
    func_001FB678(x0 + 0x11 + ww, y0 + 0xA + hh + 0xA);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9D, 0xE);
    func_001FB678(x0 + 0x11 + ww, y0 + 0xA + hh);
    func_001FB550(0xAE, 0x18);
    func_001FB678(x0 + 0x11 + ww + 0x11, y0 + 0xA + hh + 0xA);

    return InvokedFromSelectCursor;
}

void *func_001F7378(void *list, int x0, int y0, int x1, int y1)
{
    int ww;
    int hh;

    InvokedFromSelectCursor = list;
    GIF_CUR()->ul64[0] = 0x1000000000000006UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    func_001FB290();
    GIF_AD(0x019F000001FF0000UL, 0x40);
    GIF_AD(0, 8);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x4005D48621313F00UL, 6);
    GIF_CUR()->ul64[0] = 0x50AB400000008009UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    ww = (x1 - x0) - 0x11;
    hh = (y1 - y0) - 0x11;

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x93, 0x98);
    func_001FB678(x0, y0);
    func_001FB550(0x9B, 0xA0);
    func_001FB678(x0 + 8, y0 + 8);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9B, 0x98);
    func_001FB678(x0 + 8, y0);
    func_001FB550(0xA0, 0xA0);
    func_001FB678(x0 + 8 + ww, y0 + 8);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0xA0, 0x98);
    func_001FB678(x0 + 8 + ww, y0);
    func_001FB550(0xA9, 0xA0);
    func_001FB678(x0 + 8 + ww + 9, y0 + 8);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x93, 0xA0);
    func_001FB678(x0, y0 + 8);
    func_001FB550(0x9B, 0xA3);
    func_001FB678(x0 + 8, y0 + 8 + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9B, 0xA0);
    func_001FB678(x0 + 8, y0 + 8);
    func_001FB550(0xA0, 0xA3);
    func_001FB678(x0 + 8 + ww, y0 + 8 + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0xA0, 0xA0);
    func_001FB678(x0 + 8 + ww, y0 + 8);
    func_001FB550(0xA9, 0xA3);
    func_001FB678(x0 + 8 + ww + 9, y0 + 8 + hh);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x93, 0xA3);
    func_001FB678(x0, y0 + 8 + hh);
    func_001FB550(0x9B, 0xAC);
    func_001FB678(x0 + 8, y0 + 8 + hh + 9);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0x9B, 0xA3);
    func_001FB678(x0 + 8, y0 + 8 + hh);
    func_001FB550(0xA0, 0xAC);
    func_001FB678(x0 + 8 + ww, y0 + 8 + hh + 9);

    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x80);
    func_001FB550(0xA0, 0xA3);
    func_001FB678(x0 + 8 + ww, y0 + 8 + hh);
    func_001FB550(0xA9, 0xAC);
    func_001FB678(x0 + 8 + ww + 9, y0 + 8 + hh + 9);

    return InvokedFromSelectCursor;
}

extern R4CharInfo D_00323930;
extern TextItem D_00323918;

void *func_001F7798(void *list, u8 *a, int b, int c)
{
    R4CharInfo *glyph = &D_00323930;
    TextItem *it;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(&D_00323918, 0, 0x14);
    InvokedFromSelectCursor = list;
    it = &D_00323918;
    it->box.x0 = b;
    it->box.y0 = c;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->f13 = 0;
    it->f12 = 0;
    TOGetFontInfo(a, glyph);
    func_001F11E0(it, glyph);
    func_001F0EC0(it, glyph);
    it->box.x0 += glyph->h10 + 2;
    return InvokedFromSelectCursor;
}

void *func_001F7898(void *list, u8 *a, int b, int c)
{
    return func_001F7920(list, a, b, c, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F78C8(void *list, void *a, int b, int c, int d)
{
    return func_001F7920(list, a, b, c, d, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F78F8(void *list, u8 *a, int b, int c, int d, int e)
{
    return func_001F7920(list, a, b, c, d, 0x80, 0x80, 0x80, e);
}

void *func_001F7920(void *list, u8 *s, int x, int y, int style, int r, int g, int b, int a)
{
    int rx = x;
    R4CharInfo *glyph = &D_00323930;
    TextItem *it = &D_00323918;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    InvokedFromSelectCursor = list;
    it->box.x0 = rx;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->f12 = 0;
    it->f13 = style;
    while (*s != 0) {
        switch (TOGetGroup(*s)) {
        case 4:
            TOGetFontInfo(s, glyph);
            func_001F11E0(it, glyph);
            func_001F0EC0(it, glyph);
            it->box.x0 += glyph->h10 + 2;
            break;
        case 2:
            if (*s == 10) {
                if ((s[1] & 0xF) != 0) {
                    it->f13 = (it->f13 & 0xF0) | ((s[1] & 0xF) - 1);
                }
                if ((s[1] & 0xF0) >= 0x40) {
                    it->f13 = (it->f13 & 0xF) | ((s[1] & 0xF0) - 0x40);
                }
            }
            if (*s == 11) {
                *(void *volatile *)&InvokedFromSelectCursor = func_001F9D50(InvokedFromSelectCursor, s[1], it->box.x0, it->box.y0);
                it->box.x0 += 0x16;
            }
            break;
        }
        s = TOSkipCode(s);
    }
    return InvokedFromSelectCursor;
}

void *func_001F7B38(void *list, int a, u8 *b, int c, int d)
{
    return func_001F7BC8(list, a, b, c, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F7B68(void *list, int a, u8 *b, int c, int d, int e)
{
    return func_001F7BC8(list, a, b, c, d, e, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F7B98(void *list, int a, u8 *b, int c, int d, int e, int f)
{
    return func_001F7BC8(list, a, b, c, d, e, 0x80, 0x80, 0x80, f);
}

void *TOAddPktChangeMacro(int a0, u8 *s, TextItem *it);

void *func_001F7BC8(void *list, int a1, u8 *s, int x, int y, int style, int r, int g, int b, int a)
{
    TextItem *it = &D_00323918;
    R4CharInfo *glyph = &D_00323930;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    InvokedFromSelectCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->f12 = 0;
    it->f13 = style;
    while (*s != 0) {
        switch (TOGetGroup(*s)) {
        case 4:
            TOGetFontInfo(s, glyph);
            func_001F11E0(it, glyph);
            func_001F0EC0(it, glyph);
            it->box.x0 += glyph->h10 + 2;
            break;
        case 1:
            it->box.x0 = x;
            it->box.y0 += 0x14;
            break;
        case 2:
            if (*s == 0x10 && (u32)(s[1] - 0x50) < 8) {
                TOAddPktChangeMacro(a1, s, it);
                break;
            }
            if (*s == 10) {
                if ((s[1] & 0xF) != 0) {
                    it->f13 = (it->f13 & 0xF0) | ((s[1] & 0xF) - 1);
                }
                if ((s[1] & 0xF0) >= 0x40) {
                    it->f13 = (it->f13 & 0xF) | ((s[1] & 0xF0) - 0x40);
                }
            } else if (*s == 11) {
                InvokedFromSelectCursor = func_001F9D50(InvokedFromSelectCursor, s[1], it->box.x0, it->box.y0);
                it->box.x0 += 0x16;
            }
            break;
        case 3:
            TOAddPktChangeMacro(a1, s, it);
            break;
        }
        s = TOSkipCode(s);
    }
    return InvokedFromSelectCursor;
}

void *TOAddPktChangeMacro(int a0, u8 *s, TextItem *it)
{
    R4CharInfo *glyph = &D_00323930;
    u8 c;

    func_002EF0D0(glyph, 0, 0x20);
    s = TOGetChangeMacroAddress(a0, s);
    if (s == 0) {
        return InvokedFromSelectCursor;
    }
    while ((c = *s) != 0) {
        if (c == 7) {
            if ((u8)(s[1] + 0x20) < 0x10) {
                it->box.x0 += (s[1] + 0xFF20);
            }
            s = TOSkipCode(s);
        } else if ((u32)(c - 0x12) < 0x11) {
            TOAddPktChangeMacro(a0, s, it);
            s = TOSkipCode(s);
        } else {
            s = TOGetFontInfo(s, glyph);
            if (it->f12 == 1) {
                func_001F1630(it, glyph);
                func_001F0EC0(it, glyph);
                it->box.x0 += glyph->h10 + 4;
            } else {
                func_001F11E0(it, glyph);
                func_001F0EC0(it, glyph);
                it->box.x0 += glyph->h10 + 2;
            }
        }
    }
    return InvokedFromSelectCursor;
}

void *func_001F7FC0(void *list, void *p, int x, int y, int style)
{
    register int rx __asm__("$17") = x; /* DEBT(REG): break s1/s2 tie between x and y across memset calls */
    u8 *s = (u8 *)p;
    TextItem *it = &D_00323918;
    R4CharInfo *glyph = &D_00323930;

    func_002EF0D0(glyph, 0, 32);
    func_002EF0D0(it, 0, 20);
    InvokedFromSelectCursor = list;
    it->box.x0 = rx;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->f12 = 0;
    it->f13 = style;
    for (; *s; s = TOSkipCode(s)) {
        TOFontGlyphSprite(s, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return InvokedFromSelectCursor;
}

void *func_001F80D0(void *list, const char *text, int x, int y, int d)
{
    char buf[64];

    TONumberFontString(text, buf);
    return func_001F7FC0(list, buf, x, y, d);
}

void *func_001F8138(void *list, int number, int x, int y, int style)
{
    char buf[32];
    u8 *s;
    TextItem *it;
    R4CharInfo *glyph = &D_00323930;
    func_002EF0D0(glyph, 0, 32);
    func_002EF0D0(&D_00323918, 0, 20);
    InvokedFromSelectCursor = list;
    func_002F0008(buf, D_0056FF90, number);
    it = &D_00323918;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->f12 = 0;
    it->f13 = style;
    for (s = (u8 *)buf; *s; s = TOSkipCode(s)) {
        TOFontGlyphSprite(s, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return InvokedFromSelectCursor;
}

void *func_001F8258(void *list, int number, int x, int y, int style)
{
    char buf[32];
    u8 *s;
    TextItem *it;
    R4CharInfo *glyph = &D_00323930;
    func_002EF0D0(glyph, 0, 32);
    func_002EF0D0(&D_00323918, 0, 20);
    InvokedFromSelectCursor = list;
    func_002F0008(buf, D_0056FF90, number);
    x -= func_002F0840(buf) * 11;
    it = &D_00323918;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = 0x80;
    it->col.c[1] = 0x80;
    it->col.c[2] = 0x80;
    it->col.c[3] = 0x80;
    it->f12 = 0;
    it->f13 = style;
    for (s = (u8 *)buf; *s; s = TOSkipCode(s)) {
        TOFontGlyphSprite(s, glyph);
        TOGlyphAdvance(it, glyph);
    }
    return InvokedFromSelectCursor;
}

void *func_001F8390(void *list, int v, int x, int y, int d)
{
    char buf[32];

    func_002F0008(buf, D_0056FF90, v);
    return func_001F78C8(list, buf, x - func_002F0840(buf) * 12, y, d);
}
