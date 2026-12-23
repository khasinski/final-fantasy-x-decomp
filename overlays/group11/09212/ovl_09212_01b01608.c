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

typedef struct Ovl09212Work_09212_01b01608 {
    u8 pad00[0x980];
    u8 f980[0x30];
    u_long128 q9B0;
    u8 f9C0[0x30];
    u_long128 q9F0;
    u8 padA00[0x80];
    u_long128 qA80;
    u_long128 qA90;
    u_long128 qAA0;
    u_long128 qAB0;
    u_long128 qAC0;
    u8 padAD0[0x3F0];
    union {
        struct {
            s32 w0;
            s32 w4;
            s32 w8;
            s32 wC;
        } s;
        u_long128 q;
    } vEC0;
    u_long128 qED0;
    u_long128 qEE0;
    s32 wEF0;
    s32 wEF4;
    u8 padEF8[0x22C8];
    s32 w31C0;
    s32 w31C4;
    float f31C8;
    u8 pad31CC[0xC];
    s32 w31D8;
} Ovl09212Work_09212_01b01608;

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern void *g_shape_packet_ptr;
extern s32 g_effect_id;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_summoner_motion_seq;
extern s32 g_summoner_motion_seq_done;
extern P8Motion g_caster_motion_seq;
extern s32 g_caster_motion_seq_done;
extern Ovl09212Work_09212_01b01608 *g_scene_work;
extern void *g_bahamut_mdc;
extern void *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_stream_oef2_data[];
extern u8 g_work_mem[];

void *memcpy(void *, const void *, u32);
void op_et_tex_load_triger(s32);
int MsPauseChrEffectAll(s32);
void op_et_notice3_origin_on(void);

void bahamut_summon_back_color_lerp_step(void *);
void bahamut_summon_build_mdc_model(void);
float effect_target_get_yaw(s32);
void effect_target_get_pos(s32, void *, s32);
void effect_target_bindeff_on(s32);
void effect_target_set_visible(s32, s32);
void effect_target_set_visible_appear(s32, s32);
void effect_target_set_shadow(s32, s32);
void effect_target_set_draw_en_effect(s32, s32);
void effect_target_set_transparent(s32, s32, float);
void effect_target_set_org_mtx(s32, void *);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern int effect_motion_seq_update(P8Motion *);
void effect_set_map_color_mod(s32);
void effect_set_map_render(s32);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(void *);
void effect_task_enqueue(P8Task *);
void particle_mgr_init(void *, void *, void *, s32);
s32 particle_mgr_update(void *, void *);
void shape_draw_work_reset(void);
void effect_camera_init(s32);
void effect_camera_free(void);
void effect_camera_update_all(void);
EffectCamera *effect_camera_get_slot(s32);
void effect_script_start(EffectScript *, EffectScriptWord *);
s32 effect_script_run(EffectScript *);

void bahamut_summon_script_task(P8Task *a0);
void bahamut_summon_particles_task(P8Task *);
void bahamut_summon_work_init(void);
void bahamut_summon_camera_init(void);
void bahamut_summon_scene_cleanup(void);
void bahamut_summon_back_color_lerp_start(void *a0, s32 a1);

s32 bahamut_summon_scene_init(void)
{
    u8 *base;
    P8PppMgr *mgr;
    P8Task *t;

    op_oef2_set2(g_stream_oef2_data);
    base = g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_bahamut_mdc = base + 0x180000;
    g_scene_work = (Ovl09212Work_09212_01b01608 *)(base + 0x1C0000);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, base, 0x40000);
    bahamut_summon_work_init();
    bahamut_summon_build_mdc_model();
    bahamut_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(bahamut_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(bahamut_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void bahamut_summon_script_task(P8Task *a0)
{
    Ovl09212Work_09212_01b01608 *w = g_scene_work;
    s32 ret;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    ret = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (ret == 0) {
        copy_q(&w->q9B0, &w->qA90);
        copy_q(&w->q9F0, &w->qAB0);
        effect_motion_seq_update(&g_summoner_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        bahamut_summon_back_color_lerp_step(&w->vEC0);
        effect_camera_update_all();
    } else {
        w->w31D8 = 1;
        bahamut_summon_scene_cleanup();
        effect_task_free(a0);
    }
}

void bahamut_summon_particles_task(P8Task *task)
{
    Ovl09212Work_09212_01b01608 *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->w31D8 == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void bahamut_summon_work_init(void)
{
    Ovl09212Work_09212_01b01608 *w = g_scene_work;
    float pos[4];
    float rot[4];

    effect_target_get_pos(0, pos, 0);
    copy_q(&w->qAC0, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(0);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    copy_q2(&w->qA80, rot);
    copy_q(&w->qA90, pos);
    effect_target_set_org_mtx(0, w->f980);
    effect_target_make_scale_rot_mtx(0, w->f980, rot);
    copy_q(&w->q9B0, &w->qA90);
    copy_q(&w->qAA0, rot);
    copy_q(&w->qAB0, pos);
    effect_target_set_org_mtx(-1, w->f9C0);
    effect_target_make_scale_rot_mtx(-1, w->f9C0, rot);
    copy_q(&w->q9F0, &w->qAB0);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    w->f31C8 = rot[1];
    {
        s32 *ec0 = &w->vEC0.s.w0;
        w->vEC0.s.w0 = 0;
        ec0[1] = 0;
        ec0[2] = 0;
        ec0[3] = 0x80;
        bahamut_summon_back_color_lerp_start(ec0, 1);
    }
    w->w31C0 = 0;
    w->w31C4 = 0;
    w->w31D8 = 0;
    g_summoner_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
}

void bahamut_summon_camera_init(void)
{
    Ovl09212Work_09212_01b01608 *w = g_scene_work;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, w->f31C8);
    copy_q(&obj->transform.q[3], &w->qA90);
}

void bahamut_summon_scene_cleanup(void)
{
    effect_target_set_draw_en_effect(-1, 0);
    effect_target_set_shadow(-1, -1);
    effect_target_set_transparent(-1, 1, 1.0f);
    effect_camera_free();
    op_et_tex_load_triger(1);
    MsPauseChrEffectAll(1);
    op_et_notice3_origin_on();
    effect_target_bindeff_on(-1);
    effect_set_map_render(1);
}

void bahamut_summon_back_color_lerp_start(void *a0, s32 a1)
{
    Ovl09212Work_09212_01b01608 *w = g_scene_work;
    s32 *f = &w->vEC0.s.w0;

    copy_q2(&w->qED0, f);
    copy_q2(&w->qEE0, a0);
    f[0x34 / 4] = a1;
    f[0x30 / 4] = a1;
}
