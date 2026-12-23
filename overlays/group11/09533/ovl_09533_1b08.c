#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B006B8;
extern void *D_01B00CB4;
struct Chr;
extern struct Chr *D_01B00DA4;
extern float D_01B00DC0[2][4];

extern void ss_liki_spawn_smoke_particle(void *, void *, float *, float *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_smoke_update(void *pool)
{
    float pos[4];
    float dir[4];

    Ch_ElemGetPos(D_01B00DA4, 0, 0, (struct Vec4 *)pos);
    dir[0] = D_01B00DC0[0][0] - D_01B00DC0[1][0];
    dir[1] = D_01B00DC0[0][1] - D_01B00DC0[1][1];
    dir[2] = D_01B00DC0[0][2] - D_01B00DC0[1][2];
    vec3_normalize_len(dir);
    if (AtelGetEffectFlag(2) == 0) {
        pos[0] += dir[0] * 18.0f;
        pos[1] += dir[1] * 18.0f;
        pos[2] += dir[2] * 18.0f;
    }
    sceVu0ScaleVectorXYZ(dir, dir, -1.0f);
    if (AtelGetEffectFlag(2) != 0) {
        ss_liki_spawn_smoke_particle(pool, D_01B00CB4, pos, dir);
        ss_liki_spawn_smoke_particle(pool, D_01B00CB4, pos, dir);
    }
    ss_liki_spawn_smoke_particle(pool, D_01B00CB4, pos, dir);
    anim_particle_pool_update(pool);
    {
        int prev = D_01B006B8;
        D_01B006B8 = anim_particle_pool_draw(pool, &D_01B00C80, prev, 0.0f);
    }
    return 1;
}
