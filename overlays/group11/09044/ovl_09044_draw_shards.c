/* Shard effect draw: advance every shard, rebuild its matrix, then emit one textured GS triangle per live shard
 * into the depth-sorted DMA bucket table.  Variant of the 09065 renderer (containers 9044, 9335) whose handwritten
 * packet loop leaves three branch delay slots empty and pads the bucket clamp with an extra nop. */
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
    u32 buckets; /* OpChain10 * */
    u8 pad14[12];
    u32 packet; /* ShardPacket *: next free packet */
    int count, drawn;
    u8 pad2C[0xD4];
    /* Packet header template, copied in front of every shard triangle. */
    struct {
        u_long64 dma[2];
        u_long64 gif[2];
        u_long64 tex0[2];
        u32 alpha[2];
        u_long64 alphaReg;
        u_long128 test;
        u_long128 zbuf;
        u_long64 clamp[2];
    } setup;
} Scratch;
extern OpChain10 D_006F3B20[];
extern s32 D_006F2E60[6];
extern float D_004F4610[];
/* Rotate about Z, Y and X in sequence, then add translation to the final row. */
extern void func_002B5348(void *dst, void *src, void *rotation, void *translation);
extern void func_002B56D8(void *, void *, void *);
extern void func_002B52C0(void *dst, void *src, void *rotation);

/* ACC-based 4x4 transform of one row: dst = a*src.x + b*src.y + c*src.z + d*w.w */
#define APPLY(dst, src, a, b, c, d, w)                                                                       \
    VU0_OP("vmulax.xyzw ACC, $vf" #a ", $vf" #src "x");                                                      \
    VU0_OP("vmadday.xyzw ACC, $vf" #b ", $vf" #src "y");                                                     \
    VU0_OP("vmaddaz.xyzw ACC, $vf" #c ", $vf" #src "z");                                                     \
    VU0_OP("vmaddw.xyzw $vf" #dst ", $vf" #d ", $vf" #w "w")
/* Transform a vertex by the shard matrix and divide by w. */
#define PROJECT(i)                                                                                           \
    APPLY(i, i, 20, 21, 22, 23, 0);                                                                          \
    VU0_OP("vdiv Q, $vf0w, $vf" #i "w");                                                                     \
    VU0_OP("vwaitq");                                                                                        \
    VU0_OP("vmulq.xyzw $vf" #i ", $vf" #i ", Q")

/* DEBT(FAKE): Integer loads/stores of the handwritten packet loop, one instruction each, so they keep their place
 * between the VU0/MMI instructions. */
#define SHARD_LW(d, off, p) __asm__ volatile("lw %0, " #off "(%1)" : "=r"(d) : "r"(p))
#define SHARD_LWU(d, off, p) __asm__ volatile("lwu %0, " #off "(%1)" : "=r"(d) : "r"(p))
#define SHARD_SQ(v, off, p) __asm__ volatile("sq %0, " #off "(%1)" : : "r"(v), "r"(p) : "memory")

void func_01B01428(P4Thread *thread, P4List *argument)
{
    /* DEBT(REG): Keep the draw list in s7 across both passes for the packet update and draw-off call. */
    register P4List *list __asm__("$23") = argument;
    /* DEBT(REG): Keep the effect parameters in s5 from matrix setup through completion. */
    register P4Prm *prm __asm__("$21") = thread->prm;
    void *local = thread->local;
    Scratch *s;
    P4Shards *set;
    P4Shard *p, *first;
    int remaining, count;
    /* DEBT(FAKE): Never assigned.  The packet loop starts by loading the packet register from this spilled
     * variable's stack slot (0(sp)) before it loads the real cursor from the scratch area. */
    ShardPacket *unset;
    ShardPacket *out;
    unsigned int flagsForClamp;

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
        u_long128 defaultZbuf;
        const u8 *alphaBytes;
        int fixedAlpha;
        set = prm->shards;
        s->setup.dma[0] = chain;
        s->setup.gif[0] = flags;
        /* Three A+D writes, then ST, RGBAQ and XYZF2 for each triangle vertex. */
        s->setup.gif[1] = 0x412412412eeeUL;
        {
            /* DEBT(TYPE): The TEX0 word is read with the setup words' type (unsigned long), so the load stays
             * behind the GIF tag stores. */
            u_long64 tex0 = *(u_long64 *)&set->tex0;
            s->setup.tex0[1] = GS_REG_TEX0_1;
            s->setup.tex0[0] = tex0;
        }
        alphaBytes = (const u8 *)&set->alpha;
        s->setup.alpha[0] = alphaBytes[0];
        fixedAlpha = alphaBytes[1];
        s->setup.test = D_006F2CE0[6];
        s->setup.alpha[1] = fixedAlpha;
        defaultZbuf = D_006F2CE0[3];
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
    s->buckets = (u32)D_006F3B20;
    s->setup.clamp[1] = GS_REG_CLAMP_1;
    p = set->shard;
    remaining = set->count;
    first = p;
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
            /* pos holds radius, height and angle (4096 steps per turn); the table is sin, +1024 gives cos. */
            float radius = p->pos[0];
            float height = p->pos[1];
            int phase = (int)p->pos[2] & 4095;
            float x = D_004F4610[phase] * radius;
            phase = (phase + 1024) & 4095;
            p->mtx[3][0] = x;
            x = D_004F4610[phase];
            p->mtx[3][1] = height;
            p->mtx[3][2] = x * radius;
        }
        }
        ++p;
        --remaining;
    }
    s->packet = (u32)list->packet;
    p = first;
    count = set->count;
    s->drawn = 0;
    s->count = count;
    {
        /* DEBT(REG): The packet loop is handwritten assembly that names its registers: t2 UV mask, t3 XYZ mask,
         * t4 the constant 1.0 (fixed 12), t5 drawn count, t6 remaining shards, a3 packet cursor. */
        register u_long64 uvMask __asm__("$10");
        register u_long128 xyzMask __asm__("$11");
        register int one __asm__("$12");
        register int drawn __asm__("$13");
        register int i __asm__("$14");

        VU0_LQC2(28, 192, thread);
        VU0_LQC2(29, 208, thread);
        VU0_LQC2(30, 224, thread);
        VU0_LQC2(31, 240, thread);
        VU0_LQC2(24, 128, thread);
        VU0_LQC2(25, 144, thread);
        VU0_LQC2(26, 160, thread);
        VU0_LQC2(27, 176, thread);
        out = unset;
        /* DEBT(FAKE): Consume the never-assigned value so its stack reload into a3 is emitted. */
        __asm__ volatile("" : "+r"(out));
        MIPS_ADDIU0(one, 0x1000);
        uvMask = 0xffffffffUL;
        {
            u_long64 hi;
            /* DEBT(FAKE): Build the 64-bit mask from the 32-bit one instead of a folded constant. */
            MIPS_ASM_DSLL_TO(hi, uvMask, 32);
            hi |= uvMask;
            MMI_OP3V("pcpyld", xyzMask, uvMask, hi);
        }
        /* DEBT(FAKE): The drawn count is cleared before the shard count is loaded. */
        __asm__ volatile("move %0, $0" : "=r"(drawn));
        i = s->count;
        /* DEBT(FAKE): The packet cursor is loaded before the shard-count branch, not in its delay slot. */
        MIPS_ASM_LW(out, 0x20, s);
        if (i) {
            do {
                /* DEBT(REG): The handwritten loop keeps its temporaries in v0, v1 and a0. */
                register int life __asm__("$2");
                SHARD_LW(life, 0xB0, p);
                if (life > 0) {
                    register u_long128 a __asm__("$2");
                    register u_long128 b __asm__("$3");
                    register u_long128 c __asm__("$4");
                    register int depth __asm__("$2");
                    register OpChain10 *head __asm__("$2");
                    register OpChain10 *prev __asm__("$3");
                    /* DEBT(FAKE): Explicit padding nop of the handwritten loop. */
                    MIPS_NOP();
                    /* Alpha scale = remaining life, fixed 12. */
                    VU0_QMTC2(10, life);
                    VU0_OP("vitof12.xyzw $vf10, $vf10");
                    /* Shard matrix = shard rotation * effect local matrix, then * thread world matrix. */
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
                    /* ST = packed 16-bit UV (fixed 12) * Q, with Q = 1/w of the projected vertex. */
                    SHARD_LWU(a, 0x40, p);
                    SHARD_LWU(b, 0x44, p);
                    SHARD_LWU(c, 0x48, p);
                    MMI_OP3V("and", a, a, uvMask);
                    MMI_OP3V("and", b, b, uvMask);
                    MMI_OP3V("and", c, c, uvMask);
                    MMI_OP2Z("pextlh", a, a);
                    MMI_OP2Z("pextlh", b, b);
                    MMI_OP2Z("pextlh", c, c);
                    MMI_OP3V("pcpyld", a, one, a);
                    MMI_OP3V("pcpyld", b, one, b);
                    MMI_OP3V("pcpyld", c, one, c);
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
                    /* RGBAQ = vertex colour bytes, alpha scaled by the life factor. */
                    SHARD_LW(a, 0, p);
                    SHARD_LW(b, 4, p);
                    SHARD_LW(c, 8, p);
                    MMI_OP2Z("pextlb", a, a);
                    MMI_OP2Z("pextlb", b, b);
                    MMI_OP2Z("pextlb", c, c);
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
                    /* XYZF2 = projected position, fixed 4, with the fog byte cleared. */
                    VU0_OP("vftoi4.xyz $vf15, $vf15");
                    VU0_OP("vftoi4.xyz $vf16, $vf16");
                    VU0_OP("vftoi4.xyz $vf17, $vf17");
                    VU0_QMFC2(a, 15);
                    VU0_QMFC2(b, 16);
                    VU0_QMFC2(c, 17);
                    MMI_OP3V("pand", a, a, xyzMask);
                    MMI_OP3V("pand", b, b, xyzMask);
                    MMI_OP3V("pand", c, c, xyzMask);
                    SHARD_SQ(a, 112, out);
                    SHARD_SQ(b, 160, out);
                    SHARD_SQ(c, 208, out);
                    /* Bucket = (z0 + z1 + z2) / 0x9000, divided while the header template is copied. */
                    MMI_OP3V("paddw", a, a, b);
                    MMI_OP3V("paddw", a, a, c);
                    MMI_OP2V("pexew", a, a);
                    MIPS_ORI0_OUT(b, 0x9000);
                    MMI_IN2V("pdivw", a, b);
                    MMI_ASM_LQ(3, 256, s);
                    MMI_ASM_LQ(4, 272, s);
                    MMI_ASM_LQ(5, 288, s);
                    MMI_ASM_LQ(6, 304, s);
                    MMI_ASM_LQ(2, 352, s);
                    MMI_ASM_SQ(3, 0, out);
                    MMI_ASM_SQ(4, 16, out);
                    MMI_ASM_SQ(5, 32, out);
                    MMI_ASM_SQ(6, 48, out);
                    MMI_ASM_SQ(2, 64, out);
                    MMI_OUT1V("pmflo", depth);
                    /* Clamp the bucket to 0..4095. */
                    if ((unsigned)depth >= 4096) {
                        /* DEBT(FAKE): The handwritten clamp branches on `slt` and always takes `b` with the
                         * 4095 load in its delay slot, followed by a dead padding nop.  The $0 compare makes gcc
                         * emit that `b` as a conditional branch (beq $0,$0) whose fall-through, the delay-slot
                         * load and the nop, stays reachable; noreorder keeps the assembler from adding its own
                         * delay-slot nop.  C below says the >= 4096 path falls through to 0, the hardware runs
                         * the 4095 load in the delay slot and branches. */
                        register int zero __asm__("$0");
                        register int negative __asm__("$4");
                        __asm__ volatile("slt %0, %1, $0" : "=r"(negative) : "r"(depth));
                        if (negative)
                            goto negative_depth;
                        MIPS_ADDIU0(depth, 4095);
                        __asm__ volatile(".set noreorder");
                        if (zero == 0)
                            goto bucket;
                        MIPS_NOP();
                        MIPS_NOP();
                    negative_depth:
                        __asm__ volatile(".set reorder");
                        depth = 0;
                    }
                bucket:
                    /* DEBT(FAKE): The handwritten loop links the packet with trapping `add` and fixed order. */
                    __asm__ volatile("sll %0, %0, 4" : "+r"(depth));
                    MIPS_ADD(head, s->buckets, depth);
                    /* Append this DMA packet to the bucket and link to the next bucket. */
                    MIPS_ASM_LW(prev, 8, head);
                    MIPS_ASM_SW(out, 8, head);
                    MIPS_ASM_ADDIU(head, 16);
                    MIPS_ASM_SW(out, 4, prev);
                    MIPS_ASM_SW(head, 4, out);
                    MIPS_ASM_ADDIU(drawn, 1);
                    MIPS_ASM_ADDIU(out, 224);
                }
                /* DEBT(FAKE): The original packet loop uses a trapping signed decrement. */
                MIPS_ADDI(i, -1);
                /* DEBT(FAKE): The shard pointer advances before the loop branch, leaving its delay slot empty. */
                MIPS_ASM_ADDIU(p, 256);
            } while (i > 0);
            /* DEBT(FAKE): Padding nop after the loop branch, skipped when there are no shards. */
            MIPS_NOP();
        }
        MIPS_ASM_SW(out, 0x20, s);
        MIPS_ASM_SW(drawn, 0x28, s);
    }
    /* DEBT(REG): The statistics base reuses the packet cursor variable, which keeps it in a3. */
    out = (ShardPacket *)D_006F2E60;
    ((s32 *)out)[1] += (u32)count;
    ((s32 *)out)[4] += (u32)s->drawn;
    list->packet = (void *)s->packet;
    if (!s->drawn) {
        prm->flags |= prm->param->completionFlags;
        opus_draw_off(&list->ids, thread->draw_id);
        thread->drawCount--;
    }
    func_002B39C0(512);
}
