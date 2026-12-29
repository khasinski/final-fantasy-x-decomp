#include "common.h"

#include "shared/battle/resident_api.h"
#include "ffx/types.h"
#include "diamond_dust_scene_state.h"
#include "diamond_dust_scene_work.h"
#include "ffx/oef2.h"

typedef struct {
    s16 x, y, z;
} ShardVertex;

extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

void diamond_dust_ice_shards_init(void)
{
    float rotation[16];
    float aim[16];
    float velocity[4];
    float source[4];
    float direction[4];
    DiamondDustWork *work = g_scene_work;
    OmdH *model;
    ShardVertex *verts;
    ShardVertex *vertex;
    OmdPrimH *group;
    OmdG3L *tri;
    s32 i;
    s32 left;
    float min_z;
    float max_z;
    float span_z;
    float ang;
    IceShard *shard;

    model = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0);
    min_z = 50000.0f;
    max_z = -50000.0f;
    group = (OmdPrimH *)((u8 *)model + model->pa);
    verts = (ShardVertex *)((u8 *)model + model->va);
    left = model->pc;

    while (left > 0) {
        tri = (OmdG3L *)(group + 1);
        if (group->ptype == OMD_G3L) {
            for (i = 0; i < group->pc; i++, tri++) {
                float z;
                vertex = &verts[tri->face.v[0]];
                z = (float)vertex->z;
                if (z < min_z) {
                    min_z = z;
                }
                if (z > max_z) {
                    max_z = z;
                }
            }
        }
        left -= group->pc;
        group = (OmdPrimH *)tri;
    }

    span_z = max_z - min_z;
    sceVu0UnitMatrix(rotation);
    shard = work->shards;
    sceVu0RotMatrixY(rotation, rotation, work->yaw);
    source[0] = 0.0f;
    source[1] = 0.0f;
    source[2] = 70.0f;
    source[3] = 0.0f;
    sceVu0ApplyMatrix(source, rotation, source);

    ang = work->yaw + 3.1415927410125732f;
    group = (OmdPrimH *)((u8 *)model + model->pa);
    left = model->pc;
    if (ang > 3.1415927410125732f) {
        ang -= 6.2831854820251465f;
    } else if (ang < -3.1415927410125732f) {
        ang += 6.2831854820251465f;
    }

    sceVu0UnitMatrix(rotation);
    rotation[10] = 0.01f;
    rotation[5] = 0.01f;
    rotation[0] = 0.01f;
    sceVu0RotMatrixY(rotation, rotation, ang);

    while (left > 0) {
        tri = (OmdG3L *)(group + 1);
        if (group->ptype == OMD_G3L) {
            for (i = 0; i < group->pc; i++, tri++, shard++) {
                float f;
                s32 r;
                vertex = &verts[tri->face.v[0]];

                shard->pos[0] = (float)vertex->x;
                shard->pos[1] = 0.0f;
                shard->pos[2] = (float)vertex->z;
                shard->pos[3] = 1.0f;
                shard->delay = (s32)(((shard->pos[2] - min_z) / span_z) * 10.0f) + (rand() % 3);
                sceVu0ApplyMatrix(shard->pos, rotation, shard->pos);
                vec3_dir_to_pitch_yaw(direction, source, shard->pos);
                sceVu0UnitMatrix(aim);
                sceVu0RotMatrixY(aim, aim, direction[1]);
                velocity[0] = 0.0f;
                velocity[1] = 0.0f;
                velocity[2] = -(op_random(1.25f) + 1.25f);
                velocity[3] = 1.0f;
                sceVu0ApplyMatrix(velocity, aim, velocity);

                shard->angles[0] = 0.0f;
                shard->angles[1] = ang + op_random(0.31415927410125732f);
                shard->angles[2] = 0.0f;
                shard->lightAngles[0] = op_random(3.1415927410125732f);
                shard->lightAngles[1] = op_random(3.1415927410125732f);
                shard->lightAngles[2] = op_random(3.1415927410125732f);
                shard->lightStep[0] = op_random(0.031415928155183792f);
                shard->lightStep[1] = op_random(0.031415928155183792f);
                shard->lightStep[2] = 0.0f;
                shard->uv[0] = op_random_p(1.0f) + 1.0f;
                shard->uv[1] = op_random_p(1.0f) + 1.0f;
                shard->uvStep[0] = op_random(0.01f);
                shard->uvStep[1] = op_random(0.01f);
                shard->color1 = (rand() % 17) + 0x40;
                shard->color2 = (rand() % 17) + 0x20;
                shard->material = rand() % 3;
                switch (shard->material) {
                case 0:
                    shard->scale[0] = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    shard->scale[1] = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    shard->scale[2] = (op_random(0.5f) + 1.0f) * 0.02f * 1.5f;
                    break;
                case 1:
                    shard->scale[0] = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    shard->scale[1] = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    shard->scale[2] = (op_random(0.5f) + 1.0f) * 0.01f * 1.5f;
                    break;
                default:
                    shard->scale[0] = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    shard->scale[1] = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    shard->scale[2] = (op_random(0.1f) + 1.0f) * 0.01f * 1.5f;
                    break;
                }
                f = op_random(0.25f) * 1.5f + 0.75f;
                shard->angularVelocity[0] = op_random_p(0.1f) * 1.5f + 0.01f;
                shard->angularVelocity[1] = op_random_p(0.1f) * 1.5f + 0.01f;
                shard->angularVelocity[2] = 0.0f;
                shard->angularVelocity[3] = 0.0f;
                if ((rand() & 1) == 0) {
                    shard->angularVelocity[0] = -shard->angularVelocity[0];
                }
                if ((rand() & 1) == 0) {
                    shard->angularVelocity[1] = -shard->angularVelocity[1];
                }
                shard->angularAccel[0] = shard->angularVelocity[0] * -0.005f * 1.5f;
                shard->angularAccel[1] = shard->angularVelocity[1] * -0.005f * 1.5f;
                shard->angularAccel[2] = 0.0f;
                shard->angularAccel[3] = 0.0f;
                shard->velocity[0] = velocity[0] * f;
                shard->velocity[1] = -(op_random_p(4.5f) + 0.5f);
                shard->velocity[2] = velocity[2] * f;
                shard->velocity[3] = 1.0f;
                shard->acceleration[0] = shard->velocity[0] * -0.006f * 1.5f;
                shard->acceleration[1] = shard->velocity[1] * -0.012f * 1.5f;
                shard->acceleration[2] = shard->velocity[2] * -0.006f * 1.5f;
                shard->acceleration[3] = 1.0f;
                shard->tint = rand() % 17;
                shard->hold = (rand() % 21) + 45;
                r = (rand() % 11) + 20;
                {
                    s32 sum = shard->hold + r;
                    shard->fadeDuration = r;
                    shard->scaleLeft = sum;
                    shard->fadeLeft = r;
                    shard->scaleDuration = sum;
                }
            }
        }
        left -= group->pc;
        group = (OmdPrimH *)tri;
    }
}
