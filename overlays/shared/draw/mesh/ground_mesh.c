#include "shared/ego/task_and_control_init.h"

#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"
#include "shared/draw/model/model_emitter_init.h"
extern void *g_effect_oef2;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern void *g_ground_omd;

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x34];
    EgoVec pos;
    u8 pad80[0x60];
    EgoStdMat mat;
} GroundOmd_09316;

void ego_build_ground_omd_256(GroundOmd_09316 *ground, EgoVec *position, EgoIVec *rotation) {
    float mat[16];
    float v0[4];
    float v1[4];
    u32 *tex;

    tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 0);

    ego_vec_init(&ground->pos, &g_scene_root);
    sceVu0ScaleVector(&ground->pos.v, &position->v, 0.1f);
    ground->pos.v.w = 1.0f;

    ego_std_mat_init(&ground->mat, &g_scene_root, &g_root_mat, &ground->pos, rotation, &g_ego_unit_scale);
    ego_std_mat_visit(&ground->mat, g_ego_visit_mark);

    v0[0] = -6.1f;
    v0[1] = 0.0f;
    v0[2] = -6.1f;
    v0[3] = 1.0f;

    v1[0] = 6.1f;
    v1[1] = 0.0f;
    v1[2] = 6.1f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, ground->mat.worldMatrix);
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

    ground->state = 0;
}
