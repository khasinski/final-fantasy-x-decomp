#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    s32 w00;
    s32 w04;
} Pair8_09314_1368;

typedef struct {
    u8 pad00[0x14];
    Pair8_09314_1368 *p14;
} Task1368;

typedef struct {
    u8 pad00[0x10];
    Vec4 pos;
    float vx, vy, vz;
    float rot;
    float f30;
    u8 pad34[0x4];
    s32 w38;
    s32 w3C;
} Part7C40;


extern Part7C40 *simple_particle_pool_alloc(void);

void mana_beam_hit_sparks_task(Task1368 *a0)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    Pair8_09314_1368 *p = a0->p14;
    Part7C40 *s0;

    p->w04--;
    if (p->w04 <= 0) {
        effect_task_free(a0);
        return;
    }

    effect_target_get_pos(p->w00, &v00, 1);
    v10.x = 0.0f;
    v10.y = effect_target_get_yaw(-1);
    v10.z = 0.0f;
    v10.w = 0.0f;
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = 2.0f;
    v30.w = 1.0f;
    vec3_add_rotated_offset(&v10, &v00, &v30);

    v20.x = v20.y = v20.z = 0.0f;
    v20.w = 1.0f;
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = -0.2f;
    v30.w = 1.0f;
    vec3_add_rotated_offset(&v10, &v20, &v30);

    s0 = simple_particle_pool_alloc();
    if (s0 != 0) {
        shape_player_init(s0, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        s0->pos.x = v00.x + op_random(3.0f);
        s0->pos.y = v00.y + op_random(6.0f);
        s0->pos.z = v00.z + op_random(3.0f);
        s0->pos.w = 1.0f;
        s0->vx = v20.x * (op_random_p(0.5f) + 1.0f);
        s0->vy = op_random(0.1f);
        s0->vz = v20.z * (op_random_p(0.5f) + 1.0f);
        s0->rot = op_random(6.2831855f);
        {
            float sz = (op_random_p(1.0f) + 1.0f) * 0.12f;
            s0->w3C = 0;
            s0->w38 = -1;
            s0->f30 = sz;
        }
    }
}
