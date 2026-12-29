#include "shared/particle/model_particle_scene.h"
#include "packet_state.h"

extern ParticleScene9649 *g_scene_work;

extern s32 effect_target_get_chr_id(s32);
extern int effect_apply_damage(s32, s32);
extern void effect_target_set_damage_motion(s32, s32);
extern void effect_se_3d_play(void *, s32, void *, s32);

void hellfire_target_impact_cb(ParticleModel *model)
{
    s32 index = model->arg.value;
    ParticleTarget *target = &g_scene_work->targets[index];

    effect_apply_damage(effect_target_get_chr_id(index), 2);
    effect_target_set_org_mtx(index, 0);
    effect_target_set_damage_motion(index, 6);
    effect_target_play_foot_se(index, 1);
    effect_se_3d_play(g_sound_oef2_data, 3, target->position, 0x100);
    target->finished = 1;
}
