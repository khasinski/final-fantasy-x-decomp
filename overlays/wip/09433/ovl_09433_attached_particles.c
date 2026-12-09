/* Attached particle update at 0x01B04380. Emission samples joint 50, rotates a
 * ten-unit offset, and draws particles until both animation batches finish.
 * Unmatched. The two rotation matrices and their scratch pointers account
 * for most remaining register allocation and scheduling differences.
 */
#include "sprite_ring.h"
#include "effect_character.h"
#include "vu0.h"

typedef struct {
    SpriteRing ring;
    u8 pad38[8];
    float v40[4];
    P5Chr *attached;
    SpriteAnimation *anims[2];
    s32 live;
    u32 cooldown, finished;
} State;

extern void *D_01B00048;
extern float D_01B00810[16];
extern float D_01B00850[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B041C8(SpriteSpawnBatch *arg);
extern void func_01B04B40(P6Node **arg);
extern void func_002DCE08(void *dst, void *m, void *v);

/* 05AB8 forwards this record to 07D88, which requests the joint origin from character->chr. */
typedef struct {
    P5Chr *character;
    int joint;
    P5Vec *out;
} JointPosition;
extern void func_002DD128(float matrix[][4]);
extern void func_002DD020(void *, void *, void *);
extern void func_01B05AB8(JointPosition *);
extern void func_01B04BA8(float dst[][4], float left[][4], float right[][4]);
void func_01B04380(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpriteSpawnBatch spawn;
    SpriteDraw spr;
    P6Iter child;
    struct {
        P5Vec origin;
        float offset[4];
        u32 angles[4];
    } vectors;
    union {
        JointPosition query;
        float sc[4];
    } work;
    float matrices[2][4][4];
    /* DEBT(REG): The retail rotation code retains the matrix pair in s1. */
    register float (*initial)[4][4] __asm__("$17");
    P6Node *kill_arg;

    P6Node *node;
    /* DEBT(REG): Keep st in $20 for the assignment from (State *)arg->cur. */
    register State *st __asm__("$20");
    u16 *counts;
    s32 k;
    s32 i;

    node = arg->cur;
    if (node->mark == arg->mark) {
        arg->done = 0;
    } else {
        P6Node *cur = node->last;
        if (cur != node) {
            do {
                arg->cur = cur;
                cur = cur->prev;
                arg->cur->vt->fn[7](arg);
            } while (cur != node);
        }
        arg->cur = node;
        node->mark = arg->mark;
        arg->done = 1;
    }

    if (!(arg->done & 1)) {
        return;
    }

    st = (State *)arg->cur;


    {
        P5Chr *attached;
        attached = st->attached;
        child.mark = arg->mark;
        child.cur = (P6Node *)attached;
        ((P6NodeVt *)attached->p00)->fn[7](&child);
    }
    if (!st->finished) {

        float center;
        /* DEBT(REG): Keep random in $3 for the assignment from func_001ACEA0(). */
        register s32 random __asm__("$3");

        float amplitude;
        /* DEBT(REG): Keep sizeFactor in $f23 for the assignment from 0.6f. */
        register float sizeFactor __asm__("$f23");
        if (--st->cooldown != (u32)-1)
            goto draw;
        random = func_001ACEA0();
        /* DEBT(ORDER): Keep random live across this point. */
        __asm__("" : "+r"(random));
        spawn.n = ((random >> 2) & 3) + 2;
        st->cooldown = (random & 3) + 1;
        spawn.ring = &st->ring;
        func_01B041C8(&spawn);

        center = 0.99f;
        /* DEBT(ORDER): Keep center live across this point. */
        __asm__("" : "+f"(center));
        {

            /* DEBT(REG): Keep query in $2 for the assignment from st->attached. */
            register JointPosition *query __asm__("$2") = &work.query;
            /* DEBT(ORDER): Keep query live across this point. */
            __asm__("" : "+r"(query));
            query->character = st->attached;
            query->joint = 50;
            query->out = &vectors.origin;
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
            SpriteParticle *p = spawn.out_p[k];
            initial = matrices;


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
                p->animationIndex = ((rnd & 3) == 0);
                if (p->animationIndex) {
                    /* DEBT(REG): Keep term in $f0 for the assignment to size. */
                    register float term __asm__("$f0") = r * 0.1f;
                    size = term + amplitude;
                    p->c.color = 0x80808080;
                    p->rot = 0;
                } else {
                    /* DEBT(REG): Keep product in $f0 for the assignment from r * 0.75f. */
                    register float product __asm__("$f0");

                    float bias;
                    p->c.color = 0x80808080;
                    product = r * 0.75f;
                    bias = 0.15f;
                    size = product + bias;
                    p->rot = p->anim.timer;
                }
                p->baseScale = (size * amplitude + amplitude) * sizeFactor;
                /* DEBT(ORDER): Require p->baseScale at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
                __asm__("" : : "m"(p->baseScale) : "memory");
                p->growth = 0.0f;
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
                        register float (*second)[4] __asm__("$4") = matrices[1];
                        /* DEBT(ORDER): Keep second live across this point. */
                        __asm__("" : "+r"(second));
                        func_01B04BA8(second, second, initial[0]);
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
                    func_01B04BA8(mat, initial[0], matrices[1]);
                }
                vectors.offset[0] = 10.0f;
                func_002DCE08(p->pos, mat, vectors.offset);
                func_002DD020(p->pos, &vectors.origin, p->pos);
                p->pos[3] = 1.0f;
            }
        }
    } else if (st->live == 0) {
        kill_arg = &st->ring.node;
        func_01B04B40(&kill_arg);
        return;
    }

draw:
    counts = st->ring.n;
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
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = st->ring.p[k];
        for (i = 0; i < (s32)counts[k]; i++, p++) {
            if (p->active) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B00810, p->pos);
                rot = p->rot;
                scale = p->baseScale * p->growth;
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
                if (p->growth < 0.7f) {
                    p->growth += 0.07f;
                    if (p->growth > 1.0f) {
                        p->growth = 0.7f;
                    }
                }
                spr.color = p->c.color;
                p->active = step_sprite_animation(&p->anim, st->anims[p->animationIndex], &spr);
                p->pos[1] += p->vy;
                p->vy += 0.03f;
                st->live++;
            }
        }
    }

    D_01B00048 = spr.packet;
}
