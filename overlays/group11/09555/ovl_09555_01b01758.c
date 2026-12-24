#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "p8_types.h"

#include "ovl_resident.h"
#include "vu0.h"

static inline void copy_q(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_q2(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct Ovl09555D1258 {
    u8 pad00[0x4];
    s32 w4;
    u8 pad08[0xD];
    u8 b15;
    u8 b16;
    u8 pad17[0x2D];
    /* DEBT(TYPE): alias-set-0 union keeps w44[idx] store ordered before w4 = 3. */
    union { void *p; s32 i; } w44[16];
} Ovl09555D1258;

typedef struct Ovl09555Work {
    u8 pad00[0x17C0];
    u8 f17C0[0x30];
    u_long128 q17F0;
    u8 f1800[0x30];
    u_long128 q1830;
    u8 f1840[0x30];
    u_long128 q1870;
    u8 f1880[0x30];
    u_long128 q18B0;
    u8 f18C0[0x30];
    u_long128 q18F0;
    u8 f1900[0x30];
    u_long128 q1930;
    u8 f1940[0x30];
    u_long128 q1970;
    u_long128 q1980;
    u_long128 q1990;
    u_long128 q19A0;
    u_long128 q19B0;
    u_long128 q19C0;
    u_long128 q19D0;
    u_long128 q19E0;
    u_long128 q19F0;
    u_long128 q1A00;
    u_long128 q1A10;
    u_long128 q1A20;
    u_long128 q1A30;
    u_long128 q1A40;
    u_long128 q1A50;
    u_long128 q1A60;
    u8 pad1A70[0x880];
    float f22F0;
    u8 pad22F4[0x18];
    s32 w230C;
} Ovl09555Work;

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern Ovl09555D1258 g_targets;
extern void *g_shape_packet_ptr;
extern s32 g_effect_id;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_left_sister_motion_seq;
extern s32 g_left_sister_motion_seq_done;
extern P8Motion g_center_sister_motion_seq;
extern s32 g_center_sister_motion_seq_done;
extern P8Motion g_right_sister_motion_seq;
extern s32 g_right_sister_motion_seq_done;
extern Ovl09555Work *g_scene_work;
extern void *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_se_oef2_data[];
extern u8 g_work_mem[];

void *memcpy(void *, const void *, u32);

void magus_summon_cleanup(void);
s32 effect_target_get_chr_id(s32);
float effect_target_get_yaw(s32);
void effect_target_get_pos(s32, void *, s32);
void effect_target_set_visible(s32, s32);
void effect_target_set_visible_appear(s32, s32);
void effect_target_set_org_mtx(s32, void *);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern int effect_motion_seq_update(P8Motion *);
void effect_set_map_color_mod(s32);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(void *);
void effect_task_enqueue(P8Task *);
void particle_mgr_init(void *, void *, void *, s32);
s32 particle_mgr_update(void *, void *);
void shape_draw_work_reset(void);
void effect_camera_init(s32);
void effect_camera_update_all(void);
EffectCamera *effect_camera_get_slot(s32);
void effect_script_start(EffectScript *, EffectScriptWord *);
s32 effect_script_run(EffectScript *);
void animated_particle_pool_init(void *, s32);

void magus_summon_script_task(P8Task *a0);
void magus_summon_particles_task(P8Task *);
void magus_summon_work_init(void);
void magus_summon_camera_init(void);

s32 magus_summon_scene_init(void)
{
    u8 *base;
    Ovl09555D1258 *d1258;
    P8PppMgr *mgr;
    s32 idx;
    P8Task *t;

    op_oef2_set2(g_se_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_scene_work = (Ovl09555Work *)(base + 0x1A0000);

    d1258 = &g_targets;
    idx = effect_target_get_chr_id(-1);
    d1258->b15 = ++idx;
    d1258->w44[idx].p = MsGetChrHandle(idx);
    d1258->b16 = ++idx;
    d1258->w44[idx].p = MsGetChrHandle(idx);
    d1258->w4 = 3;

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(magus_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(base + 0x180000, 0x400);
    t = effect_task_alloc(magus_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void magus_summon_script_task(P8Task *a0)
{
    Ovl09555Work *w = g_scene_work;
    s32 ret;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    ret = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (ret == 0) {
        copy_q(&w->q17F0, &w->q1990);
        copy_q(&w->q1830, &w->q19B0);
        copy_q(&w->q1870, &w->q19D0);
        copy_q(&w->q18B0, &w->q19F0);
        copy_q(&w->q18F0, &w->q1A10);
        copy_q(&w->q1930, &w->q1A30);
        copy_q2(&w->q1970, &w->q1A50);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_left_sister_motion_seq);
        effect_motion_seq_update(&g_center_sister_motion_seq);
        effect_motion_seq_update(&g_right_sister_motion_seq);
        effect_camera_update_all();
    } else {
        w->w230C = 1;
        magus_summon_cleanup();
        effect_task_free(a0);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    Ovl09555Work *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->w230C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void magus_summon_work_init(void)
{
    Ovl09555Work *w = g_scene_work;
    float pos[4];
    float rot[4];

    effect_target_get_pos(0, pos, 0);
    copy_q(&w->q1A60, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(0);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    copy_q2(&w->q1980, rot);
    copy_q(&w->q1990, pos);
    effect_target_set_org_mtx(0, w->f17C0);
    effect_target_make_scale_rot_mtx(0, w->f17C0, rot);
    copy_q(&w->q17F0, &w->q1990);

    copy_q(&w->q19A0, rot);
    copy_q(&w->q19B0, pos);
    effect_target_set_org_mtx(-1, w->f1800);
    effect_target_make_scale_rot_mtx(-1, w->f1800, rot);
    copy_q(&w->q1830, &w->q19B0);

    copy_q(&w->q19C0, rot);
    copy_q(&w->q19D0, pos);
    effect_target_set_org_mtx(1, w->f1840);
    effect_target_make_scale_rot_mtx(1, w->f1840, rot);
    copy_q(&w->q1870, &w->q19D0);

    copy_q(&w->q19E0, rot);
    copy_q(&w->q19F0, pos);
    effect_target_set_org_mtx(2, w->f1880);
    effect_target_make_scale_rot_mtx(2, w->f1880, rot);
    copy_q(&w->q18B0, &w->q19F0);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->w230C = 0;
    w->f22F0 = rot[1];
    g_summoner_motion_seq_done = 1;
    g_left_sister_motion_seq_done = 1;
    g_center_sister_motion_seq_done = 1;
    g_right_sister_motion_seq_done = 1;
}

void magus_summon_camera_init(void)
{
    Ovl09555Work *w = g_scene_work;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, w->f22F0);
    copy_q(&obj->transform.q[3], &w->q1990);
}
