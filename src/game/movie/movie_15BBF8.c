/* tu_104 0x15bbf8-0x15c5a8: low; ~set (config/tu_map.tsv) */
/* Builds the DMA and GIF packets that upload pictures to GS memory. Two functions make a chain that sends a decoded
 * movie frame as 16x16 tiles, others write single DMA tags and GS transfer registers, start the GIF channel or cut a
 * data block into DMA tags. Used by the movie player in movie_str.c and by the texture animation in tex_anim.c. */
#include "common.h"
#include "ffx/gs_psm.h"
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
        __asm__(""); /* DEBT(ORDER): rounding of the width before the shift; natural form 47 */
        tbw = bw_adj >> 6;
        __asm__("" : "+r"(tbw)); /* DEBT(ORDER): width in blocks before the quadword count; natural form 47 */
        qwc = stride >> 4;
    }
    if (psm_mode == 0) {
        if (flag == 0) {
            psm = SCE_GS_PSMCT24;
        } else {
            psm = SCE_GS_PSMCT32;
        }
    } else {
        psm = SCE_GS_PSMCT16;
    }
    p = (u8 *)(tag | 0x20000000);
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 3);
    p += 0x10;
    cur_y = y0;
    TexAnim_SetGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 0x10;
    {
        u32 r6;
        register u32 r8 __asm__("$8") = flag; /* DEBT(REG): fifth argument, set first; natural form 47 */
        int *a0_p;
        u32 a1_t;
        u32 a3_m;
        a0_p = (int *)p;
        __asm__ volatile("" : "+r"(a0_p)); /* DEBT(ORDER): packet address before the other arguments; natural form 47 */
        a1_t = tbp;
        r6 = tbw;
        a3_m = psm;
        __asm__ volatile("" : "+r"(a3_m)); /* DEBT(ORDER): pixel format as the last argument; natural form 47 */
        TexAnim_setTag(a0_p, a1_t, r6, a3_m, r8);
        p += 0x10;
        y = 0;
        TexAnim_SetTrxReg((int *)p, 16, 16);
        p += 0x10;
        if (mbh > 0) {
            p2 = p + 0x10;
            do {
                for (x = 0; x < mbw; ) {
                    eop = 0;
                    if (y == mbh - 1) {
                        eop = (x == mbw - 1);
                    }
                    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 4);
                    TexAnim_SetGifTag(p2, 0xE, 1, 0, 0, 0, 0, 2);
                    TexAnim_SetTrxPos((int *)(p2 + 0x10), 0, x0 + (x << 4), cur_y + (y << 4));
                    TexAnim_SetTrxDir((int *)(p2 + 0x20), 0);
                    TexAnim_SetGifTag(p2 + 0x30, 0, 0, 2, 0, 0, eop, qwc);
                    TexAnim_SetDmaTag((u64 *)(p2 + 0x40), 0, data, 0, 3, 0, qwc);
                    data += stride;
                    p = p2 + 0x50;
                    x++;
                    if (x) { /* DEBT(FAKE): equal arms, the condition is a guess; retail only shows a block of its own for the step */
                        p2 += 0x60;
                    } else {
                        p2 += 0x60;
                    }
                }
                if (step_y != 0) {
                    cur_y += 16;
                }
                y++;
            } while (y < mbh);
        }
    }
    __asm__ volatile("" :  : "g"(pad) : "memory"); /* DEBT(PADDING): keeps the unused local, 16 bytes of the stack frame */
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

void TexAnim_setTag(int *packet, u32 b, u32 c, u32 d, int flag)
{
    u64 bits;
    if (flag == 0) {
        bits = ((u64)d << 24) | ((u64)d << 56) | ((u64)c << 48) | ((u64)b << 32);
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
    u8 *p2;
    int y;
    int x;
    int eop;

    FlushCache(0);
    qwc = 0x20;
    if (psm == SCE_GS_PSMCT32) {
        qwc = 0x40;
    }
    tbw = (w + 0x3F) / 64;
    p = (u8 *)(tag | 0x20000000);
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 3);
    p += 0x10;
    TexAnim_SetGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 0x10;
    TexAnim_setTag((int *)p, tbp, tbw, psm, flag);
    p += 0x10;
    TexAnim_SetTrxReg((int *)p, 16, 16);
    p += 0x10;
    y = 0;
    if (mbh > 0) {
        p2 = p + 0x10;
        do {
            for (x = 0; x < mbw; ) {
                eop = 0;
                if (y == mbh - 1) {
                    eop = (x == mbw - 1);
                }
                TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, 1, 0, 4);
                TexAnim_SetGifTag(p2, 0xE, 1, 0, 0, 0, 0, 2);
                TexAnim_SetTrxPos((int *)(p2 + 0x10), 0, x << 4, y << 4);
                TexAnim_SetTrxDir((int *)(p2 + 0x20), 0);
                TexAnim_SetGifTag(p2 + 0x30, 0, 0, 2, 0, 0, eop, qwc);
                TexAnim_SetDmaTag((u64 *)(p2 + 0x40), 0, data, 0, 3, 0, qwc);
                data += stride;
                p = p2 + 0x50;
                x++;
                if (x) { /* DEBT(FAKE): equal arms, the condition is a guess; retail only shows a block of its own for the step */
                    p2 += 0x60;
                } else {
                    p2 += 0x60;
                }
            }
            y++;
        } while (y < mbh);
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
    TexAnim_setTag((int *)(tag + 12), tbp, tbw, SCE_GS_PSMT8, 0);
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
