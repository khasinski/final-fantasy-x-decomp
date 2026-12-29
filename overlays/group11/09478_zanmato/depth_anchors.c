#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/target/effect_target_table.h"
#include "shared/battle/attack/paired_scene.h"
extern Scene9478 *g_scene;
extern EffectTargetTable g_targets;

extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(float *, void *, float *);

/* Difference of world positions, preserving the first input's fourth lane. */
#define DIFFERENCE(dst, left, right) \
    OVL_SUB_XYZ(dst, left, right)

void zanmato_compute_target_depth_anchors(void)
{
    float matrix[4][4];
    float relative[4], world[4], rotation[4], displacement[4];
    PairedScene *scene = &g_scene->scene;
    int i;
    displacement[2] = -100000.0f;
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixY(matrix, matrix, -scene->heading);
    for (i = 1; i < g_targets.count; i++) {
        effect_target_get_pos(i, world, 0);
        DIFFERENCE(relative, world, scene->origin.f);
        relative[3] = 1.0f;
        sceVu0ApplyMatrix(relative, matrix, relative);
        relative[2] += effect_target_get_width(i);
        if (relative[2] > displacement[2]) {
            displacement[2] = relative[2];
        }
    }

    rotation[0] = 0.0f;
    rotation[1] = scene->heading;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    displacement[0] = 0.0f;
    displacement[1] = 0.0f;
    displacement[2] += 20.0f;
    displacement[3] = 1.0f;
    MMI_COPY_VEC_A3_SRC_FIRST(scene->targetPosition.f, scene->origin.f);
    vec3_add_rotated_offset(rotation, scene->targetPosition.f, displacement);
    displacement[2] = 100.0f;
    MMI_COPY_VEC_A3_SRC_FIRST(scene->poses[0].position.f, scene->targetPosition.f);
    vec3_add_rotated_offset(rotation, scene->poses[0].position.f, displacement);
    MMI_COPY_VEC_A3_SRC_FIRST(scene->poses[1].position.f, scene->poses[0].position.f);
}
