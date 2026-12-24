#include "animated_particle_slot.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 pos;
    float f10;
    float f14;
    int w18;
    int w1C;
} SpawnTbl9732;

typedef struct {
    u8 pad00[0x2C];
    int idx;
} OvlArg9732;

extern P8PObj *g_scene_work;
extern SpawnTbl9732 g_explosion_spawn_table[];
extern u8 g_particle_mgr[];
struct Oef2Hdr;
extern struct Oef2Hdr g_res_data;
extern int g_debris_bone_ids[];

extern int particle_mgr_start(void *, void *, int, int, float, int, int);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_target_get_bone_pos(int, int, void *, void *);

P8PObj *overpass_expl1_start_entry(int idx)
{
    SpawnTbl9732 *e = &g_explosion_spawn_table[idx];
    P8PObj *ctx = &g_scene_work[idx];
    P8Vec *dst;

    particle_mgr_start(g_particle_mgr, ctx, e->w18, 0, e->f10, 0, 0);
    dst = &ctx->trans;
    MMI_COPY_VEC_A3(dst, &e->pos);
    ctx->rot.v.y = e->f14;
    return ctx;
}

void overpass_expl1_start_cb(OvlArg9732 *arg)
{
    overpass_expl1_start_entry(arg->idx);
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
