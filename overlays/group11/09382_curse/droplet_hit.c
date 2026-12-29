#include "shared/battle/resident_api.h"
#include "shared/math/vector_types.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"

typedef struct {
    unsigned char pad0[0x0C];
    unsigned int frameTime;     /* 0x00C see ScriptWork */
    unsigned char pad10[0xC0];
    Vec3 base;                  /* 0x0D0 the local position is point - base */
    unsigned char padDC[0x24];
    Vec3 point;                 /* 0x100 */
} CurseDroplet;

extern float g_target_ground_y;
extern unsigned char g_ovl_mgr[];
extern P8PObj g_particles[];

extern void sceVu0CopyVectorXYZ(float *, float *);

void curse_droplet_floor_hit_cb(CurseDroplet *part, void *unused) {
    float mat[16];
    float pos[4];
    P8PObj *spray = &g_particles[0];
    Vec3 *point = &part->point;
    Vec3 *base = &part->base;

    sceVu0UnitMatrix(mat);
    mat[0] = spray->scale.v.x;
    mat[5] = spray->scale.v.y;
    mat[10] = spray->scale.v.z;
    sceVu0RotMatrix(mat, mat, spray->rot.f);
    sceVu0CopyVectorXYZ(&mat[12], spray->trans.f);

    pos[0] = point->x - base->x;
    pos[1] = point->y - base->y;
    pos[2] = point->z - base->z;
    pos[3] = 1.0f;
    sceVu0ApplyMatrix(pos, mat, pos);

    if (pos[1] >= g_target_ground_y) {
        P8PObj *it = particle_obj_pool_alloc();
        if (it != 0) {
            particle_mgr_start(g_ovl_mgr, it, 2, 0.01f, 1, 0, 0);
            it->rot.v.y = op_random(6.2831854820251465f);
            it->trans.v.x = pos[0];
            it->trans.v.y = g_target_ground_y - 0.5f;
            it->trans.v.z = pos[2];
        }
        part->frameTime = 0xFFFF0000;
    }
}
