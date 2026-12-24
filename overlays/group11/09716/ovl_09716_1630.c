#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x260];
    int w260;           /* 0x260 */
    float f264;         /* 0x264 */
    int w268;           /* 0x268 */
    int w26C;           /* 0x26C */
    u8 sub270[0x340];   /* 0x270 */
    int w5B0;           /* 0x5B0 */
    u8 pad5B4[0x1C];
    int w5D0;           /* 0x5D0 */
} Obj9716;

extern int g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern Obj9716 *g_scene_work;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, int);
extern void boss_hsv_death_cleanup(void);
extern void MsEffectTerminate(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);

void boss_hsv_death_script_task(void *a0)
{
    Obj9716 *s1 = g_scene_work;
    int s0 = effect_script_run(&g_scene_script);
    effect_motion_seq_update(&g_caster_motion_seq);
    if (s0 == 1) {
        s1->w5D0 = 1;
        effect_task_free(a0);
    }
}

void boss_hsv_death_particles_task(void)
{
    Obj9716 *s0 = g_scene_work;
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0->w5D0 == 1) {
        boss_hsv_death_cleanup();
        MsEffectTerminate(g_effect_id);
    }
}

void boss_hsv_death_work_init(void)
{
    Obj9716 *s0 = g_scene_work;
    s0->w260 = 0;
    s0->f264 = effect_target_get_yaw(-1);
    s0->w268 = 0;
    s0->w26C = 0;
    effect_target_get_pos(-1, s0->sub270, 3);
    s0->w5B0 = 0;
    s0->w5D0 = 0;
    g_caster_motion_seq_done = 1;
}
