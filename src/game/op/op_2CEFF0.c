/* tu_333 0x2ceff0-0x2d0af0: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: bitfield/size helpers and wrappers (see w10.h). */
#define func_002CF8D0 _hdr_func_002CF8D0
#define func_002D0940 _hdr_func_002D0940
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r7.h"
#undef func_002D0940
#undef func_002CF8D0

void func_002CEFF0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_00764430.c[i] = 0;
        D_00764430.a[i] = 0;
        D_00764430.b[i] = 0;
        D_00764740.w10[i] = 0;
    }
    D_00764740.h00 = 0;
    D_00764430.h300 = 0;
    D_00764430.h302 = 0;
}

extern u64 D_006F2E80[];

void func_002CF040(s16 *v, int src)
{
    u16 dbp;
    u16 w;
    int i;
    s16 *strip;
    u32 lines;

    strip = v; /* DEBT(FAKE): a second pointer keeps the size check's loads out of the strip loop */
    if (v[5] * v[6] <= 0x3FFFF) {
        func_002DA928(D_006F2E80, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        func_002F8660(0);
        func_002DA610(0, 0);
        func_002DAC50(D_006F2E80, src);
        func_002DA610(0, 0);
        return;
    }
    /* Too large for one transfer: upload 256 lines at a time. */
    dbp = strip[0];
    w = strip[5];
    lines = 0x100;
    for (i = 0; i < strip[6]; i += 0x100) {
        func_002DA928(D_006F2E80, (s16)dbp, strip[1], strip[2], strip[3], 0, strip[5],
                      (lines << 16) >> 16); /* DEBT(FAKE): the two shifts reproduce the hoisted lui/srl pair */
        func_002F8660(0);
        func_002DA610(0, 0);
        func_002DAC50(D_006F2E80, src);
        src += w << 8;
        func_002DA610(0, 0);
        dbp += w;
    }
}

void func_002CF1D0(s16 *values, int destination)
{
    func_002DAB10(D_006F2EE0, values[0], values[1], values[2], values[3], values[4], values[5], values[6]);
    func_002DA610(0, 0);
    func_002F8660(0);
    func_002DADD0(D_006F2EE0, destination);
    func_002DA610(0, 0);
    func_002F8660(0);
}

typedef struct OpTim2Pic {
    u32 totalSize;
    u32 clutSize;
    u32 imageSize;
    u16 headerSize;
    u16 clutColors;
    u8 picFormat;
    u8 mipMaps;
    u8 clutType;
    u8 imageType;
    s16 width;
    s16 height;
    u16 gsTex0Lo;
    u16 gsTex0Mid;
    u32 gsTex0Hi;
    u64 gsTex1;
    u8 b28;
    u8 b29;
    u8 b2A;
    u8 b2B;
    u32 gsTexClut;
} OpTim2Pic;

typedef struct OpTim2 {
    u8 fileHdr[0xF];
    u8 bF;
    OpTim2Pic pic;
    u8 data[1];
} OpTim2;

extern u8 D_004F4600[];
void func_002DA928(void *buf, int tbp, int bw, int psm, int x, int y, int w, int h);
void func_002DAC50(void *dst, void *src);

void func_002CF258(OpTim2 *tim2)
{
    u_long128 li1[6];
    u_long128 li2[6];
    OpTim2Pic *pic = &tim2->pic;
    u8 *data;
    int bw;

    if (pic->imageSize != 0) {
        int psm = D_004F4600[pic->imageType];
        int tbp = pic->gsTex0Lo & 0x3FFF;

        tim2->bF = 0x6F;
        data = tim2->data;
        bw = pic->b28;
        func_002DA928(li1, tbp, bw / 4, psm,
                      pic->b2A << 4, pic->b2B << 4, pic->width, pic->height);
        /* DEBT(FAKE): keep tim2 live across call so it is allocated to $s0 */
        __asm__("" : : "r"(tim2));
        func_002DA610(0, 0);
        func_002F8660(0);
        func_002DAC50(li1, data);
    }
    if (pic->clutSize != 0) {
        func_002DA928(li2, (pic->gsTex0Hi >> 5) & 0x3FFF, 1, D_004F4600[pic->clutType],
                      0, 0, 0x10, (s16)(pic->clutSize / 64));
        func_002DA610(0, 0);
        func_002F8660(0);
        func_002DAC50(li2, data + pic->imageSize);
    }
}

void *func_002B3888(int a);
void func_002B39C0(int n);
void func_002B2788(void);

/* DEBT(ORDER): empty asm statement that keeps the original statement order */
#define ORD(x) __asm__ volatile("" : : "r"(x))

void func_002CF388(int addr, int n_, int tbp_, int flag)
{
    int n = n_;
    u16 tbp = tbp_;
    u_long128 unused[12];
    u8 *buf;
    /* DEBT(REG): the original builds the packet through fixed scratch registers (constants are reloaded in the loop) */
    u8 *p;
    u32 k;

    if (n < 0x11) {
        buf = func_002B3888(0x800);
        {
            int a1 = (s16)tbp;
            func_002DA928(buf, a1, 1, 0, 0, 0, 0x10, 0x10);
        }
        p = buf + 0x100;
        __asm__ volatile("" : "+r"(p));
        k = 0x30000005;
        ((u32 *)p)[0] = k;
        k = 0x80000000;
        k = (u32)buf - k;
        ((u32 *)p)[1] = k;
        p = buf + 0x110;
        __asm__ volatile("" : "+r"(p));
        func_002DA610(0, 0);
        {
            u64 c_e;
            register u64 c_tag __asm__("$4");
            int i;
            c_e = 0xE;
            if (n > 0) {
                i = n;
                c_tag = 0x1000000000008001;
                do {
                    u_long128 q;
                    MMI_SQ_ZERO(0, p);
                    k = 0x10000003;
                    ((u32 *)p)[0] = k;
                    ORD(p);
                    q = ((u_long128 *)buf)[1];
                    ((u64 *)p)[2] = c_tag;
                    ((u_long128 *)p)[2] = q;
                    ((u64 *)p)[3] = c_e;
                    *(u16 *)(p + 0x24) = tbp;
                    ORD(p);
                    q = ((u_long128 *)buf)[5];
                    ((u_long128 *)p)[3] = q;
                    MMI_SQ_ZERO(0x40, p);
                    k = 0x30000040;
                    *(u32 *)(p + 0x40) = k;
                    ORD(p);
                    *(u32 *)(p + 0x44) = addr;
                    ORD(p);
                    tbp += 4;
                    addr += 0x400;
                    p += 0x50;
                } while (--i != 0);
            }
        }
        MMI_SQ_ZERO(0, p);
        k = 0x70000000;
        ((u32 *)p)[0] = k;
        {
            volatile u32 *r;
            u32 v;
        wait:
            r = (volatile u32 *)0x1000A000;
            v = *r;
            v &= 0x100;
            MIPS_NOP();
            if (v != 0) {
                goto wait;
            }
        }
        {
            u32 tadr;
            volatile u32 *d;
            register u32 four __asm__("$3");
            register u32 chcr __asm__("$4");
            tadr = 0x80000100;
            tadr = (u32)buf + tadr;
            ORD(tadr);
            d = (volatile u32 *)0x10008000;
            MIPS_ADDIU0(four, 4);
            chcr = 0x105;
            ORD(chcr);
            d[0x2020 / 4] = 0;
            d[0x2030 / 4] = tadr;
            d[0x2000 / 4] = chcr;
        }
        if (flag != 0) {
            func_002DA610(0, 0);
            func_002B2788();
        }
        func_002B39C0(0x800);
    }
}
#undef ORD


typedef struct Oef2TexLoad {
    u16 h0;
    u8 pad2[6];
    u8 b8;
    u8 b9;
    u8 bA;
    u8 bB;
    u16 hC;
    u16 hE;
    u8 pad10[4];
    int w14;
    u8 b18;
} Oef2TexLoad;

extern char D_00575F40[];
extern char D_00575F68[];
extern char D_00575F78[];
extern char D_00575F88[];
extern char D_00575F98[];
extern char D_00575FA8[];
void func_002B2788(void);
void func_002EA328(int) __attribute__((noreturn));

void op_oef2_texture_load(void *p, int flag)
{
    Oef2TexLoad *t = p;
    u_long128 li[6];
    /* the declaration order of these locals (and of src/dbp below) decides register and spill-slot numbering */
    int x;
    int y;
    int h;
    u16 tbp;
    int bw;
    int w;

    if (t->w14 == 0) {
        /* debug register dump to the scratchpad (one instruction per macro) */
        u32 *dump = (u32 *)0x70003F00;
        MIPS_SW_REG(0, 0x0, dump);
        MIPS_SW_REG(2, 0x8, dump);
        MIPS_SW_REG(3, 0xC, dump);
        MIPS_SW_REG(4, 0x10, dump);
        MIPS_SW_REG(5, 0x14, dump);
        MIPS_SW_REG(6, 0x18, dump);
        MIPS_SW_REG(7, 0x1C, dump);
        MIPS_SW_REG(8, 0x20, dump);
        MIPS_SW_REG(9, 0x24, dump);
        MIPS_SW_REG(10, 0x28, dump);
        MIPS_SW_REG(11, 0x2C, dump);
        MIPS_SW_REG(12, 0x30, dump);
        MIPS_SW_REG(13, 0x34, dump);
        MIPS_SW_REG(14, 0x38, dump);
        MIPS_SW_REG(15, 0x3C, dump);
        MIPS_SW_REG(16, 0x40, dump);
        MIPS_SW_REG(17, 0x44, dump);
        MIPS_SW_REG(18, 0x48, dump);
        MIPS_SW_REG(19, 0x4C, dump);
        MIPS_SW_REG(20, 0x50, dump);
        MIPS_SW_REG(21, 0x54, dump);
        MIPS_SW_REG(22, 0x58, dump);
        MIPS_SW_REG(23, 0x5C, dump);
        MIPS_SW_REG(24, 0x60, dump);
        MIPS_SW_REG(25, 0x64, dump);
        MIPS_SW_REG(26, 0x68, dump);
        MIPS_SW_REG(27, 0x6C, dump);
        MIPS_SW_REG(28, 0x70, dump);
        MIPS_SW_REG(29, 0x74, dump);
        MIPS_SW_REG(30, 0x78, dump);
        MIPS_SW_REG(31, 0x7C, dump);
        MIPS_NOP();
        MIPS_NOP();
        MIPS_NOP();
        func_00120108(D_00575F40);
        func_002B41A8((s32)&D_00764740, (s32)D_00575F68);
        func_002B4190((s32)&D_00764740 + 0x10, (s32)D_00575F78);
        func_002B41A0((s32)&D_00764740 + 0x110, (s32)D_00575F88);
        func_002B4190((s32)&D_00764740 + 0x150, (s32)D_00575F98);
        func_002B4198(0x70003F00, (s32)D_00575FA8);
        func_002EA328(1);
    }
    w = t->hC;
    h = t->hE;
    tbp = t->h0 & 0x3FFF;
    bw = t->bA << 4;
    x = t->b8;
    y = t->b9;
    if (w * h <= 0x3FFFF) {
        func_002DA928(li, tbp, bw / 64, t->b18, x << 4, y << 4, (s16)w, (s16)h);
        func_002F8660(0);
        func_002DA610(0, 0);
        func_002DAC50(li, t->w14);
    } else {
        int src;
        u16 dbp;
        u16 ww;
        int i;
        int next;
        int lines;

        dbp = tbp;
        src = t->w14;
        ww = w;

        for (i = 0; i < h; i = next) {
            next = i + 0x100;
            lines = h - i;
            if (h >= next) {
                lines = 0x100;
            }
            func_002DA928(li, (s16)dbp, bw / 64, t->b18, (u32)(x << 20) >> 16, 0, (s16)w, (s16)lines);
            func_002F8660(0);
            func_002DA610(0, 0);
            func_002DAC50(li, src);
            src += ww << 8;
            func_002DA610(0, 0);
            dbp += ww;
        }
    }
    if (flag != 0) {
        func_002DA610(0, 0);
        func_002B2788();
    }
}


typedef struct Oef2Clut {
    u16 h0;
    u16 h2;
    int w4;
    u8 b8;
    u8 b9;
} Oef2Clut;

extern char D_00575FB0[];
void func_002EA328(int) __attribute__((noreturn));
void func_002CF388(int, int, int, int);

void op_oef2_clut_load(Oef2Clut *p, int a)
{
    if (p->w4 == 0) {
        func_00120108(D_00575FB0);
        func_002EA328(1);
    }
    func_002CF388(p->w4, p->b9, p->h0, a);
}

int func_002CF850(W10SoundVoice *voice, int value)
{
    u32 word;
    int previous;
    word = voice->header.word;
    previous = voice->header.half[0] & 0x3FFF;
    voice->active = 1;
    voice->header.word = (word & 0xFFFFC000) | (value & 0x3FFF);
    return previous;
}

int func_002CF880(W10SoundVoice *voice, int value)
{
    int v = (value & 0x3FFF) + (voice->header.half[0] & 0xFC);

    voice->active = 1;
    voice->header.word = (voice->header.word & 0xFFFFC000) | v;
    return v;
}

/* DEBT(CAST) */
u16 func_002CF8B8(void *arg0, s32 arg1) {
    u16 temp_2;

    temp_2 = (*(u16 *)((u8 *)(arg0) + (0)));
    (*(u16 *)((u8 *)(arg0) + (0))) = (u16) (arg1 & 0x3FFF);
    (*(s8 *)((u8 *)(arg0) + (0xF))) = 1;
    return temp_2;
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
s32 func_002CF8D0(void *arg0, s32 arg1) {
    register s32 _ret_v0 __asm__("$2");
    register u16 temp_5 __asm__("$5");

    __asm__ volatile("" : : : "memory");
    (*(s8 *)((u8 *)(arg0) + (0xF))) = 1;
    temp_5 = (arg1 & 0x3FFF) + ((*(u16 *)((u8 *)(arg0) + (0))) & 0x3C);
    _ret_v0 = temp_5;
    __asm__ volatile("" : "+r"(_ret_v0));
    (*(u16 *)((u8 *)(arg0) + (0))) = temp_5;
    return _ret_v0;
}

INCLUDE_HASM("game/op/op_2CEFF0", func_002CF8F8);

/* DEBT(ORDER): empty asm statement that keeps a pinned register value where it is written (no code) */
#define OPQ(x) __asm__ volatile("" : "+r"(x))
u64 _cfa_func_002CF8F8(u64 tex0, int a, int b) __asm__("func_002CF8F8");
void _cfa_func_002B2A28(void *pkt, int qwc, int prio, int z) __asm__("func_002B2A28");
extern u8 _cfa_D_006F2CE0[] __asm__("D_006F2CE0");

u8 *func_002CFA20(u8 *pkt, u8 *tex, int v, u16 uv, int prio, int a5, int a6, int col, u8 s0_, u8 s1_)
{
    u8 *env = _cfa_D_006F2CE0;
    int x;
    int y;
    /* DEBT(REG): byte sizes pinned to their registers */
    register u32 bw __asm__("$21");
    register u32 bh __asm__("$22");
    u64 km;
    int w;
    int h;
    u64 r;
    register u_long128 q __asm__("$4");
    u32 one;

    bw = tex[0xA];
    bh = tex[0xB];
    w = bw << 4;
    h = bh << 4;
    x = *(int *)(env + 0x40);
    y = *(int *)(env + 0x44);
    r = _cfa_func_002CF8F8(*(u64 *)tex, a5, a6);
    {
        /* DEBT(REG)/DEBT(ORDER): the GS register values are formed in fixed registers before the first store */
        register u64 r20 __asm__("$5") = (u64)(v / 32) | ((u64)(w / 64) << 16);
        u64 r30 = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
        u64 k10;
        register u64 k18 __asm__("$6");
        u64 k28;
        u64 k38;
        register u64 k48 __asm__("$9");
        register u64 k50 __asm__("$10");
        register u64 k58 __asm__("$11");
        register u64 k68 __asm__("$12");
        register u64 k78 __asm__("$13");
        u64 k88;
        /* DEBT(REG): the extra reference to tex keeps it in $s7 (x and y stay in caller-saved $t6/$t7) */
        __asm__ volatile("" : : "r"(r20), "r"(r30), "r"(tex));
        k10 = 0xC02B400000000001; OPQ(k10);
        k18 = 0x42412EEEEEEE; OPQ(k18);
        k28 = 0x4C; OPQ(k28);
        k38 = 0x40; OPQ(k38);
        k48 = 0x47; OPQ(k48);
        k50 = 1; OPQ(k50);
        k58 = 0x14; OPQ(k58);
        k68 = 8; OPQ(k68);
        k78 = 0x42; OPQ(k78);
        *(u64 *)(pkt + 0x10) = k10;
        *(u64 *)(pkt + 0x18) = k18;
        MMI_OP2Z("por", q, r);
        *(u64 *)(pkt + 0x20) = r20;
        k88 = 6; OPQ(k88);
        *(u64 *)(pkt + 0x28) = k28;
        *(u64 *)(pkt + 0x30) = r30;
        *(u64 *)(pkt + 0x38) = k38;
        *(u64 *)(pkt + 0x48) = k48;
        *(u64 *)(pkt + 0x50) = k50;
        *(u64 *)(pkt + 0x58) = k58;
        *(u64 *)(pkt + 0x68) = k68;
        *(u64 *)(pkt + 0x78) = k78;
        *(u64 *)(pkt + 0x40) = (int)uv;
        pkt[0x70] = s0_;
        *(u64 *)(pkt + 0x60) = 0;
        pkt[0x74] = s1_;
        MMI_ASM_SQ(4, 0x90, pkt);
        {
            register u64 tex0 __asm__("$2");
            tex0 = *(u64 *)tex; OPQ(tex0);
            *(u64 *)(pkt + 0x88) = k88;
            *(u64 *)(pkt + 0x80) = tex0;
        }
    }
    {
        /* DEBT(REG): the colour is expanded in $v0 */
        u_long128 cc;
        register int ci __asm__("$2");
        ci = col; OPQ(ci);
        MMI_OP2Z("pextlb", cc, ci);
        MMI_OP2Z("pextlh", cc, cc);
        *(u_long128 *)(pkt + 0xA0) = cc;
    }
    /* DEBT(ORDER): x is brought back from its save slot before the next constant is formed */
    __asm__ volatile("" : : "r"(x));
    km = 0xFFFFFFFE;
    *(u64 *)(pkt + 0xB8) = km;
    __asm__ volatile("");
    *(int *)(pkt + 0xB0) = x;
    *(int *)(pkt + 0xB4) = y;
    __asm__ volatile("");
    one = 0x3F800000;
    MMI_OP3V("pextlw", one, one, one);
    VU0_QMTC2_NI(31, q);
    VU0_QMTC2_NI(30, one);
    VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0xC0, pkt);
    {
        register u_long128 t __asm__("$3") = *(u_long128 *)(env + 0x20);
        bw <<= 8;
        bh <<= 8;
        x += bw;
        *(u_long128 *)(pkt + 0xF0) = t;
        y += bh;
    }
    {
        /* DEBT(REG)/DEBT(ORDER): the tail of the packet and the argument set-up of the call, in original order */
        u64 ke0;
        u64 ke8;
        register u_long128 c __asm__("$2");
        u8 *a0;
        int a1;
        register int a2 __asm__("$6");
        int a3;
        ke0 = 0x4000000000008001; OPQ(ke0);
        ke8 = 0xEEEE; OPQ(ke8);
        c = *(u_long128 *)(env + 0x50); OPQ(c);
        a0 = pkt; OPQ(a0);
        a2 = prio; OPQ(a2);
        a1 = 0x13; OPQ(a1);
        *(u_long128 *)(pkt + 0x100) = c;
        a3 = 0; OPQ(a3);
        *(int *)(pkt + 0xD0) = x;
        c = *(u_long128 *)(env + 0x60); OPQ(c);
        *(int *)(pkt + 0xD4) = y;
        *(u_long128 *)(pkt + 0x110) = c;
        __asm__ volatile("");
        *(u64 *)(pkt + 0xD8) = km;
        c = *(u_long128 *)(env + 0x70); OPQ(c);
        *(u64 *)(pkt + 0xE0) = ke0;
        *(u64 *)(pkt + 0xE8) = ke8;
        *(u_long128 *)(pkt + 0x120) = c;
        _cfa_func_002B2A28(a0, a1, a2, a3);
    }
    return pkt + 0x130;
}


void func_002B2B30(void *pkt, int a1, int a2, int a3);

void *func_002CFC70(u8 *arg0, int a1, OpTim2 *tim2, s16 tbp, s16 cbp)
{
    register u8 *pkt __asm__("$21") = arg0;
    OpTim2Pic *pic = &tim2->pic;
    u8 *cur = pkt;
    u8 *data;
    register u8 *clut __asm__("$20");
    int x;
    int y;
    int bw;
    u16 w;
    u16 h;

    if (tbp == 0) {
        tbp = pic->gsTex0Lo & 0x3FFF;
    }
    if (cbp == 0) {
        cbp = (pic->gsTex0Hi >> 5) & 0x3FFF;
    }
    data = tim2->data;
    {
        register u32 imgSize __asm__("$3") = pic->imageSize;
        clut = data + imgSize;
    }
    if (pic->clutSize != 0) {
        register u32 tag __asm__("$3");

        func_002DA928(cur + 0x10, cbp, 1, 0, 0, 0, 16, 16);
        tag = (*(u32 *)(cur + 0x60) & 0x7FFF) | 0x30000000;
        MMI_SQ_ZERO(0x70, cur);
        *(u32 *)(cur + 0x70) = tag;
        *(u32 *)(cur + 0x74) = (u32)clut;
        cur += 0x80;
    }
    if (tim2->bF != 0) {
        x = pic->b2A << 4;
        y = pic->b2B << 4;
        bw = pic->b28 << 4;
        w = (u16)pic->width;
        h = (u16)pic->height;
    } else {
        x = 0;
        y = 0;
        w = (u16)pic->width;
        h = (u16)pic->height;
        bw = w;
    }
    *(u32 *)cur = 0x10000006;
    func_002DA928(cur + 0x10, tbp, bw / 64, D_004F4600[pic->imageType], x, y, (s16)w, (s16)h);
    {
        register u32 tag __asm__("$3") = (*(u32 *)(cur + 0x60) & 0x7FFF) | 0x30000000;
        MMI_SQ_ZERO(0x70, cur);
        *(u32 *)(cur + 0x74) = (u32)data;
        *(u32 *)(cur + 0x70) = tag;
    }
    func_002B2B30(pkt, 1, a1, 0);
    cur += 0x80;
    MMI_SQ_ZERO(0, pkt);
    *(u32 *)pkt = 0x10000006;
    func_002B2B30(cur, 1, a1, 0);
    return cur + 0x10;
}

extern u8 D_004F45D0[];

typedef struct EvSlotsFull {
    u16 h00;
    u8 pad02[0xE];
    u32 w10[64];
    u8 b110[64];
    void *p150[64];
} EvSlotsFull;

int func_002CFE38(void *arg0, int mask, int kind)
{
    EvSlotsFull *slots = (EvSlotsFull *)&D_00764740;
    u8 *p = (u8 *)arg0;
    int tbp0, x0, y0, bw0, w0, h0, psm0;
    int x0_end, y0_end, tbp0_end;
    int i;
    int dst;
    int found;

    if (kind == 0) {
        register int v0_tmp __asm__("$2");
        register int v1_tmp __asm__("$3");
        register int a1_tmp __asm__("$5");
        register int a0_tmp __asm__("$4");
        v0_tmp = p[8];
        v1_tmp = p[9];
        a1_tmp = *(u16 *)(p + 0xC);
        __asm__ volatile("" : "+r"(v0_tmp), "+r"(v1_tmp), "+r"(a1_tmp));
        x0 = v0_tmp << 4;
        y0 = v1_tmp << 4;
        a0_tmp = p[0xA];
        v0_tmp = *(u16 *)(p + 0xE);
        __asm__ volatile("" : "+r"(a1_tmp), "+r"(a0_tmp), "+r"(v0_tmp));
        w0 = a1_tmp - 1;
        v1_tmp = *(u32 *)p;
        bw0 = a0_tmp << 4;
        h0 = v0_tmp - 1;
        psm0 = p[0x18];
        __asm__ volatile("" : "+r"(psm0));
        tbp0 = v1_tmp & 0x3FFF;
    } else {
        psm0 = p[8];
        x0 = 0;
        y0 = 0;
        tbp0 = *(u16 *)p;
        bw0 = 16;
        w0 = 15;
        h0 = 15;
    }

    x0_end = x0 + w0;
    y0_end = y0 + h0;
    tbp0_end = tbp0 + ((bw0 * h0 * D_004F45D0[psm0]) / 4096) - 1;

    for (i = 0; i < 64; i++) {
        if (slots->w10[i] & mask) {
            int tbp1, x1, y1, bw1, w1, h1, psm1;
            int tbp1_end;

            if (slots->b110[i] == 0) {
                u8 *q = (u8 *)slots->p150[i];
                tbp1 = *(u32 *)q & 0x3FFF;
                x1 = q[8] << 4;
                y1 = q[9] << 4;
                bw1 = q[0xA] << 4;
                w1 = *(u16 *)(q + 0xC) - 1;
                h1 = *(u16 *)(q + 0xE) - 1;
                psm1 = q[0x18];
            } else {
                u8 *q = (u8 *)slots->p150[i];
                x1 = 0;
                y1 = 0;
                bw1 = 16;
                tbp1 = *(u16 *)q;
                __asm__("" : "+r"(q));
                w1 = 15;
                psm1 = q[8];
                __asm__ volatile("" : "+r"(psm1));
                h1 = 15;
            }

            tbp1_end = tbp1 + ((bw1 * h1 * D_004F45D0[psm1]) / 4096) - 1;
            if ((tbp1 >= tbp0 && tbp0_end >= tbp1) || (tbp1 < tbp0 && tbp1_end >= tbp0)) {
                if (tbp0 == tbp1 && bw0 == bw1) {
                    if (x1 >= x0 ? (x0_end < x1) : (x1 + w1 < x0)) {
                        continue;
                    }
                    if (y1 >= y0 ? (y0_end < y1) : (y1 + h1 < y0)) {
                        continue;
                    }
                }
                slots->w10[i] = 0;
            }
        }
    }

    found = 0;
    dst = 0;
    for (i = 0; i < 64; i++) {
        if (slots->w10[i] != 0) {
            slots->w10[dst] = slots->w10[i];
            slots->b110[dst] = slots->b110[i];
            slots->p150[dst] = slots->p150[i];
            dst++;
            if (slots->p150[i] == p) {
                found++;
            }
        }
    }

    for (i = dst; i < 64; i++) {
        slots->w10[i] = 0;
        slots->b110[i] = 0;
        slots->p150[i] = 0;
    }

    if (found != 0) {
        return -1;
    }
    if (dst >= 64) {
        return -1;
    }

    slots->w10[dst] = mask;
    slots->b110[dst] = kind;
    slots->p150[dst] = p;
    slots->h00 = dst + 1;
    return dst;
}

typedef struct Oef2Tex {
    u32 w0;
    u8 pad4[0xC];
    int w10;
    int w14;
} Oef2Tex;

typedef struct Oef2Hdr {
    u64 pad0[8];
    u16 h40;
    u16 h42;
    u16 h44;
    u16 h46;
} Oef2Hdr;

void op_oef2_texture_load(void *p, int a);

int func_002D0180(void *p, int mask);
int func_002D0238(void *p, int mask);

typedef struct EvQueueTyped {
    Oef2Tex *a[64];
    Oef2Clut *b[64];
    u32 c[64];
    u16 h300;
    u16 h302;
} EvQueueTyped;

int func_002D0180(void *arg0, int mask)
{
    Oef2Tex *p = (Oef2Tex *)arg0;
    EvQueueTyped *q;
    u16 cnt;
    int idx;
    u32 tbp;

    if (p == 0) {
        return -1;
    }
    if (p->w14 == 0) {
        return -1;
    }
    tbp = p->w0 & 0x3FFF;
    if (tbp < 0x3800 || tbp >= 0x3C00) {
        if (D_00703FF6 != 0) {
            if (func_002CFE38(p, mask, 0) >= 0) {
                goto ok;
            }
            return -1;
        }
    }
    q = (EvQueueTyped *)&D_00764430;
    cnt = q->h302;
    if (cnt >= 64) {
        return -1;
    }
    q->h302 = cnt + 1;
    idx = (q->h300 + cnt) & 0x3F;
    q->a[idx] = p;
    q->b[idx] = 0;
    q->c[idx] = mask;
ok:
    return 0;
}

int func_002D0238(void *arg0, int mask)
{
    Oef2Clut *p = (Oef2Clut *)arg0;
    EvQueueTyped *q;
    u16 cnt;
    int idx;

    if (p == 0) {
        return -1;
    }
    if (p->w4 == 0) {
        return -1;
    }
    if ((u16)(p->h0 - 0x3800) >= 0x400) {
        if (D_00703FF6 != 0) {
            if (func_002CFE38(p, mask, 1) >= 0) {
                goto ok;
            }
            return -1;
        }
    }
    q = (EvQueueTyped *)&D_00764430;
    cnt = q->h302;
    if (cnt >= 64) {
        return -1;
    }
    q->h302 = cnt + 1;
    idx = (q->h300 + cnt) & 0x3F;
    q->a[idx] = 0;
    q->b[idx] = p;
    q->c[idx] = mask;
ok:
    return 0;
}

int func_002D02E8(Oef2Hdr *p, u16 start, u16 end, int mask)
{
    u16 end1;
    u16 end2;
    int i;

    if (p->h44 == 0 && p->h46 == 0) {
        return 0;
    }
    end1 = end + 1;
    end2 = end + 1;
    if (end1 >= p->h44) {
        end1 = p->h44;
    }
    if (end2 >= p->h46) {
        end2 = p->h46;
    }
    for (i = start; i < end1; i++) {
        func_002D0180(op_oef2_a_get((int)p, 2, i), mask);
    }
    for (i = start; i < end2; i++) {
        func_002D0238(op_oef2_a_get((int)p, 3, i), mask);
    }
}

void func_002D0408(void)
{
    EvQueueTyped *q = (EvQueueTyped *)&D_00764430;
    u16 base;
    u16 i;
    int total;

    if (q->h302 != 0) {
        total = 0;
        base = q->h300;
        for (i = 0; i < q->h302;) {
            u16 idx = (base + i) % 64;
            Oef2Tex *tex = q->a[idx];
            Oef2Clut *clut;

            if (tex != 0) {
                op_oef2_texture_load(tex, 1);
                q->a[idx] = 0;
                q->c[idx] = 0;
                total += tex->w10;
            }
            clut = q->b[idx];
            if (clut != 0) {
                op_oef2_clut_load(clut, 1);
                q->b[idx] = 0;
                q->c[idx] = 0;
                total += clut->h2 * 16;
            }
            i++;
            if (total > 0xFFFFF) {
                break;
            }
        }
        q->h302 -= i;
        q->h300 = (base + i) % 64;
    }
}

int func_002D0570(int mask)
{
    EvQueue *q = &D_00764430;
    u16 cnt = q->h302;
    u16 base = q->h300;
    u16 i;

    for (i = 0; i < cnt; i++) {
        if (q->c[(u16)((base + i) % 64)] & mask) {
            return -1;
        }
    }
    return 0;
}

void op_oef2_texture_load(void *p, int a);

void func_002D05F0(int a)
{
    EvQueue *q = &D_00764430;
    int i;
    u32 *pb = q->b;
    u32 *pa = q->a;
    u32 *pc = q->c;

    for (i = 0; i < 64; i++, pa++, pb++, pc++) {
        u32 va = *pa;
        u32 vb = *pb;

        if (va != 0) {
            op_oef2_texture_load((void *)va, 1);
        }
        if (vb != 0) {
            op_oef2_clut_load((Oef2Clut *)vb, 1);
        }
        *pa = 0;
        *pb = 0;
        *pc = 0;
    }
    q->h300 = 0;
    q->h302 = 0;
}

void func_002D0698(u32 mask)
{
    if (D_00703FF6 != 0) {
        EvSlotsFull *d = (EvSlotsFull *)&D_00764740;
        int i;

        if (d->h00 != 0) {
            for (i = 0; i < d->h00; i++) {
                if (d->w10[i] & mask) {
                    if (d->b110[i] == 0) {
                        op_oef2_texture_load(d->p150[i], 1);
                    } else {
                        op_oef2_clut_load((Oef2Clut *)d->p150[i], 1);
                    }
                }
            }
        }
    }
}

void op_oef2_tex_clut_ovl_clear(u32 mask)
{
    EvSlots *d = &D_00764740;
    int last = -1;
    int i;

    for (i = 0; i < 64; i++) {
        if (d->w10[i] != 0) {
            if (d->w10[i] & mask) {
                d->w10[i] = 0;
            } else {
                last = i;
            }
        }
    }
    d->h00 = last + 1;
}

typedef struct OpD07A0Out {
    u64 q0;
    u32 w8;
    u32 wC;
    u32 w10;
    u32 w14;
    u8 b18;
    u8 b19;
} OpD07A0Out;

extern u8 D_00703FF4;



extern u64 D_006F2D00;

/* DEBT(TYPE): include/ffx/funcs.h declares a two-argument prototype, so the definition goes through an asm label */
void _def_func_002D07A0(int a0, s16 id, OpD07A0Out *out) __asm__("func_002D07A0");
void _def_func_002D07A0(int a0, s16 id, OpD07A0Out *out)
{
    int v;

    if (id >= 0) {
        u_long128 *p = op_oef2_a_get(a0, 2, id);
        ((u_long128 *)out)[0] = p[0];
        ((u_long128 *)out)[1] = p[1];
        return;
    }
    if (D_00703FF4 != 0) {
        if (id == -0x8000) {
            out->q0 = 0x264A21A00;
            out->b18 = 10;
        } else {
            v = D_006F2D00 & 0x1FF;
            if (!(id & 1)) {
                v <<= 5;
            } else if (v != 0) {
                v = 0;
            } else {
                v = 0xD00;
            }
            out->q0 = (0x24120000 | v) | 0x240000000;
            out->b18 = 1;
        }
        out->w8 = 0x20200000;
        out->wC = 0x2000200;
        out->w10 = 0;
        out->w14 = 0;
        out->b19 = 0;
    } else {
        if (id == -0x8000) {
            v = 0x1A00;
        } else {
            v = D_006F2D00 & 0x1FF;
            if (!(id & 1)) {
                v <<= 5;
            } else if (v != 0) {
                v = 0;
            } else {
                v = 0xD00;
            }
        }
        out->q0 = (0x24020000 | v) | 0x1C0000000;
        out->w8 = 0x8200000;
        out->wC = 0x800200;
        out->w10 = 0;
        out->w14 = 0;
        out->b18 = 0;
        out->b19 = 0;
    }
}


void func_002D0910(u_long128 *d, u_long128 *s)
{
    d[0] = s[0];
    d[1] = s[1];
}

void func_002D0928(u_long128 *d, u_long128 *s)
{
    d[0] = s[0];
}

void func_002D0938(void) {
}

void _m2c_func_002D0940_op_oef2_clut_load(int *p, int a) __asm__("op_oef2_clut_load");
void _m2c_func_002D0940_op_oef2_texture_load(int *p, int a) __asm__("op_oef2_texture_load");
extern s32 _m2c_func_002D0940_D_00518D40 __asm__("D_00518D40");
extern s32 _m2c_func_002D0940_D_00703FF3 __asm__("D_00703FF3");
void func_002D0940(void) {
    s32 var_16;
    s32 base;

    if ((u8) _m2c_func_002D0940_D_00703FF3 != 0) {
        var_16 = 0;
        base = (s32) &_m2c_func_002D0940_D_00518D40;
        op_oef2_set2((void *)base);
        do {
            _m2c_func_002D0940_op_oef2_texture_load(op_oef2_a_get(base, 2, var_16), 1);
            _m2c_func_002D0940_op_oef2_clut_load(op_oef2_a_get(base, 3, var_16), 1);
            var_16 += 1;
        } while (var_16 < 6);
    }
}

void func_002D09D0(u8 a) {
    D_00703FF6 = a;
}

typedef struct HandlePoolTex {
    u8 pad0[0x60];
    s8 b60[8];
    u8 pad68[0x18];
    void *tex[8][2];
    Oef2Clut *clut[8][2];
} HandlePoolTex;

extern u8 D_00703FF3;

void func_002D09E0(void)
{
    int i;
    int j;

    if (D_00703FF3 != 0) {
        HandlePoolTex *pool = (HandlePoolTex *)&D_00703E20;

        for (i = 0; i < 8; i++) {
            if (pool->b60[i] != 0) {
                for (j = 0; j < 2; j++) {
                    if (pool->tex[i][j] != 0) {
                        op_oef2_texture_load(pool->tex[i][j], 1);
                    }
                    if (pool->clut[i][j] != 0) {
                        op_oef2_clut_load(pool->clut[i][j], 1);
                    }
                }
            }
        }
    }
}

void func_002D0AD0(void)
{
    op_gs1_transfer();
    func_002D05F0(0xFFFF);
}
