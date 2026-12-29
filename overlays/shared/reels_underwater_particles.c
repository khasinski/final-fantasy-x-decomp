#include "reels_underwater_scene_work.h"

extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern s32 g_target_count;

extern s32 effect_target_get_chr_id(s32 idx);
extern void effect_caster_weapon_show(void);
extern void MsEffectTerminate(int);
extern u8 *MsGetTargetListWakka(int effectId, s32 *count, s32 slot, s32 *scriptIndex);

void reels_overdrive_particles_task(P8Task *task)
{
    ReelsScene *scene = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && scene->done == 1) {
        effect_caster_weapon_show();
        MsEffectTerminate(g_effect_id);
    }
}

#include "reels_target_slots.inc.c"
