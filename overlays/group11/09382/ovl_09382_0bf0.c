#include "ovl_resident.h"
typedef struct {
    float x;
    float y;
    float z;
} OvlVec3_09382_0bf0;

typedef struct {
    unsigned char pad0[0x60];
    float f60;
    float f64;
    float f68;
    unsigned char pad6C[0x54];
    OvlVec3_09382_0bf0 rot;
    unsigned char padCC[0x04];
    OvlVec3_09382_0bf0 pos;
    unsigned char padDC[0x54];
} OvlObj_09382_0bf0;

typedef struct {
    unsigned char pad0[0x0C];
    unsigned int w0C;
    unsigned char pad10[0xC0];
    OvlVec3_09382_0bf0 vD0;
    unsigned char padDC[0x24];
    OvlVec3_09382_0bf0 v100;
} OvlPart_09382_0bf0;

extern float g_ovl_floor_y;
extern unsigned char g_ovl_mgr[];
extern OvlObj_09382_0bf0 g_ovl_objs[];

extern void sceVu0RotMatrix(float *, float *, OvlVec3_09382_0bf0 *);
extern void sceVu0CopyVectorXYZ(float *, OvlVec3_09382_0bf0 *);
extern OvlObj_09382_0bf0 *particle_obj_pool_alloc(void);
extern void particle_mgr_start(void *, OvlObj_09382_0bf0 *, int, int, int, void *, float);

void curse_droplet_floor_hit_cb(OvlPart_09382_0bf0 *part) {
    float mat[16];
    float pos[4];
    OvlObj_09382_0bf0 *base = &g_ovl_objs[0];
    OvlVec3_09382_0bf0 *v2 = &part->v100;
    OvlVec3_09382_0bf0 *v1 = &part->vD0;

    sceVu0UnitMatrix(mat);
    mat[0] = base->f60;
    mat[5] = base->f64;
    mat[10] = base->f68;
    sceVu0RotMatrix(mat, mat, &base->rot);
    sceVu0CopyVectorXYZ(&mat[12], &base->pos);

    pos[0] = v2->x - v1->x;
    pos[1] = v2->y - v1->y;
    pos[2] = v2->z - v1->z;
    pos[3] = 1.0f;
    sceVu0ApplyMatrix(pos, mat, pos);

    if (pos[1] >= g_ovl_floor_y) {
        OvlObj_09382_0bf0 *it = particle_obj_pool_alloc();
        if (it != 0) {
            particle_mgr_start(g_ovl_mgr, it, 2, 1, 0, 0, 0.01f);
            it->rot.y = op_random(6.2831854820251465f);
            it->pos.x = pos[0];
            it->pos.y = g_ovl_floor_y - 0.5f;
            it->pos.z = pos[2];
        }
        part->w0C = 0xFFFF0000;
    }
}
