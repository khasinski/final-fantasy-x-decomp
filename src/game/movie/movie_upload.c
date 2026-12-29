/* tu_104 0x15bbf8-0x15c5a8: low; ~set (config/tu_map.tsv) */
/* Builds the DMA and GIF packets that upload pictures to GS memory. Two functions make a chain that sends a decoded
 * movie frame as 16x16 tiles, others write single DMA tags and GS transfer registers, start the GIF channel or cut a
 * data block into DMA tags. Used by the movie player in movie_str.c and by the texture animation in tex_anim.c. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

/* Fields of the tags, in the order of the calls. */
enum { DMA_ID_CNT = 1, DMA_ID_REF = 3, DMA_ID_END = 7 };
enum { GIF_PACKED = 0, GIF_IMAGE = 2 };
#define GIF_AD 0xE                          /* register descriptor: the qword holds a value and a register number */
#define UNCACHED(address) ((address) | 0x20000000)
#define TILE_QWC 6                          /* the quadwords that send a 16x16 tile, without its pixels */

void TexAnim_SetDmaTag(u64 *tag, u32 spr, u32 address, u32 interrupt, u32 id, u32 priority, u32 qwc);
void TexAnim_SetGifTag(void *packet, s64 registers, s32 registerCount, s32 format, s32 prim, s32 usePrim, s32 last, s32 loops);
void TexAnim_setTag(int *packet, u32 tbp, u32 tbw, u32 psm, int source32);
void TexAnim_SetTrxPos(int *packet, u32 order, u32 x, u32 y);
void TexAnim_SetTrxReg(int *packet, u32 w, u32 h);
void TexAnim_SetTrxDir(int *packet, u32 direction);

void IpuBuildUploadChain(uptr chain, uptr data, int x0, int y0, int w, int h, int bufferWidth, int tbp, int stepRows, int output16, int output32)
{
    int mbw = w >> 4;
    int mbh = h >> 4;
    int qwc;
    u32 stride;
    int tbw;
    int psm;
    u8 *p;
    u8 *body;
    int y;
    int x;
    int eop;
    int row_y;
    int pad;

    FlushCache(0);
    stride = 16 * 16 * 2;
    if (output16 == 0) {
        stride = 16 * 16 * 4;
    }
    if (output32 == 0) {
        SaPackRgba32ToRgb24((const u64 *)data, w * h);
        stride = 16 * 16 * 3;
    }
    {
        int rounded = (bufferWidth >= 0) ? bufferWidth : (bufferWidth + 63);
        __asm__(""); /* DEBT(ORDER): rounding of the width before the shift; natural form 47 */
        tbw = rounded >> 6;
        __asm__("" : "+r"(tbw)); /* DEBT(ORDER): width in blocks before the quadword count; natural form 47 */
        qwc = stride >> 4;
    }
    if (output16 == 0) {
        if (output32 == 0) {
            psm = SCE_GS_PSMCT24;
        } else {
            psm = SCE_GS_PSMCT32;
        }
    } else {
        psm = SCE_GS_PSMCT16;
    }
    p = (u8 *)UNCACHED(chain);
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_CNT, 0, 3);
    p += 0x10;
    row_y = y0;
    TexAnim_SetGifTag(p, GIF_AD, 1, GIF_PACKED, 0, 0, 0, 2);
    p += 0x10;
    {
        u32 tbwArg;
        register u32 source32 __asm__("$8") = output32; /* DEBT(REG): fifth argument, set first; natural form 47 */
        int *packet;
        u32 tbpArg;
        u32 psmArg;
        packet = (int *)p;
        __asm__ volatile("" : "+r"(packet)); /* DEBT(ORDER): packet address before the other arguments; natural form 47 */
        tbpArg = tbp;
        tbwArg = tbw;
        psmArg = psm;
        __asm__ volatile("" : "+r"(psmArg)); /* DEBT(ORDER): pixel format as the last argument; natural form 47 */
        TexAnim_setTag(packet, tbpArg, tbwArg, psmArg, source32);
        p += 0x10;
        y = 0;
        TexAnim_SetTrxReg((int *)p, 16, 16);
        p += 0x10;
        if (mbh > 0) {
            body = p + 0x10;
            do {
                for (x = 0; x < mbw; ) {
                    eop = 0;
                    if (y == mbh - 1) {
                        eop = (x == mbw - 1);
                    }
                    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_CNT, 0, 4);
                    TexAnim_SetGifTag(body, GIF_AD, 1, GIF_PACKED, 0, 0, 0, 2);
                    TexAnim_SetTrxPos((int *)(body + 0x10), 0, x0 + (x << 4), row_y + (y << 4));
                    TexAnim_SetTrxDir((int *)(body + 0x20), 0);
                    TexAnim_SetGifTag(body + 0x30, 0, 0, GIF_IMAGE, 0, 0, eop, qwc);
                    TexAnim_SetDmaTag((u64 *)(body + 0x40), 0, data, 0, DMA_ID_REF, 0, qwc);
                    data += stride;
                    p = body + (TILE_QWC - 1) * 16;
                    x++;
                    if (x) { /* DEBT(FAKE): equal arms, the condition is a guess; retail only shows a block of its own for the step */
                        body += TILE_QWC * 16;
                    } else {
                        body += TILE_QWC * 16;
                    }
                }
                if (stepRows != 0) {
                    row_y += 16;
                }
                y++;
            } while (y < mbh);
        }
    }
    __asm__ volatile("" :  : "g"(pad) : "memory"); /* DEBT(PADDING): keeps the unused local, 16 bytes of the stack frame */
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_END, 0, 0);
    FlushCache(0);
}

void TexAnim_SetDmaTag(u64 *tag, u32 spr, u32 address, u32 interrupt, u32 id, u32 priority, u32 qwc)
{
    *tag = ((((u64)spr << 63) | ((u64)(address & 0xFFFFFFF0) << 32)) | ((u64)id << 28)) | ((((u64)qwc) | ((u64)priority << 26)) | ((u64)interrupt << 31));
}

void TexAnim_SetGifTag(void *packet, s64 registers, s32 registerCount, s32 format, s32 prim, s32 usePrim, s32 last, s32 loops) {
    s32 *tag = packet;
    s64 low;
    s32 formatPrim;
    s32 word1;

    tag[3] = (s32)(registers >> 0x20);
    word1 = (usePrim << 0xE) | (registerCount << 0x1C);
    formatPrim = (format << 0x1A) | (prim << 0xF);
    word1 |= formatPrim;
    tag[1] = word1;
    low = registers & 0xFFFFFFFFULL;
    tag[2] = (s32)low;
    tag[0] = (last << 0xF) | loops;
}

void TexAnim_SetQword(int *packet, int reg, long value) {
    packet[2] = reg;
    packet[3] = 0;
    packet[1] = (int)(value >> 32);
    packet[0] = (int)(value & 0xFFFFFFFF);
}

void TexAnim_setTag(int *packet, u32 tbp, u32 tbw, u32 psm, int source32)
{
    u64 bits;
    if (source32 == 0) {
        bits = ((u64)psm << 24) | ((u64)psm << 56) | ((u64)tbw << 48) | ((u64)tbp << 32);
    } else {
        bits = ((u64)psm << 56) | ((u64)tbw << 48) | ((u64)tbp << 32);
    }
    TexAnim_SetQword(packet, GS_REG_BITBLTBUF, bits);
}

void TexAnim_SetTrxPos(int *packet, u32 order, u32 x, u32 y) {
    TexAnim_SetQword(packet, GS_REG_TRXPOS, ((u64)order << 59) | ((u64)y << 48) | ((u64)x << 32));
}

void TexAnim_SetTrxReg(int *packet, u32 w, u32 h) {
    TexAnim_SetQword(packet, GS_REG_TRXREG, ((u64)h << 32) | w);
}

void TexAnim_SetTrxDir(int *packet, u32 direction) {
    TexAnim_SetQword(packet, GS_REG_TRXDIR, direction);
}

void GsGifDmaStartChain(sptr tag)
{
    *(volatile int *)0x1000A030 = tag; /* volatile: DMA D2_TADR (GIF) (HW MMIO) */
    *(volatile int *)0x1000A020 = 0; /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
    *(volatile int *)0x1000A000 = DMA_CHCR_SEND_CHAIN; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
}

void MovieViewer_TiledUpload(uptr chain, uptr data, int blockBytes, int w, int h, int tbp, int psm, int source32)
{
    int mbh = h >> 4;
    int mbw = w >> 4;
    int tbw;
    int qwc;
    u8 *p;
    u8 *body;
    int y;
    int x;
    int eop;

    FlushCache(0);
    qwc = 16 * 16 * 2 / 16;
    if (psm == SCE_GS_PSMCT32) {
        qwc = 16 * 16 * 4 / 16;
    }
    tbw = (w + 0x3F) / 64;
    p = (u8 *)UNCACHED(chain);
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_CNT, 0, 3);
    p += 0x10;
    TexAnim_SetGifTag(p, GIF_AD, 1, GIF_PACKED, 0, 0, 0, 2);
    p += 0x10;
    TexAnim_setTag((int *)p, tbp, tbw, psm, source32);
    p += 0x10;
    TexAnim_SetTrxReg((int *)p, 16, 16);
    p += 0x10;
    y = 0;
    if (mbh > 0) {
        body = p + 0x10;
        do {
            for (x = 0; x < mbw; ) {
                eop = 0;
                if (y == mbh - 1) {
                    eop = (x == mbw - 1);
                }
                TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_CNT, 0, 4);
                TexAnim_SetGifTag(body, GIF_AD, 1, GIF_PACKED, 0, 0, 0, 2);
                TexAnim_SetTrxPos((int *)(body + 0x10), 0, x << 4, y << 4);
                TexAnim_SetTrxDir((int *)(body + 0x20), 0);
                TexAnim_SetGifTag(body + 0x30, 0, 0, GIF_IMAGE, 0, 0, eop, qwc);
                TexAnim_SetDmaTag((u64 *)(body + 0x40), 0, data, 0, DMA_ID_REF, 0, qwc);
                data += blockBytes;
                p = body + (TILE_QWC - 1) * 16;
                x++;
                if (x) { /* DEBT(FAKE): equal arms, the condition is a guess; retail only shows a block of its own for the step */
                    body += TILE_QWC * 16;
                } else {
                    body += TILE_QWC * 16;
                }
            }
            y++;
        } while (y < mbh);
    }
    TexAnim_SetDmaTag((u64 *)p, 0, 0, 0, DMA_ID_END, 0, 0);
    FlushCache(0);
}

#define DMA_MAX_BYTES 0xFFFF0 /* per tag; the last tag of the chain has id 0 (REFE) */

void GsRefTags(uptr chain, uptr address, int size)
{
    uptr data = address;
    u64 *tag = (u64 *)(chain | 0x20000000U);

    if (size > 0) {
        do {
            int chunk = (size > DMA_MAX_BYTES) ? DMA_MAX_BYTES : size;
            int id;
            int qwc;

            size -= chunk;
            id = (size != 0) ? DMA_ID_REF : 0;
            qwc = (chunk + 0xF) / 16;
            *tag = ((u64)(u32)data << 32) | ((u64)id << 28) | (u32)qwc;
            data += chunk;
            tag += 2;
        } while (size > 0);
    }
}

#define VIF_DIRECT 0x50000000 /* VIF code: the next quadwords go to the GIF */

u32 *setLoadImageTagsTexAnim(u32 *tag, u32 *data, u32 x, u32 y, int w, int h, int tbw, u32 tbp)
{
    int qwc = (w * h) / 16;

    tbw = (tbw + 0x3F) / 64;
    tag[0] = DMA_TAG_CNT(6);
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0;
    tag[4] = 0;
    tag[5] = 0;
    tag[6] = 0;
    tag[7] = VIF_DIRECT | 5;
    TexAnim_SetGifTag(tag + 8, GIF_AD, 1, GIF_PACKED, 0, 0, 1, 4);
    TexAnim_setTag((int *)(tag + 12), tbp, tbw, SCE_GS_PSMT8, 0);
    TexAnim_SetTrxReg((int *)(tag + 16), w, h);
    TexAnim_SetTrxPos((int *)(tag + 20), 0, x, y);
    TexAnim_SetTrxDir((int *)(tag + 24), 0);
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    data[3] = (qwc + 1) | VIF_DIRECT;
    TexAnim_SetGifTag(data + 4, 0, 0, GIF_IMAGE, 0, 0, 1, qwc);
    tag[28] = (qwc + 2) | (u32)DMA_TAG_REF(0);
    tag[29] = (u32)(uptr)data & 0x7FFFFFFF;
    tag[30] = 0;
    tag[31] = 0;
    return tag + 32;
}

void GsPackTag(u64 *tag, u32 address, u32 id, u32 qwc)
{
    *tag = ((u64)address << 32) | ((u64)id << 28) | qwc;
}

void GsSetDmaCntTag(int *tag, int qwc) {
    tag[0] = qwc | DMA_TAG_CNT(0);
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0;
}
