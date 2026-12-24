#include "scene.h"

extern s32 g_ppp_packet_buf;
extern int g_effect_id;
extern s32 g_target_count;

extern s32 effect_target_get_chr_id(s32 idx);
extern void effect_caster_weapon_show(void);
extern void MsEffectTerminate(int);
extern u8 *MsGetTargetListWakka(int effectId, s32 *count, s32 slot, s32 *scriptIndex);

void reels_overdrive_particles_task(void)
{
    Scene9688 *scene = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && scene->done == 1) {
        effect_caster_weapon_show();
        MsEffectTerminate(g_effect_id);
    }
}

void reels_overdrive_build_target_slots(void)
{
    s32 target_count;
    s32 script_index;
    Scene9688 *scene = g_scene;
    s32 sceneTargets = g_target_count;
    FlightSlot *slot = scene->slots;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *targets = MsGetTargetListWakka(g_effect_id, &target_count, i, &script_index);
        if (script_index != 0) {
            s32 j;
            slot->scriptIndex = script_index;
            slot->count = target_count;
            for (j = 0; j < target_count; j++) {
                s32 k;
                for (k = 0; k < sceneTargets; k++) {
                    if (targets[j] == effect_target_get_chr_id(k)) {
                        slot->targets[j] = k;
                        break;
                    }
                }
            }
            count++;
            slot++;
        }
    }

    scene->num_slots = count;
}
