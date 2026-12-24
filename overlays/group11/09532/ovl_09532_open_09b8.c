#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
#include "ffx/oef2.h"
extern float g_bubble_alpha_curve[];
extern void *g_monster_chrs[];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_wake_parts[];
extern void *g_bubble_shape_anim;
extern ShapeDrawWork g_bubble_draw_work;
extern AnimatedParticlePool g_bubble_pool;
extern char g_msg_per_overflow[];
extern char g_msg_s1_saha_bubble_init[];
extern char g_msg_s1_saha_bubble_close[];
extern char g_msg_s1_saha_close[];


extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);

void luca_water_spawn_bubble(void *pool, void *shape_anim, float *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        effect_debug_log(g_msg_per_overflow);
        return;
    }
    p->remaining = 0x10;
    p->pos[0] = center[0] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[1] = center[1] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->pos[2] = center[2] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 7.0f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.0625f;
}

int luca_water_saha_bubble_init(void)
{
    effect_debug_log(g_msg_s1_saha_bubble_init);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(&g_bubble_draw_work, 0, 0x30);
    g_bubble_draw_work.draw.color = 0x80808080;
    g_bubble_draw_work.draw.flags = 0x80;
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 1000);
    anim_particle_pool_set_forces(&g_bubble_pool, 0, 0.0f, 0.0f);
    return 1;
}

int luca_water_saha_bubble_update(void)
{
    float m[4][4];
    int i;
    int j;
    AnimatedParticle *item;

    for (i = 0; i < 5; i++) {
        Ch_GetRootGlobalMatrix(g_monster_chrs[i], m);
        for (j = 0; j < 10; j++) {
            luca_water_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, m[3]);
        }
    }
    item = g_bubble_pool.items;
    for (i = 0; i < g_bubble_pool.count; i++, item++) {
        if (item->active != 0) {
            item->anim.alpha = g_bubble_alpha_curve[0x10 - item->remaining];
        }
    }
    anim_particle_pool_update(&g_bubble_pool);
    g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_bubble_pool, &g_bubble_draw_work, g_anim_particle_packet_ptr, 0.0f);
    return 1;
}

int luca_water_saha_bubble_close(void)
{
    effect_debug_log(g_msg_s1_saha_bubble_close);
    return 1;
}

int luca_water_saha_wake_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0625f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int luca_water_saha_wake_draw(Slot80 *p, void *m)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldMatrix, m, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int luca_water_saha_wake_update(Slot80 *p)
{
    float root_mtx[4][4];
    float scale_mtx[4][4];

    Ch_GetRootGlobalMatrix(g_monster_chrs[p - g_wake_parts], root_mtx);
    sceVu0UnitMatrix(scale_mtx);
    scale_mtx[0][0] = scale_mtx[1][1] = scale_mtx[2][2] = 100.0f;
    sceVu0MulMatrix(root_mtx, root_mtx, scale_mtx);
    return luca_water_saha_wake_draw(p, root_mtx);
}

int luca_water_saha_wake_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_saha_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
