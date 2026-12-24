#include "p8_motion.h"
#include "effect_script.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

#include "ovl_vec.h"
typedef struct {
    s32 w00;
    s32 w04;
} Pair7E8;

typedef struct {
    u8 pad00[0xD0];
    u8 vecD0[0x10];
} Obj8000;

typedef struct {
    u8 pad00[0x50];
    float f50;
    float f54;
    float f58;
    u8 pad5C[0x4];
    float f60;
    float f64;
    float f68;
} CamObj_09347_0ce0;

extern s32 g_effect_id;
extern Pair7E8 g_targets;
extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern Obj8000 g_caster_particle;
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern EffectScript g_scene_script;
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_camera_script;
extern EffectScriptWord g_camera_script_code[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void float_death_main_task(P8Task *);
extern s32 g_caster_sink_speed;

extern void effect_targets_init_field(s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_camera_init(s32);
extern void effect_camera_set_active(s32);
extern CamObj_09347_0ce0 *effect_camera_get_slot(s32);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, s32);

s32 float_death_scene_init(void)
{
    Vec4 v;
    u8 *s3 = g_work_mem;
    u8 *s2;
    P8PppMgr *s1;
    CamObj_09347_0ce0 *cam;
    P8Task *n;

    g_particle_heap_buf = s3;
    g_ppp_packet_buf = s3 + 0x40000;
    g_shape_packet_buf = s3 + 0x140000;
    g_targets.w00 = 20;
    g_targets.w04 = 0;
    effect_targets_init_field(g_effect_id);

    s2 = g_effect_oef2_data;
    s1 = &g_particle_mgr;
    s1->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(s1, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(s1, &g_caster_particle, 1, 0, 0, 0, 0.4f);
    effect_target_get_pos(-1, g_caster_particle.vecD0, 1);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_camera_init(1);
    effect_target_get_pos(-1, &v, 1);
    effect_camera_set_active(0);
    cam = effect_camera_get_slot(0);
    cam->f50 = -88.7f;
    cam->f54 = 5.0f;
    cam->f58 = 54.73f;
    {
        float x = v.x;
        float y = v.y;
        float z = v.z;
        cam->f60 = x;
        cam->f64 = y;
        cam->f68 = z;
    }
    effect_sound_follower_start(&g_caster_sound_follower, s2, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init(s3 + 0x160000, 512);
    n = effect_task_alloc(float_death_main_task);
    n->group = 2;
    effect_task_enqueue(n);
    g_caster_sink_speed = 0;
    return 0;
}
