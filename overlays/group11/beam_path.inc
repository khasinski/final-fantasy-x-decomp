/* Shared cubic beam path setup. Each effect supplies its model table and ID. */
#include "model_particle_scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3_IN2(dst, src); MMI_COPY_SQ_A3(dst); }

extern u8 BEAM_MODEL_TABLE[];

extern void BEAM_DIRECTION(float *, float *, float *);
extern void sceVu0UnitMatrix(float (*)[4]);
extern void sceVu0RotMatrixX(float (*)[4], float (*)[4], float);
extern void sceVu0RotMatrixY(float (*)[4], float (*)[4], float);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern void BEAM_SETUP(void *, ParticleModel *, s32, s32, s32, s32, float);

void BEAM_PATH_INIT(BeamPath *path, float *start, float *end, float bend)
{
    float rotation[4][4];
    float offset[4];
    float angles[4];
    float dx, dz;
    float dy;
    float *v0;
    float *v1;

    BEAM_DIRECTION(angles, start, end);
    sceVu0UnitMatrix(rotation);
    sceVu0RotMatrixX(rotation, rotation, angles[0]);
    sceVu0RotMatrixY(rotation, rotation, angles[1]);
    offset[0] = bend;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    sceVu0ApplyMatrix(offset, rotation, offset);

    {
        float x0 = start[0];
        float x1 = end[0] - x0;
        float y1 = end[1];
        /* DEBT(REG): Keep y0 in $f2 until the Y difference is computed. */
        register float y0 __asm__("$f2");
        float z1;
        /* DEBT(REG): Keep z0 in $f5 for the final coordinate subtraction. */
        register float z0 __asm__("$f5");
        /* DEBT(ORDER): Finish the X subtraction before loading the starting Y. */
        __asm__("" : "+f"(x1), "+f"(y1));
        y0 = start[1];
        /* DEBT(ORDER): Load the starting Y before the ending Z. */
        __asm__("" : "+f"(y0) : "f"(x1));
        z1 = end[2];
        /* DEBT(ORDER): Load the ending Z before the starting Z. */
        __asm__("" : "+f"(z1) : "f"(y0));
        z0 = start[2];
        /* DEBT(ORDER): Finish loading Z before dividing the coordinate differences. */
        __asm__("" : "+f"(z0) : "f"(z1));
        dx = x1 / 3.0f;
        dy = (y1 - y0) / 3.0f;
        dz = (z1 - z0) / 3.0f;
    }

    COPY_VEC(path->control[0], start);

    v1 = path->control[1];
    v0 = path->control[3];
    /* DEBT(ORDER): Keep the endpoint address live after the X division. */
    __asm__("" : "+r"(v0) : "f"(dx));
    v1[0] = start[0] + dx + offset[0];
    v1[1] = start[1] + dy + offset[1];
    v1[2] = start[2] + dz + offset[2];
    v1[3] = 1.0f;

    v1 = path->control[2];
    v1[0] = start[0] + dx * 2.0f - offset[0];
    v1[1] = start[1] + dy * 2.0f - offset[1];
    v1[2] = start[2] + dz * 2.0f - offset[2];
    v1[3] = 1.0f;

    COPY_VEC(v0, end);

    path->remaining = 0x1E;
    path->step = 1.0f / 30.0f;
    path->progress = 0.0f;

    COPY_VEC(path->initialPosition, start);

    BEAM_SETUP(BEAM_MODEL_TABLE, &path->model, BEAM_MODEL_ID, 0, 0, 0, 0.05f);
    COPY_VEC(path->model.position, start);
}
