/* Shard effect draw: advance every shard, rebuild its matrix, then emit one textured GS triangle per live shard
 * into the depth-sorted DMA bucket table.  Byte-identical in 129 battle-effect containers. */
#include "shared/draw/mesh/shard_types.h"
#include "vu0_overlay.h"
#include "ffx/particle_work_ext.h"
#include "ffx/menu_to_ext.h"

/* Match the doubleword type of P4Shards.tex0 throughout the packet. */
typedef unsigned long long ShardGsWord;

typedef union {
    OpChain10 chain;
    u_long128 q;
    ShardGsWord d[2];
    u32 w[4];
} Word;
typedef struct {
    Word stq, rgbaq, xyzf2;
} PacketVertex;

/* One DMA packet per shard: chain tag, GIF tag, TEX0/ALPHA/CLAMP A+D writes and three vertices (224 bytes). */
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

/* Scratchpad work area.  The packet loop reads and writes the bucket table and packet cursor as plain words. */
typedef struct {
    u8 pad0[16];
    uptr buckets;               /* address of the ordering table, OpChain10 [] */
    u8 pad14[12];
    uptr packet;                /* address of the next free ShardPacket */
    int count, drawn;
    u8 pad2C[0xD4];
    /* Packet header template, copied in front of every shard triangle. */
    struct {
        ShardGsWord dma[2];
        ShardGsWord gif[2];
        ShardGsWord tex0[2];
        u32 alpha[2];
        ShardGsWord alphaReg;
        u_long128 test;
        u_long128 zbuf;
        ShardGsWord clamp[2];
    } setup;
} Scratch;
extern OpChain10 g_OpModelOrderingTable[];
extern s32 g_OpDrawStats[6];
extern float eff_sin_t[];
/* Rotate about Z, Y and X in sequence, then add translation to the final row. */
extern void op_rt_m(void *dst, void *src, void *rotation, void *translation);
extern void op_mul_m(void *, void *, void *);
extern void op_rot_m(void *dst, void *src, void *rotation);

#if VU0_ASM
/* ACC-based 4x4 transform of one row: dst = a*src.x + b*src.y + c*src.z + d*w.w */
#define SHARD_APPLY(dst, src, a, b, c, d, w)                                                                 \
    "vmulax.xyzw ACC, $vf" #a ", $vf" #src "x\n\t"                                                           \
    "vmadday.xyzw ACC, $vf" #b ", $vf" #src "y\n\t"                                                          \
    "vmaddaz.xyzw ACC, $vf" #c ", $vf" #src "z\n\t"                                                          \
    "vmaddw.xyzw $vf" #dst ", $vf" #d ", $vf" #w "w\n\t"

/* Transform a vertex by the shard matrix and divide by w. */
#define SHARD_PROJECT(i)                                                                                     \
    SHARD_APPLY(i, i, 20, 21, 22, 23, 0)                                                                     \
    "vdiv Q, $vf0w, $vf" #i "w\n\t"                                                                          \
    "vwaitq\n\t"                                                                                             \
    "vmulq.xyzw $vf" #i ", $vf" #i ", Q\n\t"

#ifdef DRAW_SHARDS_NO_DELAY_SLOTS
#define SHARD_LOAD_OUT_AND_CHECK                                                                             \
    "lw %1, 0x20(%2)\n\t"                                                                                    \
    "beqz $14, 5f\n\t"                                                                                       \
    "nop\n"
#define SHARD_CLAMP_MAX                                                                                      \
    "addiu $2, $0, 4095\n\t"                                                                                 \
    "b 3f\n\t"                                                                                               \
    "nop\n\t"                                                                                                \
    "nop\n"
#define SHARD_LOOP_END                                                                                       \
    "addiu %0, %0, 256\n\t"                                                                                  \
    "bgtz $14, 1b\n\t"                                                                                       \
    "nop\n\t"                                                                                                \
    "nop\n"
#else
#define SHARD_LOAD_OUT_AND_CHECK                                                                             \
    "beqz $14, 5f\n\t"                                                                                       \
    "lw %1, 0x20(%2)\n"
#define SHARD_CLAMP_MAX                                                                                      \
    "b 3f\n\t"                                                                                               \
    "addiu $2, $0, 4095\n\t"                                                                                 \
    "nop\n"
#define SHARD_LOOP_END                                                                                       \
    "bgtz $14, 1b\n\t"                                                                                       \
    "addiu %0, %0, 256\n\t"                                                                                  \
    "nop\n"
#endif

/* INLINE_ASM: Transform every live shard, build its GS triangle packet (STQ/RGBAQ/XYZF2), compute its depth
 * bucket via pdivw overlapped with the header quadword copy, and link it into the ordering table.
 * Consumes shard array p, scratchpad s, and preloaded thread world ($vf28..$vf31) / local ($vf24..$vf27)
 * matrices; updates s->packet and s->drawn.
 * Evidence: trapping add/addi arithmetic, explicit nop padding, .set noreorder delay-slot placement,
 * COP2 macro-mode and MMI instructions, and fixed scratch registers ($2..$6, $10..$14) across the loop. */
#define DRAW_SHARDS_EMIT_PACKETS(p, out, s)                                                                  \
    __asm__ volatile(                                                                                        \
        ".set noreorder\n\t"                                                                                 \
        "addiu $12, $0, 0x1000\n\t"                                                                          \
        "lui $10, 0xffff\n\t"                                                                                \
        "dsrl32 $10, $10, 0\n\t"                                                                             \
        "dsll32 $11, $10, 0\n\t"                                                                             \
        "or $11, $11, $10\n\t"                                                                               \
        "pcpyld $11, $10, $11\n\t"                                                                           \
        "move $13, $0\n\t"                                                                                   \
        "lw $14, 0x24(%2)\n\t"                                                                               \
        SHARD_LOAD_OUT_AND_CHECK                                                                             \
        "1:\n\t"                                                                                             \
        "lw $2, 0xb0(%0)\n\t"                                                                                \
        "blez $2, 4f\n\t"                                                                                    \
        "nop\n\t"                                                                                            \
        "nop\n\t"                                                                                            \
        /* Alpha scale = remaining life, fixed 12. */                                                        \
        "qmtc2 $2, $vf10\n\t"                                                                                \
        "vitof12.xyzw $vf10, $vf10\n\t"                                                                      \
        /* Shard matrix = shard rotation * effect local matrix, then * thread world matrix. */               \
        "lqc2 $vf18, 240(%0)\n\t"                                                                            \
        SHARD_APPLY(23, 18, 24, 25, 26, 27, 0)                                                               \
        "lqc2 $vf20, 192(%0)\n\t"                                                                            \
        "lqc2 $vf21, 208(%0)\n\t"                                                                            \
        "lqc2 $vf22, 224(%0)\n\t"                                                                            \
        SHARD_APPLY(20, 20, 28, 29, 30, 31, 20)                                                              \
        SHARD_APPLY(21, 21, 28, 29, 30, 31, 21)                                                              \
        SHARD_APPLY(22, 22, 28, 29, 30, 31, 22)                                                              \
        SHARD_APPLY(23, 23, 28, 29, 30, 31, 23)                                                              \
        "lqc2 $vf15, 16(%0)\n\t"                                                                             \
        "lqc2 $vf16, 32(%0)\n\t"                                                                             \
        "lqc2 $vf17, 48(%0)\n\t"                                                                             \
        "vmove.w $vf15, $vf0\n\t"                                                                            \
        "vmove.w $vf16, $vf0\n\t"                                                                            \
        "vmove.w $vf17, $vf0\n\t"                                                                            \
        SHARD_PROJECT(15)                                                                                    \
        SHARD_PROJECT(16)                                                                                    \
        SHARD_PROJECT(17)                                                                                    \
        /* ST = packed 16-bit UV (fixed 12) * Q, with Q = 1/w of the projected vertex. */                    \
        "lwu $2, 0x40(%0)\n\t"                                                                               \
        "lwu $3, 0x44(%0)\n\t"                                                                               \
        "lwu $4, 0x48(%0)\n\t"                                                                               \
        "and $2, $2, $10\n\t"                                                                                \
        "and $3, $3, $10\n\t"                                                                                \
        "and $4, $4, $10\n\t"                                                                                \
        "pextlh $2, $0, $2\n\t"                                                                              \
        "pextlh $3, $0, $3\n\t"                                                                              \
        "pextlh $4, $0, $4\n\t"                                                                              \
        "pcpyld $2, $12, $2\n\t"                                                                             \
        "pcpyld $3, $12, $3\n\t"                                                                             \
        "pcpyld $4, $12, $4\n\t"                                                                             \
        "qmtc2 $2, $vf1\n\t"                                                                                 \
        "qmtc2 $3, $vf2\n\t"                                                                                 \
        "qmtc2 $4, $vf3\n\t"                                                                                 \
        "vitof12.xyz $vf1, $vf1\n\t"                                                                         \
        "vitof12.xyz $vf2, $vf2\n\t"                                                                         \
        "vitof12.xyz $vf3, $vf3\n\t"                                                                         \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t"                                                                   \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t"                                                                   \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t"                                                                   \
        "sqc2 $vf4, 80(%1)\n\t"                                                                              \
        "sqc2 $vf5, 128(%1)\n\t"                                                                             \
        "sqc2 $vf6, 176(%1)\n\t"                                                                             \
        /* RGBAQ = vertex colour bytes, alpha scaled by the life factor. */                                  \
        "lw $2, 0(%0)\n\t"                                                                                   \
        "lw $3, 4(%0)\n\t"                                                                                   \
        "lw $4, 8(%0)\n\t"                                                                                   \
        "pextlb $2, $0, $2\n\t"                                                                              \
        "pextlb $3, $0, $3\n\t"                                                                              \
        "pextlb $4, $0, $4\n\t"                                                                              \
        "pextlh $2, $0, $2\n\t"                                                                              \
        "pextlh $3, $0, $3\n\t"                                                                              \
        "pextlh $4, $0, $4\n\t"                                                                              \
        "qmtc2 $2, $vf4\n\t"                                                                                 \
        "qmtc2 $3, $vf5\n\t"                                                                                 \
        "qmtc2 $4, $vf6\n\t"                                                                                 \
        "vitof0.xyzw $vf4, $vf4\n\t"                                                                         \
        "vitof0.xyzw $vf5, $vf5\n\t"                                                                         \
        "vitof0.xyzw $vf6, $vf6\n\t"                                                                         \
        "vmulx.w $vf4, $vf4, $vf10x\n\t"                                                                     \
        "vmulx.w $vf5, $vf5, $vf10x\n\t"                                                                     \
        "vmulx.w $vf6, $vf6, $vf10x\n\t"                                                                     \
        "vftoi0.xyzw $vf1, $vf4\n\t"                                                                         \
        "vftoi0.xyzw $vf2, $vf5\n\t"                                                                         \
        "vftoi0.xyzw $vf3, $vf6\n\t"                                                                         \
        "sqc2 $vf1, 96(%1)\n\t"                                                                              \
        "sqc2 $vf2, 144(%1)\n\t"                                                                             \
        "sqc2 $vf3, 192(%1)\n\t"                                                                             \
        /* XYZF2 = projected position, fixed 4, with the fog byte cleared. */                                \
        "vftoi4.xyz $vf15, $vf15\n\t"                                                                        \
        "vftoi4.xyz $vf16, $vf16\n\t"                                                                        \
        "vftoi4.xyz $vf17, $vf17\n\t"                                                                        \
        "qmfc2 $2, $vf15\n\t"                                                                                \
        "qmfc2 $3, $vf16\n\t"                                                                                \
        "qmfc2 $4, $vf17\n\t"                                                                                \
        "pand $2, $2, $11\n\t"                                                                               \
        "pand $3, $3, $11\n\t"                                                                               \
        "pand $4, $4, $11\n\t"                                                                               \
        "sq $2, 112(%1)\n\t"                                                                                 \
        "sq $3, 160(%1)\n\t"                                                                                 \
        "sq $4, 208(%1)\n\t"                                                                                 \
        /* Bucket = (z0 + z1 + z2) / 0x9000, divided while the header template is copied. */                 \
        "paddw $2, $2, $3\n\t"                                                                               \
        "paddw $2, $2, $4\n\t"                                                                               \
        "pexew $2, $2\n\t"                                                                                   \
        "ori $3, $0, 0x9000\n\t"                                                                             \
        "pdivw $2, $3\n\t"                                                                                   \
        "lq $3, 256(%2)\n\t"                                                                                 \
        "lq $4, 272(%2)\n\t"                                                                                 \
        "lq $5, 288(%2)\n\t"                                                                                 \
        "lq $6, 304(%2)\n\t"                                                                                 \
        "lq $2, 352(%2)\n\t"                                                                                 \
        "sq $3, 0(%1)\n\t"                                                                                   \
        "sq $4, 16(%1)\n\t"                                                                                  \
        "sq $5, 32(%1)\n\t"                                                                                  \
        "sq $6, 48(%1)\n\t"                                                                                  \
        "sq $2, 64(%1)\n\t"                                                                                  \
        "pmflo $2\n\t"                                                                                       \
        /* Clamp the bucket to 0..4095. */                                                                   \
        "sltiu $3, $2, 4096\n\t"                                                                             \
        "bnez $3, 3f\n\t"                                                                                    \
        "nop\n\t"                                                                                            \
        "slt $4, $2, $0\n\t"                                                                                 \
        "bnez $4, 2f\n\t"                                                                                    \
        "nop\n\t"                                                                                            \
        SHARD_CLAMP_MAX                                                                                      \
        "2:\n\t"                                                                                             \
        "move $2, $0\n"                                                                                      \
        "3:\n\t"                                                                                             \
        /* Append this DMA packet to the bucket and link to the next bucket. */                              \
        "sll $2, $2, 4\n\t"                                                                                  \
        "lw $3, 16(%2)\n\t"                                                                                  \
        "add $2, $3, $2\n\t"                                                                                 \
        "lw $3, 8($2)\n\t"                                                                                   \
        "sw %1, 8($2)\n\t"                                                                                   \
        "addiu $2, $2, 16\n\t"                                                                               \
        "sw %1, 4($3)\n\t"                                                                                   \
        "sw $2, 4(%1)\n\t"                                                                                   \
        "addiu $13, $13, 1\n\t"                                                                              \
        "addiu %1, %1, 224\n"                                                                                \
        "4:\n\t"                                                                                             \
        "addi $14, $14, -1\n\t"                                                                              \
        SHARD_LOOP_END                                                                                       \
        "5:\n\t"                                                                                             \
        "sw %1, 0x20(%2)\n\t"                                                                                \
        "sw $13, 0x28(%2)\n\t"                                                                               \
        ".set reorder"                                                                                       \
        : "+r"(p), "+r"(out)                                                                                 \
        : "r"(s)                                                                                             \
        : "$2", "$3", "$4", "$5", "$6", "$10", "$11", "$12", "$13", "$14", "memory")
#else
static inline void drawShards(const P4Shard *p, Scratch *s)
{
    ShardPacket *out = (ShardPacket *)s->packet;
    int left, i;

    s->drawn = 0;
    for (left = s->count; left > 0; left--, p++) {
        OpChain10 *bucket;
        s32 depth = 0;

        if (p->life <= 0) {
            continue;
        }
        /* shard to screen: thread world * effect local * shard */
        vu0m_apply_point(&vu0_regs.vf[23], &vu0_regs.vf[24], p->mtx[3]);
        vu0_regs.vf[23] = ovl_xform(28, vu0_regs.vf[23]);
        for (i = 0; i < 3; i++) {
            vu0_regs.vf[20 + i] = ovl_xform(28, vu0m_load(p->mtx[i]));
        }
        vu0m_copy(&out->header.dma, s->setup.dma);
        vu0m_copy(&out->header.gif, s->setup.gif);
        vu0m_copy(&out->header.tex0, s->setup.tex0);
        vu0m_copy(&out->header.alpha, s->setup.alpha);
        vu0m_copy(&out->header.clamp, s->setup.clamp);
        for (i = 0; i < 3; i++) {
            Vu0Vec v = vu0m_load(p->rel[i]), st, color = vu0m_itofv(vu0m_unpack_u8x4(p->col[i]), 0, 4);

            v.f[3] = 1.0f;
            v = ovl_xform(20, v);
            v = vu0m_scalev(v, vu0m_div(1.0f, v.f[3]), 4);
            /* the original scales by w after the division, which is 1 */
            st = vu0m_scalev(vu0m_vec((p->uv[i] & 0xFFFF) / 4096.0f, (p->uv[i] >> 16) / 4096.0f, 1.0f, 0.0f), v.f[3], 3);
            color.f[3] *= p->life / 4096.0f;
            vu0m_store(&out->vertex[i].stq, st);
            vu0m_store(&out->vertex[i].rgbaq, vu0m_ftoiv(color, 0, 4));
            ovl_put_screen_point(&out->vertex[i].xyzf2, v);
            depth += out->vertex[i].xyzf2.w[2];
        }
        depth /= 0x9000;
        bucket = (OpChain10 *)s->buckets + (depth < 0 ? 0 : depth > 4095 ? 4095 : depth);
        bucket->last->next = (void *)out;
        bucket->last = (void *)out;
        out->header.dma.chain.next = bucket + 1;
        out++;
        s->drawn++;
    }
    s->packet = (uptr)out;
}
#define DRAW_SHARDS_EMIT_PACKETS(p, out, s) drawShards(p, s)
#endif

void DRAW_SHARDS_FUNC(ScriptThread *thread, OpusPool *argument)
{
    OpusPool *list = argument;
    ScriptSub *sub = thread->sub;
    void *local = thread->modelMatrix;
    Scratch *s;
    P4Shards *set;
    P4Shard *p, *first;
    int remaining, count;
    /* Original asm takes out as "+r" before loading s->packet into it, so ee-gcc spills it to 0($sp) and reloads $7. */
    ShardPacket *out;
    unsigned int flagsForClamp;

    op_unit_m_scale(local, sub->params[0].w * (1.0f / 2097152));
    op_rt_m(local, local, sub->params[0].xyz, sub->pos);
    {
        void *world = opus_local_get((ScriptThread *)thread, (ScriptSub *)sub);
        op_mul_m(thread->drawMatrix, thread->screenMatrix, world);
    }
    s = op_spr_alloc(512);
    {
        ShardGsWord flags = SCE_GIF_SET_TAG(1, 1, 1, 0x5b, 0, 12);
        /* DMA NEXT transfers the quadwords following its own tag. */
        ShardGsWord chain = (2u << 28) | (sizeof(ShardPacket) / sizeof(Word) - 1);
        u_long128 defaultZbuf;
        const u8 *alphaBytes;
        int fixedAlpha;
        set = *(P4Shards **)&sub->work; /* DEBT(CAST): the load of a union member stays in order */
        s->setup.dma[0] = chain;
        s->setup.gif[0] = flags;
        /* Three A+D writes, then ST, RGBAQ and XYZF2 for each triangle vertex. */
        s->setup.gif[1] = 0x412412412eeeUL;
        {
            ShardGsWord tex0 = set->tex0;
            s->setup.tex0[1] = GS_REG_TEX0_1;
            s->setup.tex0[0] = tex0;
        }
        alphaBytes = (const u8 *)&set->alpha;
        s->setup.alpha[0] = alphaBytes[0];
        fixedAlpha = alphaBytes[1];
        s->setup.test = g_GsEnvInitPacket[6];
        s->setup.alpha[1] = fixedAlpha;
        defaultZbuf = g_GsEnvInitPacket[3];
        s->setup.alphaReg = GS_REG_ALPHA_1;
        flagsForClamp = set->flags;
        s->setup.zbuf = defaultZbuf;
    }
    /* GS CLAMP_1 repeats both texture axes when bit 2 is set. */
    if (flagsForClamp & 4)
        s->setup.clamp[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    else {
        int clampBothAxes = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        s->setup.clamp[0] = clampBothAxes;
    }
    s->buckets = (uptr)g_OpModelOrderingTable;
    s->setup.clamp[1] = GS_REG_CLAMP_1;
    p = set->shard;
    remaining = set->count;
    first = p;
    while (remaining > 0) {
        if (!thread->updatesPaused) {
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
        op_rot_m(p->mtx, local, p->rot);
        switch (set->mode) {
        case P4_SHARD_CARTESIAN:
            p->mtx[3][0] = p->pos[0];
            p->mtx[3][1] = p->pos[1];
            p->mtx[3][2] = p->pos[2];
            break;
        case P4_SHARD_CYLINDRICAL: {
            /* pos holds radius, height and angle (4096 steps per turn); the table is sin, +1024 gives cos. */
            float radius = p->pos[0];
            float height = p->pos[1];
            int phase = (int)p->pos[2] & 4095;
            float x = eff_sin_t[phase] * radius;
            phase = (phase + 1024) & 4095;
            p->mtx[3][0] = x;
            x = eff_sin_t[phase];
            p->mtx[3][1] = height;
            p->mtx[3][2] = x * radius;
        }
        }
        ++p;
        --remaining;
    }
    s->packet = (uptr)list->packetCursor;
    p = first;
    count = set->count;
    s->drawn = 0;
    s->count = count;
    OVL_LOAD_ROWS4_2(28, 29, 30, 31, 192, 24, 25, 26, 27, 128, thread, thread->drawMatrix, thread->modelMatrix);
    DRAW_SHARDS_EMIT_PACKETS(p, out, s);
    g_OpDrawStats[1] += (u32)count;
    g_OpDrawStats[4] += (u32)s->drawn;
    list->packetCursor = (void *)s->packet;
    if (!s->drawn) {
        sub->flags.events |= ((P4Param *)sub->scratch.p)->completionFlags;
        opus_draw_off(&list->slots, thread->slotIndex);
        thread->listCursor--;
    }
    op_spr_free(512);
}
