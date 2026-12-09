#include "../../group11/09115/sprite_emitter.h"
#include "vu0.h"

extern void *D_01B00048;
extern float D_01B009B0[16];
extern float D_01B009F0[16];
extern float eff_sin_t[4096];

extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B07118(SpriteSpawnBatch *arg);
extern void func_01B07948(SpriteEmitter **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);

void func_01B072D0(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpriteSpawnBatch spawn;
    SpriteDraw spr;
    float sc[4];
    u8 padE0[32];
    SpriteEmitter *kill_arg;
    P6Node *node;
    SpriteEmitter *st;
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

    st = (SpriteEmitter *)arg->cur;
    if (st->age < 0.15f) {
        float center;
        /* DEBT(REG): Keep scale in $f26 for the assignment from 0.1f. */
        register float scale __asm__("$f26");
        /* DEBT(REG): Keep random in $3 for the assignment from func_001ACEA0(). */
        register s32 random __asm__("$3");
        /* DEBT(REG): Keep amplitude in $f21 for the assignment from 0.2f. */
        register float amplitude __asm__("$f21");
        float sizeFactor;
        if (st->cooldown-- != 0) goto draw;
        random = func_001ACEA0();
        /* DEBT(ORDER): Keep random live across this point. */
        __asm__("" : "+r"(random));
        spawn.n = ((random >> 2) & 31) + 16;
        st->cooldown = (random & 3) + 1;
        spawn.ring = &st->ring;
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
            SpriteParticle *p = spawn.out_p[k];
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
                    /* DEBT(REG): Keep bias in $f1 for the assignment to size. */
                    register float bias __asm__("$f1") = 0.05f;
                    float term = r * scale;
                    size = term + bias;
                    p->c.color = 0x80808080;
                    p->rot = 0;
                    p->baseScale = (size * amplitude + amplitude) * sizeFactor;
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
                    p->baseScale = (size * amplitude + amplitude) * sizeFactor;
                }
                p->growth = 0.0f;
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
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile SpriteDraw *)&spr)->h02. */
    ((volatile SpriteDraw *)&spr)->h02 = 0x80;
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile SpriteDraw *)&spr)->b18. */
    ((volatile SpriteDraw *)&spr)->b18 = 0;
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
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = st->ring.p[k];
        for (i = 0; i < (s32)st->ring.n[k]; i++, p++) {
            if (p->active && p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B009B0, p->pos);
                rot = p->rot;
                scale = p->baseScale * p->growth;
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
                if (p->growth < 4.0f) {
                    p->growth += 0.2f;
                    if (p->growth > 4.0f) {
                        p->growth = 4.0f;
                    }
                }
                spr.color = p->c.color;
                p->active = step_sprite_animation(&p->anim, st->anims[p->animationIndex], &spr);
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

    D_01B00048 = spr.packet;
    st->age += (1.0f / 30.0f);
}
