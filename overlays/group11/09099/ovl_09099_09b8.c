/* Effect 09099 (Bribe): start of the scene; the caster moves up to the first target. bribe_main_task then plays the
 * caster's motion with particles on one of the caster's bones. If the command ejects the target, bribe_flee_start
 * makes it run away and fade out, and the result is applied at the end; otherwise it is applied at once. The
 * underwater version is 09111. */
#include "p8_character_path.h"
#include "p8_particle_setup.h"
#include "externs.h"

extern u8 g_heap_buf[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern int g_caster_path_delay_frames[];
extern P8CharacterPath g_caster_path;
extern int g_approach_frames_left;
extern int g_target_motion_seq_done;
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_move_motion_cmds[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern float vec3_distance(void *, void *);
extern int effect_get_caster_chr_id(void);
extern void effect_chr_path_start(P8CharacterPath *, int, void *, int, float, float, float);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bribe_main_task(P8Task *);

int bribe_scene_init(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    u8 *heap = g_heap_buf;
    P8PppMgr *mgr = &g_particle_mgr;
    int dist;
    int t;
    int d;

    g_ppp_packet_buf = heap + 0x40000;
    g_particle_heap_buf = heap;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(-1, v0, 0);
    effect_target_get_pos(0, v1, 0);
    v1[1] = v0[1];
    vec3_dir_to_pitch_yaw(v2, v0, v1);
    v2[0] = 0.0f;
    v3[0] = 0.0f;
    v3[1] = 0.0f;
    v3[2] = effect_target_get_width(0) + 12.0f;
    vec3_add_rotated_offset(v2, v1, v3);

    dist = (int)(vec3_distance(v0, v1) * 0.5f);
    {
        int idx = effect_get_caster_chr_id();
        t = g_caster_path_delay_frames[idx];
    }
    effect_chr_path_start(&g_caster_path, -1, v1, dist, 0.2f, 1.1f, 1.0f);
    g_caster_path.motion.done = 1;
    g_caster_path.delay = t;
    d = dist + t - 7;
    g_approach_frames_left = d;
    if (d <= 0) {
        g_approach_frames_left = 1;
    }
    g_target_motion_seq_done = 1;
    g_damage_applied = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_move_motion_cmds);
    effect_task_enqueue(effect_task_alloc(bribe_main_task));
    return 0;
}
