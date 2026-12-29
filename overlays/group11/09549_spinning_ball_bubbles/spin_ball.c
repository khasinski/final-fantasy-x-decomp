/* 09549: start of a blitzball match. The bubbles and the ball that spins in the middle. */
#include "shared/particle/looping_particle.h"
#include "shared/math/random_unit.h"
#include "shared/particle/animated/animated_particle.h"

extern Slot80 g_spinball_part;
extern int g_effect_frame;
extern float g_spinball_pos[4];
extern char g_msg_scene_spnball_init[];

extern int effect_debug_log(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *, ShapeAnimation *);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void blitzoff_spawn_bubble(AnimatedParticlePool *pool, ShapeAnimation *shape_anim, struct Vec4 *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        return;
    }
    p->remaining = 20;
    p->life = 20;
    p->flags = 2;
    p->pos[0] = center->x + RANDOM_SIGNED() * 1.7f;
    p->pos[1] = center->y + RANDOM_SIGNED() * 1.7f;
    p->pos[2] = center->z + RANDOM_SIGNED() * 1.7f;
    p->anim.rotation = TkDegtoRad(RANDOM_UNIT() * 360.0f);
    p->anim.scale = RANDOM_UNIT() * 0.0625f * 0.1f;
}

void blitzoff_spinball_init(void)
{
    effect_debug_log(g_msg_scene_spnball_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_spinball_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    g_spinball_part.pose.position.x = 0.0f;
    g_spinball_part.pose.position.y = 0.0f;
    g_spinball_part.pose.position.z = 0.0f;
    g_spinball_part.pose.position.w = 1.0f;
    SetPartAngles(&g_spinball_part, 0, 0, 0);
    SetPartScale(&g_spinball_part, 0.01875f);
    g_spinball_pos[0] = 0.0f;
    g_spinball_pos[1] = -503.5f;
    g_spinball_pos[2] = 0.0f;
    g_spinball_pos[3] = 1.0f;
}

#define SHARED_FN blitzoff_spinball_update
#define SHARED_BALL_PART g_spinball_part
#define SHARED_BALL_POSITION g_spinball_pos
#include "blitzoff_ball_update.inc.c"
#undef SHARED_FN
#undef SHARED_BALL_PART
#undef SHARED_BALL_POSITION
