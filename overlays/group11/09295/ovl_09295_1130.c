#include "bounce_particle.h"
#include "p8_character_path.h"
#include "common.h"
#include "shape_particle.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}


extern int MsGetChrDir(s32, void *);
extern ShapeParticle *simple_particle_pool_alloc(void);
extern BounceParticle *bounce_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void thwack_launch_debris_cb(P8CharacterPath *arg)
{
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    s32 i;
    float ang;

    if (arg->remaining >= 19) {
        return;
    }

    MsGetChrPos(arg->characterId, v00);
    v30[0] = 0.0f;
    v30[2] = 0.0f;
    MsGetChrDir(arg->characterId, &v30[1]);
    ang = 4.712389f - v30[1];
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    v30[1] = ang;

    for (i = 0; i < 3; i++) {
        ShapeParticle *p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        v20[0] = op_random(25.0f);
        v20[1] = 0.0f;
        v20[2] = op_random(5.0f);
        copy_vec(v10, v00);
        vec3_add_rotated_offset(v30, v10, v20);
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        p->position[0] = v10[0];
        p->position[1] = v00[1] - 4.0f;
        p->position[2] = v10[2];
        p->position[3] = 1.0f;
        p->velocity[0] = 0.0f;
        p->velocity[2] = 0.0f;
        p->velocity[1] = -0.2f;
        p->angle = op_random(3.1415927f);
        p->scale = (op_random_p(0.4f) + 1.0f) * 0.6f;
        p->life = 12;
        p->colorDuration = 8;
        p->colorFrame = -4;
        p->startColor.rgba[3] = 0x40;
        p->endColor.rgba[3] = 0;
    }

    for (i = 0; i < 4; i++) {
        BounceParticle *p = bounce_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        v20[0] = op_random(20.0f);
        v20[1] = 0.0f;
        v20[2] = op_random(5.0f) - 10.0f;
        copy_vec(v10, v00);
        vec3_add_rotated_offset(v30, v10, v20);
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        p->pos.x = v10[0];
        p->update = 0;
        p->pos.y = v00[1] - 4.0f;
        p->pos.z = v10[2];
        p->pos.w = 1.0f;
        p->vx = op_random(2.0f);
        p->vy = -5.0f;
        p->vz = op_random(2.0f);
        p->fallSpeed = 0.0f;
        p->gravity = 1.0f;
        p->gravityFactor = 2.0f;
        p->floorY = v00[1];
        p->angle = op_random(3.1415927f);
        p->angularVelocity = 0.0f;
        p->scale = (op_random_p(0.4f) + 1.0f) * 0.006f;
        {
            volatile BounceParticle *fade = p; /* DEBT(FAKE): volatile pointer only steers field store order */
            fade->endColor.rgba[3] = 0;
            fade->life = 6;
            fade->colorDuration = 6;
            fade->colorFrame = 0;
        }
    }

    for (i = 0; i < 3; i++) {
        ShapeParticle *p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        v20[0] = op_random(20.0f);
        v20[1] = 0.0f;
        v20[2] = op_random(5.0f) - 10.0f;
        copy_vec(v10, v00);
        vec3_add_rotated_offset(v30, v10, v20);
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 2));
        p->position[0] = v10[0];
        p->position[1] = v00[1] - 4.0f;
        p->position[2] = v10[2];
        p->position[3] = 1.0f;
        p->velocity[0] = op_random(2.0f);
        p->velocity[1] = -2.0f;
        p->velocity[2] = op_random(2.0f);
        p->angle = op_random(3.1415927f);
        p->scale = (op_random_p(0.4f) + 1.0f) * 0.05f;
        {
            volatile ShapeParticle *fade = p; /* DEBT(FAKE): volatile pointer only steers field store order */
            fade->endColor.rgba[3] = 0;
            fade->life = 6;
            fade->colorDuration = 6;
            fade->colorFrame = 0;
        }
    }
}
