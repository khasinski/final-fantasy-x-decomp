#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"
#include "shared/particle/particle_spawn.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern ParticleSpawnScene *g_scene_work;
extern ParticleSpawn g_explosion_spawn_table[];
extern P8PppMgr g_particle_mgr;
struct Oef2Hdr;
extern struct Oef2Hdr g_res_data;
extern int g_debris_bone_ids[];

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, int);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_target_get_bone_pos(int, int, void *, void *);

P8PObj *overpass_expl1_start_entry(int idx)
{
    ParticleSpawn *e = &g_explosion_spawn_table[idx];
    P8PObj *ctx = &g_scene_work->particles[idx];
    P8Vec *dst;

    particle_mgr_start(&g_particle_mgr, ctx, e->resource, e->speed, 0, 0, 0);
    dst = &ctx->trans;
    MMI_COPY_VEC_A3(dst, &e->position);
    ctx->rot.v.y = e->yaw;
    return ctx;
}

void overpass_expl1_start_cb(EffectScript *script)
{
    overpass_expl1_start_entry(script->reg[0].number);
}

void overpass_expl1_emit_debris(void)
{
    float tmp[4];
    AnimatedParticleSlot *p = animated_particle_pool_alloc();

    if (p == 0) {
        return;
    }
    shape_player_init(&p->animation, op_oef2_a_get(&g_res_data, 9, 0));
    tmp[0] = op_random(2.0f) * 1000.0f;
    tmp[1] = op_random(1.0f) * 1000.0f;
    tmp[2] = op_random(1.0f) * 1000.0f;
    tmp[3] = 1.0f;
    effect_target_get_bone_pos(-1, g_debris_bone_ids[rand() % 5], tmp, p);
    p->velocity[0] = op_random(5.0f);
    p->velocity[1] = -(op_random_p(5.0f) + 3.0f);
    p->velocity[2] = op_random(5.0f);
    p->angle = op_random(3.1415927f);
    p->acceleration[0] = p->velocity[0] * -op_random(0.02f);
    p->acceleration[1] = 0.0f;
    p->acceleration[2] = p->velocity[2] * -op_random(0.02f);
    p->accelerationScale = 1.0f;
    p->baseScale = (op_random(0.2f) + 1.0f) * 0.2f;
    p->life = -1;
    p->colorDuration = 0;
}
