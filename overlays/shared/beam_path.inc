/* Shared cubic beam path setup. Each effect supplies its model table and ID. */
#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"

extern u8 BEAM_MODEL_TABLE[];

extern void BEAM_DIRECTION(float *, float *, float *);
extern void sceVu0UnitMatrix(float (*)[4]);
extern void sceVu0RotMatrixX(float (*)[4], float (*)[4], float);
extern void sceVu0RotMatrixY(float (*)[4], float (*)[4], float);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern void *BEAM_SETUP(void *, ParticleModel *, s32, float, s32, s32, s32);

/* The two inner control points lie at one and two thirds of the way; `bend`
 * moves them sideways in opposite directions. */
void BEAM_PATH_INIT(BeamPath *path, float *start, float *end, float bend)
{
    float rotation[4][4];
    float offset[4];
    float angles[4];
    float dx, dy, dz;
    float *point;

    BEAM_DIRECTION(angles, start, end);
    sceVu0UnitMatrix(rotation);
    sceVu0RotMatrixX(rotation, rotation, angles[0]);
    sceVu0RotMatrixY(rotation, rotation, angles[1]);
    offset[0] = bend;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(offset, rotation, offset);

    dx = (end[0] - start[0]) / 3.0f;
    dy = (end[1] - start[1]) / 3.0f;
    dz = (end[2] - start[2]) / 3.0f;

    copy_vec(path->control[0], start);

    point = path->control[1];
    point[0] = start[0] + dx + offset[0];
    point[1] = start[1] + dy + offset[1];
    point[2] = start[2] + dz + offset[2];
    point[3] = 1.0f;

    point = path->control[2];
    point[0] = start[0] + dx * 2.0f - offset[0];
    point[1] = start[1] + dy * 2.0f - offset[1];
    point[2] = start[2] + dz * 2.0f - offset[2];
    point[3] = 1.0f;

    copy_vec(path->control[3], end);

    path->remaining = 30;
    path->step = 1.0f / 30.0f;
    path->progress = 0.0f;

    copy_vec(path->initialPosition, start);

    BEAM_SETUP(BEAM_MODEL_TABLE, &path->model, BEAM_MODEL_ID, 0.05f, 0, 0, 0);
    copy_vec(path->model.position, start);
}
