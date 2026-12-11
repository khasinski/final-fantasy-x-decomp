#include "directional_sprite_emitter.h"
#include "vu0.h"

extern void *D_01B00048;
extern float D_01B00E80[16];
extern float D_01B00EC0[16];
extern float eff_sin_t[4096];

extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern void SPAWN_BATCH(SpriteSpawnBatch *arg);
extern void RELEASE_PARTICLES(DirectionalSpriteEmitter **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);

void UPDATE_PARTICLES(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpriteSpawnBatch spawn;
    SpriteDraw spr;
    SpriteParticle **spawned;
    u16 *counts;
    float sc[4];
    u8 padE0[32];
    DirectionalSpriteEmitter *kill_arg;
    P6Node *node;
    DirectionalSpriteEmitter *st;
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

    st = (DirectionalSpriteEmitter *)arg->cur;
    if (st->age < 0.5f) {
        spawn.n = (func_001ACEA0() & 31) + 16;
        spawn.ring = &st->ring;
        SPAWN_BATCH(&spawn);

        spawned = spawn.out_p;
        for (k = 0; k < 2; k++) {
            u32 offset = k * sizeof(*spawned);
            SpriteParticle **base = spawned;
            SpriteParticle *p = *(SpriteParticle **)((u32)base + offset);
            for (i = 0; i < (s32)spawn.out_n[k]; i++, p++) {
                float r;
                u32 rnd;
                p->anim.frame = 0;
                p->anim.timer = 0;
                r = func_001ACED8() - 0.99f;
                rnd = func_001ACEA0();
                p->anim.timer = rnd;
                p->animationIndex = ((rnd & 3) == 0);
                p->rot = p->anim.timer;
                if (p->animationIndex) {
                    p->baseScale = 0.05f;
                    p->c.color = 0x80808080;
                } else {
                    p->baseScale = 0.05f;
                    p->c.color = 0x40808080;
                }
                p->baseScale = p->baseScale * r + 0.005f;
                p->growth = 0.0f;
                p->active = 1;
                func_002DD0B0(p->pos, st->origin);
                p->pos[0] += 15.0f - (func_001ACED8() - 0.99f) * 30.0f;
                p->pos[1] += 15.0f - (func_001ACED8() - 0.99f) * 30.0f;
                p->pos[2] += 15.0f - (func_001ACED8() - 0.99f) * 30.0f;
                p->vx = st->velocity[0] * -7.0f * r;
                p->vy = st->velocity[1] * -7.0f * r;
                p->vz = st->velocity[2] * -7.0f * r;
            }
        }
    } else if (st->live == 0) {
        kill_arg = st;
        RELEASE_PARTICLES(&kill_arg);
        return;
    }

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
    counts = st->ring.n;
    spr.p1C = mtx;
    spr.u08 = 0;
    {
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = st->ring.p[k];
        for (i = 0; i < (s32)*(u16 *)((u32)counts + (k << 1)); i++, p++) {
            if (p->active && p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B00E80, p->pos);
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
                {
                    /* DEBT(FAKE): retail keeps the matrix address live in a callee-saved
                     * register across the loop but rebuilds it from sp for this call. */
                    void *dst;
                    __asm__("addiu %0, $sp, 64" : "=r"(dst));
                    func_002DCE38(dst, D_01B00EC0, mat);
                }
                __asm__("" :: "r"(mtx));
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
