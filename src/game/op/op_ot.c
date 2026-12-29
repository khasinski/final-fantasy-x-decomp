/* tu_327 0x2b1e08-0x2b33f8: low; ~op (config/tu_map.tsv) */
/* Drawing base of the op effect system. It sets the GS registers of a frame, fills VRAM, frame and Z buffer, and
 * keeps the ordering tables, lists of GS packets sorted by priority. op_ot_draw, called each frame by the main loop
 * (sg_main.c) and the Sphere Grid, sends these lists to the GS and runs the ppp callback list between them. Other
 * modules can register callbacks for four points of this pass; a counter can limit how many frames they run. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_to_ext.h" /* SCE_GIF_SET_TAG, SCE_GS_SET_* */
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

/* All ordering tables are parts of one array of buckets, with END tags at the end of three parts:
 *   0x0000 g_OpOtBucketMain, 0x000C g_OpWotBucket, 0x001C g_OpModelOrderingTable up to the END tag at 0x101C
 *   0x1020 g_OpOtBucketAfterPpp up to 0x102F (g_OpWotChainEndTag)
 *   0x1030 g_OpOtBucketLast up to 0x103B (g_OpOtBucketLastEndTag)
 * op_wot_chain_init empties the buckets from g_OpWotBucket to 0x102F and joins them to one chain for a second pass. */
#define OP_BUCKET_COUNT 0x103B
#define OP_WOT_BUCKET_COUNT 0x1023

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
extern sptr g_OpGlobalPacketBufPtr;
extern Matrix4 g_OpInitUnitMatrices[4];
extern s16 g_OpLoopEndSyncH[3];
extern DmaChannel *g_OpDmaVif0;
extern DmaChannel *g_OpDmaVif1;
extern DmaChannel *g_OpDmaFromSpr;
extern DmaChannel *g_OpDmaToSpr;
extern u32 g_OpInitDrawColor;
extern Vec4 g_OpInitOneVec;

void ops_init_draw_work(void)
{
    int i;

    if (g_OpsInitDrawDone != 0) {
        return;
    }
    g_OpsInitDrawDone = 1;
    g_OpEffectPacketBufPtr = g_OpEffectPacketBuf;
    g_OpGlobalPacketBufPtr = OP_GLOBAL_PACKET_BASE;
    sceVu0UnitMatrix(&g_OpInitUnitMatrices[0]);
    sceVu0UnitMatrix(&g_OpInitUnitMatrices[1]);
    sceVu0UnitMatrix(&g_OpInitUnitMatrices[2]);
    sceVu0UnitMatrix(&g_OpInitUnitMatrices[3]);
    g_OpLoopEndSyncH[2] = 0;
    g_OpLoopEndSyncH[1] = 0;
    g_OpLoopEndSyncH[0] = 0;
    g_OpOtDrawTime[2] = 0;
    g_OpOtDrawTime[1] = 0;
    g_OpOtDrawTime[0] = 0;
    g_OpDmaVif0 = sceDmaGetChan(DMA_CHAN_VIF0);
    g_OpDmaVif1 = sceDmaGetChan(DMA_CHAN_VIF1);
    g_OpDmaGif = sceDmaGetChan(DMA_CHAN_GIF);
    g_OpDmaFromSpr = sceDmaGetChan(DMA_CHAN_FROM_SPR);
    g_OpDmaToSpr = sceDmaGetChan(DMA_CHAN_TO_SPR);
    g_OpInitDrawColor = 0x80808080;
    g_OpInitOneVec.w = 1.0f;
    g_OpInitOneVec.z = 1.0f;
    g_OpInitOneVec.y = 1.0f;
    g_OpInitOneVec.x = 1.0f;
    for (i = 0; i < OP_TIMED_CAPACITY; i++) {
        g_OpTimedActiveIds[i] = -1;
        g_OpTimedCallbacks[i].fn = 0;
    }
}

void op_init_draw_stub(void) {
}

static inline void initGsEnvRegisters(GsEnvPacket *packet, const SgDrawEnv *env)
{
    packet->zbuf.ad.reg = GS_REG_ZBUF_1;
    packet->xyoffset.ad.data = env->ad.xyoffset.data;
    packet->xyoffset.ad.reg = GS_REG_XYOFFSET_1;
    packet->scissor.ad.data = env->ad.scissor.data;
    packet->scissor.ad.reg = GS_REG_SCISSOR_1;
    packet->test.ad.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2); /* alpha > 0, depth >= */
    packet->test.ad.reg = GS_REG_TEST_1;
    packet->tex1.ad.data = SCE_GS_SET_TEX1(1, 0, 1, 0, 0, 0, 0); /* fixed level 0, linear when magnified */
    packet->tex1.ad.reg = GS_REG_TEX1_1;
    packet->clamp.ad.reg = GS_REG_CLAMP_1;
    packet->texa.ad.data = SCE_GS_SET_TEXA(0, 0, 0x80);
    packet->texa.ad.reg = GS_REG_TEXA;
    packet->clamp.ad.data = 0;
    packet->fogcol.ad.data = SCE_GS_SET_FOGCOL(g_OpFogParam.color[0], g_OpFogParam.color[1], g_OpFogParam.color[2]);
    packet->fogcol.ad.reg = GS_REG_FOGCOL;
}

/* Prepares the ordering tables of a frame and the two packets with the GS registers of its page: one without writes to
 * the Z buffer in the first bucket, one with them in the last. */
void op_gs1_init(SgDBuff *base, int page)
{
    SgDrawEnv *env = (page & 1) ? &base->page[1].draw : &base->page[0].draw;
    GsEnvPacket *packet;

    u64 lowWord;
    u64 zbufData;

    op_fog_param_set();
    lowWord = 0xFFFFFFFFULL;
    packet = &g_GsEnvInitPacket;
    packet->gif.fields.tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 9);
    packet->gif.fields.registers = GIF_REGS_AD(11); /* A+D; the tag uses nine of them */
    packet->frame.ad.data = env->ad.frame.data;
    packet->frame.ad.reg = GS_REG_FRAME_1;
    zbufData = env->ad.zbuf.data;
    g_OpGsZbufReg = zbufData & lowWord;
    packet->zbuf.ad.data = zbufData | (1ULL << 32); /* ZMSK: no writes to the Z buffer */
    initGsEnvRegisters(packet, env);

    packet = &g_OpMdGsEnvPacket;
    packet->gif.fields.tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 9);
    packet->gif.fields.registers = GIF_REGS_AD(11); /* A+D; the tag uses nine of them */
    packet->frame.ad.data = env->ad.frame.data;
    packet->frame.ad.reg = GS_REG_FRAME_1;
    zbufData = env->ad.zbuf.data;
    lowWord &= zbufData;
    packet->zbuf.ad.data = lowWord;
    initGsEnvRegisters(packet, env);

    op_ot_chain_init();
    op_packet_add_ot_main(&g_GsEnvInitPacket.dma, sizeof(g_GsEnvInitPacket) / sizeof(Qword), 0, 0);
    op_packet_add_ot_main(&g_OpMdGsEnvPacket.dma, sizeof(g_OpMdGsEnvPacket) / sizeof(Qword), OP_BUCKET_COUNT - 1, 0);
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

/* Sends the registers of the first packet at once, in a chain of its own. */
void op_gs1_transfer(void)
{
    struct {
        u_long128 dma, gif, frame, zbuf, xyoffset, scissor;
        u_long128 test, tex1, texa, clamp, fogcol;
    } chain;
    GsEnvPacket *env = &g_GsEnvInitPacket;

    chain.dma = DMA_TAG_END(10);
    chain.gif = env->gif.quad;
    chain.frame = env->frame.quad;
    chain.zbuf = env->zbuf.quad;
    chain.xyoffset = env->xyoffset.quad;
    chain.scissor = env->scissor.quad;
    chain.test = env->test.quad;
    chain.tex1 = env->tex1.quad;
    chain.texa = env->texa.quad;
    chain.clamp = env->clamp.quad;
    chain.fogcol = env->fogcol.quad;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, &chain);
    sceGsSyncPath(0, 0);
}

void op_random_seed(void)
{
    register int seed __asm__("$3") = rand(); /* DEBT(REG): VU seed comes from v1, not the return register. */

    VU0_RAND_SEED(seed);
}

int op_log2_ceil(int n)
{
    int log = 0;
    int power;

    for (power = 1; power < n; power <<= 1) {
        log++;
    }
    return log;
}

/* One upload of the 16x16 block in the scratchpad: transfer registers inline, pixels by reference. */
typedef struct OpVramTransfer {
    OpDmaTag count;
    GifPacketTag gif;
    union {
        u_long128 quad;
        struct {
            u32 source;
            u16 destination; /* base address in blocks */
        } bitblt;
    } buffer;
    u_long128 direction;
    u_long128 imageTag;
    OpDmaTag reference;
} OpVramTransfer;

/* sceGsSetDefLoadImage writes six quadwords. The first REF sends
 * everything up to the image tag. Each block reuses that tag below.
 * The first REF and final END use just the count field of the same
 * packet cursor. Separate tag pointers change the loop registers. */
typedef struct OpVramFill {
    Qword gif, bitbltbuf, trxpos, trxreg, trxdir, imageTag;
    Qword reserved[10];
    OpDmaTag setupRef;
    OpVramTransfer blocks[8 + 1]; /* last slot holds just DMA_TAG_END */
} OpVramFill;

/* The fill functions build a chain in the scratchpad and send it once for 32 blocks of VRAM (256 bytes each):
 *   0x000 registers of sceGsSetDefLoadImage, 0x100 REF tag for them, 0x110 eight OpVramTransfer and the END tag,
 *   0x800 the pixels of the 16x16 block (four blocks of VRAM) */
#define FILL_SCRATCH_SIZE 0xC00
#define FILL_PIXELS 0x800
#define FILL_PIXEL_BYTES 0x400

/* Clears blockCount blocks of VRAM from block on. */
void op_vram_clear(s32 block, s32 blockCount)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    s32 firstBlock = block;
    u16 destination;
    OpVramFill *setup;
    OpVramTransfer *packet;
    u8 *pixels;
    u8 *cpuPixels;
    s32 i;
    s32 j;
    s32 k;
    register u32 tag __asm__("$4"); /* DEBT(REG): releasing a0 reallocates the tag and block index. */

    setup = op_spr_alloc(FILL_SCRATCH_SIZE);
    destination = firstBlock;
    sceGsSetDefLoadImage(setup, (s16)destination, 1, SCE_GS_PSMCT32, 0, 0, 16, 16);
    {
        u32 offset = DMA_SPR_BIT;

        tag = DMA_TAG_REF(0);
        offset |= FILL_PIXELS;
        packet = (OpVramTransfer *)&setup->setupRef;
        pixels = (u8 *)setup + offset;
        tag |= 5;
        /* DEBT(ORDER): the two constants are built interleaved */
        __asm__("" : "+r"(offset), "+r"(tag), "+r"(packet));
    }
    packet->count.tag = tag;
    __asm__(""); /* DEBT(ORDER): store the REF tag before computing its scratchpad address. */
    packet->count.address = (u32)(uptr)setup + DMA_SPR_BIT;
    __asm__(""); /* DEBT(ORDER): the CPU address mask otherwise moves ahead of the DMA address store. */
    cpuPixels = (u8 *)DMA_SCRATCHPAD_CPU(pixels);
    for (k = 0; k < FILL_PIXEL_BYTES; k += 0x10) {
        *(u_long128 *)(cpuPixels + k) = 0;
    }
    for (i = 0; i < blockCount / 32; i++) {
        sceGsSyncPath(0, 0);
        packet = setup->blocks;
        for (j = 0; j < 8; j++) {
            MMI_SQ_ZERO(0, packet);
            tag = DMA_TAG_CNT(4);
            packet->count.tag = tag;
            packet->buffer.quad = setup->bitbltbuf.ul128;
            packet->gif.tag = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2);
            packet->gif.registers = GIF_REGS_AD(4);
            packet->direction = setup->trxdir.ul128;
            __asm__(""); /* DEBT(ORDER): finish the TRXDIR copy before patching BITBLTBUF. */
            packet->buffer.bitblt.destination = destination;
            packet->imageTag = setup->imageTag.ul128;
            MMI_SQ_ZERO(0x50, packet);
            tag = DMA_TAG_REF(FILL_PIXEL_BYTES / 16);
            packet->reference.tag = tag;
            __asm__(""); /* DEBT(ORDER): keep the tag store ahead of the reference address. */
            packet->reference.address = (u32)(uptr)pixels;
            __asm__(""); /* DEBT(ORDER): otherwise the next block increment moves up. */
            destination += 4;
            packet++;
        }
        MMI_SQ_ZERO(0, packet);
        tag = DMA_TAG_END(0);
        packet->count.tag = tag;
        OP_GIF_DMA_KICK(setup);
    }
    sceGsSyncPath(0, 0);
    op_spr_free(FILL_SCRATCH_SIZE);
}

/* Head of an image upload: CNT tag, the GIF tag of the setup packet and the A+D address of BITBLTBUF. */
/* DEBT(ORDER): a macro with one use; the notes of do { } while (0) keep the order of the stores */
#define OP_IMAGE_HEAD(packet, setup, tag) \
    do { \
        MMI_SQ_ZERO(0, packet); \
        (tag) = DMA_TAG_CNT(4); \
        (packet)->count.tag = (tag); \
        (packet)->buffer.quad = (setup)->bitbltbuf.ul128; \
        (packet)->gif.tag = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2); \
        (packet)->gif.registers = GIF_REGS_AD(4); \
    } while (0)

/* Fills blockCount blocks of VRAM from block on with one color; format is a GS pixel format of 24 bits. */
void op_vram_fill_rgb(s32 block, s32 blockCount, s32 color, s32 format)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    OpVramFill *setup = op_spr_alloc(FILL_SCRATCH_SIZE);
    OpVramTransfer *packet;
    OpDmaTag *header;
    u8 *pixels;
    u8 *pixel;
    u8 *end;
    s8 red, green, blue;
    u32 tag;
    s32 i;

    sceGsSetDefLoadImage(setup, (s16)block, 1, (s16)format, 0, 0, 16, 16);
    {
        /* DEBT(ORDER): the two constants are built interleaved */
        u32 offset;
        offset = DMA_SPR_BIT;
        tag = DMA_TAG_REF(0);
        offset |= FILL_PIXELS;
        packet = (OpVramTransfer *)&setup->setupRef;
        pixels = (u8 *)setup + offset;
        tag |= 5;
        __asm__("" : "+r"(offset), "+r"(tag), "+r"(packet)); /* DEBT(ORDER): both constants and packet are complete before the first store */
        packet->count.tag = tag;
        __asm__(""); /* DEBT(ORDER): the tag is stored before the address is computed */
    }
    packet->count.address = (u32)(uptr)setup + DMA_SPR_BIT;
    __asm__(""); /* DEBT(ORDER): keep the CPU pointer and RGB extraction after the DMA setup. */
    pixel = (u8 *)DMA_SCRATCHPAD_CPU(pixels);
    red = color;
    green = color >> 8;
    end = pixel + FILL_PIXEL_BYTES;
    blue = color >> 16;
    do {
        pixel[6] = red;
        pixel[3] = red;
        pixel[0] = red;
        pixel[7] = green;
        pixel[4] = green;
        pixel[1] = green;
        pixel[8] = blue;
        pixel[5] = blue;
        pixel[2] = blue;
        pixel += 9;
    } while ((sptr)pixel < (sptr)end);
    for (i = 0; i < blockCount / 32; i++) {
        s32 j;
        sceGsSyncPath(0, 0);
        packet = setup->blocks;
        for (j = 7; j >= 0; j--) {
            OP_IMAGE_HEAD(packet, setup, tag);
            packet->direction = setup->trxdir.ul128;
            packet->buffer.bitblt.destination = block;
            packet->imageTag = setup->imageTag.ul128;
            DMA_PACKET_TAG(packet, 0x50, reference, tag, DMA_TAG_REF(FILL_PIXEL_BYTES * 3 / 4 / 16)); /* three bytes a pixel */
            packet->reference.address = (u32)(uptr)pixels;
            block += 4;
            packet++;
        }
        DMA_PACKET_TAG(packet, 0, count, tag, DMA_TAG_END(0));
        OP_GIF_DMA_KICK(setup);
    }
    sceGsSyncPath(0, 0);
    op_spr_free(FILL_SCRATCH_SIZE);
}

/* Addresses in VRAM, in blocks: the frame buffers of 512x416 pixels are at 0 and OP_FRAME_BLOCKS. */
#define OP_ZBUF_BLOCK 0x2100

void op_zbuf_fill(s32 depth) {
    op_vram_fill_rgb(OP_ZBUF_BLOCK, OP_FRAME_BLOCKS, depth, SCE_GS_PSMZ24);
}

/* Fills the frame buffer that is drawn now, or the other one. */
void op_frame_fill_rgb(s32 color, s32 other)
{
    s32 block = g_GsEnvFrameEntry & 0x1FF; /* FBP */

    if (other == 0) {
        if (block != 0) {
            block = OP_FRAME_BLOCKS;
        }
    } else {
        if (block != 0) {
            block = 0;
        } else {
            block = OP_FRAME_BLOCKS;
        }
    }
    op_vram_fill_rgb(block, OP_FRAME_BLOCKS, color, SCE_GS_PSMCT24);
}

void *op_spr_alloc(s32);
void op_spr_free(s32);

/* A chain of one packet that writes one GS register */
typedef struct OpRegisterPacket {
    u64 dmaTag, dmaPad;
    GifPacketTag gif;
    GsAdPacket write;
} OpRegisterPacket;

void op_texflush(void)
{
    OpRegisterPacket *packet = op_spr_alloc(0x100);

    packet->dmaTag = DMA_TAG_END(2);
    packet->gif.tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    packet->gif.registers = GIF_REG_AD;
    packet->write.data = 0;
    packet->write.reg = GS_REG_TEXFLUSH;
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(packet));
    sceGsSyncPath(0, 0);
    op_spr_free(0x100);
}

#ifndef FFX_TARGET_INTL
/* Sends the ordering tables of a frame: the main one, then the packets that belong after the ppp callbacks, then, if ordered by
 * op_wot_triger, the chain from g_OpWotBucket on once more, and the last buckets. The callbacks run between them. */
void op_ot_draw(void) {
    s32 startTime;

    D_003F3828 = 0; /* nothing in the C code reads these two */
    D_003F3824 = 0;
    op_func_before_ot_run();
    startTime = EE_T0_COUNT & 0xFFFF;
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
    if (g_OpSysFlags.b[OP_SYS_WOT] != 0) {
        op_wot_chain_init();
    }
    op_func_before_wot_run();
    if (g_OpSysFlags.b[OP_SYS_WOT] != 0) {
        sceGsSyncPath(0, 0);
        FlushCache(0);
        sceDmaSend(g_OpDmaGif, g_OpWotBucket);
    }
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketLast);
    sceGsSyncPath(0, 0);
    op_func_final_run();
    g_OpOtDrawTime[0] = EE_T0_COUNT - startTime;
}
#endif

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

/* The JP build finishes each chain update before the return instruction. */
#ifdef FFX_TARGET_JP
#define OP_CHAIN_COMMIT() __asm__ volatile("" : : : "memory")
#else
#define OP_CHAIN_COMMIT() ((void)0)
#endif

/* Every bucket starts as a DMA NEXT tag to the following one; END tags close the three tables. */
void op_ot_chain_init(void)
{
    OpChain10 *bucket;
    s32 i;

    for (bucket = g_OpOtBucketMain, i = 0; i < OP_BUCKET_COUNT; i++, bucket++) {
        *(u_long128 *)bucket = DMA_TAG_NEXT(0);
        OP_BUCKET_LINK(bucket, bucket + 1);
    }
    op_tag_set(&g_OpModelOrderingTableEndTag, DMA_TAG_END(0));
    op_tag_set(&g_OpWotChainEndTag, DMA_TAG_END(0));
    op_tag_set(&g_OpOtBucketLastEndTag, DMA_TAG_END(0));
    OP_CHAIN_COMMIT();
}

void op_wot_chain_init(void) {
    OpChain10 *bucket;
    s32 i;

    for (bucket = g_OpWotBucket, i = 0; i < OP_WOT_BUCKET_COUNT; i++, bucket++) {
        *(u_long128 *)bucket = DMA_TAG_NEXT(0);
        OP_BUCKET_LINK(bucket, bucket + 1);
    }
    g_OpWotChainEndTag = DMA_TAG_END(0);
    OP_CHAIN_COMMIT();
}

static inline int init_ordered_packet(OpChain10 *pkt, int qwc, int prio)
{
    /* DEBT(REG): Keep the working priority and its scaled offset in v1. */
    register int p __asm__("$3") = prio;
    /* DEBT(REG): The lower clamp updates the incoming priority in a2. */
    register int clamped __asm__("$6") = prio;
    MMI_SQ_ZERO(0x0, pkt);
    pkt->tag = DMA_TAG_NEXT(qwc - 1);
    /* DEBT(ORDER): Keep both priority copies live until the packet tag has been stored. */
    __asm__ volatile("" : "+r"(clamped) : "r"(p));
    if (p <= 0) {
        clamped = 0;
    }
    p = clamped;
    return p;
}

#include "op_bucket.h"

void op_packet_add_wot(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpWotBucket, 0x10);
    OP_CHAIN_COMMIT();
}

void op_packet_add_ot_after_ppp(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpOtBucketAfterPpp, 0xF);
    OP_CHAIN_COMMIT();
}

void op_packet_add_ot_model(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpModelOrderingTable, OP_MODEL_BUCKETS);
    OP_CHAIN_COMMIT();
}

void op_packet_add_ot_main(OpChain10 *pkt, int qwc, int prio, int unused)
{
    int priority = init_ordered_packet(pkt, qwc, prio);
    link_ordered_packet(pkt, priority, g_OpOtBucketMain, OP_MAIN_BUCKETS);
    OP_CHAIN_COMMIT();
}

extern char g_OpOtChainCodeErrMsg[];
extern char g_OpOtChainOldAddrFmt[];
extern char g_OpOtChainNowAddrFmt[];

/* Walks the main table and stops the program at a packet that is no part of a chain. */
void op_ot_chain_check(void)
{
    OpChain10 *packet = g_OpOtBucketMain;
    OpChain10 *previous = 0;

    do {
#ifdef FFX_TARGET_JP
        /* DEBT(REG): keep the tag bits in v1 across the chain validation. */
        register u32 tag EE_ONLY(__asm__("$3")) = packet->tag & DMA_TAG_END(0);
#else
        u32 tag = packet->tag & DMA_TAG_END(0);
#endif

        if (tag == DMA_TAG_END(0)) {
            return;
        }
        if (tag != DMA_TAG_NEXT(0)) {
            OpDebugPrintf(g_OpOtChainCodeErrMsg);
            OpDebugPrintf(g_OpOtChainOldAddrFmt, previous);
            OpDebugPrintf(g_OpOtChainNowAddrFmt, packet);
            /* Address the slots independently. Keeping a dump base across
             * the loop adds a saved register and grows the frame by 16. */
            {
                OpChain10 **oldSlot = &OP_SPR_DUMP->previous;
                OpChain10 **badSlot = &OP_SPR_DUMP->packet;
                *oldSlot = previous;
                *badSlot = packet;
            }
#ifdef FFX_TARGET_JP
            *(volatile s32 *)0 = 0;
#else
            MIPS_CRASH();
#endif
        }
        previous = packet;
        packet = (OpChain10 *)packet->next;
    } while (1);
}

void op_wot_triger(s32 on) {
    if (on) {
        g_OpWotTrigger = 1;
    } else {
        g_OpWotTrigger = 0;
    }
}

/* Runs the callbacks of a bank in the order in which they were registered. One with a count ends after that many runs. */
void op_func_ot(s32 bank) {
    OpTimedCallback *callback;
    OpTimedHandler fn;
    s8 *active = &g_OpTimedActiveIds[bank];
    s8 id;
    s32 i = 0;

    do {
        id = active[i];
        if (id < 0) {
            break;
        }
        callback = &g_OpTimedCallbacks[bank + id];
        fn = callback->fn;
        fn(callback->arguments[0], callback->arguments[1]);
        if (callback->count != 0) {
            if (--callback->count == 0) {
                op_func_ot_free(id, bank);
                i--;
            }
        }
        i++;
    } while (i < OP_TIMED_BANK_SIZE);
}

void op_func_before_ot_run(void) {
    op_func_ot(OP_TIMED_BEFORE_OT);
}

void op_func_after_ot3d_run(void) {
    op_func_ot(OP_TIMED_AFTER_OT3D);
}

int op_func_before_wot_run(void) {
    op_func_ot(OP_TIMED_BEFORE_WOT);
    NO_RESULT;
}

int op_func_final_run(void) {
    op_func_ot(OP_TIMED_FINAL);
    NO_RESULT;
}

/* Registers a callback and returns its number in the bank, or -1 if the bank is full. count 0: until it is removed. */
s32 op_func_ot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count, s32 bank)
{
    s8 *slot = &g_OpTimedActiveIds[bank];
    s8 *end = slot + OP_TIMED_BANK_SIZE;
    OpTimedCallback *callback;
    s8 active;
    s8 id;

    do {
        active = *slot;
        if (active < 0) {
            break;
        }
        slot++;
    } while ((sptr)slot < (sptr)end);
    if (active >= 0) {
        return -1;
    }
    callback = &g_OpTimedCallbacks[bank];
    for (id = 0; id < OP_TIMED_BANK_SIZE; id++, callback++) {
        if (callback->fn == 0) {
            callback->fn = fn;
            callback->arguments[0] = firstValue;
            callback->arguments[1] = secondValue;
            callback->count = count;
            *slot = id;
            return id;
        }
    }
    return -1;
}

s32 op_func_before_ot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count) {
    return op_func_ot_set(fn, firstValue, secondValue, count, OP_TIMED_BEFORE_OT);
}

s32 op_func_after_ot3d_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count) {
    return op_func_ot_set(fn, firstValue, secondValue, count, OP_TIMED_AFTER_OT3D);
}

s32 op_func_before_wot_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count) {
    return op_func_ot_set(fn, firstValue, secondValue, count, OP_TIMED_BEFORE_WOT);
}

s32 op_func_final_set(OpTimedHandler fn, void *firstValue, void *secondValue, u16 count) {
    return op_func_ot_set(fn, firstValue, secondValue, count, OP_TIMED_FINAL);
}

#ifndef FFX_PARTIAL_EE
/* Packet initialization sets the two arenas and caches channels
 * 0, 1, 2, 8 and 9 before any effect draw is queued. */
u8 *g_OpEffectPacketBufPtr PAL_DATA("op_effect_base") = 0;
u8 *g_OpEffectPacketCursor PAL_DATA("op_effect_cursor") = 0;
u8 *g_OpEffectPacketEnd PAL_DATA("op_effect_end") = 0;
sptr g_OpGlobalPacketBufPtr PAL_DATA("op_global_base") = 0;
sptr g_OpGlobalPacketCursor PAL_DATA("op_global_cursor") = 0;
DmaChannel *g_OpDmaVif0 PAL_DATA("op_dma_vif0") = 0;
DmaChannel *g_OpDmaVif1 PAL_DATA("op_dma_vif1") = 0;
DmaChannel *g_OpDmaGif PAL_DATA("op_dma_gif") = 0;
DmaChannel *g_OpDmaFromSpr PAL_DATA("op_dma_from_spr") = 0;
DmaChannel *g_OpDmaToSpr PAL_DATA("op_dma_to_spr") = 0;
#endif
