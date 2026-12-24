/* tu_104 0x15bbf8-0x15c5a8: low; ~set (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

void TexAnim_SetDmaTag(u64 *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void TexAnim_SetGifTag(void *arg0, s64 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void TexAnim_setTag(int *packet, u32 b, u32 c, u32 d, int flag);
void TexAnim_SetTrxPos(int *p, u32 b, u32 c, u32 d);
void TexAnim_SetTrxReg(int *p, u32 b, u32 c);
void TexAnim_SetTrxDir(int *p, u32 b);

void IpuBuildUploadChain(uptr tag, uptr data, int x0, int y0, int w, int h, int bw, int tbp, int step_y, int psm_mode, int flag)
{
    int mbw = w >> 4;
    int mbh = h >> 4;
    int qwc;
    u32 stride;
    int tbw;
    int psm;
    u8 *p;
    u8 *p2;
    int y;
    int x;
    int eop;
    int cur_y;
    int pad;

    FlushCache(0);
    stride = 0x200;
    if (psm_mode == 0) {
        stride = 0x400;
    }
    if (flag == 0) {
        SaPackRgba32ToRgb24((const u64 *)data, w * h);
        stride = 0x300;
    }
    {
        int bw_adj = (bw >= 0) ? bw : (bw + 63);
        __asm__(""); /* DEBT(ORDER): rounding of the width before the shift; natural form 65 */
        tbw = bw_adj >> 6;
        __asm__("" : "+r"(tbw)); /* DEBT(ORDER): width in blocks before the quadword count; natural form 65 */
        qwc = stride >> 4;
    }
    if (psm_mode == 0) {
        if (flag == 0) {
            psm = 1;
        } else {
            psm = 0;
        }
    } else {
        psm = 2;
    }
    p = (u8 *)(tag | 0x20000000);
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 3);
    p += 0x10;
    cur_y = y0;
    TexAnim_SetGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 0x10;
    {
        register u32 r6 __asm__("$6"); /* DEBT(REG): third argument, shared by both tag calls; natural form 65 */
        register u32 r8 __asm__("$8") = flag; /* DEBT(REG): fifth argument, set first; natural form 65 */
        int *a0_p;
        register u32 a1_t __asm__("$5"); /* DEBT(REG): second argument; natural form 65 */
        u32 a3_m;
        a0_p = (int *)p;
        __asm__ volatile("" : "+r"(a0_p)); /* DEBT(ORDER): packet address before the other arguments; natural form 65 */
        a1_t = tbp;
        r6 = tbw;
        a3_m = psm;
        __asm__ volatile("" : "+r"(a3_m)); /* DEBT(ORDER): pixel format as the last argument; natural form 65 */
        TexAnim_setTag(a0_p, a1_t, r6, a3_m, r8);
        p += 0x10;
        y = 0;
        TexAnim_SetTrxReg((int *)p, 16, 16);
        p += 0x10;
        p2 = p + 0x10;
        if (mbh > 0) {
            do {
                for (x = 0; x < mbw; ) {
                    eop = 0;
                    if (y == mbh - 1) {
                        eop = (x == mbw - 1);
                    }
                    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 4);
                    p = p2 + 0x50;
                    TexAnim_SetGifTag(p2, 0xE, 1, 0, 0, 0, 0, 2);
                    TexAnim_SetTrxPos((int *)(p2 + 0x10), 0, x0 + (x << 4), cur_y + (y << 4));
                    x++;
                    TexAnim_SetTrxDir((int *)(p2 + 0x20), 0);
                    TexAnim_SetGifTag(p2 + 0x30, 0, 0, 2, 0, 0, eop, qwc);
                    {
                        register int t2_q __asm__("$10"); /* DEBT(REG): seventh argument; natural form 65 */
                        u64 *a0_p2;
                        u32 a1_z;
                        register u32 a3_z __asm__("$7"); /* DEBT(REG): fourth argument; natural form 65 */
                        register u32 t1_z __asm__("$9"); /* DEBT(REG): sixth argument; natural form 65 */
                        r6 = data;
                        t2_q = qwc;
                        a0_p2 = (u64 *)(p2 + 0x40);
                        __asm__("" : "+r"(a0_p2) : "r"(r6), "r"(t2_q)); /* DEBT(ORDER): data address and count before the tag address; natural form 65 */
                        a1_z = 0;
                        a3_z = 0;
                        r8 = 3;
                        t1_z = 0;
                        __asm__("" : "+r"(a3_z), "+r"(r8), "+r"(t1_z) : "r"(a1_z)); /* DEBT(ORDER): constant arguments before the data step; natural form 65 */
                        TexAnim_SetDmaTag(a0_p2, a1_z, r6, a3_z, r8, t1_z, t2_q);
                        data += stride;
                    }
                    __asm__ volatile("" :  : "g"(pad) : "memory"); /* DEBT(PADDING): keeps the unused local, 16 bytes of the stack frame */
                    p2 += 0x60;
                }
                if (step_y != 0) {
                    cur_y += 16;
                }
                y++;
            } while (y < mbh);
        }
    }
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 7, 0, 0);
    FlushCache(0);
}

void TexAnim_SetDmaTag(u64 *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    *p = ((((u64)a << 63) | ((u64)(b & 0xFFFFFFF0) << 32)) | ((u64)d << 28)) | ((((u64)f) | ((u64)e << 26)) | ((u64)c << 31));
}

void TexAnim_SetGifTag(void *arg0, s64 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 *tag = arg0;
    s64 v0;
    s32 a3;
    s32 t1;

    tag[3] = (s32)(arg1 >> 0x20);
    t1 = (arg5 << 0xE) | (arg2 << 0x1C);
    a3 = (arg3 << 0x1A) | (arg4 << 0xF);
    t1 |= a3;
    tag[1] = t1;
    v0 = arg1 & 0xFFFFFFFFULL;
    tag[2] = (s32)v0;
    tag[0] = (arg6 << 0xF) | arg7;
}

void TexAnim_SetQword(int *p, int a, long b) {
    p[2] = a;
    p[3] = 0;
    p[1] = (int)(b >> 32);
    p[0] = (int)(b & 0xFFFFFFFF);
}

/* DEBT(ORDER): bitfield terms are grouped to preserve the original instruction order. */
void TexAnim_setTag(int *packet, u32 b, u32 c, u32 d, int flag)
{
    u64 bits;
    if (flag == 0) {
        bits = (((u64)d << 24) | ((u64)c << 48)) | (((u64)b << 32) | ((u64)d << 56));
    } else {
        bits = ((u64)d << 56) | ((u64)c << 48) | ((u64)b << 32);
    }
    TexAnim_SetQword(packet, 0x50, bits);
}

void TexAnim_SetTrxPos(int *p, u32 b, u32 c, u32 d) {
    TexAnim_SetQword(p, 0x51, ((u64)b << 59) | ((u64)d << 48) | ((u64)c << 32));
}

void TexAnim_SetTrxReg(int *p, u32 b, u32 c) {
    TexAnim_SetQword(p, 0x52, ((u64)c << 32) | b);
}

void TexAnim_SetTrxDir(int *p, u32 b) {
    TexAnim_SetQword(p, 0x53, b);
}

void GsGifDmaStartChain(sptr a)
{
    *(volatile int *)0x1000A030 = a; /* volatile: DMA D2_TADR (GIF) (HW MMIO) */
    *(volatile int *)0x1000A020 = 0; /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
    *(volatile int *)0x1000A000 = 0x105; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
}

void MovieViewer_TiledUpload(uptr tag, uptr data, int stride, int w, int h, int tbp, int psm, int flag)
{
    int mbh = h >> 4;
    int mbw = w >> 4;
    int tbw;
    int qwc;
    u8 *p;
    int y;
    int x;
    int eop;

    FlushCache(0);
    qwc = 0x20;
    tbw = (w + 0x3F) / 64;
    p = (u8 *)(tag | 0x20000000);
    if (psm == 0) {
        qwc = 0x40;
    }
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 3);
    p += 0x10;
    TexAnim_SetGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 0x10;
    {
        register int *a4 __asm__("$4") = (int *)p; /* DEBT(REG): packet address as the first argument; natural form 11 */
        int a5 = tbp;
        __asm__("" : "+r"(a4), "+r"(a5)); /* DEBT(ORDER): first two arguments before the block width; natural form 11 */
        TexAnim_setTag(a4, a5, tbw, psm, flag);
    }
    p += 0x10;
    TexAnim_SetTrxReg((int *)p, 16, 16);
    p += 0x10;
    {
        u8 *p2 = p + 0x10;
        for (y = 0; y < mbh; y++) {
            for (x = 0; x < mbw; p2 += 0x60) {
                eop = 0;
                if (y == mbh - 1) {
                    eop = (x == mbw - 1);
                }
                TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 4);
                p = p2 + 0x50;
                TexAnim_SetGifTag(p2, 0xE, 1, 0, 0, 0, 0, 2);
                {
                    int xx = x << 4;
                    int *a4 = (int *)(p2 + 0x10);
                    int z5;
                    z5 = 0;
                    __asm__ volatile("" : "+r"(z5)); /* DEBT(ORDER): column offset before the packet address; natural form 11 */
                    TexAnim_SetTrxPos(a4, z5, xx, y << 4);
                }
                __asm__(""); /* DEBT(ORDER): column step after the position call; natural form 11 */
                x++;
                __asm__(""); /* DEBT(ORDER): column step before the direction call; natural form 11 */
                TexAnim_SetTrxDir((int *)(p2 + 0x20), 0);
                {
                    int qw = qwc;
                    int e;
                    e = eop;
                    TexAnim_SetGifTag(p2 + 0x30, 0, 0, 2, 0, 0, e, qw);
                }
                {
                    register int st __asm__("$3") = stride; /* DEBT(REG): stride in v1; natural form 11 */
                    u32 d = data;
                    int a10;
                    u64 *a4;
                    int a5;
                    register int a7 __asm__("$7"); /* DEBT(REG): fourth argument; natural form 11 */
                    int a8;
                    int a9;
                    a10 = qwc;
                    __asm__ volatile("" : "+r"(a10)); /* DEBT(ORDER): count before the tag address; natural form 11 */
                    a4 = (u64 *)(p2 + 0x40);
                    a5 = 0;
                    a7 = 0;
                    __asm__("" : "+r"(a5) : "r"(a4)); /* DEBT(ORDER): tag address before the constant arguments; natural form 11 */
                    a8 = 3;
                    a9 = 0;
                    __asm__ volatile("" : "+r"(a8), "+r"(a9)); /* DEBT(ORDER): constant arguments before the data step; natural form 11 */
                    data += st;
                    TexAnim_SetDmaTag(a4, a5, d, a7, a8, a9, a10);
                }
                __asm__(""); /* DEBT(ORDER): pointer step at the end of the loop body; natural form 11 */
            }
        }
    }
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 7, 0, 0);
    FlushCache(0);
}

void GsRefTags(uptr tag_addr, uptr data_addr, int size)
{
    uptr data = data_addr;
    u64 *tag = (u64 *)(tag_addr | 0x20000000U);

    if (size > 0) {
        do {
            int chunk = (size > 0xFFFF0) ? 0xFFFF0 : size;
            int id;
            int qwc;

            size -= chunk;
            id = (size != 0) ? 3 : 0;
            qwc = (chunk + 0xF) / 16;
            *tag = ((u64)(u32)data << 32) | ((u64)id << 28) | (u32)qwc;
            data += chunk;
            tag += 2;
        } while (size > 0);
    }
}

u32 *setLoadImageTagsTexAnim(u32 *tag, u32 *data, u32 x, u32 y, int w, int h, int tbw, u32 tbp)
{
    int qwc = (w * h) / 16;

    tbw = (tbw + 0x3F) / 64;
    tag[0] = 0x10000006;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0;
    tag[4] = 0;
    tag[5] = 0;
    tag[6] = 0;
    tag[7] = 0x50000005;
    TexAnim_SetGifTag(tag + 8, 0xE, 1, 0, 0, 0, 1, 4);
    TexAnim_setTag((int *)(tag + 12), tbp, tbw, 0x13, 0);
    TexAnim_SetTrxReg((int *)(tag + 16), w, h);
    TexAnim_SetTrxPos((int *)(tag + 20), 0, x, y);
    TexAnim_SetTrxDir((int *)(tag + 24), 0);
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    data[3] = (qwc + 1) | 0x50000000;
    TexAnim_SetGifTag(data + 4, 0, 0, 2, 0, 0, 1, qwc);
    tag[28] = (qwc + 2) | 0x30000000;
    tag[29] = (u32)(uptr)data & 0x7FFFFFFF;
    tag[30] = 0;
    tag[31] = 0;
    return tag + 32;
}

void GsPackTag(u64 *p, u32 a, u32 b, u32 c)
{
    *p = ((u64)a << 32) | ((u64)b << 28) | c;
}

void GsSetDmaCntTag(int *p, int v) {
    p[0] = v | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}
