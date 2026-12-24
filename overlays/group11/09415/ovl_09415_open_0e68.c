/* 09415: the sahagins dive. Bubbles around them and the splashes on the water. */
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern float g_bubble_alpha_curve[];     /* by age, BUBBLE_LIFE frames */
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_splash_parts[];
extern void *g_bubble_shape_anim;        /* a ShapeAnimation; with that type the stores change their order */
extern ShapeDrawWork g_bubble_draw_work;
extern AnimatedParticlePool g_bubble_pool;
extern char g_msg_particle_overflow[];
extern char g_msg_bubble_draw_init[];
extern char g_msg_splash_init[];

extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(AnimatedParticlePool *, AnimatedParticle *, int);
extern void anim_particle_pool_update(AnimatedParticlePool *);
extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *, ShapeAnimation *);
extern void *anim_particle_pool_draw(AnimatedParticlePool *, ShapeDrawParams *, void *, float);
extern void anim_particle_pool_set_forces(AnimatedParticlePool *, float gravity, float drag, float *matrix);

#define BUBBLE_LIFE 32

/* A random number from 0 to 1, and one from -1 to 1. */
static __inline__ float random_unit(void)
{
    return (float)(rand() & 0x7FFF) / 32767.0f;
}

static __inline__ float random_signed(void)
{
    return (random_unit() - 0.5f) * 2.0f;
}

void sahagin_dive_spawn_bubble(AnimatedParticlePool *pool, ShapeAnimation *shape_anim, struct Vec4 *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_particle_overflow);
        return;
    }
    p->remaining = BUBBLE_LIFE;
    p->pos[0] = center->x + random_signed() * 7.0f;
    p->pos[1] = center->y + random_signed() * 7.0f;
    p->pos[2] = center->z + random_signed() * 7.0f;
    p->velocity[0] = random_signed() * 0.5f;
    p->velocity[1] = random_signed() * 0.5f;
    p->velocity[2] = random_signed() * 0.5f;
    p->anim.rotation = TkDegtoRad(random_unit() * 360.0f);
    p->anim.scale = random_unit() * 0.015;
}

int sahagin_dive_emit_bubbles(int idx)
{
    struct Vec4 pos;
    int i;

    Ch_ElemGetPos(g_monster_chrs[idx], 57, 0, &pos);
    for (i = 0; i < 5; i++) {
        sahagin_dive_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    }
    return 1;
}

int sahagin_dive_bubble_draw_init(void)
{
    effect_debug_log(g_msg_bubble_draw_init, g_effect_frame);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 1000);
    anim_particle_pool_set_forces(&g_bubble_pool, 0.025f, 0.0f, 0);
    return 1;
}

int sahagin_dive_bubble_draw_update(void)
{
    int i;
    AnimatedParticle *item = g_bubble_pool.items;
    void *packet;

    for (i = 0; i < g_bubble_pool.count; i++, item++) {
        if (item->active != 0) {
            item->anim.alpha = g_bubble_alpha_curve[BUBBLE_LIFE - item->remaining] * 0.5f;
        }
    }
    anim_particle_pool_update(&g_bubble_pool);
    packet = g_shape_packet_ptr;
    g_shape_packet_ptr = anim_particle_pool_draw(&g_bubble_pool, &g_bubble_draw_work.draw, packet, 0.0f);
    return 1;
}

int sahagin_dive_splash_init(Slot80 *p)
{
    int idx = p - g_splash_parts;

    effect_debug_log(g_msg_splash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    if (idx == 0) {
        p->pose.position.x = -3.637575f;
        p->pose.position.y = -120.72407f;
        p->pose.position.z = -26.220215f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        p->pose.position.x = -59.213173f;
        p->pose.position.y = -120.62401f;
        p->pose.position.z = -33.756535f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.075f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 2) {
        p->pose.position.x = -34.6952f;
        p->pose.position.y = -121.43228f;
        p->pose.position.z = -33.901085f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.049f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
