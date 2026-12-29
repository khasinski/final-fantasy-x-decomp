#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9649 *g_scene_work;
extern void *g_ground_slab_mesh;
extern void vec3_add_rotated_offset(float *, float *, float *);

void hellfire_init_ground_slab_bounds(void)
{
    float slabMtx[4][4];
    float slabInverse[4][4];
    float slabPos[4];
    float rot[4];
    float offset[4];
    float min[4];
    float max[4];
    ParticleScene9649 *scene;
    float yaw;
    s32 bits;

    offset[0] = 23.4334011f;
    offset[1] = 0.0f;
    offset[2] = -7.58119392f;
    offset[3] = 1.0f;
    scene = g_scene_work;

    rot[0] = 0.0f;
    yaw = scene->facing[1] - 1.22173059f;
    if (yaw > 3.14159274f) {
        yaw -= 6.28318548f;
    } else if (yaw < -3.14159274f) {
        yaw += 6.28318548f;
    }
    rot[1] = yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;

    MMI_COPY_VEC_A3(slabPos, scene->front);
    vec3_add_rotated_offset(rot, slabPos, offset);

    yaw = scene->facing[1] - 1.74532926f;
    if (yaw > 3.14159274f) {
        yaw -= 6.28318548f;
    } else if (yaw < -3.14159274f) {
        yaw += 6.28318548f;
    }
    rot[1] = yaw;

    sceVu0UnitMatrix(&slabMtx[0][0]);
    sceVu0RotMatrix(&slabMtx[0][0], &slabMtx[0][0], rot);

    {
        float *dst;
        float scale = 0.100000001f;
        dst = slabMtx[3];
        VU0_SCALE_XYZ_VF1(dst, slabPos, scale);
    }

    sceVu0InversMatrix(&slabInverse[0][0], &slabMtx[0][0]);

    min[0] = -4.9000001f;
    min[1] = 0.0f;
    min[2] = -4.9000001f;
    min[3] = 1.0f;
    max[0] = 4.80000019f;
    max[1] = 0.0f;
    max[2] = 4.80000019f;
    max[3] = 1.0f;
    yiRectToOMD(g_ground_slab_mesh, 0x80000, 0, 0, &slabInverse[0][0], min, max, 1);

    {
        float *boundsMin = scene->bounds.min;
        MMI_COPY_VEC_A3(boundsMin, min);
    }
    MMI_COPY_VEC_A3(scene->bounds.max, max);
}
