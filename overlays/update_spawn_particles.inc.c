#include "p6_visit.h"
#include "directional_sprite_emitter.h"
#include "vu0.h"

extern void *D_01B00048;
extern float D_01B00E80[16];
extern float D_01B00EC0[16];
extern float eff_sin_t[4096];

extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern void SPAWN_BATCH(EgoReservation *arg);
extern void RELEASE_PARTICLES(EgoAncBldDirectional **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);

void UPDATE_PARTICLES(EgoIter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    EgoReservation spawn;
    SpriteDraw spr;
    u8 **spawned;
    u16 *counts;
    float sc[4];
    u8 padE0[32];
    EgoAncBldDirectional *kill_arg;
    EgoAncBldDirectional *st;
    s32 k;
    s32 i;

    EgoVisitChildren(arg);

    if (!(arg->done & 1)) {
        return;
    }

    st = (EgoAncBldDirectional *)arg->cur;
    if (st->age < 0.5f) {
        spawn.count = (func_001ACEA0() & 31) + 16;
        spawn.ring = &st->ring;
        SPAWN_BATCH(&spawn);

        spawned = spawn.segments;
        for (k = 0; k < 2; k++) {
            u32 offset = k * sizeof(*spawned);
            u8 **base = spawned;
            SpriteParticle *p = SpriteSegment(*(u8 **)((u8 *)base + offset));
            for (i = 0; i < (s32)spawn.lengths[k]; i++, p++) {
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

    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile SpriteDraw *)&spr)->flags. */
    ((volatile SpriteDraw *)&spr)->flags = 0x80;
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile SpriteDraw *)&spr)->field18. */
    ((volatile SpriteDraw *)&spr)->field18 = 0;
    spr.matrix = mtx;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    counts = st->ring.lengths;
    spr.secondMatrix = mtx;
    spr.packedParams = 0;
    {
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = SpriteSegment(st->ring.segments[k]);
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
                __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                                 "lqc2     $vf30, 0(%1)\n"
                                 "lqc2     $vf29, 0x10(%1)\n"
                                 "vmove.xyzw $vf28, $vf30\n"
                                 "vmulay.xyzw ACC, $vf30, $vf31y\n"
                                 "vmaddx.xyzw $vf30, $vf29, $vf31x\n"
                                 "sqc2     $vf30, 0(%1)\n"
                                 "vmulay.xyzw ACC, $vf29, $vf31y\n"
                                 "vmsubx.xyzw $vf29, $vf28, $vf31x\n"
                                 "sqc2     $vf29, 0x10(%1)"
                                 :
                                 : "r"(sc), "r"(mat)
                                 : "memory");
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
                p->active = step_sprite_animation(&p->anim, st->anims[p->animationIndex], &spr, 0);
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
