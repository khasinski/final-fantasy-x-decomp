/* tu_333 0x2ceff0-0x2d0af0: low; ~op (config/tu_map.tsv) */
/* OEF2 texture and palette transfers, VRAM residency and resource queues. */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/gs_image.h"
#include "ffx/oef2_range.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/platform_cd.h"
#include "ffx/globals.h"
#include "op_vu0.h"
extern u64 g_GsEnvFrameEntry;

extern GsStoreImage g_OpGsStoreImage;
extern GsLoadImage g_OpGsLoadImage;

void op_oef2_tex_clut_init(void)
{
    int i;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++) {
        g_OpOef2CueRing.masks[i] = 0;
        g_OpOef2CueRing.textures[i] = 0;
        g_OpOef2CueRing.palettes[i] = 0;
        g_OpOef2TexClutOvlSet.masks[i] = 0;
    }
    g_OpOef2TexClutOvlSet.limit = 0;
    g_OpOef2CueRing.head = 0;
    g_OpOef2CueRing.count = 0;
}

/* DEBT(TYPE): this unit passes full words. The SDK's s16 prototype adds
 * sign extensions to the strip coordinates in op_oef2_texture_load. */

void op_gs_loadImage(const s16 *operands, u8 *src)
{
    const OpImageTransfer *v = (const OpImageTransfer *)operands;
    u16 dbp;
    u16 w;
    int i;
    u16 lines;

    if (v->width * v->height <= 0x3FFFF) {
        sceGsSetDefLoadImage(&g_OpGsLoadImage, v->base, v->bufferWidth, v->format, v->x, v->y, v->width, v->height);
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceGsExecLoadImage(&g_OpGsLoadImage, src);
        sceGsSyncPath(0, 0);
        return;
    }
    /* Upload large images in strips of 256 lines. */
    dbp = v->base;
    w = v->width;
    lines = 0x100;
    for (i = 0; i < v->height; i += 0x100) {
        sceGsSetDefLoadImage(&g_OpGsLoadImage, (s16)dbp, v->bufferWidth, v->format, v->x, 0, v->width,
                      (s16)lines);
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceGsExecLoadImage(&g_OpGsLoadImage, src);
        src += w << 8;
        sceGsSyncPath(0, 0);
        dbp += w;
    }
}

void op_gs_store(const OpImageTransfer *values, u_long128 *destination)
{
    sceGsSetDefStoreImage(&g_OpGsStoreImage, values->base, values->bufferWidth, values->format, values->x, values->y, values->width, values->height);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceGsExecStoreImage(&g_OpGsStoreImage, destination);
    sceGsSyncPath(0, 0);
    FlushCache(0);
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
    /* The four bytes of GsRegs hold a place in GS memory instead, in units of 16 pixels as in Oef2Texture. */
    u8 bufferWidth;
    u8 pad29;
    u8 x;
    u8 y;
    u32 gsTexClut;
} OpTim2Pic;

typedef struct OpTim2 {
    u8 fileHdr[0xF];
    u8 hasPlacement; /* last reserved byte of the file header: use bufferWidth, x and y of the picture */
    OpTim2Pic pic;
    u8 data[1];
} OpTim2;

extern u8 g_OpTim2PsmTable[];

void op_tim2_upload(OpTim2 *tim2)
{
    GsLoadImage imageLoad __attribute__((aligned(16)));
    GsLoadImage clutLoad __attribute__((aligned(16)));
    OpTim2Pic *pic = &tim2->pic;
    u8 *data;
    int bw;

    if (pic->imageSize != 0) {
        int psm = g_OpTim2PsmTable[pic->imageType];
        int tbp = pic->gsTex0Lo & 0x3FFF;

        tim2->hasPlacement = 0x6F;
        bw = pic->bufferWidth;
        sceGsSetDefLoadImage(&imageLoad, tbp, bw / 4, psm,
                      pic->x << 4, pic->y << 4, pic->width, pic->height);
        data = tim2->data;
        sceGsSyncPath(0, 0);
        FlushCache(0);
        sceGsExecLoadImage(&imageLoad, data);
    }
    if (pic->clutSize != 0) {
        sceGsSetDefLoadImage(&clutLoad, (pic->gsTex0Hi >> 5) & 0x3FFF, 1, g_OpTim2PsmTable[pic->clutType],
                      0, 0, 0x10, (s16)(pic->clutSize / 64));
        sceGsSyncPath(0, 0);
        FlushCache(0);
        sceGsExecLoadImage(&clutLoad, data + pic->imageSize);
    }
}

void *op_spr_alloc(int a);
void op_spr_free(int n);
void op_texflush(void);

/* DEBT(ORDER): empty asm statement that keeps the original statement order */
#define ORD(x) __asm__("" : : "r"(x))

/* Each 16x16 palette reuses the template BITBLTBUF and IMAGE tag. */
typedef struct OpClutTransfer {
    OpChain10 count;
    struct { u64 tag, registers; } gif;
    union {
        u_long128 quad;
        struct {
            u32 source;
            u16 destination;
        } bitblt;
    } buffer;
    Qword image;
    OpChain10 reference;
} OpClutTransfer;

void op_clut_dma_upload(u8 *palettes, int paletteCount, int tbp_, int flushTextures)
{
    int n = paletteCount;
    u16 tbp = tbp_;
    /* DEBT(PADDING): the original frame has 0xC0 unused bytes, the size of the two requests of op_tim2_upload */
    GsLoadImage unusedImageLoad __attribute__((aligned(16)));
    GsLoadImage unusedClutLoad __attribute__((aligned(16)));
    Qword *buf;
    OpClutTransfer *p;
    u32 word;
    int i;

    if (n < 0x11) {
        buf = op_spr_alloc(0x800);
        sceGsSetDefLoadImage(buf, (s16)tbp, 1, 0, 0, 0, 0x10, 0x10);
        p = (OpClutTransfer *)&buf[16];
        /* DEBT(ORDER): Keep p live here to preserve the original instruction order. */
        __asm__("" : "+r"(p));
        word = 0x30000005;
        p->count.tag = word;
        word = 0x80000000;
        word = (u32)(uptr)buf - word;
        p->count.next = (void *)(uptr)word;
        p = (OpClutTransfer *)&buf[17];
        /* DEBT(ORDER): Keep p live here to preserve the original instruction order. */
        __asm__("");
        sceGsSyncPath(0, 0);
        for (i = 0; i < n; i++) {
            u_long128 q;

            MMI_SQ_ZERO(0, p);
            word = 0x10000003;
            p->count.tag = word;
            q = buf[1].ul128;
            p->gif.tag = 0x1000000000008001ULL;
            p->buffer.quad = q;
            p->gif.registers = 0xE;
            p->buffer.bitblt.destination = tbp;
            p->image.ul128 = buf[5].ul128;
            MMI_SQ_ZERO(0x40, p);
            word = 0x30000040;
            p->reference.tag = word;
            ORD(p);
            p->reference.next = palettes;
            ORD(p);
            tbp += 4;
            palettes += 0x400;
            p++;
        }
        MMI_SQ_ZERO(0, p);
        p->count.tag = 0x70000000;
    wait: /* the original reads the address again in every round; gcc moves it out of a real loop */
        if (GIF_CHCR & 0x100) {
            goto wait; /* DEBT(GOTO): any while or do loop is 8 instructions off */
        }
        OP_GIF_DMA_KICK(buf);
        if (flushTextures != 0) {
            sceGsSyncPath(0, 0);
            op_texflush();
        }
        op_spr_free(0x800);
    }
}
#undef ORD


extern char g_OpOef2TextureLoadErrMsg[];
extern char g_OpTexcuevDumpLabel[];
extern char g_OpTexcuevDumpLabel10[];
extern char g_OpTexcuevDumpLabel110[];
extern char g_OpTexcuevDumpLabel150[];
extern char g_OpAllRegDumpLabel[];
void op_texflush(void);
void func_002EA328(int) __attribute__((noreturn));

void op_oef2_texture_load(Oef2Texture *tex, int flushTextures)
{
    u_long128 load[6];
    /* the declaration order of these locals (and of src/dbp below) decides register and spill-slot numbering */
    int x;
    int y;
    int h;
    u16 tbp;
    int bw;
    int w;

    if (tex->data == 0) {
        /* debug register dump to the scratchpad (one instruction per macro) */
        u32 *dump = (u32 *)0x70003F00;
        MIPS_DUMP_GPRS(dump);
        DebugPrintf(g_OpOef2TextureLoadErrMsg);
        op_dump_words_32(&g_OpOef2TexClutOvlSet, g_OpTexcuevDumpLabel);
        op_dump_words_256(g_OpOef2TexClutOvlSet.masks, g_OpTexcuevDumpLabel10);
        op_dump_words_64(g_OpOef2TexClutOvlSet.kinds, g_OpTexcuevDumpLabel110);
        op_dump_words_256(g_OpOef2TexClutOvlSet.resources, g_OpTexcuevDumpLabel150);
        op_dump_words_128(dump, g_OpAllRegDumpLabel);
        func_002EA328(1);
    }
    w = tex->width;
    h = tex->height;
    tbp = tex->header.halfwords[0] & 0x3FFF;
    bw = tex->bufferWidth << 4;
    x = tex->x;
    y = tex->y;
    if (w * h <= 0x3FFFF) {
        EE_PROTO(int (*)(void *, int, int, int, int, int, int, int), sceGsSetDefLoadImage)(load, tbp, bw / 64, tex->format, x << 4, y << 4, (s16)w, (s16)h);
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceGsExecLoadImage(load, DISC_PTR(u8, tex->data));
    } else {
        u8 *src;
        u16 dbp;
        u16 rowWidth;
        int i;
        int next;
        int lines;

        dbp = tbp;
        src = DISC_PTR(u8, tex->data);
        rowWidth = w;

        for (i = 0; i < h; i = next) {
            next = i + 0x100;
            lines = h - i;
            if (h >= next) {
                lines = 0x100;
            }
            sceGsSetDefLoadImage(load, (s16)dbp, bw / 64, tex->format, (u32)(x << 20) >> 16, 0, (s16)w, (s16)lines);
            FlushCache(0);
            sceGsSyncPath(0, 0);
            sceGsExecLoadImage(load, src);
            src += rowWidth << 8;
            sceGsSyncPath(0, 0);
            dbp += rowWidth;
        }
    }
    if (flushTextures != 0) {
        sceGsSyncPath(0, 0);
        op_texflush();
    }
}


extern char g_OpOef2ClutLoadErrMsg[];
void op_oef2_clut_load(Oef2Clut *clut, int flushTextures)
{
    if (clut->data == 0) {
        DebugPrintf(g_OpOef2ClutLoadErrMsg);
        func_002EA328(1);
    }
    op_clut_dma_upload(DISC_PTR(u8, clut->data), clut->paletteCount, clut->address, flushTextures);
}

int op_oef2_tex_pos_replace(Oef2Texture *tex, int value)
{
    u32 word;
    int previous;
    word = tex->header.word;
    previous = tex->header.halfwords[0] & 0x3FFF;
    tex->relocated = 1;
    tex->header.word = (word & 0xFFFFC000) | (value & 0x3FFF);
    return previous;
}

int op_oef2_tex_pos_set(Oef2Texture *tex, int value)
{
    int v = (value & 0x3FFF) + (tex->header.halfwords[0] & 0xFC);

    tex->relocated = 1;
    tex->header.word = (tex->header.word & 0xFFFFC000) | v;
    return v;
}

u16 op_oef2_clut_change(Oef2Clut *clut, s32 address)
{
    u16 previous = clut->address;
    clut->address = address & 0x3FFF;
    clut->relocated = 1;
    return previous;
}

s32 op_oef2_clut_change_monster(Oef2Clut *clut, s32 address)
{
    u16 newAddress = (address & 0x3FFF) + (clut->address & 0x3C);

    clut->address = newAddress;
    clut->relocated = 1;
    return newAddress;
}

/* Texel (a, b) of the texture as the texture coordinates (s, t, 1, 0). TW and TH in tex0 are the logarithms of the size. */
u_long128 op_tex0_texel_to_stq(u64 tex0, int a, int b);

#if VU0_ASM
INCLUDE_HASM("game/op/op_2CEFF0", op_tex0_texel_to_stq);
#else
extern u32 g_OpTexSizeTable[];

/* value / size without the whole part, cut to 1/4096. The EE divides 32-bit values: value has 16 bits. */
static inline float opTexelRatio(int value, s32 size)
{
    s32 rest = (s32)((u32)value << 16) % (s32)((u32)size << 16);

    return (float)((rest >> 4) / size) / 4096.0f;
}

u_long128 op_tex0_texel_to_stq(u64 tex0, int a, int b)
{
    float st[4];
    u_long128 packed;

    st[0] = opTexelRatio(a, (s32)g_OpTexSizeTable[tex0 >> 26 & 0xF]);
    st[1] = opTexelRatio(b, (s32)g_OpTexSizeTable[tex0 >> 30 & 0xF]);
    st[2] = 1.0f;
    st[3] = 0.0f;
    __builtin_memcpy(&packed, st, sizeof(packed));
    return packed;
}
#endif

/* Draws a texture into another frame buffer, then restores the frame settings of g_GsEnvInitPacket. */
typedef struct OpTexDrawPacket {
    OpChain10 dma;
    struct { u64 tag, registers; } gif;
    GsAdPacket frame;
    GsAdPacket scissor;
    GsAdPacket test;
    GsAdPacket tex1;
    GsAdPacket clamp;
    struct {
        u8 low;
        u8 pad1[3];
        u8 high;
        u8 pad5[3];
        u64 reg;
    } alpha;
    GsAdPacket tex0;
    u_long128 st0;
    u_long128 rgba;
    struct { s32 x, y; u64 z; } xyz0;
    u_long128 st1;
    struct { s32 x, y; u64 z; } xyz1;
    struct { u64 tag, registers; } restoreGif;
    u_long128 restore[4];
} OpTexDrawPacket;

/* base is the destination in GS blocks, (texelX, texelY) the first texel. Returns the end of the packet. */
u8 *op_tex_draw_to_frame_packet(u8 *pkt, Oef2Texture *tex, int base, int test, int prio, int texelX, int texelY, int color,
                                u8 alphaLow, u8 alphaHigh)
{
    OpTexDrawPacket *p = (OpTexDrawPacket *)pkt;
    GsEnvPacket *env = &g_GsEnvInitPacket;
    u32 bw = tex->bufferWidth;
    /* DEBT(REG): Preserve the height across GS packet setup. */
    register u32 bh __asm__("$22") = tex->b0B;
    int w = bw << 4;
    int h = bh << 4;
    int x = env->xyoffset.words[0];
    int y = env->xyoffset.words[1];
    u_long128 stq;

    test = (u16)test;
    stq = op_tex0_texel_to_stq(tex->header.tex0, texelX, texelY);
    p->gif.tag = 0xC02B400000000001;
    p->gif.registers = 0x42412EEEEEEE;
    p->frame.data = (u64)(base / 32) | ((u64)(w / 64) << 16);
    p->frame.reg = 0x4C;
    p->scissor.data = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    p->scissor.reg = 0x40;
    p->test.data = test;
    p->test.reg = 0x47;
    p->tex1.data = 1;
    p->tex1.reg = 0x14;
    p->clamp.data = 0;
    p->clamp.reg = 8;
    p->alpha.low = alphaLow;
    p->alpha.high = alphaHigh;
    p->alpha.reg = 0x42;
    p->st0 = stq;
    {
        /* DEBT(REG): Read TEX0 through v0. A plain u64, not the union member: that load would conflict with the quadword stores. */
        register u64 tex0 __asm__("$2") = *(u64 *)tex;

        p->tex0.reg = 6;
        p->tex0.data = tex0;
    }
    {
        /* DEBT(REG): Expand the color in v0 before packing it. */
        register int ci __asm__("$2") = color;

        MMI_EXPAND_U8X4_SQ(p, 0xA0, ci);
    }
    p->xyz0.x = x;
    p->xyz0.y = y;
    p->xyz0.z = 0xFFFFFFFE;
    OP_STORE_ST_PLUS_ONE((u8 *)p, stq);
    p->xyz1.x = x + (bw << 8);
    p->xyz1.y = y + (bh << 8);
    p->xyz1.z = 0xFFFFFFFE;
    p->restoreGif.tag = 0x4000000000008001;
    p->restoreGif.registers = 0xEEEE;
    p->restore[0] = gsEnvQuad(&env->frame);
    p->restore[1] = gsEnvQuad(&env->scissor);
    p->restore[2] = gsEnvQuad(&env->test);
    p->restore[3] = gsEnvQuad(&env->tex1);
    op_packet_add_wot(&p->dma, 0x13, prio, 0);
    return (u8 *)(p + 1);
}


void op_packet_add_ot_main(void *pkt, int qwc, int prio, int unused);

/* One image upload: the transfer registers inline, the pixels by reference. */
typedef struct OpTim2Upload {
    /* 0x00 */ u32 dmaTag;
    /* 0x04 */ u32 dmaPad[3];
    /* 0x10 */ GsLoadImage image;
    /* 0x70 */ u32 sourceTag;
    /* 0x74 */ u32 sourceAddress;
    /* 0x78 */ u32 sourcePad[2];
} OpTim2Upload;

void *op_tim2_upload_packet(u8 *pkt, int prio, OpTim2 *tim2, s16 tbp, s16 cbp)
{
    OpTim2Pic *pic = &tim2->pic;
    OpTim2Upload *cur = (OpTim2Upload *)pkt;
    u8 *data;
    u8 *clut;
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
        u32 imgSize = pic->imageSize;
        clut = data + imgSize;
    }
    if (pic->clutSize != 0) {
        u32 tag;

        sceGsSetDefLoadImage(&cur->image, cbp, 1, 0, 0, 0, 16, 16);
        tag = (*(u32 *)&cur->image.giftag2 & 0x7FFF) | 0x30000000; /* NLOOP of the image tag, id ref */
        MMI_SQ_ZERO(0x70, cur); /* sourceTag */
        cur->sourceTag = tag;
        cur->sourceAddress = (u32)(uptr)clut;
        cur++;
    }
    if (tim2->hasPlacement != 0) {
        x = pic->x << 4;
        y = pic->y << 4;
        bw = pic->bufferWidth << 4;
        w = (u16)pic->width;
        h = (u16)pic->height;
    } else {
        x = 0;
        y = 0;
        w = (u16)pic->width;
        h = (u16)pic->height;
        bw = w;
    }
    cur->dmaTag = 0x10000006;
    sceGsSetDefLoadImage(&cur->image, tbp, bw / 64, g_OpTim2PsmTable[pic->imageType], x, y, (s16)w, (s16)h);
    {
        u32 tag = (*(u32 *)&cur->image.giftag2 & 0x7FFF) | 0x30000000;
        MMI_SQ_ZERO(0x70, cur); /* sourceTag */
        cur->sourceAddress = (u32)(uptr)data;
        cur->sourceTag = tag;
    }
    op_packet_add_ot_main(pkt, 1, prio, 0);
    cur++;
    MMI_SQ_ZERO(0, pkt);
    ((OpTim2Upload *)pkt)->dmaTag = 0x10000006;
    op_packet_add_ot_main(cur, 1, prio, 0);
    return &cur->image;
}

extern u8 g_OpPsmBlockSizeTable[];

int op_oef2_tex_clut_ovl_add(void *resource, int mask, int kind)
{
    Oef2ResidentSet *slots = &g_OpOef2TexClutOvlSet;
    int tbp0, x0, y0, bw0, w0, h0, psm0;
    int x0_end, y0_end, tbp0_end;
    int i;
    int dst;
    int found;

    if (kind == OEF2_TEXTURE) {
        Oef2Texture *added = resource;
        x0 = added->x << 4;
        y0 = added->y << 4;
        bw0 = added->bufferWidth << 4;
        w0 = added->width - 1;
        h0 = added->height - 1;
        psm0 = added->format;
        tbp0 = added->header.word & 0x3FFF;
    } else {
        Oef2Clut *added = resource;
        psm0 = added->format;
        x0 = 0;
        y0 = 0;
        tbp0 = added->address;
        bw0 = 16;
        w0 = 15;
        h0 = 15;
    }

    x0_end = x0 + w0;
    y0_end = y0 + h0;
    tbp0_end = tbp0 + ((bw0 * h0 * g_OpPsmBlockSizeTable[psm0]) / 4096) - 1;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++) {
        if (slots->masks[i] & mask) {
            int tbp1, x1, y1, bw1, w1, h1, psm1;
            int tbp1_end;

            if (slots->kinds[i] == OEF2_TEXTURE) {
                Oef2Texture *present = slots->resources[i];
                tbp1 = present->header.word & 0x3FFF;
                x1 = present->x << 4;
                y1 = present->y << 4;
                bw1 = present->bufferWidth << 4;
                w1 = present->width - 1;
                h1 = present->height - 1;
                psm1 = present->format;
            } else {
                Oef2Clut *present = slots->resources[i];
                x1 = 0;
                y1 = 0;
                bw1 = 16;
                w1 = 15;
                psm1 = present->format;
                h1 = 15;
                tbp1 = present->address;
            }

            tbp1_end = tbp1 + ((bw1 * h1 * g_OpPsmBlockSizeTable[psm1]) / 4096) - 1;
            if ((tbp1 >= tbp0 && tbp0_end >= tbp1) || (tbp1 < tbp0 && tbp1_end >= tbp0)) {
                if (tbp0 == tbp1 && bw0 == bw1) {
                    if (x1 >= x0 ? (x0_end < x1) : (x1 + w1 < x0)) {
                        continue;
                    }
                    if (y1 >= y0 ? (y0_end < y1) : (y1 + h1 < y0)) {
                        continue;
                    }
                }
                slots->masks[i] = 0;
            }
        }
    }

    found = 0;
    dst = 0;
    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++) {
        if (slots->masks[i] != 0) {
            slots->masks[dst] = slots->masks[i];
            slots->kinds[dst] = slots->kinds[i];
            slots->resources[dst] = slots->resources[i];
            dst++;
            if (slots->resources[i] == resource) {
                found++;
            }
        }
    }

    for (i = dst; i < OEF2_QUEUE_CAPACITY; i++) {
        slots->masks[i] = 0;
        slots->kinds[i] = 0;
        slots->resources[i] = 0;
    }

    if (found != 0) {
        return -1;
    }
    if (dst >= OEF2_QUEUE_CAPACITY) {
        return -1;
    }

    slots->masks[dst] = mask;
    slots->kinds[dst] = kind;
    slots->resources[dst] = resource;
    slots->limit = dst + 1;
    return dst;
}

int op_oef2_tex_cue(Oef2Texture *tex, int mask)
{
    Oef2UploadQueue *queue;
    u16 count;
    int slot;
    u32 tbp;

    if (tex == 0) {
        return -1;
    }
    if (tex->data == 0) {
        return -1;
    }
    tbp = tex->header.word & 0x3FFF;
    if ((tbp < 0x3800 || tbp >= 0x3C00) && g_OpTexVdispLoadTrigger != 0) {
        if (op_oef2_tex_clut_ovl_add(tex, mask, OEF2_TEXTURE) < 0) {
            return -1;
        }
    } else {
        queue = &g_OpOef2CueRing;
        count = queue->count;
        if (count >= OEF2_QUEUE_CAPACITY) {
            return -1;
        }
        queue->count = count + 1;
        slot = (queue->head + count) & (OEF2_QUEUE_CAPACITY - 1);
        queue->textures[slot] = tex;
        queue->palettes[slot] = 0;
        queue->masks[slot] = mask;
    }
    return 0;
}

int op_oef2_clut_cue(Oef2Clut *clut, int mask)
{
    Oef2UploadQueue *queue;
    u16 count;
    int slot;

    if (clut == 0) {
        return -1;
    }
    if (clut->data == 0) {
        return -1;
    }
    if ((u16)(clut->address - 0x3800) >= 0x400 && g_OpTexVdispLoadTrigger != 0) {
        if (op_oef2_tex_clut_ovl_add(clut, mask, OEF2_CLUT) < 0) {
            return -1;
        }
    } else {
        queue = &g_OpOef2CueRing;
        count = queue->count;
        if (count >= OEF2_QUEUE_CAPACITY) {
            return -1;
        }
        queue->count = count + 1;
        slot = (queue->head + count) & (OEF2_QUEUE_CAPACITY - 1);
        queue->textures[slot] = 0;
        queue->palettes[slot] = clut;
        queue->masks[slot] = mask;
    }
    return 0;
}

int op_oef2_tex_clut_cue_multi(Oef2Hdr *resource, u16 start, u16 end, int mask)
{
    u16 textureEnd;
    u16 clutEnd;
    int i;

    if (resource->cnt[2] == 0 && resource->cnt[3] == 0) {
        return 0;
    }
    textureEnd = end + 1;
    clutEnd = end + 1;
    if (textureEnd >= resource->cnt[2]) {
        textureEnd = resource->cnt[2];
    }
    if (clutEnd >= resource->cnt[3]) {
        clutEnd = resource->cnt[3];
    }
    for (i = start; i < textureEnd; i++) {
        op_oef2_tex_cue(op_oef2_a_get(resource, OEF2_TABLE_TEXTURES, i), mask);
    }
    for (i = start; i < clutEnd; i++) {
        op_oef2_clut_cue(op_oef2_a_get(resource, OEF2_TABLE_CLUTS, i), mask);
    }
    NO_RESULT;
}

void op_oef2_tex_clut_cue_loop(void)
{
    Oef2UploadQueue *queue = &g_OpOef2CueRing;
    u16 head;
    u16 i;
    int total;

    if (queue->count != 0) {
        total = 0;
        head = queue->head;
        for (i = 0; i < queue->count;) {
            u16 slot = (head + i) % OEF2_QUEUE_CAPACITY;
            Oef2Texture *tex = queue->textures[slot];
            Oef2Clut *clut;

            if (tex != 0) {
                op_oef2_texture_load(tex, 1);
                queue->textures[slot] = 0;
                queue->masks[slot] = 0;
                total += tex->size;
            }
            clut = queue->palettes[slot];
            if (clut != 0) {
                op_oef2_clut_load(clut, 1);
                queue->palettes[slot] = 0;
                queue->masks[slot] = 0;
                total += clut->size16 * 16;
            }
            i++;
            if (total > 0xFFFFF) {
                break;
            }
        }
        queue->count -= i;
        queue->head = (head + i) % OEF2_QUEUE_CAPACITY;
    }
}

int op_oef2_tex_clut_cue_check(int mask)
{
    Oef2UploadQueue *queue = &g_OpOef2CueRing;
    u16 count = queue->count;
    u16 head = queue->head;
    u16 i;

    for (i = 0; i < count; i++) {
        if (queue->masks[(u16)((head + i) % OEF2_QUEUE_CAPACITY)] & mask) {
            return -1;
        }
    }
    return 0;
}

void op_oef2_tex_clut_cue_trans(int unusedMask)
{
    Oef2UploadQueue *queue = &g_OpOef2CueRing;
    int i;
    Oef2Clut **clutSlot = queue->palettes;
    Oef2Texture **texSlot = queue->textures;
    u32 *maskSlot = queue->masks;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++, texSlot++, clutSlot++, maskSlot++) {
        Oef2Texture *tex = *texSlot;
        Oef2Clut *clut = *clutSlot;

        if (tex != 0) {
            op_oef2_texture_load(tex, 1);
        }
        if (clut != 0) {
            op_oef2_clut_load(clut, 1);
        }
        *texSlot = 0;
        *clutSlot = 0;
        *maskSlot = 0;
    }
    queue->head = 0;
    queue->count = 0;
}

void op_oef2_tex_clut_ovl_trans(u32 mask)
{
    if (g_OpTexVdispLoadTrigger != 0) {
        Oef2ResidentSet *slots = &g_OpOef2TexClutOvlSet;
        int i;

        if (slots->limit != 0) {
            for (i = 0; i < slots->limit; i++) {
                if (slots->masks[i] & mask) {
                    if (slots->kinds[i] == OEF2_TEXTURE) {
                        op_oef2_texture_load(slots->resources[i], 1);
                    } else {
                        op_oef2_clut_load(slots->resources[i], 1);
                    }
                }
            }
        }
    }
}

void op_oef2_tex_clut_ovl_clear(u32 mask)
{
    Oef2ResidentSet *slots = &g_OpOef2TexClutOvlSet;
    int last = -1;
    int i;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++) {
        if (slots->masks[i] != 0) {
            if (slots->masks[i] & mask) {
                slots->masks[i] = 0;
            } else {
                last = i;
            }
        }
    }
    slots->limit = last + 1;
}

extern u8 g_OpFrameTexFullSize;




void op_oef2_tex0_get(Oef2Hdr *resource, s16 id, Oef2TextureCopy *out)
{
    int tbp;

    if (id >= 0) {
        u_long128 *texture = op_oef2_a_get(resource, OEF2_TABLE_TEXTURES, id);
        out->quadwords[0] = texture[0];
        out->quadwords[1] = texture[1];
        return;
    }
    if (g_OpFrameTexFullSize != 0) {
        if (id == -0x8000) {
            out->packed.tex0 = 0x264A21A00;
            out->texture.format = 10;
        } else {
            tbp = g_GsEnvFrameEntry & 0x1FF;
            if (!(id & 1)) {
                tbp <<= 5;
            } else if (tbp != 0) {
                tbp = 0;
            } else {
                tbp = 0xD00;
            }
            out->packed.tex0 = (0x24120000 | tbp) | 0x240000000;
            out->texture.format = 1;
        }
        out->packed.origin = 0x20200000;
        out->packed.dimensions = 0x2000200;
        out->texture.size = 0;
        out->texture.data = 0;
        out->texture.pad19[0] = 0;
    } else {
        if (id == -0x8000) {
            tbp = 0x1A00;
        } else {
            tbp = g_GsEnvFrameEntry & 0x1FF;
            if (!(id & 1)) {
                tbp <<= 5;
            } else if (tbp != 0) {
                tbp = 0;
            } else {
                tbp = 0xD00;
            }
        }
        out->packed.tex0 = (0x24020000 | tbp) | 0x1C0000000;
        out->packed.origin = 0x8200000;
        out->packed.dimensions = 0x800200;
        out->texture.size = 0;
        out->texture.data = 0;
        out->texture.format = 0;
        out->texture.pad19[0] = 0;
    }
}


void op_texinfo_copy(u_long128 *dst, u_long128 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
}

void op_clutinfo_copy(u_long128 *dst, u_long128 *src)
{
    dst[0] = src[0];
}

void op_et_battle_tex_load(void *buf) {
}

extern u8 g_OpEtTexOef2[];

void op_et_tex_load(void) {
    Oef2Hdr *base;
    int i;

    if (g_OpSysFlags.b[3] != 0) {
        base = (Oef2Hdr *)g_OpEtTexOef2;
        op_oef2_set2(base);
        for (i = 0; i < 6; i++) {
            op_oef2_texture_load(op_oef2_a_get(base, OEF2_TABLE_TEXTURES, i), 1);
            op_oef2_clut_load(op_oef2_a_get(base, OEF2_TABLE_CLUTS, i), 1);
        }
    }
}

void op_tex_vdisp_load_triger(u8 on) {
    g_OpTexVdispLoadTrigger = on;
}

extern u8 g_OpEtTexLoadTrigger;

void op_tex_pool_load(void)
{
    int i;
    int j;

    if (g_OpEtTexLoadTrigger != 0) {
        HandlePool *pool = &g_OpusHandlePool;

        for (i = 0; i < 8; i++) {
            if (pool->textureMask.used[i] != 0) {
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

void op_gs1_transfer_flush(void)
{
    op_gs1_transfer();
    op_oef2_tex_clut_cue_trans(0xFFFF);
}
