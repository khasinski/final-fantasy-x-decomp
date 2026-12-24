/* tu_327 0x2b1e08-0x2b33f8: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: wrappers (see w10.h). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/globals.h"
#include "op_vu0.h"
extern u64 g_GsEnvFrameEntry;

void op_init_draw(void)
{
    ops_init_draw_work();
    op_init_draw_stub();
    ops_init_spr();
}

extern u64 g_OpGsZbufReg;
extern s32 D_003F3824;
extern s32 D_003F3828;
extern s16 g_OpOtDrawTime[3];
extern OpChain10 g_OpOtBucketMain[];
extern OpChain10 g_OpWotBucket[];
extern OpChain10 g_OpModelOrderingTable[];
extern OpChain10 g_OpOtBucketAfterPpp[];
extern OpChain10 g_OpOtBucketLast[];
extern u_long128 g_OpModelOrderingTableEndTag;
extern u_long128 g_OpWotChainEndTag;
extern u_long128 g_OpOtBucketLastEndTag;
void op_ot_chain_init(void);
void op_wot_chain_init(void);
void op_packet_add_ot_main(OpChain10 *, int, int, int);

extern s8 g_OpsInitDrawDone;
extern u8 g_OpEffectPacketBuf[];
extern s32 g_OpGlobalPacketBufPtr;
extern u8 g_OpInitUnitMatrices[];
extern s16 g_OpLoopEndSyncH[3];
extern DmaChannel *g_OpDmaVif0;
extern DmaChannel *g_OpDmaVif1;
extern DmaChannel *g_OpDmaFromSpr;
extern DmaChannel *g_OpDmaToSpr;
extern u32 g_OpInitDrawColor;
extern float g_OpInitOneVec[4];

void ops_init_draw_work(void)
{
    int i;

    if (g_OpsInitDrawDone != 0) {
        return;
    }
    g_OpsInitDrawDone = 1;
    g_OpEffectPacketBufPtr = g_OpEffectPacketBuf;
    g_OpGlobalPacketBufPtr = 0x01D00000;
    sceVu0UnitMatrix(g_OpInitUnitMatrices + 0x00);
    sceVu0UnitMatrix(g_OpInitUnitMatrices + 0x40);
    sceVu0UnitMatrix(g_OpInitUnitMatrices + 0x80);
    sceVu0UnitMatrix(g_OpInitUnitMatrices + 0xC0);
    g_OpLoopEndSyncH[2] = 0;
    g_OpLoopEndSyncH[1] = 0;
    g_OpLoopEndSyncH[0] = 0;
    g_OpOtDrawTime[2] = 0;
    g_OpOtDrawTime[1] = 0;
    g_OpOtDrawTime[0] = 0;
    g_OpDmaVif0 = sceDmaGetChan(0);
    g_OpDmaVif1 = sceDmaGetChan(1);
    g_OpDmaGif = sceDmaGetChan(2);
    g_OpDmaFromSpr = sceDmaGetChan(8);
    g_OpDmaToSpr = sceDmaGetChan(9);
    g_OpInitDrawColor = 0x80808080;
    g_OpInitOneVec[3] = 1.0f;
    g_OpInitOneVec[2] = 1.0f;
    g_OpInitOneVec[1] = 1.0f;
    g_OpInitOneVec[0] = 1.0f;
    for (i = 0; i < OP_TIMED_CAPACITY; i++) {
        g_OpTimedActiveIds[i] = -1;
        g_OpTimedCallbacks[i].fn = 0;
    }
}

void op_init_draw_stub(void) {
}

static inline void initGsEnvRegisters(GsEnvPacket *dst, const SgDrawEnv *src)
{
    dst->zbuf.ad.reg = 0x4E;
    dst->xyoffset.ad.data = src->ad.xyoffset.data;
    dst->xyoffset.ad.reg = 0x18;
    dst->scissor.ad.data = src->ad.scissor.data;
    dst->scissor.ad.reg = 0x40;
    dst->test.ad.data = 0x5000D;
    dst->test.ad.reg = 0x47;
    dst->tex1.ad.data = 0x21;
    dst->tex1.ad.reg = 0x14;
    dst->clamp.ad.reg = 8;
    dst->texa.ad.data = 0x8000000000ULL;
    dst->texa.ad.reg = 0x3B;
    dst->clamp.ad.data = 0;
    dst->fogcol.ad.data = (u64)((u8 *)&g_OpFogParam)[0] | ((u64)((u8 *)&g_OpFogParam)[1] << 8) | ((u64)((u8 *)&g_OpFogParam)[2] << 16);
    dst->fogcol.ad.reg = 0x3D;
}

void op_gs1_init(SgDBuff *base, int page)
{
    SgDrawEnv *src = (page & 1) ? &base->page[1].draw : &base->page[0].draw;
    GsEnvPacket *dst;

    u64 mask;
    u64 zbuf;

    op_fog_param_set();
    mask = 0xFFFFFFFFULL;
    dst = &g_GsEnvInitPacket;
    dst->gif.ul64[0] = 0x9000000000008001ULL;
    dst->gif.ul64[1] = 0x00000EEEEEEEEEEEULL;
    dst->frame.ad.data = src->ad.frame.data;
    dst->frame.ad.reg = 0x4C;
    zbuf = src->ad.zbuf.data;
    g_OpGsZbufReg = zbuf & mask;
    dst->zbuf.ad.data = zbuf | (1ULL << 32);
    initGsEnvRegisters(dst, src);

    dst = &g_OpMdGsEnvPacket;
    dst->gif.ul64[0] = 0x9000000000008001ULL;
    dst->gif.ul64[1] = 0x00000EEEEEEEEEEEULL;
    dst->frame.ad.data = src->ad.frame.data;
    dst->frame.ad.reg = 0x4C;
    zbuf = src->ad.zbuf.data;
    mask &= zbuf;
    dst->zbuf.ad.data = mask;
    initGsEnvRegisters(dst, src);

    op_ot_chain_init();
    op_packet_add_ot_main(&g_GsEnvInitPacket.dma, sizeof(g_GsEnvInitPacket) / sizeof(Qword), 0, 0);
    op_packet_add_ot_main(&g_OpMdGsEnvPacket.dma, sizeof(g_OpMdGsEnvPacket) / sizeof(Qword), 0x103A, 0);
    g_OpDrawStats.submittedQuads = 0;
    g_OpDrawStats.submittedTriangles = 0;
    g_OpDrawStats.submittedShapes = 0;
    g_OpDrawStats.drawnQuads = 0;
    g_OpDrawStats.drawnTriangles = 0;
    g_OpDrawStats.drawnShapes = 0;
}

void op_gs1_init_thunk(SgDBuff *base, int page) {
    op_gs1_init(base, page);
}

void op_gs1_transfer(void)
{
    u_long128 buf[11];
    GsEnvPacket *s = &g_GsEnvInitPacket;

    buf[0] = 0x7000000A;
    buf[1] = s->gif.ul128;
    buf[2] = s->frame.quad;
    buf[3] = s->zbuf.quad;
    buf[4] = s->xyoffset.quad;
    buf[5] = s->scissor.quad;
    buf[6] = s->test.quad;
    buf[7] = s->tex1.quad;
    buf[8] = s->texa.quad;
    buf[9] = s->clamp.quad;
    buf[10] = s->fogcol.quad;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, buf);
    sceGsSyncPath(0, 0);
}

void op_random_seed(void)
{
    register int seed __asm__("$3") = rand(); /* DEBT(REG): the original copies the result to $3 */

    VU0_RAND_SEED(seed);
}

int op_log2_ceil(int n)
{
    int i = 0;
    int v;

    for (v = 1; v < n; v <<= 1) {
        i++;
    }
    return i;
}

/* One quadword as the DMA controller reads it, so the address is a 32-bit word on every host. */
typedef struct OpDmaTag {
    u32 tag;
    u32 address;
    u64 upper;
} OpDmaTag;

/* One upload of the 16x16 block in the scratchpad: transfer registers inline, pixels by reference. */
typedef struct OpVramTransfer {
    OpDmaTag count;
    struct { u64 tag, registers; } gif;
    union {
        u_long128 quad;
        struct {
            u32 source;
            u16 destination;
        } bitblt;
    } buffer;
    u_long128 direction;
    u_long128 imageTag;
    OpDmaTag reference;
} OpVramTransfer;

void op_vram_clear(s32 x0, s32 n)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    s32 xr = x0;
    u16 x;
    Qword *buf;
    OpVramTransfer *packet;
    u8 *tex;
    u8 *c;
    s32 i;
    s32 j;
    s32 k;
    register u32 tag __asm__("$4"); /* DEBT(REG): all tag words are built in $4 */

    buf = (Qword *)op_spr_alloc(0xC00);
    x = xr;
    sceGsSetDefLoadImage(buf, (s16)x, 1, 0, 0, 0, 0x10, 0x10);
    {
        u32 offset = 0x80000000;

        tag = 0x30000000;
        offset |= 0x800;
        packet = (OpVramTransfer *)(buf + 16);
        tex = (u8 *)buf + offset;
        tag |= 5;
        /* DEBT(ORDER): the two constants are built interleaved */
        __asm__("" : "+r"(offset), "+r"(tag), "+r"(packet));
    }
    packet->count.tag = tag;
    __asm__(""); /* DEBT(ORDER) */
    packet->count.address = (u32)((u8 *)buf - (u8 *)0x80000000);
    __asm__(""); /* DEBT(ORDER) */
    c = (u8 *)DMA_SCRATCHPAD_CPU(tex);
    for (k = 0; k < 0x400; k += 0x10) {
        *(u_long128 *)(c + k) = 0;
    }
    for (i = 0; i < n / 32; i++) {
        sceGsSyncPath(0, 0);
        packet = (OpVramTransfer *)(buf + 17);
        for (j = 0; j < 8; j++) {
            MMI_SQ_ZERO(0, packet);
            tag = 0x10000004;
            packet->count.tag = tag;
            packet->buffer.quad = buf[1].ul128;
            packet->gif.tag = 0x2000000000000001ULL;
            packet->gif.registers = 0xEEEE;
            packet->direction = buf[4].ul128;
            __asm__(""); /* DEBT(ORDER) */
            packet->buffer.bitblt.destination = x;
            packet->imageTag = buf[5].ul128;
            MMI_SQ_ZERO(0x50, packet);
            tag = 0x30000040;
            packet->reference.tag = tag;
            __asm__(""); /* DEBT(ORDER) */
            packet->reference.address = (u32)(uptr)tex;
            __asm__(""); /* DEBT(ORDER) */
            x += 4;
            packet++;
        }
        MMI_SQ_ZERO(0, packet);
        tag = 0x70000000;
        packet->count.tag = tag;
        OP_GIF_DMA_KICK(buf);
    }
    sceGsSyncPath(0, 0);
    op_spr_free(0xC00);
}

/* One quadword of an image load packet. half[2] of BITBLTBUF is the destination base address. */
typedef union OpImageQuad {
    u_long128 quad;
    u16 half[8];
} OpImageQuad;

/* DMA tag word of a packet: clears its quadword, then stores the word. The word goes through a variable of the caller. */
#define OP_PACKET_TAG(packet, offset, tag, value) \
    do { \
        MMI_SQ_ZERO(offset, packet); \
        (tag) = (value); \
        *(u32 *)((packet) + (offset)) = (tag); \
    } while (0)

/* Head of an image upload: CNT tag, the GIF tag of the setup packet and the A+D address of BITBLTBUF. */
/* DEBT(ORDER): a macro with one use; the notes of do { } while (0) keep the order of the stores */
#define OP_IMAGE_HEAD(packet, setup, tag) \
    do { \
        MMI_SQ_ZERO(0, packet); \
        (tag) = 0x10000004; \
        *(u32 *)(packet) = (tag); \
        ((OpImageQuad *)((packet) + 0x20))->quad = ((OpImageQuad *)((setup) + 0x10))->quad; \
        *(u64 *)((packet) + 0x10) = 0x2000000000000001ULL; \
        *(u64 *)((packet) + 0x18) = 0xEEEE; \
    } while (0)

void op_vram_fill_rgb(s32 x, s32 n, s32 col, s32 y)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    u8 *buf = (u8 *)op_spr_alloc(0xC00);
    u8 *p;
    u8 *tex;
    sptr c;
    sptr end;
    s8 r, g, b;
    u32 tag;
    s32 i;

    sceGsSetDefLoadImage(buf, (s16)x, 1, (s16)y, 0, 0, 0x10, 0x10);
    {
        /* DEBT(ORDER): the two constants are built interleaved */
        u32 k1;
        k1 = 0x80000000;
        tag = 0x30000000;
        k1 |= 0x800;
        p = buf + 0x100;
        tex = buf + k1;
        tag |= 5;
        __asm__("" : "+r"(k1), "+r"(tag), "+r"(p)); /* DEBT(ORDER): both constants and p are complete before the first store */
        *(u32 *)p = tag;
        __asm__(""); /* DEBT(ORDER): the tag is stored before the address is computed */
    }
    *(u32 *)(p + 4) = buf - (u8 *)0x80000000;
    __asm__(""); /* DEBT(ORDER) */
    c = DMA_SCRATCHPAD_CPU(tex);
    r = col;
    g = col >> 8;
    end = c + 0x400;
    b = col >> 16;
    do {
        ((u8 *)c)[6] = r;
        ((u8 *)c)[3] = r;
        ((u8 *)c)[0] = r;
        ((u8 *)c)[7] = g;
        ((u8 *)c)[4] = g;
        ((u8 *)c)[1] = g;
        ((u8 *)c)[8] = b;
        ((u8 *)c)[5] = b;
        ((u8 *)c)[2] = b;
        c += 9;
    } while (c < end);
    for (i = 0; i < n / 32; i++) {
        s32 j;
        sceGsSyncPath(0, 0);
        p = buf + 0x110;
        for (j = 7; j >= 0; j--) {
            OP_IMAGE_HEAD(p, buf, tag);
            ((OpImageQuad *)(p + 0x30))->quad = ((OpImageQuad *)(buf + 0x40))->quad;
            ((OpImageQuad *)(p + 0x20))->half[2] = x;
            ((OpImageQuad *)(p + 0x40))->quad = ((OpImageQuad *)(buf + 0x50))->quad;
            OP_PACKET_TAG(p, 0x50, tag, 0x30000030);
            *(u32 *)(p + 0x54) = (u32)(uptr)tex;
            x += 4;
            p += 0x60;
        }
        OP_PACKET_TAG(p, 0, tag, 0x70000000);
        OP_GIF_DMA_KICK(buf);
    }
    sceGsSyncPath(0, 0);
    op_spr_free(0xC00);
}

void op_zbuf_fill(s32 a) {
    op_vram_fill_rgb(0x2100, 0xD00, a, 0x31);
}

void op_frame_fill_rgb(s32 a, s32 b)
{
    s32 v = g_GsEnvFrameEntry & 0x1FF;

    if (b == 0) {
        if (v != 0) {
            v = 0xD00;
        }
    } else {
        if (v != 0) {
            v = 0;
        } else {
            v = 0xD00;
        }
    }
    op_vram_fill_rgb(v, 0xD00, a, 1);
}

void *op_spr_alloc(s32);
void op_spr_free(s32);

void op_texflush(void)
{
    u64 *p = (u64 *)op_spr_alloc(0x100);

    p[0] = 0x70000002UL;
    p[2] = 0x1000000000008001UL;
    p[3] = 0xEUL;
    p[4] = 0;
    p[5] = 0x3FUL;
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(p));
    sceGsSyncPath(0, 0);
    op_spr_free(0x100);
}

void op_ot_draw(void) {
    s32 temp_18;

    D_003F3828 = 0;
    D_003F3824 = 0;
    op_func_before_ot_run();
    temp_18 = *(volatile s32 *)0x10000000 & 0xFFFF; /* volatile: EE T0_COUNT (HW MMIO) */
    op_et_tex_load();
    op_tex_pool_load();
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketMain);
    sceGsSyncPath(0, 0);
    pppCallbackListRun(&g_pppOtList);
    op_func_after_ot3d_run();
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketAfterPpp);
    if (g_OpSysFlags.b[7] != 0) {
        op_wot_chain_init();
    }
    op_func_before_wot_run();
    if (g_OpSysFlags.b[7] != 0) {
        sceGsSyncPath(0, 0);
        FlushCache(0);
        sceDmaSend(g_OpDmaGif, g_OpWotBucket);
    }
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketLast);
    sceGsSyncPath(0, 0);
    op_func_final_run();
    g_OpOtDrawTime[0] = *(volatile s32 *)0x10000000 - temp_18; /* volatile: EE T0_COUNT (HW MMIO) */
}

/* Link a bucket into the doubly linked chain: next is the following bucket, last points to the bucket itself (empty). */
#define OP_BUCKET_LINK(bucket, following) \
    do { \
        (bucket)->next = (following); \
        (bucket)->last = (bucket); \
    } while (0)

/* A DMA tag occupies an entire quadword. The setter needs both the inline function and the macro in it: with the macro
 * alone the compiler loads the addresses of the end tags before the loop, with the function alone it reorders the stores. */
#define OP_TAG_STORE(tag, value) \
    do { \
        *(tag) = (value); \
    } while (0)

static inline void op_tag_set(u_long128 *tag, u_long128 value)
{
    OP_TAG_STORE(tag, value);
}

/* Every bucket starts as a DMA NEXT tag to the following one; END tags close the three tables. */
void op_ot_chain_init(void)
{
    OpChain10 *bucket;
    s32 i;

    for (bucket = g_OpOtBucketMain, i = 0; i < 0x103B; i++, bucket++) {
        *(u_long128 *)bucket = 0x20000000;
        OP_BUCKET_LINK(bucket, bucket + 1);
    }
    op_tag_set(&g_OpModelOrderingTableEndTag, 0x70000000);
    op_tag_set(&g_OpWotChainEndTag, 0x70000000);
    op_tag_set(&g_OpOtBucketLastEndTag, 0x70000000);
}

void op_wot_chain_init(void) {
    OpChain10 *bucket;
    s32 i;

    for (bucket = g_OpWotBucket, i = 0; i < 0x1023; i++, bucket++) {
        *(u_long128 *)bucket = 0x20000000;
        OP_BUCKET_LINK(bucket, bucket + 1);
    }
    g_OpWotChainEndTag = 0x70000000;
}

static inline int init_ordered_packet(OpChain10 *pkt, int qwc, int prio)
{
    /* DEBT(REG): Keep the working priority and its scaled offset in v1. */
    register int p __asm__("$3") = prio;
    /* DEBT(REG): The lower clamp updates the incoming priority in a2. */
    register int r_prio __asm__("$6") = prio;
    MMI_SQ_ZERO(0x0, pkt);
    pkt->tag = (qwc - 1) | 0x20000000;
    /* DEBT(ORDER): Keep both priority copies live until the packet tag has been stored. */
    __asm__ volatile("" : "+r"(r_prio) : "r"(p));
    if (p <= 0) {
        r_prio = 0;
    }
    p = r_prio;
    return p;
}

typedef struct OpBucket10 {
    u32 tag;
    struct OpBucket10 *next;
    struct OpBucket10 *last;
    u32 pad;
} OpBucket10;

/* Makes a packet the newest one of its bucket. */
#define OP_BUCKET_APPEND(bucket, packet) \
    do { \
        (packet)->next = (bucket) + 1; \
        (bucket)->last = (packet); \
    } while (0)

static inline void link_ordered_packet(OpChain10 *pkt_, int priority, OpChain10 *table, int limit)
{
    /* DEBT(REG): Scale the bucket index in v1. */
    register int p __asm__("$3") = priority;
    /* DEBT(REG): Form the bucket address in v0. */
    register OpBucket10 *head __asm__("$2");
    OpBucket10 *last;
    OpBucket10 *pkt = (OpBucket10 *)pkt_;

    if (p >= limit) {
        p = limit - 1;
    }
    head = (OpBucket10 *)table;
    p *= sizeof(OpBucket10);
    head = (OpBucket10 *)((u8 *)head + p);

    last = head->last;
    last->next = pkt;
    OP_BUCKET_APPEND(head, pkt);
}

void op_packet_add_wot(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpWotBucket, 0x10);
}

void op_packet_add_ot_after_ppp(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpOtBucketAfterPpp, 0xF);
}

void op_packet_add_ot_model(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpModelOrderingTable, 0x1000);
}

void op_packet_add_ot_main(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpOtBucketMain, 0x103C);
}

extern char g_OpOtChainCodeErrMsg[];
extern char g_OpOtChainOldAddrFmt[];
extern char g_OpOtChainNowAddrFmt[];

void op_ot_chain_check(void)
{
    OpChain10 *p = g_OpOtBucketMain;
    OpChain10 *prev = 0;

    do {
        u32 tag = p->tag & 0x70000000;

        if (tag == 0x70000000) {
            return;
        }
        if (tag != 0x20000000) {
            DebugPrintf(g_OpOtChainCodeErrMsg);
            DebugPrintf(g_OpOtChainOldAddrFmt, prev);
            DebugPrintf(g_OpOtChainNowAddrFmt, p);
            *(OpChain10 **)0x70003F80 = prev; /* for the crash dump */
            *(OpChain10 **)0x70003F90 = p;
            MIPS_CRASH();
        }
        prev = p;
        p = (OpChain10 *)p->next;
    } while (1);
}

void op_wot_triger(s32 on) {
    if (on) {
        g_OpWotTrigger = 1;
    } else {
        g_OpWotTrigger = 0;
    }
}

void op_func_ot(s32 bank) {
    OpTimedCallback *e;
    OpTimedHandler fn;
    s8 *list = &g_OpTimedActiveIds[bank];
    s8 id;
    s32 i = 0;

    do {
        id = list[i];
        if (id < 0) {
            break;
        }
        e = &g_OpTimedCallbacks[bank + id];
        fn = e->fn;
        fn(e->arg0, e->arg1);
        if (e->count != 0) {
            if (--e->count == 0) {
                op_func_ot_free(id, bank);
                i--;
            }
        }
        i++;
    } while (i < OP_TIMED_BANK_SIZE);
}

void op_func_before_ot_run(void) {
    op_func_ot(OP_TIMED_BANK_0);
}

void op_func_after_ot3d_run(void) {
    op_func_ot(OP_TIMED_BANK_1);
}

int op_func_before_wot_run(void) {
    op_func_ot(OP_TIMED_BANK_2);
    NO_RESULT;
}

int op_func_final_run(void) {
    op_func_ot(OP_TIMED_BANK_3);
    NO_RESULT;
}

s32 op_func_ot_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count, s32 bank)
{
    s8 *p = &g_OpTimedActiveIds[bank];
    s8 *end = p + OP_TIMED_BANK_SIZE;
    OpTimedCallback *e;
    s8 active;
    s8 id;

    do {
        active = *p;
        if (active < 0) {
            break;
        }
        p++;
    } while ((sptr)p < (sptr)end);
    if (active >= 0) {
        return -1;
    }
    e = &g_OpTimedCallbacks[bank];
    for (id = 0; id < OP_TIMED_BANK_SIZE; id++, e++) {
        if (e->fn == 0) {
            e->fn = fn;
            e->arg0 = arg0;
            e->arg1 = arg1;
            e->count = count;
            *p = id;
            return id;
        }
    }
    return -1;
}

s32 op_func_before_ot_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count) {
    return op_func_ot_set(fn, arg0, arg1, count, OP_TIMED_BANK_0);
}

s32 op_func_after_ot3d_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count) {
    return op_func_ot_set(fn, arg0, arg1, count, OP_TIMED_BANK_1);
}

s32 op_func_before_wot_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count) {
    return op_func_ot_set(fn, arg0, arg1, count, OP_TIMED_BANK_2);
}

s32 op_func_final_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count) {
    return op_func_ot_set(fn, arg0, arg1, count, OP_TIMED_BANK_3);
}
