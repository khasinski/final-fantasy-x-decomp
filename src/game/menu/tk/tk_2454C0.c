/* tu_270 0x2454c0-0x249328: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_packet.h"
#include "ffx/dma_channel.h"
#include "ffx/model_work.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_draw.h"

u64 func_001F6EA0(void);
void func_00245978(int x, int y, int w, int h);
GsAdPacket *func_00248910(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *func_00248B30(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *func_00248D50(GsAdPacket *q, int n, TkSpr *src, int x, int y);
GsAdPacket *func_00248E18(GsAdPacket *q, int n, TkSpr *src, int x, int y);
GsAdPacket *func_00248ED8(GsAdPacket *q, int n1, int n, TkSpr *src, int x, int y);
GsAdPacket *func_00248F98(GsAdPacket *q, int x, int y, int w1, int w2);

u32 func_002454C0(void) { return 0x1D57B00; }

void *func_002454D0(void) {
    return D_00573078;
}

int func_002454E0(u8 *s) { return func_00205DF0(s); }

int func_00245500(u8 *s) { return func_0020E2C8(s); }

int func_00245520(u8 *text, int font) { return func_00205E40(font, text); }


void func_00245548(void)
{
    func_00124F08();
    D_0069BCD8 = D_0069BCDC = Sg_PacketGetPtr();
}

void TkMenuDrawScissorClear(void) { func_00245978(0, 0, 0x1FF, 0x19F); }

void func_00245598(void)
{
    TkDmaTag *p = (TkDmaTag *)D_0069BCDC;

    p->control = 0x70;
    p->qwc = 0;
    p->address = 0;
    p->vifNop = 0;
    p->vifDirect = 0;
}

void func_002455C0(void)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);

    q[0].data = 0x1000000000008004UL;
    q[0].reg = 0xE;
    q[1].data = 5;
    q[1].reg = 8;
    q[2].data = 0x3000D;
    q[2].reg = 0x47;
    q[3].data = 0x44;
    q[3].reg = 0x42;
    q[4].data = 0;
    q[4].reg = 0x49;
    q += 5;
    tkFinishPacket(tag, (u8 *)q);
    D_0069BCDC = (u8 *)q;
}

void func_00247640(TkSpr *a, int b, int c, int d);
void func_00247A20(int a, int b, int c, int d);
void func_00247490(int a, int b, int c, int d);
void func_00247408(int a, int b, int c);
int func_00242040(void);

void func_00245658(int x, int y, int h, int top, int page, int total)
{
    int rx = x;
    register int ry __asm__("$18") = y; /* DEBT(REG): retain the scrollbar origin in s2 across sprite calls. */
    TkSpr *spr = func_00247F48(0x2C, &D_003264A0);
    int bar_h = h - 0x18;
    int alpha = func_00242040() << 3;

    alpha &= 0xFF;
    alpha = (alpha > 0x7F) ? 0 : 0x80;
    if (page < total) {
        if (top != 0) {
            func_00247A20(rx, ry - 7, 0x2E, alpha);
        }
        if (top + page < total) {
            func_00247490(rx, ry + h - 9, 0x2E, alpha);
        }
        func_00247408(rx + 3, ry + 9, 0x2C);
        __asm__("" : "+r"(ry)); /* DEBT(ORDER): form the bottom edge after drawing the top edge. */
        func_00247408(rx + 3, h + ry - 0xD, 0x2D);
        func_00247640(spr, rx + 3, ry + 0x11, h - 0x20);
        {
            register int y0 __asm__("$2") = ry + 0xD; /* DEBT(REG): keep the thumb origin in v0 during scaling. */
            int ty = (bar_h * top) / total;
            int th = (bar_h * page) / total - 1;
            TkMenuDrawRect(rx + 5, y0 + ty, 5, th, 0x80DFA6AD, 0x80DFA6AD);
        }
    }
}

void func_002457F8(int id, int x, int y, int w, int h)
{
    func_00247408(x, y, id);
    func_00247408(x + w - 0x10, y, id + 1);
    func_00247408(x, y + h - 0x10, id + 2);
    func_00247408(x + w - 0x10, y + h - 0x10, id + 3);
    func_002476C8(func_00247F48(id + 4, &D_003264A0), x + 0x10, y, w - 0x20);
    func_00247640(func_00247F48(id + 5, &D_003264A0), x, y + 0x10, h - 0x20);
    func_00247750(func_00247F48(id + 6, &D_003264A0), x + 0x10, y + 0x10, w - 0x20, h - 0x20);
    func_00247640(func_00247F48(id + 7, &D_003264A0), x + w - 0x10, y + 0x10, h - 0x20);
    func_002476C8(func_00247F48(id + 8, &D_003264A0), x + 0x10, y + h - 0x10, w - 0x20);
}

void func_00245978(int x, int y, int w, int h)
{
    u8 *p;
    TkDmaTag *tag;
    GsAdPacket *q;
    int dx, dy;
    int x0, x1, y0, y1;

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
    p = D_0069BCDC;
    tag = (TkDmaTag *)p;
    q = (GsAdPacket *)(p + 0x10);
    q[0].data = 0x2000000000008001UL;
    q[0].reg = 0xEE;
    q[1].data = ((u64)x0) | ((u64)x1 << 16) | ((u64)y0 << 32) | ((u64)y1 << 48);
    q[1].reg = 0x40;
    q[2].data = 0x3000C;
    q[2].reg = 0x47;
    q += 3;
    tkFinishPacket(tag, (u8 *)q);
    D_0069BCDC = (u8 *)q;
}

void TkMenuDrawRect(int x, int y, int w, int h, u32 c0, u32 c1)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);
    int x0 = (x + 0x700) << 4;
    int y0 = (y + 0x730) << 4;
    int x1 = (x + w + 0x700) << 4;
    int y1 = (y + h + 0x730) << 4;

    q[0].data = 0xA400000000008001UL;
    q[0].reg = 0xF515151510UL;
    q[1].data = 0x14C;
    q[1].reg = c0;
    q[2].data = x0 | ((u64)y0 << 16);
    q[2].reg = c1;
    q[3].data = x1 | ((u64)y0 << 16);
    q[3].reg = c0;
    q[4].data = x0 | ((u64)y1 << 16);
    q[4].reg = c1;
    q[5].data = x1 | ((u64)y1 << 16);
    q[5].reg = 0;
    q += 6;
    tkFinishPacket(tag, (u8 *)q);
    D_0069BCDC = (u8 *)q;
}

void func_00245B68(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F87D8(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245BF0(int a, int b) {
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    int y = b - 3; /* DEBT(ORDER): temporaries steer argument evaluation order */
    int x = a - 0x16;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F85A8(p + 0x10, x, y, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245C70(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F87D8(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245CF8(void) {
}

void func_00245D00(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248910((GsAdPacket *)(tag + 1), a, b, 0x20, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245D90(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248910((GsAdPacket *)(tag + 1), a, b, 0x24, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245E20(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248910((GsAdPacket *)(tag + 1), a, b, 0x26, c, 0x1);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245EB0(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248910((GsAdPacket *)(tag + 1), a, b, 0x22, c, 0x1);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245F40(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248B30((GsAdPacket *)(tag + 1), a, b, 0x20, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00245FD0(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248B30((GsAdPacket *)(tag + 1), a, b, 0x24, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246060(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248B30((GsAdPacket *)(tag + 1), a, b, 0x26, c, 0x1);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002460F0(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248B30((GsAdPacket *)(tag + 1), a, b, 0x22, c, 0x1);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246180(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248F98((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246210(int a0, int a1, int a2) { func_00245B68(a0, a1, a2); }

void func_00246218(int a0, int a1, int a2) { func_00245B68(a0, a1, a2); }

void func_00246220(int a0, int a1, int a2) { func_00247408(a0, a1, 0); }

void func_00246228(void) {
}

void func_00246230(int a0, int a1, int a2) { func_00247880(a0, a1, 0); }

void func_00246238(u8 *a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F7898(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002462C0(u8 *a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F7B38(p + 0x10, b, a, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246348(char *s, int x, int y, int a)
{
    TkDmaTag *c = (TkDmaTag *)D_0069BCDC;
    u8 *end;

    if (func_002F0840(s) != 0) {
        D_0069BCDC = (u8 *)(c + 1);
        end = func_001F41C0(c + 1, s, x, y, a);
        D_0069BCDC = (u8 *)end;
        tkFinishPacket(c, end);
    }
}

void func_00246408(u8 *s, int y, int a, int b)
{
    TkDmaTag *c = (TkDmaTag *)D_0069BCDC;
    u8 *end;

    D_0069BCDC = (u8 *)(c + 1);
    end = func_001F78C8(D_0069BCDC, s, y - func_002454E0(s), a, b);
    D_0069BCDC = (u8 *)end;
    tkFinishPacket(c, end);
}

void func_002464C0(u8 *a, int b, int c, int d, int e)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F78F8(p + 0x10, a, b, c, d, e);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246558(u8 *a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F7798(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002465E0(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8138(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246670(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8258(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246700(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8390(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246790(u8 *a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F7FC0(p + 0x10, a, b, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246818(u8 *a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F7FC0(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002468A8(u8 *a, int b, int c)
{
    u8 *p;
    TkDmaTag *tag;
    u16 w = func_00245500(a);

    p = D_0069BCDC;
    tag = (TkDmaTag *)p;
    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F7FC0(p + 0x10, a, b - w, c, 0);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246958(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F8E30(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002469E8(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8ED8(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246A78(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F8FE8(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246B08(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F9138(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246B98(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F9090(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246C28(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F8D88(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246CB8(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8BD8(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

int func_00246D40(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)D_0069BCDC;
    u8 *end;

    D_0069BCDC = (u8 *)(c + 1);
    end = func_001F6F88(c + 1, x, y, x + w - 1, y + h - 1);
    D_0069BCDC = (u8 *)end;
    tkFinishPacket(c, end);
    if (w >= 0x29) {
        if (h >= 9) {
            func_00245978(x + 0x14, y + 4, w - 0x28, h - 8);
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_00246E30(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)D_0069BCDC;
    u8 *end;

    D_0069BCDC = (u8 *)(c + 1);
    end = func_001F6F88(c + 1, x, y, x + w - 1, y + h - 1);
    D_0069BCDC = (u8 *)end;
    tkFinishPacket(c, end);
}

void func_00246EC0(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F9350(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246F48(int a) {
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F91D8(p + 0x10, 0, a, 0x200);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00246FC8(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F91D8(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

int func_00247050(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)D_0069BCDC;
    u8 *end;

    D_0069BCDC = (u8 *)(c + 1);
    end = func_001F8860(c + 1, x, y, w, h);
    D_0069BCDC = (u8 *)end;
    tkFinishPacket(c, end);
    if (w >= 0x25) {
        if (h >= 0xB) {
            func_00245978(x + 0x12, y + 5, w - 0x24, h - 0xA);
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_00247138(int a, int b) {
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_002417D8(p + 0x10, a, b);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002471B8(MenuClipBounds *o, int mode, int v)
{
    int y, h, d, t1, t2;

    switch (mode) {
    case 1:
        y = o->height;
        h = (y * (v < 0 ? -v : v)) / 4096;
        if (v >= 0) {
            t1 = y - h + 3;
            y = o->y + t1;
        } else {
            y = o->y;
        }
        h = h - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 2:
        h = o->height;
        d = (h * (v < 0 ? -v : v)) / 4096;
        if (v >= 0) {
            y = o->y + 3;
        } else {
            t2 = d + 3;
            y = o->y + t2;
        }
        h = h - d - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 0:
    default:
        y = o->y + 3;
        h = o->height - 6;
        break;
    }
    func_00245978(0, y, 0x1FF, h);
}

void func_002472A8(MenuClipBounds *o, int mode, int v) {
    int b = o->y;
    int a = o->height;

    o->height = a - 10;
    o->y = b + 10;
    func_002471B8(o, mode, v);
    o->y = b;
    o->height = a;
}

void func_00247300(int a, int b) {
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = func_001F8800(p + 0x10, a, b);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247380(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_001F9548(p + 0x10, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247408(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248558((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247490(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248590((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247520(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248608((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002475B0(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_002485D0((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247640(TkSpr *a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248E18((GsAdPacket *)(tag + 1), d, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_002476C8(TkSpr *a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248D50((GsAdPacket *)(tag + 1), d, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247750(TkSpr *a, int b, int c, int d, int e)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248ED8((GsAdPacket *)(tag + 1), d, e, a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

static inline u8 *_tk_PutTex0(u8 *p, u64 tex, u32 col)
{
    GsAdPacket *cur = (GsAdPacket *)p;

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
    return (u8 *)cur;
}

void func_002477E0(u64 tex, u32 col)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = _tk_PutTex0(0x10 + p, tex, col);
    n = (u32)(D_0069BCDC - p);
    n = (n + 15) >> 4;
    tag->control = 0x10;
    tag->mark = 0;
    tag->qwc = n - 1;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | (n - 1);
}

void func_00247880(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248738((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247908(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248770((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247998(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248820((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247A20(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248858((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247AB0(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248898((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247B38(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_002488D0((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247BC8(int x, int y, int z)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248648((GsAdPacket *)(tag + 1), x, y, z);
    n = (u32)(D_0069BCDC - p);
    n += 15;
    n = (n >> 4) - 1; /* DEBT(FAKE): split keeps the original register use */
    tag->control = 0x10;
    tag->qwc = n;
    tag->mark = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | n;
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void func_00247CF8(int x, int y, int z, int w)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_00248680((GsAdPacket *)(tag + 1), x, y, z, w);
    n = (u32)(D_0069BCDC - p);
    n += 15;
    n = (n >> 4) - 1; /* DEBT(FAKE): split keeps the original register use */
    tag->control = 0x10;
    tag->qwc = n;
    tag->mark = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | n;
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void func_00247E30(int a, int b, int c)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_002486C0((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, D_0069BCDC);
}

void func_00247EB8(int a, int b, int c, int d)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;

    D_0069BCDC = p + 0x10;
    D_0069BCDC = (u8 *)func_002486F8((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, D_0069BCDC);
}

TkSpr *func_00247F48(u32 i, TkSpriteTable *tbl)
{
    if (i >= tbl->count) {
        return 0;
    }
    return (TkSpr *)((u8 *)tbl + tbl->offsets[i]);
}

static __inline__ void spriteTexture(GsAdPacket *q, u64 tex, u32 alpha)
{
    GsAdPacket *p2;

    q[0].data = 0x1000000000000001UL;
    {
        register u64 r14 asm("$3") = 0xE; /* DEBT(REG): keep the GIF register selector in v1 during tag stores. */
        q[0].reg = r14;
    }
    q[1].data = 1;
    q[1].reg = 0x14;
    q[2].data = 0x2400000000008001UL;
    p2 = q + 2;
    p2[0].reg = 0x16;
    p2[1].data = tex;
    /* DEBT(FAKE): A second use of tex keeps the result live until GCC folds the shifted term to zero. */
    p2[1].reg = (u32)((alpha << 24) | 0x808080) | ((tex >> 32) >> 32);
}

GsAdPacket *func_00247F70(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;
    int u1;
    int x1;
    int y1;
    int d;

    x <<= 4;
    y <<= 4;
    spr = func_00247F48(id, &D_003264A0);
    x += 0x7000;
    y += 0x7300;
    tex = func_001F6EA0();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = e->u << 4;
            u0 += 8;
            v0 = e->v << 4;
            v0 += 8;
            x0 = e->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = e->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (e->tw << 4);
            vb = v0 + (e->th << 4);
            x1 = x0 + (e->w << 4);
            y1 = y0 + (e->h << 4);
            if (u1 > 0xFF0) {
                d = u1 - 0xFF0;
                x1 -= d;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = u1 | ((u64)vb << 16);
            q[3].data = x1 | ((u64)y1 << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *func_00248168(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;

    x <<= 4;
    y <<= 4;
    spr = func_00247F48(id, &D_003264A0);
    x += 0x7000;
    y += 0x7300;
    tex = func_001F6EA0();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = (e->u << 4) - 8;
            if (u0 < 0) {
                u0 = 0;
            }
            v0 = (e->v << 4) + 8;
            vb = v0 + (e->th << 4);
            x0 = x - (e->dx << 4) + offx;
            y0 = (e->dy << 4) + y + offy;
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = (u0 + (e->tw << 4)) | ((u64)vb << 16);
            q[3].data = (x0 - (e->w << 4)) | ((u64)(y0 + (e->h << 4)) << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *func_00248350(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;
    int u1;
    int x1;
    int y1;
    int d;

    x <<= 4;
    y <<= 4;
    spr = func_00247F48(id, &D_003264A0);
    x += 0x7000;
    y += 0x7300;
    tex = func_001F6EA0();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = e->u << 4;
            u0 += 8;
            v0 = e->v << 4;
            v0 -= 8;
            if (v0 < 0) {
                v0 = 0;
            }
            x0 = e->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = e->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (e->tw << 4);
            vb = v0 + (e->th << 4);
            vb -= 8;
            x1 = x0 + (e->w << 4);
            y1 = y0 + (e->h << 4);
            if (u1 > 0xFF0) {
                d = u1 - 0xFF0;
                x1 -= d;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y1 << 16);
            q[2].reg = u1 | ((u64)vb << 16);
            q[3].data = x1 | ((u64)y0 << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *func_00248558(GsAdPacket *q, int x, int y, int id)
{
    return func_00247F70(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_00248590(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00247F70(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *func_002485D0(GsAdPacket *q, int x, int y, int id, int unused)
{
    return func_00247F70(q, 0, x, y, id, 8, 0, 0x80);
}

GsAdPacket *func_00248608(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00247F70(q, 0, x, y, id, 8, 0, alpha);
}

GsAdPacket *func_00248648(GsAdPacket *q, int x, int y, int id)
{
    return func_00247F70(q, 1, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_00248680(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00247F70(q, 1, x, y, id, 0, 0, alpha);
}

GsAdPacket *func_002486C0(GsAdPacket *q, int x, int y, int id)
{
    return func_00247F70(q, 2, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_002486F8(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00247F70(q, 2, x, y, id, 0, 0, alpha);
}

GsAdPacket *func_00248738(GsAdPacket *q, int x, int y, int id)
{
    return func_00248168(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_00248770(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00248168(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *func_002487B0(GsAdPacket *q, int x, int y, int id)
{
    return func_00248168(q, 1, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_002487E8(GsAdPacket *q, int x, int y, int id)
{
    return func_00248168(q, 2, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_00248820(GsAdPacket *q, int x, int y, int id)
{
    return func_00248350(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *func_00248858(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00248350(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *func_00248898(GsAdPacket *q, int x, int y, int id)
{
    return func_00248350(q, 0, x, y, id, 8, 0, 0x80);
}

GsAdPacket *func_002488D0(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return func_00248350(q, 0, x, y, id, 8, 0, alpha);
}

GsAdPacket *func_00248910(GsAdPacket *q, int x, int y, int id, int w, int flag)
{
    TkSprPart *p;
    GsAdPacket *cur;
    register TkSpr *src __asm__("$19") = func_00247F48(id, &D_003264A0); /* DEBT(REG): keep the sprite in s3 and the packet cursor in s2. */

    func_00247F48(id + 1, &D_003264A0);
    switch (flag) {
    case 0:
        w -= 0x24;
        break;
    case 1:
        w -= 0x24;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = q;
    if (w > 0) {
        u64 tex = func_001F6EA0();
        int x0;
        int x1;
        int y0;
        int y1;
        int u1;
        int v0;
        int h1;

        cur[0].data = 0x1000000000000001UL;
        cur[0].reg = 0xE;
        cur[1].data = 1;
        cur[1].reg = 0x14;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *p2 = cur + 2;
            cur += 4;
            p2[0].reg = 0x16;
            p2[1].data = tex;
            p2[1].reg = 0x80808080UL;
        }

        p = src->parts;
        x0 = x + p->w;
        if (flag != 0) {
            x0 += 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + p->h;
        x1 = x0 + w;
        u1 = (src->parts[0].u + p->w - 1) << 4;
        v0 = (p->v << 4) + 8;
        h1 = p->th << 4;
        u1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = 0x6400000000008001UL;
        cur[0].reg = 0xF53530UL;
        cur[1].data = 0x156;
        cur[1].reg = u1 | ((u64)v0 << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u1 | ((u64)(v0 + h1) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        p = src->parts;
    }
    cur = func_00248558(cur, x, y, id);
    x += p->w + w;
    return func_00248558(cur, flag != 0 ? x + 8 : x, y, id + 1);
}

GsAdPacket *func_00248B30(GsAdPacket *q, int x, int y, int id, int w, int flag)
{
    TkSprPart *p;
    GsAdPacket *cur;
    TkSpr *src = func_00247F48(id, &D_003264A0);

    func_00247F48(id + 1, &D_003264A0);
    switch (flag) {
    case 0:
        w -= 0x24;
        break;
    case 1:
        w -= 0x24;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = q;
    if (w > 0) {
        u64 tex = func_001F6EA0();
        int x0;
        int x1;
        int y0;
        int y1;
        int u1;
        int v0;
        int h1;

        cur[0].data = 0x1000000000000001UL;
        cur[0].reg = 0xE;
        cur[1].data = 1;
        cur[1].reg = 0x14;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *p2 = cur + 2;
            cur += 4;
            p2[0].reg = 0x16;
            p2[1].data = tex;
            p2[1].reg = 0x80808080UL;
        }

        p = src->parts;
        x0 = x - p->w;
        if (flag != 0) {
            x0 -= 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + p->h;
        x1 = x0 - w;
        u1 = (src->parts[0].u + p->w - 1) << 4;
        v0 = (p->v << 4) + 8;
        h1 = p->th << 4;
        u1 -= 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = 0x6400000000008001UL;
        cur[0].reg = 0xF53530UL;
        cur[1].data = 0x156;
        cur[1].reg = u1 | ((u64)v0 << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u1 | ((u64)(v0 + h1) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        p = src->parts;
    }
    cur = func_00248738(cur, x, y, id);
    x -= p->w + w;
    return func_00248738(cur, flag != 0 ? x - 8 : x, y, id + 1);
}

GsAdPacket *func_00248D50(GsAdPacket *q, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + p->h;
        int x0 = x + 0x700;
        int x1 = x0 + n;
        int u1 = (src->parts[0].u + p->w - 1) << 4;
        int v0 = (p->v << 4) + 8;
        int h1 = p->th << 4;
        u1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u1 | ((u64)v0 << 16);
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = u1 | ((u64)(v0 + h1) << 16);
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *func_00248E18(GsAdPacket *q, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + n;
        int v1 = (p->v + p->th - 1) << 4;
        int x0 = x + 0x700;
        int x1 = x0 + p->w;
        int u0 = src->parts[0].u << 4;
        int w1 = p->tw << 4;
        u64 v1s;
        u0 += 8;
        v1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        v1s = (u64)v1 << 16;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u0 | v1s;
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = (u0 + w1) | v1s;
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *func_00248ED8(GsAdPacket *q, int n1, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + n;
        int x0 = x + 0x700;
        int x1 = x0 + n1;
        int v1 = (p->v + p->th - 1) << 4;
        int u1 = (src->parts[0].u << 4) + 8;
        int w1 = p->tw << 4;
        u64 v1s;
        v1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        v1s = (u64)v1 << 16;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u1 | ((u64)v1 << 16);
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = (u1 + w1) | ((u64)v1 << 16);
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *func_00248F98(GsAdPacket *q, int x, int y, int w1, int w2)
{
    register int rx __asm__("$22") = x; /* DEBT(REG): retain the left edge in s6 across the sprite lookups. */
    int ry = y;
    int rw1 = w1;
    int rw2 = w2;
    TkSpr *s1 = func_00247F48(0x29, &D_003264A0);
    TkSpr *s2;
    u64 tex;
    GsAdPacket *p2;

    rw1 -= 0x10;
    s2 = func_00247F48(0x2A, &D_003264A0);
    rw2 -= 0x10;
    tex = func_001F6EA0();
    q[0].data = 0x1000000000000001UL;
    q[0].reg = 0xE;
    q[1].data = 1;
    q[1].reg = 0x14;
    q[2].data = 0x2400000000008001UL;
    p2 = q + 2;
    q += 4;
    p2[0].reg = 0x16;
    p2[1].data = tex;
    p2[1].reg = 0x80808080UL;
    q = func_00248558(q, rx, ry, 0x29);
    q = func_00248D50(q, rw1, s1, rx + s1->parts[0].w, ry);
    {
        register int t1 __asm__("$3") = rx + 0x10; /* DEBT(REG): form the second segment origin in v1 before adding the width. */
        rx = t1 + rw1;
    }
    q = func_00248558(q, rx, ry, 0x2A);
    q = func_00248D50(q, rw2, s2, rx + s2->parts[0].w, ry);
    {
        int t2 = rx + 0x10;
        return func_00248558(q, t2 + rw2, ry, 0x2B);
    }
}

void func_00249108(int x0, int y0, int x1, int y1, int x2, int y2)
{
    u8 *p = D_0069BCDC;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);


    q[0].data = 0x8400000000008001UL;
    q[0].reg = 0xF5151510UL;
    q[1].data = 0x14B;
    q[1].reg = 0x80FFFFFFFFUL;
    q[2].data = (x0 << 4) | ((u64)(y0 << 4) << 16);
    q[2].reg = 0x80FFFFFFFFUL;
    q[3].data = (x1 << 4) | ((u64)(y1 << 4) << 16);
    q[3].reg = 0x80FFFFFFFFUL;
    q[4].data = (x2 << 4) | ((u64)(y2 << 4) << 16);
    q[4].reg = 0;
    q += 5;
    tkFinishPacket(tag, (u8 *)q);
    D_0069BCDC = (u8 *)q;
}

void func_002491D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 (*arg6)(s32, s32, s32)) {
    s32 temp_3;
    s32 temp_4;
    s32 temp_6;
    s32 var_16;
    s32 var_17;
    s32 var_18;
    s32 var_2;
    s32 var_7;

    var_7 = arg3;
    var_2 = (arg5 < 0) ? -arg5 : arg5;
    temp_6 = var_2 + 0xFFF;
    temp_4 = ((s32)temp_6 / 4096);
    var_18 = arg4 - temp_4;
    var_17 = arg1 - (temp_4 * arg2);
    if (arg5 != 0) {
        temp_3 = arg2 * arg5;
        var_7 += temp_4 * 2;
        var_17 += ((s32)temp_3 / 4096);
    }
    if (var_7 > 0) {
        var_16 = var_7;
        do {
            var_16 -= 1;
            arg6(var_18, arg0, var_17);
            var_17 += arg2;
            var_18 += 1;
        } while (var_16 != 0);
    }
}

void func_002492A0(u8 *buf) /* DEBT(TYPE): argument unused, the global is reread */
{
    DmaChannel *h = func_002DB6D8(1);

    DMA_ENABLE_TAG_TRANSFER(h);
    func_00124F08();
    func_002F8660(0);
    func_002DBA28(h, D_0069BCD8);
}

void func_002492F0(void)
{
    TkMenuDrawScissorClear();
    func_00245598();
    func_002492A0(D_0069BCD8);
    func_00124F08();
    func_00245548();
}
