#include "p6_visit.h"
#include "sprite_emitter.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void *D_01B00048;
extern float D_01B009B0[16];
extern float D_01B009F0[16];
extern float eff_sin_t[4096];

extern void func_01B07118(P6Reservation *arg);
extern void func_01B07948(SpriteEmitter **arg);

void func_01B072D0(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    P6Reservation spawn;
    SpriteDraw spr;
    float sc[4];
    u8 padE0[32];
    SpriteEmitter *kill_arg;
    SpriteEmitter *st;
    s32 k;
    s32 i;

    P6VisitChildren(arg);

    if (!(arg->done & 1)) {
        return;
    }

    st = (SpriteEmitter *)arg->cur;
    if (st->age < 0.15f) {
        float center;
        float scale;
        /* DEBT(REG): Keep random in $3 for the assignment from func_001ACEA0(). */
        register s32 random __asm__("$3");
        if (st->cooldown-- == 0) {
            random = func_001ACEA0();
            spawn.count = ((random >> 2) & 31) + 16;
            st->cooldown = (random & 3) + 1;
            spawn.ring = &st->ring;
            func_01B07118(&spawn);

            center = 0.99f;
            scale = 0.1f;
            for (k = 0; k < 2; k++) {
                SpriteParticle *p = SpriteSegment(spawn.segments[k]);
                for (i = 0; i < (s32)spawn.lengths[k]; i++, p++) {
                    float r;
                    /* DEBT(REG): Keep rnd in $3 for the assignment from func_001ACEA0(). */
                    register u32 rnd __asm__("$3");
                    p->anim.frame = 0;
                    p->anim.timer = 0;
                    r = func_001ACED8() - center;
                    rnd = func_001ACEA0();
                    p->anim.timer = rnd;
                    p->animationIndex = ((rnd & 3) == 0);
                    if (p->animationIndex) {
                        p->c.color = 0x80808080;
                        p->rot = 0;
                        p->baseScale = ((r * scale + 0.05f) * 0.2f + 0.2f) * 0.6f;
                    } else {
                        p->c.color = 0x40808080;
                        p->rot = p->anim.timer;
                        p->baseScale = ((r * 0.75f + 0.15f) * 0.2f + 0.2f) * 0.6f;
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
        }
    } else if (st->live == 0) {
        kill_arg = st;
        func_01B07948(&kill_arg);
        return;
    }

    /* DEBT(ORDER): Preserve the compiler-visible access in the assignment to ((SpriteDraw *)&spr)->flags. */
    ((volatile SpriteDraw *)&spr)->flags = 0x80;
    /* DEBT(ORDER): Preserve the compiler-visible access in the assignment to ((SpriteDraw *)&spr)->field18. */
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
    spr.secondMatrix = mtx;
    spr.packedParams = 0;
    {
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = SpriteSegment(st->ring.segments[k]);
        for (i = 0; i < (s32)st->ring.lengths[k]; i++, p++) {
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
                    func_002DCE38(dst, D_01B009F0, mat);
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
