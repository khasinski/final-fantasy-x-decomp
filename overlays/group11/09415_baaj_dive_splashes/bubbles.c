/* 09415: the sahagins dive. Bubbles around them and the splashes on the water. */
#include "shared/particle/looping_particle.h"
#include "shared/math/random_unit.h"
#include "shared/particle/animated/animated_particle.h"

#include "bubble_resources.h"
#include "ffx/oef2.h"
extern float g_bubble_alpha_curve[];     /* by age, BUBBLE_LIFE frames */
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

void sahagin_dive_spawn_bubble(AnimatedParticlePool *pool, ShapeAnimation *shape_anim, struct Vec4 *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_particle_overflow);
        return;
    }
    p->remaining = BUBBLE_LIFE;
    p->pos[0] = center->x + RANDOM_SIGNED() * 7.0f;
    p->pos[1] = center->y + RANDOM_SIGNED() * 7.0f;
    p->pos[2] = center->z + RANDOM_SIGNED() * 7.0f;
    p->velocity[0] = RANDOM_SIGNED() * 0.5f;
    p->velocity[1] = RANDOM_SIGNED() * 0.5f;
    p->velocity[2] = RANDOM_SIGNED() * 0.5f;
    p->anim.rotation = TkDegtoRad(RANDOM_UNIT() * 360.0f);
    p->anim.scale = RANDOM_UNIT() * 0.015;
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
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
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
        SetPartPosition(p, -3.637575f, -120.72407f, -26.220215f);
        SetPartScale(p, 0.075f);
    } else if (idx == 1) {
        SetPartPosition(p, -59.213173f, -120.62401f, -33.756535f);
        SetPartScale(p, 0.075f);
    } else if (idx == 2) {
        SetPartPosition(p, -34.6952f, -121.43228f, -33.901085f);
        SetPartScale(p, 0.049f);
    }
    SetPartAngles(p, 0, 0, 0);
    return 1;
}
