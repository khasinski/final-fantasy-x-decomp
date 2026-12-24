/* Effect 09215 (Breath): starts the scene. It sets up the particle manager and a pool of 256 sparks, and queues three
 * tasks: packet reset, the shot sequence and the main update. The sequence turns the caster to one target after the
 * other and fires a burst that flies at it and sprays sparks; each target takes damage when its burst arrives. The
 * effect ends when all shots, the motion and the particles are done. */
#include "sequence.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern int g_effect_id;
extern Sequence g_breath_sequence;
extern void *g_shape_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void shape_draw_work_reset_packet(P8Task *);
extern void burst_breath_sequence_task(P8Task *);
extern void burst_breath_main_task(P8Task *);
extern void effect_targets_sort_list(int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void simple_particle_pool_init(void *, int);

int burst_breath_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8Task *t;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    effect_targets_sort_list(g_effect_id, 0);
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    g_breath_sequence.motion.done = 1;
    g_breath_sequence.done = 0;
    g_breath_sequence.index = 0;
    g_breath_sequence.delay = 0;
    g_breath_sequence.phase = 0;
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    effect_task_enqueue(effect_task_alloc(burst_breath_sequence_task));
    simple_particle_pool_init(p + 0x160000, 256);
    t = effect_task_alloc(burst_breath_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
