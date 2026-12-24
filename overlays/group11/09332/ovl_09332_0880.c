/* Effect 09332 (Crane): an attack on one target, with its main action after 410 frames. The init starts one motion
 * each for the target and the caster and three countdowns; the main task in ovl_09332_0998.c starts a particle above
 * the target at frame 410 and a second one at the target at frame 440, together with 16 frames of screen shake. When
 * motions, sounds and particles are done it hides three parts of the target's model. */
#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "externs.h"


extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_motion_seqs[];
extern int g_ovl_w446c;
extern int g_ovl_w4470;
extern P8PppMgr g_ovl_mgr;
extern void *g_particle_heap_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void crane_main_task(P8Task *);

int crane_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8Motion *motion;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    g_particle_0_delay_frames = 410;
    g_particle_1_delay_frames = 440;
    g_screen_shake_countdown = 440;
    g_ovl_w446c = 0;
    g_ovl_w4470 = 0;
    effect_sound_seq_init(g_caster_sound_seq, res, g_caster_sound_cmds);
    motion = g_motion_seqs;
    effect_motion_seq_init(0, &motion[0], g_target_motion_cmds);
    effect_motion_seq_init(-1, &motion[1], g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(crane_main_task));
    return 0;
}
