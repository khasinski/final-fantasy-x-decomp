/* Attached particle update at 0x01B04380. Emission samples joint 50, rotates a
 * ten-unit offset, and draws particles until both animation batches finish.
 * Unmatched. The two rotation matrices and their scratch pointers account
 * for most remaining register allocation and scheduling differences.
 */
#include "common.h"
#include "vu0.h"

typedef struct Node Node;
struct Node {
    void (**vtable)(void *);
    u8 pad04[0x04];
    Node *next;
    u8 pad0C[0x04];
    Node *child;
    u8 pad14[0x06];
    u8 flag1A;
    u8 pad1B[0x05];
    float pos20[4];
    u8 pad30[0x70];
    float matA0[12];
    float posD0[4];
};

typedef struct {
    Node *node;
    u8 flag4;
    u8 flag5;
    u8 pad06[0x0A];
} UpdateArg;

typedef struct {
    u16 frame;
    u16 timer;
} AnimSt;

typedef struct {
    s16 off;
    s16 dur;
    u16 pad04;
    u16 pad06;
} AnimFrame;

typedef struct {
    u8 pad00[0x06];
    s16 count;
    u8 pad08[0x08];
    AnimFrame frames[1];
} Anim;

typedef struct {
    float pos[4];
    AnimSt anim;
    float vx;
    float vy;
    float vz;
    float f20;
    u32 f24;
    union {
        u32 color;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } rgba;
    } c;
    float f2C;
    u32 rot;
    u8 active;
    u8 pad35[11];
} Particle;

typedef struct {
    u8 pad00[0x24];
    Particle *p[2];
    u16 n[2];
    u8 pad30[0x10];
    float v40[4];
    Node *attached;
    Anim *anims[2];
    s32 live;
    u32 cooldown, finished;
} State;

typedef struct {
    State *obj;
    u16 n;
    u16 out_n[2];
    u16 pad0A;
    Particle *out_p[2];
} SpawnBatch;

typedef struct {
    u16 h00;
    u16 h02;
    u32 color;
    unsigned long u08;
    void *p10;
    u32 u14;
    u8 b18;
    u8 pad19[0x03];
    void *p1C;
    u8 pad20[0x10];
} Spr;

extern u32 D_01B00048;
extern float D_01B00810[16];
extern float D_01B00850[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B041C8(SpawnBatch *arg);
extern void func_01B04B40(State **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
typedef struct {
    Node *node;
    int joint;
    float *out;
} Query;
extern void func_002DD128(void *);
extern void func_002DD020(void *, void *, void *);
extern void func_01B05AB8(Query *);
extern void func_01B04BA8(void *, void *, void *);
extern u32 func_002CD590(void *data, Spr *spr);

static inline int anim_step(AnimSt *st, Anim *anim, Spr *spr)
{
    u16 frame = st->frame;
    AnimFrame *f;
    if ((s32)frame >= anim->count) {
        return 0;
    }
    f = &anim->frames[frame];
    spr->u14 = func_002CD590((u8 *)anim + f->off, spr);
    st->timer += 0x100;
    if ((s32)st->timer >= f->dur) {
        st->timer -= f->dur;
        st->frame++;
    }
    return 1;
}

void func_01B04380(UpdateArg *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpawnBatch spawn;
    Spr spr;
    UpdateArg child;
    struct {
        float origin[4], offset[4];
        u32 angles[4];
    } vectors;
    union {
        Query query;
        float sc[4];
    } work;
    float matrices[2][4][4];
    /* DEBT(REG): The retail rotation code retains the matrix pair in s1. */
    register float (*initial)[4][4] __asm__("$17");
    State *kill_arg;
    /* DEBT(REG): Keep node in $18 for the update node = arg->node. */
    register Node *node __asm__("$18");
    /* DEBT(REG): Keep st in $20 for the assignment from (State *)arg->node. */
    register State *st __asm__("$20");
    u16 *counts;
    s32 k;
    s32 i;

    node = arg->node;
    if (node->flag1A == arg->flag5) {
        arg->flag4 = 0;
    } else {
        Node *cur = node->child;
        if (cur != node) {
            do {
                arg->node = cur;
                cur = cur->next;
                ((void (*)(void *))arg->node->vtable[7])(arg);
            } while (cur != node);
        }
        arg->node = node;
        node->flag1A = arg->flag5;
        arg->flag4 = 1;
    }

    if (!(arg->flag4 & 1)) {
        return;
    }

    st = (State *)arg->node;
    /* DEBT(ORDER): Keep st live across this point. */
    __asm__("" : "+r"(st));
    {
        Node *attached;
        attached = st->attached;
        child.flag5 = arg->flag5;
        child.node = attached;
        attached->vtable[7](&child);
    }
    if (!st->finished) {
        /* DEBT(REG): Keep center in $f24 for the assignment from 0.99f. */
        register float center __asm__("$f24");
        /* DEBT(REG): Keep random in $3 for the assignment from func_001ACEA0(). */
        register s32 random __asm__("$3");
        /* DEBT(REG): Keep amplitude in $f22 for the assignment from 0.05f. */
        register float amplitude __asm__("$f22");
        /* DEBT(REG): Keep sizeFactor in $f23 for the assignment from 0.6f. */
        register float sizeFactor __asm__("$f23");
        if (--st->cooldown != (u32)-1)
            goto draw;
        random = func_001ACEA0();
        /* DEBT(ORDER): Keep random live across this point. */
        __asm__("" : "+r"(random));
        spawn.n = ((random >> 2) & 3) + 2;
        st->cooldown = (random & 3) + 1;
        spawn.obj = st;
        func_01B041C8(&spawn);

        center = 0.99f;
        /* DEBT(ORDER): Keep center live across this point. */
        __asm__("" : "+f"(center));
        {
            /* DEBT(REG): The retail joint query uses v0 as its work pointer. */
            /* DEBT(REG): Keep query in $2 for the assignment from st->attached. */
            register Query *query __asm__("$2") = &work.query;
            /* DEBT(ORDER): Keep query live across this point. */
            __asm__("" : "+r"(query));
            query->node = st->attached;
            query->joint = 50;
            query->out = vectors.origin;
            amplitude = 0.05f;
            /* DEBT(ORDER): Keep amplitude live across this point. */
            __asm__("" : "+f"(amplitude));
            func_01B05AB8(query);
        }
        sizeFactor = 0.6f;
        /* DEBT(ORDER): Keep sizeFactor live across this point. */
        __asm__("" : "+f"(sizeFactor));
        func_002DD128(mat);
        vectors.offset[2] = 0;
        vectors.offset[1] = 0;
        vectors.offset[3] = 1;
        vectors.angles[0] = 0;
        for (k = 0; k < 2; k++) {
            Particle *p = spawn.out_p[k];
            initial = matrices;
            /* DEBT(ORDER): Keep initial live across this point. */
            __asm__("" : "+r"(initial));
            for (i = 0; i < (s32)spawn.out_n[k]; i++, p++) {
                float r, size;
                /* DEBT(REG): Keep rnd in $3 for the assignment from func_001ACEA0(). */
                register u32 rnd __asm__("$3");
                p->anim.frame = 0;
                p->anim.timer = 0;
                r = func_001ACED8() - center;
                rnd = func_001ACEA0();
                /* DEBT(ORDER): Keep rnd live across this point. */
                __asm__("" : "+r"(rnd));
                p->anim.timer = rnd;
                p->f24 = ((rnd & 3) == 0);
                if (p->f24) {
                    /* DEBT(REG): Keep term in $f0 for the assignment to size. */
                    register float term __asm__("$f0") = r * 0.1f;
                    size = term + amplitude;
                    p->c.color = 0x80808080;
                    p->rot = 0;
                } else {
                    /* DEBT(REG): Keep product in $f0 for the assignment from r * 0.75f. */
                    register float product __asm__("$f0");
                    /* DEBT(REG): Keep bias in $f1 for the assignment from 0.15f. */
                    register float bias __asm__("$f1");
                    p->c.color = 0x80808080;
                    product = r * 0.75f;
                    bias = 0.15f;
                    size = product + bias;
                    p->rot = p->anim.timer;
                }
                p->f20 = (size * amplitude + amplitude) * sizeFactor;
                /* DEBT(ORDER): Require p->f20 at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
                __asm__("" : : "m"(p->f20) : "memory");
                p->f2C = 0.0f;
                p->active = 1;
                p->vy = (func_001ACED8() - center) * 0.5f;
                vectors.angles[1] = func_001ACEA0();
                vectors.angles[2] = func_001ACEA0() & 0x7fff;
                {
                    float sn, cs;
                    sn = eff_sin_t[(int)vectors.angles[2] >> 4];
                    cs = eff_sin_t[(int)(vectors.angles[2] + 16384) >> 4];
                    matrices[0][0][0] = cs;
                    matrices[0][0][1] = sn;
                    matrices[0][0][2] = 0;
                    matrices[0][0][3] = 0;
                    matrices[0][1][0] = -sn;
                    matrices[0][1][1] = cs;
                    matrices[0][1][2] = 0;
                    matrices[0][1][3] = 0;
                    matrices[0][2][0] = 0;
                    matrices[0][2][1] = 0;
                    sn = eff_sin_t[(vectors.angles[1] >> 4) & 4095];
                    cs = eff_sin_t[((vectors.angles[1] + 16384) >> 4) & 4095];
                    initial[0][2][2] = 1;
                    matrices[0][2][3] = 0;
                    matrices[0][3][0] = 0;
                    matrices[0][3][1] = 0;
                    matrices[0][3][2] = 0;
                    initial[0][3][3] = 1;
                    matrices[1][0][0] = cs;
                    matrices[1][0][1] = 0;
                    matrices[1][0][2] = -sn;
                    matrices[1][0][3] = 0;
                    matrices[1][1][0] = 0;
                    initial[1][1][1] = 1;
                    matrices[1][1][2] = 0;
                    matrices[1][1][3] = 0;
                    matrices[1][2][0] = sn;
                    matrices[1][2][1] = 0;
                    matrices[1][2][2] = cs;
                    matrices[1][2][3] = 0;
                    matrices[1][3][0] = 0;
                    matrices[1][3][1] = 0;
                    matrices[1][3][2] = 0;
                    initial[1][3][3] = 1;
                    {
                        /* DEBT(REG): Keep second in $4 for the func_01B04BA8 operands. */
                        register void *second __asm__("$4") = matrices[1];
                        /* DEBT(ORDER): Keep second live across this point. */
                        __asm__("" : "+r"(second));
                        func_01B04BA8(second, second, initial);
                    }
                    sn = eff_sin_t[(vectors.angles[0] >> 4) & 4095];
                    cs = eff_sin_t[((vectors.angles[0] + 16384) >> 4) & 4095];
                    matrices[0][0][0] = 1;
                    matrices[0][0][1] = 0;
                    matrices[0][0][2] = 0;
                    matrices[0][0][3] = 0;
                    matrices[0][1][0] = 0;
                    matrices[0][1][1] = cs;
                    matrices[0][1][2] = sn;
                    matrices[0][1][3] = 0;
                    matrices[0][2][0] = 0;
                    matrices[0][2][1] = -sn;
                    matrices[0][2][2] = cs;
                    matrices[0][2][3] = 0;
                    func_01B04BA8(mat, initial, matrices[1]);
                }
                vectors.offset[0] = 10.0f;
                func_002DCE08(p->pos, mat, vectors.offset);
                func_002DD020(p->pos, vectors.origin, p->pos);
                p->pos[3] = 1.0f;
            }
        }
    } else if (st->live == 0) {
        kill_arg = st;
        func_01B04B40(&kill_arg);
        return;
    }

draw:
    counts = st->n;
    {
        /* DEBT(REG): Keep the draw counts in s8 after emission completes. */
        /* DEBT(REG): Keep base in $30 for the assignment to counts. */
        register u16 *base __asm__("$30") = counts;
        /* DEBT(ORDER): Keep base live across this point. */
        __asm__("" : "+r"(base));
        counts = base;
    }
    spr.p10 = mtx;
    spr.b18 = 0;
    spr.h02 = 0x80;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    spr.p1C = mtx;
    spr.u08 = 0;
    {
        u32 tmp = D_01B00048;
        st->live = 0;
        spr.u14 = tmp;
    }

    for (k = 0; k < 2; k++) {
        Particle *p = st->p[k];
        for (i = 0; i < (s32)counts[k]; i++, p++) {
            if (p->active) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B00810, p->pos);
                rot = p->rot;
                scale = p->f20 * p->f2C;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                work.sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
                work.sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
                VU0_LQC2(31, 0, work.sc);
                VU0_LQC2(30, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_SQC2(30, 0, mat);
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(29, 0x10, mat);
                func_002DCE38(mtx, D_01B00850, mat);
                if (p->f2C < 0.7f) {
                    p->f2C += 0.07f;
                    if (p->f2C > 1.0f) {
                        p->f2C = 0.7f;
                    }
                }
                spr.color = p->c.color;
                p->active = anim_step(&p->anim, st->anims[p->f24], &spr);
                p->pos[1] += p->vy;
                p->vy += 0.03f;
                st->live++;
            }
        }
    }

    D_01B00048 = spr.u14;
}
