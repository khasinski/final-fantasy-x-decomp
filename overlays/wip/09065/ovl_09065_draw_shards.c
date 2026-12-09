/* Unmatched P4 shard simulation and packet emission, 0x01B01890..0x01B01EB8.
 * DEBT(REG): The original fixes R5900 registers across the VU and packet stages.
 * The remaining differences include scheduling, depth clamping and the tail call.
 */
#include "p4_overlay.h"
#include "vu0.h"

typedef union {
    u_long128 q;
    u_long64 d[2];
    u32 w[4];
} Word;
typedef struct {
    u8 *pad, *next, *tail, *reserved;
} DrawBucket;
typedef struct {
    u8 pad0[16];
    DrawBucket *buckets;
    u8 pad14[12];
    Word *packet;
    int count, drawn;
    u8 pad2C[0xD4];
    Word tag[7];
} Scratch;
extern DrawBucket D_006F3B20[];
extern u32 D_006F2E60[];
extern float D_004F4610[];
extern void func_002B57D0(void *, float);
extern void func_002B5348(void *, void *, void *, void *);
extern void *func_002A48D8(void *, void *);
extern void func_002B56D8(void *, void *, void *);
extern void func_002B52C0(void *, void *, void *);
extern void func_00296070(void *, int);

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

static inline void shard_vertices(P4Shard *input, int life)
{
    /* DEBT(REG): Keep p in $16 for the VU0_LQC2 operands. */
    register P4Shard *p __asm__("$16") = input;
    /* DEBT(ORDER): Require p at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p));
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
static inline void shard_material(P4Shard *input, Word *output, u_long64 m, int scale)
{
    /* DEBT(REG): Keep p in $16 for the assignment to uv0. */
    register P4Shard *p __asm__("$16") = input;
    /* DEBT(REG): Keep out in $7 for the VU0_SQC2 operands. */
    register Word *out __asm__("$7") = output;
    /* DEBT(REG): Keep mask in $10 for the assignment to uv0 &. */
    register u_long64 mask __asm__("$10") = m;
    /* DEBT(REG): Keep one in $12 for the value scale. */
    register int one __asm__("$12") = scale;
    /* DEBT(REG): Keep a in $2 for the MMI_OP2Z operands. */
    /* DEBT(REG): Keep b in $3 for the MMI_OP2Z operands. */
    /* DEBT(REG): Keep c in $4 for the MMI_OP2Z operands. */
    register u_long128 a __asm__("$2"), b __asm__("$3"), c __asm__("$4");
    /* DEBT(REG): Keep uv0 in $2 for the assignment from p->uv[0]. */
    /* DEBT(REG): Keep uv1 in $3 for the assignment from p->uv[1]. */
    /* DEBT(REG): Keep uv2 in $4 for the assignment from p->uv[2]. */
    register u_long64 uv0 __asm__("$2"), uv1 __asm__("$3"), uv2 __asm__("$4");
    /* DEBT(ORDER): Require p, out, mask, one at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(p), "r"(out), "r"(mask), "r"(one));
    uv0 = p->uv[0];
    uv1 = p->uv[1];
    uv2 = p->uv[2];
    uv0 &= mask;
    uv1 &= mask;
    uv2 &= mask;
    MMI_OP2Z("pextlh", a, uv0);
    MMI_OP2Z("pextlh", b, uv1);
    MMI_OP2Z("pextlh", c, uv2);
    __asm__ volatile("pcpyld %0, %1, %0" : "+r"(a) : "r"(one));
    __asm__ volatile("pcpyld %0, %1, %0" : "+r"(b) : "r"(one));
    __asm__ volatile("pcpyld %0, %1, %0" : "+r"(c) : "r"(one));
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
        /* DEBT(REG): Keep c0 in $2 for the MMI_OP2Z operands. */
        /* DEBT(REG): Keep c1 in $3 for the MMI_OP2Z operands. */
        /* DEBT(REG): Keep c2 in $4 for the MMI_OP2Z operands. */
        register u32 c0 __asm__("$2") = p->col[0], c1 __asm__("$3") = p->col[1], c2 __asm__("$4") = p->col[2];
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

static inline int shard_depth(Word *output, u_long128 m, Scratch *s)
{
    /* DEBT(REG): Keep out in $7 for the assignment from a. */
    register Word *out __asm__("$7") = output;
    /* DEBT(REG): Keep mask in $11 for the MMI_OP3 operands. */
    register u_long128 mask __asm__("$11") = m;
    /* DEBT(REG): Keep scratch in $17 for the value s. */
    register volatile Scratch *scratch __asm__("$17") = s;
    /* DEBT(REG): Keep a in $2 for the VU0_QMFC2 operands. */
    /* DEBT(REG): Keep b in $3 for the VU0_QMFC2 operands. */
    /* DEBT(REG): Keep c in $4 for the VU0_QMFC2 operands. */
    register u_long128 a __asm__("$2"), b __asm__("$3"), c __asm__("$4");
    /* DEBT(REG): Keep depth in $2 for the MMI_OUT1V operands. */
    register int depth __asm__("$2");
    /* DEBT(ORDER): Require out, mask, scratch at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(out), "r"(mask), "r"(scratch));
    VU0_OP("vftoi4.xyz $vf15, $vf15");
    VU0_OP("vftoi4.xyz $vf16, $vf16");
    VU0_OP("vftoi4.xyz $vf17, $vf17");
    VU0_QMFC2(a, 15);
    VU0_QMFC2(b, 16);
    VU0_QMFC2(c, 17);
    MMI_OP3("pand", a, a, mask);
    MMI_OP3("pand", b, b, mask);
    MMI_OP3("pand", c, c, mask);
    /* DEBT(ORDER): Require a, b, c at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : : "r"(a), "r"(b), "r"(c) : "memory");
    out[7].q = a;
    out[10].q = b;
    out[13].q = c;
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    MMI_OP3("paddw", a, a, b);
    MMI_OP3("paddw", a, a, c);
    MMI_OP2("pexew", a, a);
    MMI_IN2V("pdivw", a, 0x9000);
    {
        /* DEBT(REG): Keep q0 in $3 for the assignment to ((volatile Word *)out)[0].q. */
        /* DEBT(REG): Keep q1 in $4 for the assignment to ((volatile Word *)out)[1].q. */
        register u_long128 q0 __asm__("$3") = scratch->tag[0].q, q1 __asm__("$4") = scratch->tag[1].q;
        /* DEBT(REG): Keep q2 in $5 for the assignment to ((volatile Word *)out)[2].q. */
        /* DEBT(REG): Keep q3 in $6 for the assignment to ((volatile Word *)out)[3].q. */
        register u_long128 q2 __asm__("$5") = scratch->tag[2].q, q3 __asm__("$6") = scratch->tag[3].q;
        /* DEBT(REG): Keep q4 in $2 for the assignment to ((volatile Word *)out)[4].q. */
        register u_long128 q4 __asm__("$2") = scratch->tag[6].q;
        /* DEBT(ORDER): Require q0, q1, q2, q3, q4 at this point to constrain instruction scheduling. */
        __asm__ volatile("" : : "r"(q0), "r"(q1), "r"(q2), "r"(q3), "r"(q4));
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Word *)out)[0].q. */
        ((volatile Word *)out)[0].q = q0;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Word *)out)[1].q. */
        ((volatile Word *)out)[1].q = q1;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Word *)out)[2].q. */
        ((volatile Word *)out)[2].q = q2;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Word *)out)[3].q. */
        ((volatile Word *)out)[3].q = q3;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Word *)out)[4].q. */
        ((volatile Word *)out)[4].q = q4;
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__ volatile("" : : : "memory");
    }
    MMI_OUT1V("pmflo", depth);
    {
        /* DEBT(REG): Keep in_range in $3 for the test (!in_range). */
        register int in_range __asm__("$3") = (u32)depth < 4096;
        /* DEBT(ORDER): Keep in_range live across this point. */
        __asm__("" : "+r"(in_range));
        if (!in_range) {
            /* DEBT(REG): Keep negative in $4 for the test (negative). */
            register int negative __asm__("$4") = depth < 0;
            /* DEBT(ORDER): Keep negative live across this point. */
            __asm__("" : "+r"(negative));
            if (negative) {
                depth = 0;
                /* DEBT(ORDER): Keep depth live across this point. */
                __asm__("" : "+r"(depth));
            } else {
                depth = 4095;
                /* DEBT(ORDER): Keep depth live across this point. */
                __asm__("" : "+r"(depth));
            }
        }
        /* DEBT(ORDER): Keep depth live across this point. */
        __asm__("" : "+r"(depth));
    }
    return depth;
}

void func_01B01890(u8 *thread_arg, u8 *list_arg)
{
    /* DEBT(REG): Keep thread in $20 for the func_002B56D8 operands. */
    register u8 *thread __asm__("$20") = thread_arg;
    /* DEBT(REG): Keep list in $23 for the value list_arg. */
    register u8 *list __asm__("$23") = list_arg;
    /* DEBT(REG): Keep prm in $21 for the func_002B57D0 operands. */
    register u8 *prm __asm__("$21") = *(u8 **)(thread + 0x220);
    /* DEBT(REG): Keep local in $22 for the func_002B57D0 operands. */
    register void *local __asm__("$22") = thread + 0x80;
    /* DEBT(REG): Keep s in $17 for the assignment from func_002B3888(512). */
    register Scratch *s __asm__("$17");
    /* DEBT(REG): Keep set in $19 for the assignment from *(P4Shards **)(prm + 0xbc). */
    register P4Shards *set __asm__("$19");
    /* DEBT(REG): Keep p in $16 for the assignment from set->shard. */
    register P4Shard *p __asm__("$16"), *first;
    /* DEBT(REG): Hold the draw output pointer in $7 while writing the packet. */
    register Word *out __asm__("$7");
    /* DEBT(REG): Keep iterations in $18 for the test (iterations = set->count; iterations > 0; iterations--, p++). */
    /* DEBT(REG): Keep count in $8 for the test (iterations = set->count; iterations > 0; iterations--, p++). */
    /* DEBT(REG): Hold the shard count in $13 for the loop bound. */
    /* DEBT(REG): Carry the element index in $14 through the draw loop. */
    register int iterations __asm__("$18"), count __asm__("$8"), n __asm__("$13"), i __asm__("$14");
    /* DEBT(REG): Use $12 for the constant one in the shard draw loop. */
    register int one __asm__("$12");
    /* DEBT(REG): Keep the packed XYZ mask in $11 while constructing shard vertices. */
    register u_long128 xyz_mask __asm__("$11");
    /* DEBT(REG): Keep the packed UV mask in $10 while constructing shard vertices. */
    /* DEBT(REG): Use $11 for the wide mask after the packed coordinate mask is consumed. */
    register u_long64 uv_mask __asm__("$10"), wide_mask __asm__("$11");

    func_002B57D0(local, *(float *)(prm + 0x3c) * (1.0f / 2097152));
    {
        /* DEBT(REG): Keep pos in $7 for the func_002B5348 operands. */
        register void *pos __asm__("$7") = prm + 0x90;
        /* DEBT(ORDER): Keep pos live across this point. */
        __asm__("" : "+r"(pos));
        func_002B5348(local, local, prm + 0x30, pos);
    }
    {
        /* DEBT(REG): Keep world in $6 for the func_002B56D8 operands. */
        register void *world __asm__("$6") = func_002A48D8(thread, prm);
        /* DEBT(ORDER): Keep world live across this point. */
        __asm__("" : "+r"(world));
        func_002B56D8(thread + 0xc0, thread + 0x2c0, world);
    }
    s = func_002B3888(512);
    /* DEBT(ORDER): Keep s live across this point. */
    __asm__ volatile("" : "+r"(s));
    {
        /* DEBT(REG): Keep flags in $3 for the assignment to s->tag[1].d[0]. */
        /* DEBT(REG): Keep chain in $2 for the assignment to s->tag[0].d[0]. */
        register u_long64 flags __asm__("$3") = 0xc02dc00000008001UL, chain __asm__("$2") = 0x2000000d;
        /* DEBT(REG): Keep registers in $4 for the assignment to s->tag[1].d[1]. */
        register u_long64 registers __asm__("$4") = 0x412412412eeeUL;
        /* DEBT(REG): Keep env in $3 for the assignment from D_006F2CE0[6]. */
        register u_long128 env __asm__("$3");
        /* DEBT(REG): Keep tex in $6 for the assignment to s->tag[2].d[1]. */
        /* DEBT(REG): Keep blend in $7 for the assignment to s->tag[3].d[1]. */
        register u_long64 tex __asm__("$6") = 6, blend __asm__("$7") = 66;
        /* DEBT(REG): Keep second in $4 for the assignment from ((u8 *)set)[17]. */
        register int second __asm__("$4");
        /* DEBT(ORDER): Require flags, chain, registers at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(flags), "r"(chain), "r"(registers));
        set = *(P4Shards **)(prm + 0xbc);
        /* DEBT(ORDER): Require set at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(set));
        s->tag[1].d[0] = flags;
        s->tag[0].d[0] = chain;
        s->tag[1].d[1] = registers;
        env = D_006F2CE0[6];
        /* DEBT(ORDER): Keep env live across this point. */
        __asm__("" : "+r"(env));
        s->tag[2].d[0] = set->d08;
        s->tag[2].d[1] = tex;
        s->tag[3].w[0] = ((u8 *)set)[16];
        second = ((u8 *)set)[17];
        s->tag[4].q = env;
        s->tag[3].w[1] = second;
        env = D_006F2CE0[3];
        /* DEBT(ORDER): Keep env live across this point. */
        __asm__("" : "+r"(env));
        s->tag[3].d[1] = blend;
        s->tag[5].q = env;
    }
    if (set->w00 & 4)
        s->tag[6].d[0] = 0;
    else {
        int test = 5;
        /* DEBT(ORDER): Keep test live across this point. */
        __asm__("" : "+r"(test));
        s->tag[6].d[0] = test;
    }
    s->buckets = D_006F3B20;
    s->tag[6].d[1] = 8;
    p = set->shard;
    first = p;
    for (iterations = set->count; iterations > 0; iterations--, p++) {
        if (!*(s16 *)(thread + 0x212)) {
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
            p->life += p->wait;
        }
        func_002B52C0(p->mtx, local, p->rot);
        switch (set->mode) {
        case 0:
            p->wpos[0] = p->pos[0];
            p->wpos[1] = p->pos[1];
            p->wpos[2] = p->pos[2];
            break;
        case 1: {
            /* DEBT(REG): Keep phase in $3 for the assignment from 0xfff. */
            register int phase __asm__("$3") = (int)p->pos[2];
            /* DEBT(REG): Keep radius in $f1 for the assignment to p->wpos[0]. */
            register float radius __asm__("$f1") = p->pos[0];
            /* DEBT(REG): Keep table in $4 for the assignment to p->wpos[2]. */
            register float *table __asm__("$4") = D_004F4610;
            float height = p->pos[1];
            /* DEBT(ORDER): Keep phase, radius, table live across this point. */
            __asm__("" : "+r"(phase), "+f"(radius), "+r"(table));
            phase &= 0xfff;
            {
                float y = height;
                /* DEBT(REG): Keep sn in $f0 for the assignment to p->wpos[0]. */
                register float sn __asm__("$f0") = table[phase];
                p->wpos[0] = sn * radius;
                p->wpos[1] = y;
                p->wpos[2] = table[(phase + 1024) & 0xfff] * radius;
            }
        }
        }
    }
    /* DEBT(ORDER): Keep first live across this point. */
    __asm__ volatile("" : "+r"(first));
    p = first;
    /* DEBT(ORDER): Keep p live across this point. */
    __asm__("" : "+r"(p));
    s->packet = *(Word **)(list + 0x54);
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
    /* The original reloads an unused stack word before selecting the packet. */
    one = 4096;
    uv_mask = 0xffffffffffff0000UL;
    /* DEBT(ORDER): Keep uv_mask live across this point with one available. */
    __asm__("" : "+r"(uv_mask) : "r"(one));
    uv_mask >>= 32;
    wide_mask = uv_mask << 32;
    /* DEBT(ORDER): Keep wide_mask live across this point. */
    __asm__("" : "+r"(wide_mask));
    wide_mask |= uv_mask;
    MMI_OP3("pcpyld", xyz_mask, uv_mask, wide_mask);
    /* DEBT(ORDER): Keep xyz_mask live across this point. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : "+r"(xyz_mask) : : "memory");
    n = 0;
    i = s->count;
    out = s->packet;
    /* DEBT(ORDER): Require n at this point to constrain instruction scheduling. */
    __asm__("" : : "r"(n));
    if (i)
        do {
            /* DEBT(REG): Keep life in $2 for the test (life > 0). */
            register int life __asm__("$2") = p->life;
            if (life > 0) {
                int depth;
                /* DEBT(REG): Keep head in $2 for the MIPS_ADD operands. */
                /* DEBT(REG): Keep prev in $3 for the assignment from (DrawBucket *)head->tail. */
                register DrawBucket *head __asm__("$2"), *prev __asm__("$3");
                shard_vertices(p, life);
                shard_material(p, out, uv_mask, one);
                depth = shard_depth(out, xyz_mask, s);
                /* DEBT(ORDER): Keep depth live across this point. */
                __asm__ volatile("" : "+r"(depth));
                /* DEBT(FAKE): MIPS_ADD explicitly selects the instruction for head, s->buckets, depth * 16. */
                MIPS_ADD(head, s->buckets, depth * 16);
                prev = (DrawBucket *)head->tail;
                head->tail = (u8 *)out;
                prev->next = (u8 *)out;
                out[0].w[1] = (u32)(head + 1);
                /* DEBT(ORDER): Prevent memory operations from moving across this point. */
                __asm__ volatile("" : : : "memory");
                n++;
                out += 14;
            }
            /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for i, -1. */
            MIPS_ADDI(i, -1);
            p++;
        } while (i > 0);
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Scratch *)s)->packet. */
    ((volatile Scratch *)s)->packet = out;
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Scratch *)s)->drawn. */
    ((volatile Scratch *)s)->drawn = n;
    {
        /* DEBT(REG): Keep stats in $7 for the assignment from count. */
        register u32 *stats __asm__("$7") = D_006F2E60;
        /* DEBT(ORDER): Keep stats live across this point. The memory clobber also constrains loads and stores. */
        __asm__ volatile("" : "+r"(stats) : : "memory");
        stats[1] += count;
        stats[4] += s->drawn;
    }
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" : : : "memory");
    *(Word **)(list + 0x54) = s->packet;
    if (!s->drawn) {
        *(u16 *)(prm + 0xb0) |= *(u16 *)(*(u8 **)(prm + 0xa8) + 2);
        func_00296070(list, *(s16 *)(thread + 0x214));
        (*(s16 *)(thread + 0x218))--;
    }
    func_002B39C0(512);
}
