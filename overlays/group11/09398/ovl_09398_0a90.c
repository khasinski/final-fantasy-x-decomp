/* Effect 09398 (Bulldoze): the impact at the first target and the way back of the caster. This init starts the hit
 * particles, which apply the result to all targets after 10 frames, and moves the caster from where it stands to its
 * own battle position; two dust particles are left behind on each frame of the way. bulldoze_main_task turns the
 * caster to the target shortly before it arrives and ends the effect. */
#include "vu0.h"
#include "p8_character_path.h"
#include "ffx/oef2.h"
#include "p8_effects.h"

#define VEC_COPY(dst, src) MMI_COPY_VEC_A3(dst, src)

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern const P8MotCmd g_caster_return_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void bulldoze_main_task(P8Task *);
extern void bulldoze_path_dust_cb(P8CharacterPath *);
extern u8 effect_apply_damage_all[];
extern P8Motion g_caster_motion_seq;
extern P8CharacterPath g_caster_return_path;
extern P8SoundFollower g_caster_sound_follower;
extern s32 g_frames_to_arrival_motion;
extern s32 g_arrival_motion_started;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_arrival_particle;
extern P8PObj g_hit_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_target_get_btl_pos(int, P8Vec *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, void *);
extern void vec3_dir_to_pitch_yaw(P8Vec *, P8Vec *, P8Vec *);
extern float vec3_distance(P8Vec *, P8Vec *);
extern void effect_chr_path_start(P8CharacterPath *, int, P8Vec *, float, float, float, int);
extern void animated_particle_pool_init(void *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

int bulldoze_scene_init(void)
{
    P8Vec v0;
    P8Vec v1;
    P8Vec v2;
    u8 *heap = g_work_mem;
    P8PppMgr *mgr;
    P8CharacterPath *o6360;
    P8PObj *eff;
    P8Task *t;
    s32 s0;
    u8 *q;
    float ang;

    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    g_particle_heap_buf = heap;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_target_get_pos(-1, &v0, 0);
    effect_target_get_btl_pos(-1, &v1);
    v1.v.y = v0.v.y;
    s0 = (s32)(vec3_distance(&v0, &v1) / 5.0f);
    o6360 = &g_caster_return_path;
    effect_chr_path_start(o6360, -1, &v1, 0.2f, 1.1f, 1.0f, s0);
    o6360->motion.done = 1;
    o6360->onStep = bulldoze_path_dust_cb;
    vec3_dir_to_pitch_yaw(&v2, &v0, &v1);
    v2.v.x = 0.0f;
    g_frames_to_arrival_motion = s0 - 20;
    if (g_frames_to_arrival_motion <= 0) {
        g_frames_to_arrival_motion = 1;
    }
    g_arrival_motion_started = 0;
    eff = &g_hit_particle;
    particle_mgr_start(mgr, eff, 2, 0.1f, 10, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &eff->trans, 0);
    eff->trans.v.y -= 15.0f;
    ang = v2.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    eff->rot.v.y = ang;
    q = heap + 0x170000;
    effect_sound_seq_init(q, &g_effect_oef2_data, g_hit_sound_cmds);
    eff->attachment = q;
    eff = &g_arrival_particle;
    particle_mgr_start(mgr, eff, 1, 0.15f, g_frames_to_arrival_motion + 4, 0, 0);
    effect_target_get_pos(0, &eff->trans, 0);
    VEC_COPY(&eff->trans, &v1);
    {
        float f1 = eff->trans.v.y;
        P8SoundFollower *o6420 = &g_caster_sound_follower;
        f1 -= 0.5f;
        eff->trans.v.y = f1;
        eff->rot.v.y = v2.v.y;
        effect_sound_follower_start(o6420, &g_effect_oef2_data, g_caster_sound_cmds, 1);
        o6420->target = -1;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_return_motion_cmds);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(heap + 0x160000, 512);
    t = effect_task_alloc(bulldoze_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
