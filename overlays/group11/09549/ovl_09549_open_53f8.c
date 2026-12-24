#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_spinball_part;
extern int g_effect_frame;
extern float g_spinball_pos[4];
extern char g_msg_scene_spnball_init[];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern int effect_debug_log(char *, ...);
extern AnimatedParticle *anim_particle_pool_alloc(void *, void *);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void blitzoff_spawn_bubble(void *pool, void *shape_anim, float *center)
{
    AnimatedParticle *p;

    p = anim_particle_pool_alloc(pool, shape_anim);
    if (p == 0) {
        return;
    }
    p->remaining = 0x14;
    p->life = 0x14;
    p->flags = 2;
    p->pos[0] = center[0] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[1] = center[1] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[2] = center[2] + (((float)(rand() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->anim.rotation = TkDegtoRad(((float)(rand() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(rand() & 0x7FFF) / 32767.0f) * 0.0625f * 0.100000001f;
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
    g_spinball_part.pose.angles[0] = 0;
    g_spinball_part.pose.angles[1] = 0;
    g_spinball_part.pose.angles[2] = 0;
    g_spinball_part.pose.angles[3] = 1;
    g_spinball_part.pose.scale[0] = 0.0187500007f;
    g_spinball_part.pose.scale[1] = 0.0187500007f;
    g_spinball_part.pose.scale[2] = 0.0187500007f;
    g_spinball_part.pose.scale[3] = 1.0f;
    g_spinball_pos[0] = 0.0f;
    g_spinball_pos[1] = -503.5f;
    g_spinball_pos[2] = 0.0f;
    g_spinball_pos[3] = 1.0f;
}

#define SHARED_FN blitzoff_spinball_update
#define SHARED_S1 g_spinball_part
#define SHARED_S2 g_spinball_pos
#include "shared/func_01B05660_09549.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
