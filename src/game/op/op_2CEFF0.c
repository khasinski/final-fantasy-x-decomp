/* tu_333 0x2ceff0-0x2d0af0: low; ~op (config/tu_map.tsv) */
/* OEF2 texture and palette transfers, VRAM residency and resource queues. */
#define op_et_tex_load _hdr_op_et_tex_load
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
extern u64 g_GsEnvFrameEntry;
#undef op_et_tex_load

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
int sceGsSetDefLoadImage(void *buf, int tbp, int bw, int psm, int x, int y, int w, int h);
int sceGsExecLoadImage(void *packet, void *src);

void op_gs_loadImage(const OpImageTransfer *v, u8 *src)
{
    u16 dbp;
    u16 w;
    int i;
    const OpImageTransfer *strip;
    u32 lines;

    strip = v; /* DEBT(FAKE): a second pointer keeps the size check's loads out of the strip loop */
    if (v->width * v->height <= 0x3FFFF) {
        sceGsSetDefLoadImage(&g_OpGsLoadImage, v->base, v->bufferWidth, v->format, v->x, v->y, v->width, v->height);
        FlushCache(0);
        func_002DA610(0, 0);
        sceGsExecLoadImage(&g_OpGsLoadImage, src);
        func_002DA610(0, 0);
        return;
    }
    /* Upload large images in strips of 256 lines. */
    dbp = strip->base;
    w = strip->width;
    lines = 0x100;
    for (i = 0; i < strip->height; i += 0x100) {
        sceGsSetDefLoadImage(&g_OpGsLoadImage, (s16)dbp, strip->bufferWidth, strip->format, strip->x, 0, strip->width,
                      (lines << 16) >> 16); /* DEBT(FAKE): the two shifts reproduce the hoisted lui/srl pair */
        FlushCache(0);
        func_002DA610(0, 0);
        sceGsExecLoadImage(&g_OpGsLoadImage, src);
        src += w << 8;
        func_002DA610(0, 0);
        dbp += w;
    }
}

void op_gs_store(const OpImageTransfer *values, u_long128 *destination)
{
    sceGsSetDefStoreImage(&g_OpGsStoreImage, values->base, values->bufferWidth, values->format, values->x, values->y, values->width, values->height);
    func_002DA610(0, 0);
    FlushCache(0);
    sceGsExecStoreImage(&g_OpGsStoreImage, destination);
    func_002DA610(0, 0);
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

extern u8 g_OpTim2PsmTable[];

void op_tim2_upload(OpTim2 *tim2)
{
    GsLoadImage li1 __attribute__((aligned(16)));
    GsLoadImage li2 __attribute__((aligned(16)));
    OpTim2Pic *pic = &tim2->pic;
    u8 *data;
    int bw;

    if (pic->imageSize != 0) {
        int psm = g_OpTim2PsmTable[pic->imageType];
        int tbp = pic->gsTex0Lo & 0x3FFF;

        tim2->bF = 0x6F;
        bw = pic->b28;
        sceGsSetDefLoadImage(&li1, tbp, bw / 4, psm,
                      pic->b2A << 4, pic->b2B << 4, pic->width, pic->height);
        data = tim2->data;
        func_002DA610(0, 0);
        FlushCache(0);
        sceGsExecLoadImage(&li1, data);
    }
    if (pic->clutSize != 0) {
        sceGsSetDefLoadImage(&li2, (pic->gsTex0Hi >> 5) & 0x3FFF, 1, g_OpTim2PsmTable[pic->clutType],
                      0, 0, 0x10, (s16)(pic->clutSize / 64));
        func_002DA610(0, 0);
        FlushCache(0);
        sceGsExecLoadImage(&li2, data + pic->imageSize);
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

/* INLINE_ASM: Kick GIF DMA channel 2 in chain mode from uncached buffer `buf + 0x100`.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): dead `li $3, 4` (unused channel-2 mask) emitted
 * verbatim in op_2CEFF0 and op_2B1E08 — impossible from C at -O2 — plus fixed
 * $5=(buf + 0x80000100), $2=0x10008000 base with 0x2020/0x2030/0x2000 offsets, and $4=0x105.
 * Consumes: buf (u8 *, DMA buffer base).
 * Produces: writes D2_QWC=0, D2_TADR=(buf + 0x80000100), D2_CHCR=0x105. */
#define OP_GIF_DMA_KICK(buf) \
    __asm__ volatile( \
        "lui   $5, 0x8000\n\t" \
        "ori   $5, $5, 0x100\n\t" \
        "addu  $5, %0, $5\n\t" \
        "lui   $2, 0x1000\n\t" \
        "ori   $2, $2, 0x8000\n\t" \
        "li    $3, 4\n\t" \
        "li    $4, 0x105\n\t" \
        "sw    $0, 0x2020($2)\n\t" \
        "sw    $5, 0x2030($2)\n\t" \
        "sw    $4, 0x2000($2)" \
        : \
        : "r"(buf) \
        : "$2", "$3", "$4", "$5", "memory")

void op_clut_dma_upload(u8 *addr, int n_, int tbp_, int flag)
{
    int n = n_;
    u16 tbp = tbp_;
    u_long128 unused[12];
    Qword *buf;
    OpClutTransfer *p;
    u32 k;

    if (n < 0x11) {
        buf = op_spr_alloc(0x800);
        {
            int a1 = (s16)tbp;
            sceGsSetDefLoadImage(buf, a1, 1, 0, 0, 0, 0x10, 0x10);
        }
        p = (OpClutTransfer *)&buf[16];
        /* DEBT(ORDER): Keep p live here to preserve the original instruction order. */
        __asm__("" : "+r"(p));
        k = 0x30000005;
        p->count.tag = k;
        k = 0x80000000;
        k = (u32)(uptr)buf - k;
        p->count.next = (void *)(uptr)k;
        p = (OpClutTransfer *)&buf[17];
        /* DEBT(ORDER): Keep p live here to preserve the original instruction order. */
        __asm__("");
        func_002DA610(0, 0);
        {
            int i;
            if (n > 0) {
                i = n;
                do {
                    u_long128 q;
                    MMI_SQ_ZERO(0, p);
                    k = 0x10000003;
                    p->count.tag = k;
                    q = buf[1].ul128;
                    p->gif.tag = 0x1000000000008001ULL;
                    p->buffer.quad = q;
                    p->gif.registers = 0xE;
                    p->buffer.bitblt.destination = tbp;
                    q = buf[5].ul128;
                    p->image.ul128 = q;
                    MMI_SQ_ZERO(0x40, p);
                    k = 0x30000040;
                    p->reference.tag = k;
                    ORD(p);
                    p->reference.next = addr;
                    ORD(p);
                    tbp += 4;
                    addr += 0x400;
                    p++;
                } while (--i != 0);
            }
        }
        MMI_SQ_ZERO(0, p);
        k = 0x70000000;
        p->count.tag = k;
        {
            volatile u32 *r; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
            u32 v;
        wait:
            r = (volatile u32 *)0x1000A000; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
            v = *r;
            v &= 0x100;
            __asm__ volatile("nop");
            if (v != 0) {
                goto wait; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        OP_GIF_DMA_KICK(buf);
        if (flag != 0) {
            func_002DA610(0, 0);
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

void op_oef2_texture_load(Oef2Texture *t, int flag)
{
    u_long128 li[6];
    /* the declaration order of these locals (and of src/dbp below) decides register and spill-slot numbering */
    int x;
    int y;
    int h;
    u16 tbp;
    int bw;
    int w;

    if (t->data == 0) {
        /* debug register dump to the scratchpad (one instruction per macro) */
        u32 *dump = (u32 *)0x70003F00;
        __asm__ volatile("sw       $0, 0x0(%0)\n"
                         "sw       $2, 0x8(%0)\n"
                         "sw       $3, 0xC(%0)\n"
                         "sw       $4, 0x10(%0)\n"
                         "sw       $5, 0x14(%0)\n"
                         "sw       $6, 0x18(%0)\n"
                         "sw       $7, 0x1C(%0)\n"
                         "sw       $8, 0x20(%0)\n"
                         "sw       $9, 0x24(%0)\n"
                         "sw       $10, 0x28(%0)\n"
                         "sw       $11, 0x2C(%0)\n"
                         "sw       $12, 0x30(%0)\n"
                         "sw       $13, 0x34(%0)\n"
                         "sw       $14, 0x38(%0)\n"
                         "sw       $15, 0x3C(%0)\n"
                         "sw       $16, 0x40(%0)\n"
                         "sw       $17, 0x44(%0)\n"
                         "sw       $18, 0x48(%0)\n"
                         "sw       $19, 0x4C(%0)\n"
                         "sw       $20, 0x50(%0)\n"
                         "sw       $21, 0x54(%0)\n"
                         "sw       $22, 0x58(%0)\n"
                         "sw       $23, 0x5C(%0)\n"
                         "sw       $24, 0x60(%0)\n"
                         "sw       $25, 0x64(%0)\n"
                         "sw       $26, 0x68(%0)\n"
                         "sw       $27, 0x6C(%0)\n"
                         "sw       $28, 0x70(%0)\n"
                         "sw       $29, 0x74(%0)\n"
                         "sw       $30, 0x78(%0)\n"
                         "sw       $31, 0x7C(%0)\n"
                         "nop\n"
                         "nop\n"
                         "nop"
                         :
                         : "r"(dump)
                         : "memory");
        DebugPrintf(g_OpOef2TextureLoadErrMsg);
        op_dump_words_32(&g_OpOef2TexClutOvlSet, g_OpTexcuevDumpLabel);
        op_dump_words_256(g_OpOef2TexClutOvlSet.masks, g_OpTexcuevDumpLabel10);
        op_dump_words_64(g_OpOef2TexClutOvlSet.kinds, g_OpTexcuevDumpLabel110);
        op_dump_words_256(g_OpOef2TexClutOvlSet.resources, g_OpTexcuevDumpLabel150);
        op_dump_words_128(dump, g_OpAllRegDumpLabel);
        func_002EA328(1);
    }
    w = t->width;
    h = t->height;
    tbp = t->header.halfwords[0] & 0x3FFF;
    bw = t->bufferWidth << 4;
    x = t->x;
    y = t->y;
    if (w * h <= 0x3FFFF) {
        sceGsSetDefLoadImage(li, tbp, bw / 64, t->format, x << 4, y << 4, (s16)w, (s16)h);
        FlushCache(0);
        func_002DA610(0, 0);
        sceGsExecLoadImage(li, DISC_PTR(u8, t->data));
    } else {
        u8 *src;
        u16 dbp;
        u16 ww;
        int i;
        int next;
        int lines;

        dbp = tbp;
        src = DISC_PTR(u8, t->data);
        ww = w;

        for (i = 0; i < h; i = next) {
            next = i + 0x100;
            lines = h - i;
            if (h >= next) {
                lines = 0x100;
            }
            sceGsSetDefLoadImage(li, (s16)dbp, bw / 64, t->format, (u32)(x << 20) >> 16, 0, (s16)w, (s16)lines);
            FlushCache(0);
            func_002DA610(0, 0);
            sceGsExecLoadImage(li, src);
            src += ww << 8;
            func_002DA610(0, 0);
            dbp += ww;
        }
    }
    if (flag != 0) {
        func_002DA610(0, 0);
        op_texflush();
    }
}


extern char g_OpOef2ClutLoadErrMsg[];
void op_oef2_clut_load(Oef2Clut *p, int a)
{
    if (p->data == 0) {
        DebugPrintf(g_OpOef2ClutLoadErrMsg);
        func_002EA328(1);
    }
    op_clut_dma_upload(DISC_PTR(u8, p->data), p->paletteCount, p->address, a);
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

u16 op_oef2_clut_change(Oef2Clut *clut, s32 value)
{
    u16 previous = clut->address;
    clut->address = value & 0x3FFF;
    clut->relocated = 1;
    return previous;
}

s32 op_oef2_clut_change_monster(Oef2Clut *clut, s32 arg1)
{
    s32 result;
    u16 address;

    /* DEBT(ORDER): Keep the flag store ahead of the header halfword update. */
    address = (arg1 & 0x3FFF) + (clut->address & 0x3C);
    clut->address = address;
    result = address;
    clut->relocated = 1;
    return result;
}

INCLUDE_HASM("game/op/op_2CEFF0", op_tex0_texel_to_stq);

/* DEBT(ORDER): empty asm statement that keeps a pinned register value where it is written (no code) */
#define OPQ(x) __asm__ volatile("" : "+r"(x))
u64 op_tex0_texel_to_stq(u64 tex0, int a, int b);

u8 *op_tex_draw_to_frame_packet(u8 *pkt, u8 *tex, int v, int uv, int prio, int a5, int a6, int col, int s0_, int s1_)
{
    GsEnvPacket *env = &g_GsEnvInitPacket;
    int x;
    int y;
    /* DEBT(REG): preserve the width across GS packet setup. */
    register u32 bw __asm__("$21");
    /* DEBT(REG): Preserve the height across GS packet setup. */
    register u32 bh __asm__("$22");
    u64 km;
    int w;
    int h;
    u64 r;
    /* DEBT(REG): Keep the quadword in a0 through packet setup. */
    register u_long128 q __asm__("$4");

    uv = (u16)uv;
    s0_ = (u8)s0_;
    s1_ = (u8)s1_;
    bw = tex[0xA];
    bh = tex[0xB];
    w = bw << 4;
    h = bh << 4;
    x = env->xyoffset.words[0];
    y = env->xyoffset.words[1];
    r = op_tex0_texel_to_stq(*(u64 *)tex, a5, a6);
    {
        u64 r20 = (u64)(v / 32) | ((u64)(w / 64) << 16);
        u64 r30 = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
        u64 k10;
        register u64 k18 __asm__("$6");
        u64 k28;
        u64 k38;
        u64 k48;
        u64 k50;
        u64 k58;
        u64 k68;
        u64 k78;
        u64 k88;
        k10 = 0xC02B400000000001;
        k18 = 0x42412EEEEEEE;
        k28 = 0x4C;
        k38 = 0x40;
        k48 = 0x47;
        k50 = 1;
        k58 = 0x14;
        k68 = 8;
        k78 = 0x42;
        __asm__("" : : "r"(k10), "r"(k18), "r"(k28), "r"(k38), "r"(k48), "r"(k50), "r"(k58), "r"(k68), "r"(k78));
        *(u64 *)(pkt + 0x10) = k10;
        *(u64 *)(pkt + 0x18) = k18;
        __asm__ volatile("por %0, $0, %1" : "=r"(q) : "r"(r));
        *(u64 *)(pkt + 0x20) = r20;
        k88 = 6;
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
        __asm__ volatile("sq $4, 0x90(%0)" : : "r"(pkt) : "memory");
        {
            register u64 tex0 __asm__("$2") = *(u64 *)tex;
            *(u64 *)(pkt + 0x88) = k88;
            *(u64 *)(pkt + 0x80) = tex0;
        }
    }
    {
        u_long128 cc;
        /* DEBT(REG): Expand the color in v0 before packing it. */
        register int ci __asm__("$2");
        ci = col;
        __asm__ volatile("pextlb   %0, $0, %1\n"
                         "pextlh   %0, $0, %0"
                         : "=r"(cc)
                         : "r"(ci));
        *(u_long128 *)(pkt + 0xA0) = cc;
    }
    __asm__("");
    km = 0xFFFFFFFE;
    *(u64 *)(pkt + 0xB8) = km;
    *(int *)(pkt + 0xB0) = x;
    *(int *)(pkt + 0xB4) = y;
    /* DEBT(ORDER): Write the coordinates before expanding the vector constant. */
    __asm__("");
    /* INLINE_ASM: Add (1.0f, 1.0f, 1.0f, 1.0f) to vector q in VU0 and store at pkt+0xC0. */
    __asm__ volatile(
        "lui       $2, 0x3f80\n\t"
        "pextlw    $2, $2, $2\n\t"
        "qmtc2.ni  %0, $vf31\n\t"
        "qmtc2.ni  $2, $vf30\n\t"
        "vadd.xyzw $vf31, $vf31, $vf30\n\t"
        "sqc2      $vf31, 0xC0(%1)"
        :
        : "r"(q), "r"(pkt)
        : "$2", "memory");
    {
        u_long128 t = env->frame.quad;
        bw <<= 8;
        bh <<= 8;
        x += bw;
        *(u_long128 *)(pkt + 0xF0) = t;
        y += bh;
    }
    {
        u64 ke0 = 0x4000000000008001;
        u64 ke8 = 0xEEEE;
        u8 *a0;
        int a1;
        register int a2 __asm__("$6");
        int a3;
        {
            u_long128 c = env->scissor.quad;
            a0 = pkt; OPQ(a0);
            a2 = prio;
            a1 = 0x13; OPQ(a1);
            *(u_long128 *)(pkt + 0x100) = c;
        }
        a3 = 0;
        *(int *)(pkt + 0xD0) = x;
        {
            u_long128 c = env->test.quad;
            *(int *)(pkt + 0xD4) = y;
            *(u_long128 *)(pkt + 0x110) = c;
        }
        *(u64 *)(pkt + 0xD8) = km;
        {
            u_long128 c = env->tex1.quad;
            *(u64 *)(pkt + 0xE0) = ke0;
            *(u64 *)(pkt + 0xE8) = ke8;
            *(u_long128 *)(pkt + 0x120) = c;
        }
        op_packet_add_wot((OpChain10 *)a0, a1, a2, a3);
    }
    return pkt + 0x130;
}


void op_packet_add_ot_main(void *pkt, int a1, int a2, int a3);

void *op_tim2_upload_packet(u8 *pkt, int a1, OpTim2 *tim2, s16 tbp, s16 cbp)
{
    OpTim2Pic *pic = &tim2->pic;
    u8 *cur = pkt;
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

        sceGsSetDefLoadImage(cur + 0x10, cbp, 1, 0, 0, 0, 16, 16);
        tag = (*(u32 *)(0x60 + cur) & 0x7FFF) | 0x30000000;
        MMI_SQ_ZERO(0x70, cur);
        *(u32 *)(cur + 0x70) = tag;
        *(u32 *)(cur + 0x74) = (u32)(uptr)clut;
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
    sceGsSetDefLoadImage(cur + 0x10, tbp, bw / 64, g_OpTim2PsmTable[pic->imageType], x, y, (s16)w, (s16)h);
    {
        u32 tag = (*(u32 *)(cur + 0x60) & 0x7FFF) | 0x30000000;
        MMI_SQ_ZERO(0x70, cur);
        *(u32 *)(cur + 0x74) = (u32)(uptr)data;
        *(u32 *)(cur + 0x70) = tag;
    }
    op_packet_add_ot_main(pkt, 1, a1, 0);
    cur += 0x80;
    MMI_SQ_ZERO(0, pkt);
    *(u32 *)pkt = 0x10000006;
    op_packet_add_ot_main(cur, 1, a1, 0);
    return cur + 0x10;
}

extern u8 g_OpPsmBlockSizeTable[];

int op_oef2_tex_clut_ovl_add(void *arg0, int mask, int kind)
{
    Oef2ResidentSet *slots = &g_OpOef2TexClutOvlSet;
    int tbp0, x0, y0, bw0, w0, h0, psm0;
    int x0_end, y0_end, tbp0_end;
    int i;
    int dst;
    int found;

    if (kind == OEF2_TEXTURE) {
        Oef2Texture *p = arg0;
        x0 = p->x << 4;
        y0 = p->y << 4;
        bw0 = p->bufferWidth << 4;
        w0 = p->width - 1;
        h0 = p->height - 1;
        psm0 = p->format;
        tbp0 = p->header.word & 0x3FFF;
    } else {
        Oef2Clut *p = arg0;
        psm0 = p->format;
        x0 = 0;
        y0 = 0;
        tbp0 = p->address;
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
                Oef2Texture *q = slots->resources[i];
                tbp1 = q->header.word & 0x3FFF;
                x1 = q->x << 4;
                y1 = q->y << 4;
                bw1 = q->bufferWidth << 4;
                w1 = q->width - 1;
                h1 = q->height - 1;
                psm1 = q->format;
            } else {
                Oef2Clut *q = slots->resources[i];
                x1 = 0;
                y1 = 0;
                bw1 = 16;
                w1 = 15;
                psm1 = q->format;
                h1 = 15;
                tbp1 = q->address;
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
            if (slots->resources[i] == arg0) {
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
    slots->resources[dst] = arg0;
    slots->limit = dst + 1;
    return dst;
}

int op_oef2_tex_cue(Oef2Texture *p, int mask)
{
    Oef2UploadQueue *q;
    u16 cnt;
    int idx;
    u32 tbp;

    if (p == 0) {
        return -1;
    }
    if (p->data == 0) {
        return -1;
    }
    tbp = p->header.word & 0x3FFF;
    if (tbp < 0x3800 || tbp >= 0x3C00) {
        if (g_OpTexVdispLoadTrigger != 0) {
            if (op_oef2_tex_clut_ovl_add(p, mask, OEF2_TEXTURE) >= 0) {
                goto ok; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return -1;
        }
    }
    q = &g_OpOef2CueRing;
    cnt = q->count;
    if (cnt >= OEF2_QUEUE_CAPACITY) {
        return -1;
    }
    q->count = cnt + 1;
    idx = (q->head + cnt) & (OEF2_QUEUE_CAPACITY - 1);
    q->textures[idx] = p;
    q->palettes[idx] = 0;
    q->masks[idx] = mask;
ok:
    return 0;
}

int op_oef2_clut_cue(Oef2Clut *p, int mask)
{
    Oef2UploadQueue *q;
    u16 cnt;
    int idx;

    if (p == 0) {
        return -1;
    }
    if (p->data == 0) {
        return -1;
    }
    if ((u16)(p->address - 0x3800) >= 0x400) {
        if (g_OpTexVdispLoadTrigger != 0) {
            if (op_oef2_tex_clut_ovl_add(p, mask, OEF2_CLUT) >= 0) {
                goto ok; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            return -1;
        }
    }
    q = &g_OpOef2CueRing;
    cnt = q->count;
    if (cnt >= OEF2_QUEUE_CAPACITY) {
        return -1;
    }
    q->count = cnt + 1;
    idx = (q->head + cnt) & (OEF2_QUEUE_CAPACITY - 1);
    q->textures[idx] = 0;
    q->palettes[idx] = p;
    q->masks[idx] = mask;
ok:
    return 0;
}

int op_oef2_tex_clut_cue_multi(Oef2Hdr *p, u16 start, u16 end, int mask)
{
    u16 end1;
    u16 end2;
    int i;

    if (p->cnt[2] == 0 && p->cnt[3] == 0) {
        return 0;
    }
    end1 = end + 1;
    end2 = end + 1;
    if (end1 >= p->cnt[2]) {
        end1 = p->cnt[2];
    }
    if (end2 >= p->cnt[3]) {
        end2 = p->cnt[3];
    }
    for (i = start; i < end1; i++) {
        op_oef2_tex_cue(op_oef2_a_get(p, 2, i), mask);
    }
    for (i = start; i < end2; i++) {
        op_oef2_clut_cue(op_oef2_a_get(p, 3, i), mask);
    }
}

void op_oef2_tex_clut_cue_loop(void)
{
    Oef2UploadQueue *q = &g_OpOef2CueRing;
    u16 base;
    u16 i;
    int total;

    if (q->count != 0) {
        total = 0;
        base = q->head;
        for (i = 0; i < q->count;) {
            u16 idx = (base + i) % OEF2_QUEUE_CAPACITY;
            Oef2Texture *tex = q->textures[idx];
            Oef2Clut *clut;

            if (tex != 0) {
                op_oef2_texture_load(tex, 1);
                q->textures[idx] = 0;
                q->masks[idx] = 0;
                total += tex->size;
            }
            clut = q->palettes[idx];
            if (clut != 0) {
                op_oef2_clut_load(clut, 1);
                q->palettes[idx] = 0;
                q->masks[idx] = 0;
                total += clut->size16 * 16;
            }
            i++;
            if (total > 0xFFFFF) {
                break;
            }
        }
        q->count -= i;
        q->head = (base + i) % OEF2_QUEUE_CAPACITY;
    }
}

int op_oef2_tex_clut_cue_check(int mask)
{
    Oef2UploadQueue *q = &g_OpOef2CueRing;
    u16 cnt = q->count;
    u16 base = q->head;
    u16 i;

    for (i = 0; i < cnt; i++) {
        if (q->masks[(u16)((base + i) % OEF2_QUEUE_CAPACITY)] & mask) {
            return -1;
        }
    }
    return 0;
}

void op_oef2_tex_clut_cue_trans(int a)
{
    Oef2UploadQueue *q = &g_OpOef2CueRing;
    int i;
    Oef2Clut **pb = q->palettes;
    Oef2Texture **pa = q->textures;
    u32 *pc = q->masks;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++, pa++, pb++, pc++) {
        Oef2Texture *va = *pa;
        Oef2Clut *vb = *pb;

        if (va != 0) {
            op_oef2_texture_load(va, 1);
        }
        if (vb != 0) {
            op_oef2_clut_load(vb, 1);
        }
        *pa = 0;
        *pb = 0;
        *pc = 0;
    }
    q->head = 0;
    q->count = 0;
}

void op_oef2_tex_clut_ovl_trans(u32 mask)
{
    if (g_OpTexVdispLoadTrigger != 0) {
        Oef2ResidentSet *d = &g_OpOef2TexClutOvlSet;
        int i;

        if (d->limit != 0) {
            for (i = 0; i < d->limit; i++) {
                if (d->masks[i] & mask) {
                    if (d->kinds[i] == OEF2_TEXTURE) {
                        op_oef2_texture_load(d->resources[i], 1);
                    } else {
                        op_oef2_clut_load(d->resources[i], 1);
                    }
                }
            }
        }
    }
}

void op_oef2_tex_clut_ovl_clear(u32 mask)
{
    Oef2ResidentSet *d = &g_OpOef2TexClutOvlSet;
    int last = -1;
    int i;

    for (i = 0; i < OEF2_QUEUE_CAPACITY; i++) {
        if (d->masks[i] != 0) {
            if (d->masks[i] & mask) {
                d->masks[i] = 0;
            } else {
                last = i;
            }
        }
    }
    d->limit = last + 1;
}

extern u8 g_OpFrameTexFullSize;




void op_oef2_tex0_get(Oef2Hdr *resource, s16 id, Oef2TextureCopy *out)
{
    int v;

    if (id >= 0) {
        u_long128 *p = op_oef2_a_get(resource, 2, id);
        out->quadwords[0] = p[0];
        out->quadwords[1] = p[1];
        return;
    }
    if (g_OpFrameTexFullSize != 0) {
        if (id == -0x8000) {
            out->packed.tex0 = 0x264A21A00;
            out->texture.format = 10;
        } else {
            v = g_GsEnvFrameEntry & 0x1FF;
            if (!(id & 1)) {
                v <<= 5;
            } else if (v != 0) {
                v = 0;
            } else {
                v = 0xD00;
            }
            out->packed.tex0 = (0x24120000 | v) | 0x240000000;
            out->texture.format = 1;
        }
        out->packed.origin = 0x20200000;
        out->packed.dimensions = 0x2000200;
        out->texture.size = 0;
        out->texture.data = 0;
        out->texture.pad19[0] = 0;
    } else {
        if (id == -0x8000) {
            v = 0x1A00;
        } else {
            v = g_GsEnvFrameEntry & 0x1FF;
            if (!(id & 1)) {
                v <<= 5;
            } else if (v != 0) {
                v = 0;
            } else {
                v = 0xD00;
            }
        }
        out->packed.tex0 = (0x24020000 | v) | 0x1C0000000;
        out->packed.origin = 0x8200000;
        out->packed.dimensions = 0x800200;
        out->texture.size = 0;
        out->texture.data = 0;
        out->texture.format = 0;
        out->texture.pad19[0] = 0;
    }
}


void op_texinfo_copy(u_long128 *d, u_long128 *s)
{
    d[0] = s[0];
    d[1] = s[1];
}

void op_clutinfo_copy(u_long128 *d, u_long128 *s)
{
    d[0] = s[0];
}

void func_002D0938(void) {
}

extern u8 g_OpEtTexOef2[];

void op_et_tex_load(void) {
    u8 *base;
    int i;

    if (D_00703FF0.b[3] != 0) {
        base = g_OpEtTexOef2;
        op_oef2_set2(base);
        for (i = 0; i < 6; i++) {
            op_oef2_texture_load(op_oef2_a_get((struct Oef2Hdr *)base, 2, i), 1);
            op_oef2_clut_load(op_oef2_a_get((struct Oef2Hdr *)base, 3, i), 1);
        }
    }
}

void op_tex_vdisp_load_triger(u8 a) {
    g_OpTexVdispLoadTrigger = a;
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
