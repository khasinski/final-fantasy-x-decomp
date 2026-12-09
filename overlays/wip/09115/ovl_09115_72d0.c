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
    Anim *anims[2];
    float age;
    s32 live;
    u32 cooldown;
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
extern float D_01B009B0[16];
extern float D_01B009F0[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B07118(SpawnBatch *arg);
extern void func_01B07948(State **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);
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

void func_01B072D0(UpdateArg *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpawnBatch spawn;
    Spr spr;
    float sc[4];
    u8 padE0[32];
    State *kill_arg;
    Node *node;
    State *st;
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
    if (st->age < 0.15f) {
        /* DEBT(REG): Keep center in $f22 for the assignment from 0.99f. */
        register float center __asm__("$f22");
        /* DEBT(REG): Keep scale in $f26 for the assignment from 0.1f. */
        register float scale __asm__("$f26");
        /* DEBT(REG): Keep random in $3 for the assignment from func_001ACEA0(). */
        register s32 random __asm__("$3");
        /* DEBT(REG): Keep amplitude in $f21 for the assignment from 0.2f. */
        register float amplitude __asm__("$f21");
        /* DEBT(REG): Keep sizeFactor in $f25 for the assignment from 0.6f. */
        register float sizeFactor __asm__("$f25");
        if (--st->cooldown != (u32)-1) goto draw;
        random = func_001ACEA0();
        /* DEBT(ORDER): Keep random live across this point. */
        __asm__("" : "+r"(random));
        spawn.n = ((random >> 2) & 31) + 16;
        st->cooldown = (random & 3) + 1;
        spawn.obj = st;
        func_01B07118(&spawn);

        scale = 0.1f;
        center = 0.99f;
        /* DEBT(ORDER): Keep center live across this point. */
        __asm__("" : "+f"(center));
        amplitude = 0.2f;
        sizeFactor = 0.6f;
        /* DEBT(ORDER): Keep center, scale live across this point with amplitude available. */
        __asm__("" : "+f"(center), "+f"(scale) : "f"(amplitude));
        for (k = 0; k < 2; k++) {
            Particle *p = spawn.out_p[k];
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
                    /* DEBT(REG): Keep bias in $f1 for the assignment to size. */
                    register float bias __asm__("$f1") = 0.05f;
                    /* DEBT(REG): Keep term in $f0 for the assignment to size. */
                    register float term __asm__("$f0") = r * scale;
                    size = term + bias;
                    p->c.color = 0x80808080;
                    p->rot = 0;
                    p->f20 = (size * amplitude + amplitude) * sizeFactor;
                } else {
                    /* DEBT(REG): Keep product in $f0 for the assignment from r * 0.75f. */
                    register float product __asm__("$f0");
                    /* DEBT(REG): Keep bias in $f1 for the assignment from 0.15f. */
                    register float bias __asm__("$f1");
                    p->c.color = 0x40808080;
                    product = r * 0.75f;
                    bias = 0.15f;
                    size = product + bias;
                    p->rot = p->anim.timer;
                    p->f20 = (size * amplitude + amplitude) * sizeFactor;
                }
                p->f2C = 0.0f;
                p->active = 1;
                p->vx = 2.0f - (func_001ACED8() - center) * 4.0f;
                p->vy = -(func_001ACED8() - center) * scale;
                p->vz = 2.0f - (func_001ACED8() - center) * 4.0f;
                func_002DD0B0(p->pos, st->v40);
                p->pos[1] -= 2.0f;
            }
        }
    } else if (st->live == 0) {
        kill_arg = st;
        func_01B07948(&kill_arg);
        return;
    }

draw:
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Spr *)&spr)->h02. */
    ((volatile Spr *)&spr)->h02 = 0x80;
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile Spr *)&spr)->b18. */
    ((volatile Spr *)&spr)->b18 = 0;
    spr.p10 = mtx;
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
        for (i = 0; i < (s32)st->n[k]; i++, p++) {
            if (p->active && p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B009B0, p->pos);
                rot = p->rot;
                scale = p->f20 * p->f2C;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
                sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
                VU0_LQC2(31, 0, sc);
                VU0_LQC2(30, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_SQC2(30, 0, mat);
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(29, 0x10, mat);
                func_002DCE38(mtx, D_01B009F0, mat);
                if (p->f2C < 4.0f) {
                    p->f2C += 0.2f;
                    if (p->f2C > 4.0f) {
                        p->f2C = 4.0f;
                    }
                }
                spr.color = p->c.color;
                p->active = anim_step(&p->anim, st->anims[p->f24], &spr);
                p->c.rgba.a -= 4;
                p->pos[0] += p->vx;
                p->pos[1] += p->vy;
                p->pos[2] += p->vz;
                p->vx *= 0.92f;
                p->vz *= 0.92f;
                p->vy -= 0.03f;
                st->live++;
            }
        }
    }

    D_01B00048 = spr.u14;
    st->age += (1.0f / 30.0f);
}
