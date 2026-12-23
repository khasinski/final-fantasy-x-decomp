#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    int active;
    u8 pad04[0x30];
    int w34;
    u8 pad38[0x4C];
    float f84;
    u8 pad88[0x38];
} PtObj_09533_16c0;

typedef struct {
    int count;
    PtObj_09533_16c0 *objs;
} PtPool_09533_16c0;

extern float D_01B00660[];
extern int D_01B006B8;
extern void *D_01B00CB0;
struct Chr;
extern struct Chr *D_01B00DA4;
extern float D_01B00DC0[2][4];

extern void ss_liki_spawn_bubble_particle(void *, void *, float *, float *);
struct Chr;
struct Vec4;

int ss_liki_bubble_update(PtPool_09533_16c0 *pool)
{
    float pos[4];
    float dir[4];
    int i;
    PtObj_09533_16c0 *obj;

    Ch_ElemGetPos(D_01B00DA4, 0, 0, (struct Vec4 *)pos);
    dir[0] = D_01B00DC0[0][0] - D_01B00DC0[1][0];
    dir[1] = D_01B00DC0[0][1] - D_01B00DC0[1][1];
    dir[2] = D_01B00DC0[0][2] - D_01B00DC0[1][2];
    vec3_normalize_len(dir);
    sceVu0ScaleVectorXYZ(dir, dir, -1.0f);
    ss_liki_spawn_bubble_particle(pool, D_01B00CB0, pos, dir);
    ss_liki_spawn_bubble_particle(pool, D_01B00CB0, pos, dir);
    ss_liki_spawn_bubble_particle(pool, D_01B00CB0, pos, dir);
    ss_liki_spawn_bubble_particle(pool, D_01B00CB0, pos, dir);
    ss_liki_spawn_bubble_particle(pool, D_01B00CB0, pos, dir);
    obj = pool->objs;
    for (i = 0; i < pool->count; i++, obj++) {
        if (obj->active != 0) {
            obj->f84 = D_01B00660[16 - obj->w34];
        }
    }
    anim_particle_pool_update(pool);
    {
        int prev = D_01B006B8;
        D_01B006B8 = anim_particle_pool_draw(pool, &D_01B00C80, prev, 0.0f);
    }
    return 1;
}
