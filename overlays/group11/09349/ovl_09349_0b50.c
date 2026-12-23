#include "p8_motion.h"
#include "common.h"
#include "ffx/oef2.h"
#include "p8_types.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float pos[4];
    u8 padE0[0x8];
    float fE8;
    u8 padEC[0x18];
    void *p104;
    u8 pad108[0x8];
    void *p110;
    u8 pad114[0x1C];
} Ovl09349Obj;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float pos[4];
    u8 padE0[0x30];
    void *p110;
    u8 pad114[0x24C];
    float pos2[4];
    u8 pad370[0x10];
    void *mgr;
    void *cb1;
    void *cb2;
    u8 pad38C[0x8];
    int w394;
    u8 pad398[0x4];
    s16 h39C;
    u8 pad39E[0x2];
} OvlProj;

extern u8 g_heap_base[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern int g_meteor_vibrate_delay_frames;
extern int g_hit_vibrate_delay_frames;
extern P8PppMgr g_particle_mgr;
extern Ovl09349Obj g_particles[4];
extern OvlProj g_meteor_projectile;
extern u8 g_screen_fades[];
extern P8Motion g_caster_motion_seq;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern u8 g_meteor_sound_cmds[];
extern u8 g_hit_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 shape_draw_work_reset_packet[];
extern u8 meteor_strike_main_task[];
extern u8 meteor_strike_attach_bone92_cb[];
extern u8 meteor_strike_emit_sparks_cb[];
extern u8 effect_apply_damage_all[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_ground_y(int);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern int particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_projectile_start(void *, int, float);
extern float vec3_distance(void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, int);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define COPY_VEC(dst_ptr, src_ptr) copy_vec((dst_ptr), (src_ptr))

int meteor_strike_scene_init(void)
{
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    u8 *heap = g_heap_base;
    P8PppMgr *mgr;
    Ovl09349Obj *obj;
    float y;
    int t;
    float ang;
    u8 *p;

    float *p10;
    float *p20;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_shape_packet_buf = heap + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_res_data, 8, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    y = effect_target_get_ground_y(0) - 10.0f;
    p10 = v10;
    effect_target_get_pos(-1, p10, 0);
    p20 = v20;
    effect_target_get_pos(0, p20, 4);
    v20[1] -= 2.0f;
    if (v20[1] > y) {
        v20[1] = y;
    }
    vec3_dir_to_pitch_yaw(v00, p10, p20);
    v30[0] = 0.0f;
    v30[1] = -13.0f;
    v30[2] = -12.0f;
    vec3_add_rotated_offset(v00, p10, v30);

    obj = &g_particles[2];
    particle_mgr_start(mgr, obj, 2, 0.03f, 0, 0, 0);
    effect_target_get_pos(-1, obj->pos, 0);
    obj->fC4 = v00[1];
    obj->p104 = meteor_strike_attach_bone92_cb;

    obj = (Ovl09349Obj *)&g_meteor_projectile;
    particle_mgr_start(mgr, obj, 4, 0.1f, 24, 0, 0);
    COPY_VEC(((OvlProj *)obj)->pos, p10);
    ((OvlProj *)obj)->fC4 = v00[1];
    effect_sound_seq_init(heap + 0x168000, &g_res_data, g_meteor_sound_cmds);
    ((OvlProj *)obj)->p110 = heap + 0x168000;
    COPY_VEC(((OvlProj *)obj)->pos2, p20);
    ((OvlProj *)obj)->mgr = mgr;
    ((OvlProj *)obj)->cb1 = meteor_strike_emit_sparks_cb;
    ((OvlProj *)obj)->cb2 = 0;
    ((OvlProj *)obj)->w394 = 45;
    ((OvlProj *)obj)->h39C = 0;
    particle_projectile_start(obj, 0, 10.0f);

    obj = &g_particles[3];
    particle_mgr_start(mgr, obj, 3, 0.08f, 45, 0, 0);
    effect_target_get_pos(-1, obj->pos, 0);
    COPY_VEC(obj->pos, p10);
    obj->fC4 = v00[1];

    t = (int)(vec3_distance(p10, p20) / 10.0f) - 1;

    obj = &g_particles[1];
    particle_mgr_start(mgr, obj, 1, 0.1f, t + 45, 0, effect_apply_damage_all);
    COPY_VEC(obj->pos, p20);
    obj->fE8 = -6.0f;
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->fC4 = ang;
    effect_sound_seq_init(heap + 0x168040, &g_res_data, g_hit_sound_cmds);
    obj->p110 = heap + 0x168040;

    obj = &g_particles[0];
    particle_mgr_start(mgr, obj, 0, 0.25f, t + 47, 0, 0);
    COPY_VEC(obj->pos, p20);
    obj->fE8 = -6.0f;
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->fC4 = ang;

    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(g_screen_fades + 0x40, 0.5f, 1.0f, 16, t + 57);
    effect_set_map_color_mod(1);
    g_meteor_vibrate_delay_frames = 24;
    g_hit_vibrate_delay_frames = t + 45;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    p = effect_task_alloc(shape_draw_work_reset_packet);
    p[0x18] = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(heap + 0x160000, 256);
    p = effect_task_alloc(meteor_strike_main_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}
