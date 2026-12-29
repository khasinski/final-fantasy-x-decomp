#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "task_api.h"

extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void boss_hsv_death_cleanup(void);
extern void MsEffectTerminate(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);

void boss_hsv_death_script_task(void *task)
{
    BossHsvDeathWork *work = g_scene_work;
    int finished = effect_script_run(&g_scene_script);
    effect_motion_seq_update(&g_caster_motion_seq);
    if (finished == 1) {
        work->finished = 1;
        effect_task_free(task);
    }
}

void boss_hsv_death_particles_task(P8Task *task)
{
    BossHsvDeathWork *work = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
        boss_hsv_death_cleanup();
        MsEffectTerminate(g_effect_id);
    }
}

void boss_hsv_death_work_init(void)
{
    BossHsvDeathWork *work = g_scene_work;
    work->rotation.v.x = 0.0f;
    work->rotation.v.y = effect_target_get_yaw(-1);
    work->rotation.v.z = 0.0f;
    work->rotation.v.w = 0.0f;
    effect_target_get_pos(-1, &work->position, 3);
    work->w5B0 = 0;
    work->finished = 0;
    g_caster_motion_seq_done = 1;
}
