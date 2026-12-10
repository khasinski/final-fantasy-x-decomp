#include "p4_overlay.h"
#include "ffx/v6.h"
#include "ffx/w6.h"
#include "vu0.h"

typedef union {
    OpChain10 chain;
    u_long128 q;
    u_long64 d[2];
    u32 w[4];
} Word;
typedef struct {
    Word stq, rgbaq, xyzf2;
} PacketVertex;

typedef struct {
    struct {
        Word dma;
        Word gif;
        Word tex0;
        Word alpha;
        Word clamp;
    } header;
    PacketVertex vertex[3];
} ShardPacket;

typedef struct {
    u8 pad0[16];
    OpChain10 *buckets;
    u8 pad14[12];
    ShardPacket *packet;
    int count, drawn;
    u8 pad2C[0xD4];
    struct {
        Word dma;
        Word gif;
        Word tex0;
        Word alpha;
        Word test;
        Word zbuf;
        Word clamp;
    } setup;
} Scratch;
extern OpChain10 D_006F3B20[];
extern s32 D_006F2E60[6];
extern float D_004F4610[];
/* Rotate about Z, Y and X in sequence, then add translation to the final row. */
extern void func_002B5348(void *dst, void *src, void *rotation, void *translation);
extern void func_002B56D8(void *, void *, void *);
extern void func_002B52C0(void *dst, void *src, void *rotation);

#define APPLY(dst, src, a, b, c, d, w)                                                                       \
    VU0_OP("vmulax.xyzw ACC, $vf" #a ", $vf" #src "x");                                                      \
    VU0_OP("vmadday.xyzw ACC, $vf" #b ", $vf" #src "y");                                                     \
    VU0_OP("vmaddaz.xyzw ACC, $vf" #c ", $vf" #src "z");                                                     \
    VU0_OP("vmaddw.xyzw $vf" #dst ", $vf" #d ", $vf" #w "w")
#define PROJECT(i)                                                                                           \
    APPLY(i, i, 20, 21, 22, 23, 0);                                                                          \
    VU0_OP("vdiv Q, $vf0w, $vf" #i "w");                                                                     \
    VU0_OP("vwaitq");                                                                                        \
    VU0_OP("vmulq.xyzw $vf" #i ", $vf" #i ", Q")

static inline void shard_vertices(P4Shard *p, int life)
{
    VU0_QMTC2(10, life);
    VU0_OP("vitof12.xyzw $vf10, $vf10");
    VU0_LQC2(18, 240, p);
    APPLY(23, 18, 24, 25, 26, 27, 0);
    VU0_LQC2(20, 192, p);
    VU0_LQC2(21, 208, p);
    VU0_LQC2(22, 224, p);
    APPLY(20, 20, 28, 29, 30, 31, 20);
    APPLY(21, 21, 28, 29, 30, 31, 21);
    APPLY(22, 22, 28, 29, 30, 31, 22);
    APPLY(23, 23, 28, 29, 30, 31, 23);
    VU0_LQC2(15, 16, p);
    VU0_LQC2(16, 32, p);
    VU0_LQC2(17, 48, p);
    VU0_OP("vmove.w $vf15, $vf0");
    VU0_OP("vmove.w $vf16, $vf0");
    VU0_OP("vmove.w $vf17, $vf0");
    PROJECT(15);
    PROJECT(16);
    PROJECT(17);
}
static inline void shard_material(P4Shard *p, ShardPacket *out, u_long64 mask, int one)
{

    u_long128 a, b, c;

    u_long64 uv0, uv1, uv2;
    uv0 = p->uv[0];
    uv1 = p->uv[1];
    uv2 = p->uv[2];
    uv0 &= mask;
    uv1 &= mask;
    uv2 &= mask;
    MMI_OP2Z("pextlh", a, uv0);
    MMI_OP2Z("pextlh", b, uv1);
    MMI_OP2Z("pextlh", c, uv2);
    MMI_OP3("pcpyld", a, one, a);
    MMI_OP3("pcpyld", b, one, b);
    MMI_OP3("pcpyld", c, one, c);
    VU0_QMTC2(1, a);
    VU0_QMTC2(2, b);
    VU0_QMTC2(3, c);
    VU0_OP("vitof12.xyz $vf1, $vf1");
    VU0_OP("vitof12.xyz $vf2, $vf2");
    VU0_OP("vitof12.xyz $vf3, $vf3");
    VU0_OP("vmulw.xyz $vf4, $vf1, $vf15w");
    VU0_OP("vmulw.xyz $vf5, $vf2, $vf16w");
    VU0_OP("vmulw.xyz $vf6, $vf3, $vf17w");
    VU0_SQC2(4, 80, out);
    VU0_SQC2(5, 128, out);
    VU0_SQC2(6, 176, out);
    {
        /* DEBT(ORDER): Load the three packed RGBA words in vertex order before expanding their channels. */
        const volatile u32 *colors = p->col;
        u32 c0 = colors[0];
        u32 c1 = colors[1];
        u32 c2 = colors[2];
        MMI_OP2Z("pextlb", a, c0);
        MMI_OP2Z("pextlb", b, c1);
        MMI_OP2Z("pextlb", c, c2);
    }
    MMI_OP2Z("pextlh", a, a);
    MMI_OP2Z("pextlh", b, b);
    MMI_OP2Z("pextlh", c, c);
    VU0_QMTC2(4, a);
    VU0_QMTC2(5, b);
    VU0_QMTC2(6, c);
    VU0_OP("vitof0.xyzw $vf4, $vf4");
    VU0_OP("vitof0.xyzw $vf5, $vf5");
    VU0_OP("vitof0.xyzw $vf6, $vf6");
    VU0_OP("vmulx.w $vf4, $vf4, $vf10x");
    VU0_OP("vmulx.w $vf5, $vf5, $vf10x");
    VU0_OP("vmulx.w $vf6, $vf6, $vf10x");
    VU0_OP("vftoi0.xyzw $vf1, $vf4");
    VU0_OP("vftoi0.xyzw $vf2, $vf5");
    VU0_OP("vftoi0.xyzw $vf3, $vf6");
    VU0_SQC2(1, 96, out);
    VU0_SQC2(2, 144, out);
    VU0_SQC2(3, 192, out);
}

static inline OpChain10 *shard_bucket(ShardPacket *out, u_long128 mask, Scratch *scratch)
{
    u_long128 a, b, c;
    int quotient;
    /* DEBT(REG): PMFLO writes the low depth quotient to v0 before the bucket range check. */
    register int depth __asm__("$2");
    OpChain10 *head;
    VU0_OP("vftoi4.xyz $vf15, $vf15");
    VU0_OP("vftoi4.xyz $vf16, $vf16");
    VU0_OP("vftoi4.xyz $vf17, $vf17");
    VU0_QMFC2(a, 15);
    VU0_QMFC2(b, 16);
    VU0_QMFC2(c, 17);
    MMI_OP3("pand", a, a, mask);
    MMI_OP3("pand", b, b, mask);
    MMI_OP3("pand", c, c, mask);
    out->vertex[0].xyzf2.q = a;
    out->vertex[1].xyzf2.q = b;
    out->vertex[2].xyzf2.q = c;
    /* Sum the three projected vectors lane-wise, then move the Z sum
     * to the low word for signed conversion to an ordering-table bucket. */
    MMI_OP3("paddw", a, a, b);
    MMI_OP3("paddw", a, a, c);
    MMI_OP2("pexew", a, a);
    /* PDIVW writes both LO lanes. Track its low quotient across the header copy. */
    __asm__ volatile("pdivw %1, %2" : "=l"(quotient) : "r"(a), "r"(0x9000) : "hi", "hi1", "lo1");
    {
        /* The projected XYZ values are dead. Reuse their three quadwords for GIF, TEX and blend. */
        u_long128 chain, clamp;
        chain = scratch->setup.dma.q;
        a = scratch->setup.gif.q;
        b = scratch->setup.tex0.q;
        c = scratch->setup.alpha.q;
        clamp = scratch->setup.clamp.q;
        out->header.dma.q = chain;
        out->header.gif.q = a;
        out->header.tex0.q = b;
        out->header.alpha.q = c;
        out->header.clamp.q = clamp;
    }
    __asm__ volatile("pmflo %0" : "=r"(depth) : "l"(quotient));
    if ((unsigned)depth >= 4096) {
        if (depth < 0)
            depth = 0;
        else
            depth = 4095;
    }
    /* DEBT(FAKE): The handwritten packet loop traps on signed bucket-address overflow. */
    __asm__ volatile("add %0, %1, %2" : "=r"(head) : "r"(scratch->buckets), "0"(depth * sizeof(*head)));
    return head;
}

static inline void shard_cylindrical_translation(float *dst, float radius, float height, float angle)
{
    int phase = (int)angle & 4095;
    float x = D_004F4610[phase] * radius;
    phase = (phase + 1024) & 4095;
    dst[0] = x;
    dst[1] = height;
    dst[2] = D_004F4610[phase] * radius;
}

void SHARD_DRAW(P4Thread *thread, P4List *argument)
{
    /* DEBT(REG): Keep the draw list in s7 across both passes for the packet update and draw-off call. */
    register P4List *list __asm__("$23") = argument;
    /* DEBT(REG): Keep the effect parameters in s5 from matrix setup through completion. */
    register P4Prm *prm __asm__("$21") = thread->prm;
    void *local = thread->local;
    Scratch *s;
    P4Shards *set;
    P4Shard *p, *first;
    ShardPacket *out;

    int remaining, count, n, i;
    int one;
    unsigned int flagsForClamp;
    u_long128 xyz_mask;

    u_long64 uv_mask, wide_mask;
    op_unit_m_scale(local, prm->scale * (1.0f / 2097152));
    func_002B5348(local, local, prm->rotation, prm->position);
    {
        void *world = opus_local_get((ScriptThread *)thread, (ScriptSub *)prm);
        func_002B56D8(thread->world, thread->parent, world);
    }
    s = func_002B3888(512);
    {

        u_long64 flags = SCE_GIF_SET_TAG(1, 1, 1, 0x5b, 0, 12);
        /* DMA NEXT transfers the quadwords following its own tag. */
        u_long64 chain = (2u << 28) | (sizeof(ShardPacket) / sizeof(Word) - 1);
        u_long128 defaultTest, defaultZbuf;

        const u8 *alphaBytes;
        int fixedAlpha;
        defaultTest = D_006F2CE0[6];
        s->setup.gif.d[0] = flags;
        s->setup.dma.d[0] = chain;
        /* Three A+D writes, then ST, RGBAQ and XYZF2 for each triangle vertex. */
        s->setup.gif.d[1] = 0x412412412eeeUL;
        set = prm->shards;
        s->setup.tex0.d[0] = set->tex0;
        s->setup.tex0.d[1] = GS_REG_TEX0_1;
        alphaBytes = (const u8 *)&set->alpha;
        s->setup.alpha.w[0] = alphaBytes[0];
        fixedAlpha = alphaBytes[1];
        s->setup.test.q = defaultTest;
        s->setup.alpha.w[1] = fixedAlpha;
        defaultZbuf = D_006F2CE0[3];
        s->setup.alpha.d[1] = GS_REG_ALPHA_1;
        flagsForClamp = set->flags;
        s->setup.zbuf.q = defaultZbuf;
    }
    /* GS CLAMP_1 repeats both texture axes when bit 2 is set. */
    if (flagsForClamp & 4)
        s->setup.clamp.d[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    else {
        int clampBothAxes = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        s->setup.clamp.d[0] = clampBothAxes;
    }
    s->buckets = D_006F3B20;
    first = set->shard;
    remaining = set->count;
    s->setup.clamp.d[1] = GS_REG_CLAMP_1;
    p = first;
    while (remaining > 0) {
        if (!thread->freeze) {
            p->vel[0] += p->acc[0];
            p->vel[1] += p->acc[1];
            p->vel[2] += p->acc[2];
            p->rvel[0] += p->racc[0];
            p->rvel[1] += p->racc[1];
            p->rvel[2] += p->racc[2];
            p->pos[0] += p->vel[0];
            p->pos[1] += p->vel[1];
            p->pos[2] += p->vel[2];
            p->rot[0] += p->rvel[0];
            p->rot[1] += p->rvel[1];
            p->rot[2] += p->rvel[2];
            p->life = (s32)((u32)p->life + p->wait);
        }
        func_002B52C0(p->mtx, local, p->rot);
        switch (set->mode) {
        case P4_SHARD_CARTESIAN:
            p->mtx[3][0] = p->pos[0];
            p->mtx[3][1] = p->pos[1];
            p->mtx[3][2] = p->pos[2];
            break;
        case P4_SHARD_CYLINDRICAL: {
            shard_cylindrical_translation(p->mtx[3], p->pos[0], p->pos[1], p->pos[2]);
        }
        }
        ++p;
        --remaining;
    }
    p = first;
    s->packet = list->packet;
    /* DEBT(ORDER): Store the packet cursor in scratch before loading the shard count. */
    __asm__ volatile("" : : "m"(s->packet));
    count = set->count;
    s->drawn = 0;
    s->count = count;
    VU0_LQC2(28, 192, thread);
    VU0_LQC2(29, 208, thread);
    VU0_LQC2(30, 224, thread);
    VU0_LQC2(31, 240, thread);
    VU0_LQC2(24, 128, thread);
    VU0_LQC2(25, 144, thread);
    VU0_LQC2(26, 160, thread);
    VU0_LQC2(27, 176, thread);
    one = 4096;
    uv_mask = 0xffffffffUL;
    wide_mask = (uv_mask << 32) | uv_mask;
    /* DEBT(ORDER): Pack the XYZ lane mask before entering the draw loop, as in the original. */
    MMI_OP3V("pcpyld", xyz_mask, uv_mask, wide_mask);
    n = 0;
    i = s->count;
    out = s->packet;
    if (i)
        do {
            int life = p->life;
            if (life > 0) {
                OpChain10 *head, *prev;
                shard_vertices(p, life);
                shard_material(p, out, uv_mask, one);
                head = shard_bucket(out, xyz_mask, s);

                /* Append this DMA packet to the bucket and link to the next bucket. */
                prev = head->last;
                head->last = &out->header.dma.chain;
                /* DEBT(ORDER): Update the bucket tail before advancing head to the next bucket. */
                __asm__ volatile("" : "+r"(head) : "m"(head->last));
                prev->next = out;
                out->header.dma.chain.next = head + 1;
                n++;
                ++out;
            }
            /* DEBT(FAKE): The original packet loop uses a trapping signed decrement. */
            __asm__ volatile("addi %0, %0, -1" : "+r"(i));
            p++;
        } while (i > 0);
    s->packet = out;
    s->drawn = n;
    {
        s32 *shardStats = &D_006F2E60[1];
        shardStats[0] += (u32)count;
        shardStats[3] += (u32)s->drawn;
    }
    /* DEBT(ORDER): Finish updating draw statistics before reloading the packet cursor for the caller. */
    __asm__ volatile("" : "+m"(s->packet) : "m"(D_006F2E60[1]), "m"(D_006F2E60[4]));
    list->packet = s->packet;
    if (!s->drawn) {
        prm->flags |= prm->param->completionFlags;
        opus_draw_off(&list->ids, thread->draw_id);
        thread->drawCount--;
    }
    func_002B39C0(512);
}
