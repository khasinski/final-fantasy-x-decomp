#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
struct Chr;
extern struct Chr *g_monster1_chr;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_part;
extern void *g_blood_shape_anims[2];
extern ShapeDrawWork g_blood_draw_works[2];
extern void *g_blood_particles[2];
extern AnimatedParticlePool g_blood_pools[2];
extern char g_msg_particle_overflow[];
extern char g_msg_blood_init[];
extern char g_msg_blood_close[];
extern char g_msg_smoke_init[];


extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, float, float, int);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void sahagin_eaten_spawn_blood_particle(void *pool, void *shape_anim, float *spawn_pos, int variant)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_particle_overflow);
        return;
    }
    p->remaining = 0x10;
    p->life = 0x10;
    p->pos[0] = spawn_pos[0];
    p->pos[1] = spawn_pos[1];
    p->pos[2] = spawn_pos[2];
    p->velocity[0] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->velocity[1] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->velocity[2] = (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 0.75f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = 0.1875f;
    if (variant == 0) {
        p->anim.r = 0x18;
        p->anim.g = 0x7;
        p->anim.b = 0x6;
        p->anim.alpha = 1.0f;
    } else {
        p->anim.r = 0x3C;
        p->anim.g = 0x6E;
        p->anim.b = 0x5A;
        p->anim.alpha = 1.0f;
    }
}

void sahagin_eaten_blood_init(void)
{
    int i;
    void *tex = 0;

    effect_debug_log(g_msg_blood_init, g_effect_frame);
    for (i = 0; i < 2; i++) {
        ShapeDrawWork *sp;
        if (i == 0) {
            tex = op_oef2_a_get(g_effect_oef2, 4, 0);
        } else if (i == 1) {
            tex = op_oef2_a_get(g_effect_oef2, 4, 1);
        }
        g_blood_shape_anims[i] = tex;
        sp = &g_blood_draw_works[i];
        memset(sp, 0, 0x30);
        sp->draw.flags = 0x80;
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&g_blood_pools[i], g_blood_particles[i], 500);
        anim_particle_pool_set_forces(&g_blood_pools[i], 0.0f, 0.0f, 0);
    }
}

int sahagin_eaten_blood_update(void)
{
    float pos[4];
    int i;

    Ch_ElemGetPos(g_monster1_chr, 0x3C, 0, (struct Vec4 *)pos);
    if ((((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f > 0.0f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&g_blood_pools[0], g_blood_shape_anims[0], pos, 0);
        }
    }
    if (((float)(rand() & 0x7FFF) / 32767.0f) < 0.25f) {
        for (i = 0; i < 1; i++) {
            sahagin_eaten_spawn_blood_particle(&g_blood_pools[1], g_blood_shape_anims[1], pos, 1);
        }
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_update(&g_blood_pools[i]);
        g_shape_packet_ptr = anim_particle_pool_draw(&g_blood_pools[i], &g_blood_draw_works[i], g_shape_packet_ptr, 0.0f);
    }
    return 1;
}

int sahagin_eaten_blood_close(void)
{
    effect_debug_log(g_msg_blood_close, g_effect_frame);
    return 1;
}

int sahagin_eaten_smoke_init(void)
{
    effect_debug_log(g_msg_smoke_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_smoke_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    g_smoke_part.pose.position.x = 68.4491501f;
    g_smoke_part.pose.position.y = -29.7276402f;
    g_smoke_part.pose.position.z = -169.938049f;
    g_smoke_part.pose.position.w = 0.0f;
    g_smoke_part.pose.angles[0] = 0;
    g_smoke_part.pose.angles[1] = 0x8000;
    g_smoke_part.pose.angles[2] = 0;
    g_smoke_part.pose.angles[3] = 0;
    g_smoke_part.pose.scale[2] = g_smoke_part.pose.scale[1] = g_smoke_part.pose.scale[0] = 0.3125f;
    g_smoke_part.pose.scale[3] = 1.0f;
    return 1;
}

int sahagin_eaten_smoke_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&g_smoke_part);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_smoke_part, PARTICLE_STEP_CALLBACKS) != 0) {
        if (AtelGetEffectFlag(1) != 0) {
            return 0;
        }
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_smoke_part);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(&g_smoke_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    }
    return 1;
}
