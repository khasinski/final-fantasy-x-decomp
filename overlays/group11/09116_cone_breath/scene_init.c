/* Effect 09116 (Breath): sets up the scene of a breath attack. The picture darkens, the caster plays its motions, and
 * cone_breath_emit_cloud_step sends clouds of sprites from bone 16 of the caster. The distance to the farthest target
 * sets how long the clouds live and when the targets are hit; each target gets its own particle, which deals its
 * damage. cone_breath_main_task runs the scene every frame. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/impact_particle.h"
#include "shared/particle/particle_config.h"

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern int g_target_count;
extern void shape_draw_work_reset_packet(P8Task *);
extern void cone_breath_main_task(P8Task *);
extern void cone_breath_attach_bone16_cb(P8PObj *);
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_caster_motion_seq;
extern P8PObj g_target_hit_particles[];
extern P8Fade g_screen_fades[];
extern u8 *g_shape_packet_buf;
extern int g_breath_travel_frames;
extern int g_breath_start_delay;
extern int g_breath_emit_frames;
extern int g_breath_fade_delay_frames;
extern float g_max_target_distance;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_bone_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

int rand(void);
P8Task *impact_particle_pool_init(ImpactParticle *particles, int count);
int effect_target_get_chr_id(int idx);
void effect_target_get_pos(int idx, float *out, int kind);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_set_map_color_mod(int on);
void effect_sound_seq_init(void *seq, void *res, void *cmds);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *task);
void particle_mgr_init(void *mgr, void *data, void *buf, int size);
void *particle_mgr_start(void *mgr, void *obj, int idx, float scale, int delay, int trigger, void *on_frame);
void vec3_dir_to_pitch_yaw(float *out, float *from, float *to);
float vec3_distance(float *from, float *to);
void effect_screen_fade_gray_start(P8Fade *fade, float start, float end, int frames, int delay);

int cone_breath_scene_init(void)
{
    u8 *base = g_work_mem;
    float v00[4];
    float v10[4];
    float v20[4];
    float max_dist = 0.0f;
    float d;
    int n;
    int i = 0;
    int d_int;
    int delay;
    P8PppMgr *mgr;
    P8PObj *obj;
    P8Task *t;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    obj = &g_caster_bone_particle;
    particle_mgr_start(mgr, obj, 0, 0.12f, 0x1D, 0, 0);
    effect_target_get_pos(-1, obj->trans.f, 1);
    obj->on_tick = cone_breath_attach_bone16_cb;
    effect_sound_seq_init(base + 0x18E000, g_effect_oef2_data, g_caster_sound_cmds);
    obj->attachment = base + 0x18E000;

    effect_target_get_pos(-1, v00, 1);
    n = g_target_count;
    for (; i < n; i++) {
        effect_target_get_pos(i, v10, 1);
        d = vec3_distance(v00, v10);
        if (max_dist < d) {
            max_dist = d;
        }
    }

    g_max_target_distance = max_dist;
    d_int = (int)(max_dist / 2.5f);
    g_breath_travel_frames = d_int;
    delay = d_int + 0x49;

    obj = g_target_hit_particles;
    for (i = 0; i < n; i++, obj++) {
        particle_mgr_start(mgr, obj, 1, 0.2f, delay + (rand() % 10), 0, particle_apply_damage);
        effect_target_get_pos(i, obj->trans.f, 1);
        obj->param.chr = effect_target_get_chr_id(i);
        vec3_dir_to_pitch_yaw(v20, obj->trans.f, v00);
        obj->rot.v.y = v20[1];
        effect_sound_seq_init(base + (i * 0x40 + 0x18E040), g_effect_oef2_data, g_target_sound_cmds);
        obj->attachment = base + (i * 0x40 + 0x18E040);
    }

    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 0x20, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 0x20, 0x94);
    effect_set_map_color_mod(1);
    g_breath_start_delay = 0x1D;
    g_breath_emit_frames = 0x59;
    g_breath_fade_delay_frames = 0x1E;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    impact_particle_pool_init((ImpactParticle *)(base + 0x180000), 0x200);

    t = effect_task_alloc(cone_breath_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
