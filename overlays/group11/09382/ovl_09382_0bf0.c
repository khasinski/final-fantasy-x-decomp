#include "ovl_resident.h"
#include "ovl_vec.h"
#include "p8_types.h"

typedef struct {
    unsigned char pad0[0x0C];
    unsigned int w0C;
    unsigned char pad10[0xC0];
    Vec3 vD0;
    unsigned char padDC[0x24];
    Vec3 v100;
} OvlPart_09382_0bf0;

extern float g_target_ground_y;
extern unsigned char g_ovl_mgr[];
extern P8PObj g_particles[];

extern void sceVu0CopyVectorXYZ(float *, float *);
extern P8PObj *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, P8PObj *, int, int, int, void *, float);

void curse_droplet_floor_hit_cb(OvlPart_09382_0bf0 *part, void *unused) {
    float mat[16];
    float pos[4];
    P8PObj *base = &g_particles[0];
    Vec3 *v2 = &part->v100;
    Vec3 *v1 = &part->vD0;

    sceVu0UnitMatrix(mat);
    mat[0] = base->scale.v.x;
    mat[5] = base->scale.v.y;
    mat[10] = base->scale.v.z;
    sceVu0RotMatrix(mat, mat, base->rot.f);
    sceVu0CopyVectorXYZ(&mat[12], base->trans.f);

    pos[0] = v2->x - v1->x;
    pos[1] = v2->y - v1->y;
    pos[2] = v2->z - v1->z;
    pos[3] = 1.0f;
    sceVu0ApplyMatrix(pos, mat, pos);

    if (pos[1] >= g_target_ground_y) {
        P8PObj *it = particle_obj_pool_alloc();
        if (it != 0) {
            particle_mgr_start(g_ovl_mgr, it, 2, 1, 0, 0, 0.01f);
            it->rot.v.y = op_random(6.2831854820251465f);
            it->trans.v.x = pos[0];
            it->trans.v.y = g_target_ground_y - 0.5f;
            it->trans.v.z = pos[2];
        }
        part->w0C = 0xFFFF0000;
    }
}
