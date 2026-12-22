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
extern u64 g_GsEnvFrameEntry;

void op_init_draw(void)
{
    ops_init_draw_work();
    func_002B1F88();
    ops_init_spr();
}

extern u64 g_OpGsZbufReg;
extern s32 D_003F3824;
extern s32 D_003F3828;
extern s16 g_OpOtDrawTime;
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
extern s16 _op_g_OpOtDrawTime[3] __asm__("g_OpOtDrawTime");
extern s16 g_OpLoopEndSyncH[3];
extern DmaChannel *g_OpDmaVif0;
extern DmaChannel *g_OpDmaVif1;
extern DmaChannel *g_OpDmaFromSpr;
extern DmaChannel *g_OpDmaToSpr;
extern u32 g_OpInitDrawColor;
extern float D_006F2E50[4];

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
    _op_g_OpOtDrawTime[2] = 0;
    _op_g_OpOtDrawTime[1] = 0;
    _op_g_OpOtDrawTime[0] = 0;
    g_OpDmaVif0 = sceDmaGetChan(0);
    g_OpDmaVif1 = sceDmaGetChan(1);
    g_OpDmaGif = sceDmaGetChan(2);
    g_OpDmaFromSpr = sceDmaGetChan(8);
    g_OpDmaToSpr = sceDmaGetChan(9);
    g_OpInitDrawColor = 0x80808080;
    D_006F2E50[3] = 1.0f;
    D_006F2E50[2] = 1.0f;
    D_006F2E50[1] = 1.0f;
    D_006F2E50[0] = 1.0f;
    for (i = 0; i < OP_TIMED_CAPACITY; i++) {
        g_OpTimedActiveIds[i] = -1;
        g_OpTimedCallbacks[i].fn = 0;
    }
}

void func_002B1F88(void) {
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
    func_002DA610(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, buf);
    func_002DA610(0, 0);
}

void op_random_seed(void)
{
    register int seed __asm__("$3") = func_002EFD78();

    __asm__ volatile("qmtc2.ni %0, $vf31\n"
                     "vrinit   R, $vf31x"
                     :
                     : "r"(seed));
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

/* INLINE_ASM: Kick GIF DMA channel 2 in chain mode from uncached buffer `buf + 0x100`.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): dead `li $3, 4` (unused channel-2 mask) emitted
 * verbatim in both op_vram_clear and op_vram_fill_rgb — impossible from C at -O2 — plus fixed
 * $5=(buf + 0x80000100), $2=0x10008000 base with 0x2020/0x2030/0x2000 offsets, and $4=0x105
 * (matching the inline DMA kick template in op_md_vu0.h).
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

void op_vram_clear(s32 x0, s32 n)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    s32 xr = x0;
    u16 x;
    u8 *buf;
    u8 *p;
    register u32 k0 __asm__("$4");
    u8 *tex;
    register u8 *qb __asm__("$20"); /* DEBT(REG) */
    u8 *c;
    s32 k;
    s32 i;
    s32 lim;
    s32 next;

    buf = (u8 *)op_spr_alloc(0xC00);
    x = xr;
    sceGsSetDefLoadImage(buf, (s16)x, 1, 0, 0, 0, 0x10, 0x10);
    {
        /* DEBT(ORDER): the two constants are built interleaved */
        u32 k1;
        k1 = 0x80000000;
        k0 = 0x30000000;
        k1 |= 0x800;
        p = buf + 0x100;
        tex = buf + k1;
        k0 |= 5;
        __asm__("" : "+r"(k1), "+r"(k0), "+r"(p));
        *(u32 *)p = k0;
        __asm__("");
    }
    *(u32 *)(p + 4) = (u32)(buf - (u8 *)0x80000000);
    __asm__(""); /* DEBT(ORDER) */
    c = (u8 *)(DMA_SCRATCHPAD_CPU(tex) + 0x3F0);
    for (k = 0x3F0; k >= 0; k -= 0x10) {
        *(u_long128 *)c = 0;
        c -= 0x10;
    }
    if (n / 32 > 0) {
        i = 0;
        qb = buf + 0x110;
        /* DEBT(FAKE): do-while with the bound recomputed by hand at the bottom (see below) */
        do {
        register s32 j __asm__("$3"); /* DEBT(REG) */
        register u64 tag __asm__("$8"); /* DEBT(REG): constants rebuilt on every pass, not hoisted */
        u64 regs;
        func_002DA610(0, 0);
        next = i + 1;
        tag = 0x2000000000000001ULL;
        regs = 0xEEEE;
        __asm__ volatile("" : "+r"(regs));
        p = qb;
        for (j = 7; j >= 0; j--) {
            /* DEBT(REG): the tag words are rebuilt in $4 on every iteration (not hoisted) */
            MMI_SQ_ZERO(0, p);
            k0 = 0x10000004;
            *(u32 *)p = k0;
            __asm__(""); /* DEBT(ORDER) */
            *(u_long128 *)(p + 0x20) = *(u_long128 *)(buf + 0x10);
            *(u64 *)(p + 0x10) = tag;
            *(u64 *)(p + 0x18) = regs;
            *(u_long128 *)(p + 0x30) = *(u_long128 *)(buf + 0x40);
            __asm__(""); /* DEBT(ORDER) */
            *(u16 *)(p + 0x24) = x;
            __asm__(""); /* DEBT(ORDER) */
            *(u_long128 *)(p + 0x40) = *(u_long128 *)(buf + 0x50);
            MMI_SQ_ZERO(0x50, p);
            k0 = 0x30000040;
            __asm__("");
            *(u32 *)(p + 0x50) = k0;
            *(u32 *)(p + 0x54) = (u32)(uptr)tex;
            __asm__(""); /* DEBT(ORDER) */
            x += 4;
            p += 0x60;
        }
        MMI_SQ_ZERO(0, p);
        {
            /* DEBT(ORDER): DMA channel kick of the original asm block: order preserved,
             * including its unused `li $3, 4` */
            u32 addr;
            volatile u32 *d; /* volatile: DMA D0_CHCR (VIF0) (HW MMIO) */
            u32 chcr;
            k0 = 0x70000000;
            *(u32 *)p = k0;
            __asm__("");
            addr = 0x80000100;
            addr = (u32)(uptr)buf + addr;
            __asm__ volatile("" : "+r"(addr));
            d = (volatile u32 *)0x10008000; /* volatile: DMA D0_CHCR (VIF0) (HW MMIO) */
            __asm__ volatile("" : "+r"(d));
            j = 4;
            __asm__ volatile("" : "+r"(j));
            chcr = 0x105;
            __asm__ volatile("" : "+r"(chcr));
            d[0x2020 / 4] = 0;
            d[0x2030 / 4] = addr;
            d[0x2000 / 4] = chcr;
            {
                /* DEBT(REG): n / 32 spelled out, with its -1 in $6 as in the original */
                register s32 ge __asm__("$6");
                s32 l;
                __asm__("");
                ge = -1;
                l = n + 31;
                __asm__ volatile("" : "+r"(l));
                ge = ge < n;
                i = next;
                if (ge) {
                    l = n;
                }
                lim = l >> 5;
            }
        }
        } while (i < lim);
    }
    func_002DA610(0, 0);
    op_spr_free(0xC00);
}


void op_vram_fill_rgb(s32 x, s32 n, s32 col, s32 y)
{
    u_long128 pad[12]; /* DEBT(FAKE): unused 0xC0-byte local area of the original frame */
    u8 *buf = (u8 *)op_spr_alloc(0xC00);
    u32 *p;
    u8 *tex;
    sptr c;
    sptr end;
    s8 r, g, b;
    s32 i;
    s32 lim;
    s32 next;

    sceGsSetDefLoadImage(buf, (s16)x, 1, (s16)y, 0, 0, 0x10, 0x10);
    {
        /* DEBT(ORDER): the two constants are built interleaved */
        u32 k1;
        u32 k0;
        k1 = 0x80000000;
        k0 = 0x30000000;
        k1 |= 0x800;
        p = (u32 *)(buf + 0x100);
        tex = buf + k1;
        k0 |= 5;
        __asm__("" : "+r"(k1), "+r"(k0), "+r"(p));
        p[0] = k0;
        __asm__("");
    }
    p[1] = buf - (u8 *)0x80000000;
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
    if (n / 32 > 0) {
        i = 0;
        /* DEBT(FAKE): do-while with the bound recomputed by hand at the bottom (see below) */
        do {
        u8 *q;
        register s32 j __asm__("$3"); /* DEBT(REG) */
        u64 tag;
        u64 regs;
        u32 k;
        func_002DA610(0, 0);
        next = i + 1;
        tag = 0x2000000000000001ULL;
        regs = 0xEEEE;
        q = buf + 0x110;
        for (j = 7; j >= 0; j--) {
            MMI_SQ_ZERO(0, q);
            k = 0x10000004;
            *(u32 *)q = k;
            __asm__ volatile("" : "+r"(tag), "+r"(regs) :  : "memory"); /* DEBT(ORDER) */
            *(u_long128 *)(q + 0x20) = *(u_long128 *)(buf + 0x10);
            *(u64 *)(q + 0x10) = tag;
            *(u64 *)(q + 0x18) = regs;
            *(u_long128 *)(q + 0x30) = *(u_long128 *)(buf + 0x40);
            __asm__(""); /* DEBT(ORDER) */
            *(u16 *)(q + 0x24) = x;
            __asm__(""); /* DEBT(ORDER) */
            *(u_long128 *)(q + 0x40) = *(u_long128 *)(buf + 0x50);
            MMI_SQ_ZERO(0x50, q);
            k = 0x30000030;
            *(u32 *)(q + 0x50) = k;
            __asm__(""); /* DEBT(ORDER) */
            *(u32 *)(q + 0x54) = (u32)(uptr)tex;
            x += 4;
            q += 0x60;
        }
        MMI_SQ_ZERO(0, q);
        {
            k = 0x70000000;
            *(u32 *)q = k;
            OP_GIF_DMA_KICK(buf);
            {
                /* DEBT(REG): n / 32 spelled out, with its -1 in $6 as in the original */
                register s32 ge __asm__("$6");
                s32 l;
                ge = -1;
                l = n + 31;
                __asm__ volatile("" : "+r"(l));
                ge = ge < n;
                i = next;
                if (ge) {
                    l = n;
                }
                lim = l >> 5;
            }
        }
        } while (i < lim);
    }
    func_002DA610(0, 0);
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
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(p));
    func_002DA610(0, 0);
    op_spr_free(0x100);
}

/* DEBT(TYPE): called as int functions (no prototype in the original), their prototypes return void */
int _m2c_op_ot_draw_op_func_final_run() __asm__("op_func_final_run");
int _m2c_op_ot_draw_op_func_before_wot_run() __asm__("op_func_before_wot_run");
void op_ot_draw(void) {
    s32 temp_18;

    D_003F3828 = 0;
    D_003F3824 = 0;
    op_func_before_ot_run();
    temp_18 = *(volatile s32 *)0x10000000 & 0xFFFF; /* volatile: EE T0_COUNT (HW MMIO) */
    op_et_tex_load();
    op_tex_pool_load();
    func_002DA610(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketMain);
    func_002DA610(0, 0);
    pppCallbackListRun(&g_pppOtList);
    op_func_after_ot3d_run();
    func_002DA610(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketAfterPpp);
    if (D_00703FF0.b[7] != 0) {
        op_wot_chain_init();
    }
    _m2c_op_ot_draw_op_func_before_wot_run();
    if (D_00703FF0.b[7] != 0) {
        func_002DA610(0, 0);
        FlushCache(0);
        sceDmaSend(g_OpDmaGif, g_OpWotBucket);
    }
    func_002DA610(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, g_OpOtBucketLast);
    func_002DA610(0, 0);
    _m2c_op_ot_draw_op_func_final_run();
    g_OpOtDrawTime = *(volatile s32 *)0x10000000 - temp_18; /* volatile: EE T0_COUNT (HW MMIO) */
}


/* A DMA NEXT tag occupies the entire 16-byte bucket before its links are filled. */
static inline void init_bucket_tag(OpChain10 *bucket, u_long128 tag)
{
    *(volatile u_long128 *)bucket = tag; /* DEBT(CAST): emit one aligned quadword store. */
    __asm__(""); /* DEBT(ORDER): write the full tag before linking it. */
}

void op_ot_chain_init(void)
{
    OpChain10 *next;
    OpChain10 *bucket;
    s32 remaining;
    u_long128 val;
    register u_long128 *p1 __asm__("$3"); /* DEBT(REG): address the first and last end tags through v1. */
    u_long128 end;
    u_long128 *p2;

    bucket = g_OpOtBucketMain;
    val = 0x20000000;
    remaining = 0x103A;
    do {
        init_bucket_tag(bucket, val);
        next = bucket + 1;
        bucket->last = bucket;
        bucket->next = next;
        remaining -= 1;
        bucket = next;
        __asm__(""); /* DEBT(ORDER): keep the bucket advance out of the branch delay slot. */
    } while (remaining >= 0);
    p1 = &g_OpModelOrderingTableEndTag;
    end = 0x70000000;
    *p1 = end;
    __asm__(""); /* DEBT(ORDER): finish this end tag before loading the next address. */
    p2 = &g_OpWotChainEndTag;
    *p2 = end;
    __asm__(""); /* DEBT(ORDER): finish this end tag before loading the next address. */
    p1 = &g_OpOtBucketLastEndTag;
    *p1 = end;
}

void op_wot_chain_init(void) {
    OpChain10 *next;
    OpChain10 *bucket;
    s32 remaining;
    u_long128 val;

    bucket = g_OpWotBucket;
    val = 0x20000000;
    remaining = 0x1022;
    do {
        init_bucket_tag(bucket, val);
        next = bucket + 1;
        bucket->next = next;
        bucket->last = bucket;
        remaining -= 1;
        bucket = next;
        __asm__(""); /* DEBT(ORDER): keep the bucket advance out of the branch delay slot. */
    } while (remaining >= 0);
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

static inline void link_ordered_packet(OpChain10 *pkt_, int priority, OpChain10 *table, int limit)
{
    /* DEBT(REG): Scale the bucket index in v1. */
    register int p __asm__("$3") = priority;
    /* DEBT(REG): Form the bucket address in v0. */
    register OpBucket10 *head __asm__("$2");
    /* DEBT(REG): Reuse a1 for the tail once the packet length is stored. */
    register OpBucket10 *last __asm__("$5");
    OpBucket10 *pkt = (OpBucket10 *)pkt_;

    head = (OpBucket10 *)table;
    if (p >= limit) {
        p = limit - 1;
    }
    p <<= 4;
    head = (OpBucket10 *)(p + (sptr)head);

    last = head->last;
    last->next = pkt;
    /* DEBT(ORDER): Link the previous tail before setting the new packet link. */
    __asm__("");
    pkt->next = head + 1;
    head->last = pkt;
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
            *(volatile OpChain10 **)0x70003F80 = prev; /* volatile: EE scratchpad RAM (HW SPR) */
            *(volatile OpChain10 **)0x70003F90 = p; /* volatile: EE scratchpad RAM (HW SPR) */
            __asm__ volatile("sw $0, 0x0($0)");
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

void op_func_before_wot_run(void) {
    op_func_ot(OP_TIMED_BANK_2);
}

void op_func_final_run(void) {
    op_func_ot(OP_TIMED_BANK_3);
}

s32 op_func_ot_set(OpTimedHandler fn, void *arg0, void *arg1, u16 count, s32 bank)
{
    s8 *p = &g_OpTimedActiveIds[bank];
    s8 *end = p + OP_TIMED_BANK_SIZE;
    OpTimedCallback *e;
    s8 id;

    do {
        if (*p < 0) {
            goto search; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        p++;
    } while ((sptr)p < (sptr)end);
    return -1;
found:
    e->fn = fn;
    e->arg0 = arg0;
    e->arg1 = arg1;
    e->count = count;
    *p = id;
    return id;
search:
    e = &g_OpTimedCallbacks[bank];
    for (id = 0; id < OP_TIMED_BANK_SIZE; id++, e++) {
        if (e->fn == 0) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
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
