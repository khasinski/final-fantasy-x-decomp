#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern int g_impact_particle_active_count;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;

void cone_breath_emit_cloud_step(void);
extern int effect_motion_seq_update(P8Motion *);
int particle_mgr_update(void *mgr, void *packet);

void cone_breath_main_task(P8Task *task)
{
    int s0;
    int v1;

    cone_breath_emit_cloud_step();
    s0 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    v1 = effect_motion_seq_update(&g_caster_motion_seq);
    if (v1 == 1 && s0 == 1 && g_impact_particle_active_count == 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
