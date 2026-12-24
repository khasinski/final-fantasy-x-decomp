#include "ego_init.h"

#include "ovl_resident.h"
#include "ffx/oef2.h"
extern void *g_effect_oef2;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern void *g_ground_omd;

extern void func_01B09CC0(void *);
extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x34];
    EgoVec pos;
    u8 pad80[0x60];
    EgoStdMat mat;
} GroundOmd_09316;

static __inline__ void set_mat_order(EgoStdMat *obj, u8 order) {
    struct { EgoStdMat *obj; u8 pad; u8 order; } m;
    m.obj = obj;
    m.order = order;
    func_01B09CC0(&m);
}

void ego_build_ground_omd_256(GroundOmd_09316 *a0, EgoVec *a1, EgoIVec *a2) {
    float mat[16];
    float v0[4];
    float v1[4];
    u32 *tex;

    tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 0);

    ego_vec_init(&a0->pos, &g_scene_root);
    sceVu0ScaleVector(&a0->pos.v, &a1->v, 0.1f);
    a0->pos.v.w = 1.0f;

    ego_std_mat_init(&a0->mat, &g_scene_root, &g_root_mat, &a0->pos, a2, &g_ego_unit_scale);
    set_mat_order(&a0->mat, g_ego_visit_mark);

    v0[0] = -6.1f;
    v0[1] = 0.0f;
    v0[2] = -6.1f;
    v0[3] = 1.0f;

    v1[0] = 6.1f;
    v1[1] = 0.0f;
    v1[2] = 6.1f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, a0->mat.mA0);
    sceVu0InversMatrix(mat, mat);

    yiRectToOMD(g_ground_omd, 0x40000, 0, 0, mat, v0, v1, 1);
    yiRectToOMD_maketex(
        g_ground_omd,
        v0,
        v1,
        0x100,
        ((*tex & 0x3FFF) >> 5) | 0x01040000,
        0x00FF000000FF0000ULL,
        1.0f
    );

    a0->state = 0;
}
