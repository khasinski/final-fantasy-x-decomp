#include "shared/ego/task_and_control_init.h"

#include "shared/battle/resident_api.h"
extern void *g_effect_oef2;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern u8 g_ego_visit_mark;

#include "scene_globals.h"
#include "ffx/oef2.h"
#include "shared/draw/model/model_emitter_init.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x34];
    EgoVec pos;
    u8 pad80[0x60];
    EgoStdMat mat;
} GroundOmd_09247;

void meteor_decal_init(GroundOmd_09247 *decal, EgoVec *position, EgoIVec *angles) {
    float mat[16];
    float v0[4];
    float v1[4];
    u32 *tex;

    tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 5);

    ego_vec_init(&decal->pos, &g_scene_root);
    sceVu0ScaleVector(&decal->pos.v, &position->v, 0.1f);
    decal->pos.v.w = 1.0f;

    ego_std_mat_init(&decal->mat, &g_scene_root, &g_root_mat, &decal->pos, angles, &g_ego_unit_scale);
    ego_std_mat_visit(&decal->mat, g_ego_visit_mark);

    v0[0] = -8.0f;
    v0[1] = 0.0f;
    v0[2] = -8.0f;
    v0[3] = 1.0f;

    v1[0] = 8.0f;
    v1[1] = 0.0f;
    v1[2] = 8.0f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, decal->mat.worldMatrix);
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

    decal->state = 0;
}
