#include "shared/particle/looping_particle.h"

extern Slot80 g_ballup_part;
extern float g_ballup_pos[4];
extern char g_msg_scene_ballup_init[];

extern int effect_debug_log(char *, ...);

void blitzoff_ballup_init(void)
{
    effect_debug_log(g_msg_scene_ballup_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_ballup_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    g_ballup_part.pose.position.x = 0.0f;
    g_ballup_part.pose.position.y = 0.0f;
    g_ballup_part.pose.position.z = 0.0f;
    g_ballup_part.pose.position.w = 1.0f;
    SetPartAngles(&g_ballup_part, 0, 0, 0);
    g_ballup_part.pose.scale[0] = 0.03125f;
    g_ballup_part.pose.scale[1] = 0.0375f;
    g_ballup_part.pose.scale[2] = 0.03125f;
    g_ballup_part.pose.scale[3] = 1.0f;
    g_ballup_pos[0] = 0.0f;
    g_ballup_pos[1] = -505.0f;
    g_ballup_pos[2] = 0.0f;
    g_ballup_pos[3] = 1.0f;
}

#define SHARED_FN blitzoff_ballup_update
#define SHARED_BALL_PART g_ballup_part
#define SHARED_BALL_POSITION g_ballup_pos
#include "blitzoff_ball_update.inc.c"
#undef SHARED_FN
#undef SHARED_BALL_PART
#undef SHARED_BALL_POSITION
