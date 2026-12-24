#include "ego_init.h"

#include "ovl_resident.h"
extern void *g_effect_oef2;
extern u8 g_ego_unit_scale[];
extern u8 g_root_mat[];
extern u8 g_ego_visit_mark;

extern void func_01B0B2D8(void *);
extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);

#include "externs.h"
#include "ffx/oef2.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x34];
    EgoVec pos;
    u8 pad80[0x60];
    EgoStdMat mat;
} GroundOmd_09247;

static __inline__ void set_mat_order(EgoStdMat *obj, u8 order) {
    struct { EgoStdMat *obj; u8 pad; u8 order; } m;
    m.obj = obj;
    m.order = order;
    func_01B0B2D8(&m);
}

void meteor_decal_init(GroundOmd_09247 *a0, EgoVec *a1, EgoIVec *a2) {
    float mat[16];
    float v0[4];
    float v1[4];
    u32 *tex;

    tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 5);

    ego_vec_init(&a0->pos, (EgoNode *)g_scene_root);
    sceVu0ScaleVector(&a0->pos.v, &a1->v, 0.1f);
    a0->pos.v.w = 1.0f;

    ego_std_mat_init(&a0->mat, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &a0->pos, a2, (EgoVec *)g_ego_unit_scale);
    set_mat_order(&a0->mat, g_ego_visit_mark);

    v0[0] = -8.0f;
    v0[1] = 0.0f;
    v0[2] = -8.0f;
    v0[3] = 1.0f;

    v1[0] = 8.0f;
    v1[1] = 0.0f;
    v1[2] = 8.0f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, a0->mat.mA0);
    sceVu0InversMatrix(mat, mat);

    yiRectToOMD(g_ground_omd, 0x40000, 0, 0, mat, v0, v1, 1);
    yiRectToOMD_maketex(
        g_ground_omd,
        v0,
        v1,
        0x80,
        ((*tex & 0x3FFF) >> 5) | 0x01020000,
        0x007F0000007F0000ULL,
        1.0f
    );

    a0->state = 0;
}
