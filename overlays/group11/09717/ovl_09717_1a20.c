#include "effect_script.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "color_track.h"
#include "p8_particle_setup.h"
#include "animated_particle_slot.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x60];
    float f60;
    float f64;
    float f68;
    float f6C;
    u16 h70;
    u16 h72;
    u16 h74;
    u16 h76;
    u8 pad78[0x08];
    float m80[16];
    u8 padC0[0x04];
    float fC4;
    u8 padC8[0x08];
    float pos[4];
    u8 padE0[0x04];
    float fE4;
    u8 padE8[0x1C];
    void *p104;
    u8 pad108[0x18];
    int w120;
    u16 h124;
    u8 b126;
    u8 pad127[0x09];
} Ovl09717Obj;

typedef struct {
    u8 pad00[0xF0];
    u8 bF0;
    u8 bF1;
    u8 bF2;
    u8 bF3;
    u8 padF4[0x04];
    int wF8;
    float fFC;
    float f100;
    u8 pad104[0x0C];
    int w110;
    int w114;
    int w118;
    u8 pad11C[0x08];
    u16 h124;
} OvlFadeObj;

typedef struct {
    Ovl09717Obj objs[0x2E];
    Ovl09717Obj objs2[0x1C];
    ColorTrack flashes[3];
    BlurTrack blur0;
    BlurTrack blur1;
    ParticleShake lights[10];
    u8 pad5BD8[0x1A8];
    OvlFadeObj fade;
    u8 pad5EA8[0x18];
    float f5EC0;
    int w5EC4;
} Ovl09717Work;

typedef struct {
    float pos[4];
    float f10;
    float f14;
    int w18;
    int w1C;
} OvlTbl660;

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    int w18;
    int w1C;
} OvlTblD00;

typedef struct {
    u8 pad00[0x2C];
    int w2C;
    int w30;
    int w34;
    int w38;
} OvlEvt;

extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_offset_y_script;
extern EffectScript g_scene_script;
extern Ovl09717Work *g_scene_work;
extern void *g_shape_packet_buf;
extern u8 g_work_mem[];
extern int g_targets[2];
extern void *g_shape_packet_ptr;
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_offset_y_script_code[];
extern EffectScriptWord g_scene_script_code[];
extern OvlTbl660 g_particle_params[];
extern float g_burst_positions[][4];
extern OvlTblD00 g_screen_shake_params[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void particle_mgr_free_all(void *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void particle_mgr_free(void *, void *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_zoom_blur_start(void *, int);
extern void effect_screen_blur_start(BlurTrack *, int);

void tanker_explosion_script_update_task(P8Task *a0);
void tanker_explosion_particle_update_task(P8Task *);
void tanker_explosion_reset_done_flag(void);
void tanker_explosion_free_all_particles(void);

int tanker_explosion_start(void)
{
    u8 *p;
    P8PppMgr *mgr;
    P8Task *t;

    p = g_work_mem;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x100000;
    g_shape_packet_buf = p + 0x200000;
    g_scene_work = (Ovl09717Work *)(p + 0x230000);
    g_targets[0] = 20;
    g_targets[1] = 0;
    effect_targets_init_field(g_effect_id);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x100000);
    tanker_explosion_reset_done_flag();
    effect_script_start(&g_offset_y_script, g_offset_y_script_code);
    effect_script_start(&g_scene_script, g_scene_script_code);
    t = effect_task_alloc(tanker_explosion_script_update_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x220000, 0x200);
    t = effect_task_alloc(tanker_explosion_particle_update_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void tanker_explosion_script_update_task(P8Task *a0)
{
    Ovl09717Work *w;

    w = g_scene_work;
    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    effect_script_run(&g_offset_y_script);
    if (effect_script_run(&g_scene_script)) {
        w->w5EC4 = 1;
        tanker_explosion_free_all_particles();
        effect_task_free(a0);
    }
}

void tanker_explosion_particle_update_task(P8Task *task)
{
    Ovl09717Work *w;

    w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->w5EC4 == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void tanker_explosion_reset_done_flag(void)
{
    g_scene_work->w5EC4 = 0;
}

void tanker_explosion_free_all_particles(void)
{
    particle_mgr_free_all(&g_particle_mgr);
}

void tanker_explosion_spawn_debris_particle(void)
{
    AnimatedParticleSlot *p;

    p = animated_particle_pool_alloc();
    if (p != 0) {
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        effect_target_get_bone_pos(-1, 10, 0, p);
        p->pos[0] += op_random(2.0f);
        p->pos[2] += op_random(2.0f);
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = op_random(0.2f);
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -0.005f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.5f) + 1.0f) * 0.5f;
        p->life = -1;
        p->colorDuration = 0;
    }
}

Ovl09717Obj *tanker_explosion_start_table_particle(int idx)
{
    OvlTbl660 *t;
    Ovl09717Obj *obj;

    t = &g_particle_params[idx];
    obj = &g_scene_work->objs[idx];
    particle_mgr_start(&g_particle_mgr, obj, t->w18, 0, 0, 0, t->f10);
    MMI_COPY_VEC_A3(obj->pos, t->pos);
    obj->fC4 = t->f14;
    return obj;
}

void tanker_explosion_evt_start_particle(OvlEvt *e)
{
    tanker_explosion_start_table_particle(e->w2C);
}

void tanker_explosion_evt_free_particle(OvlEvt *e)
{
    particle_mgr_free(&g_particle_mgr, &g_scene_work->objs[e->w30]);
}

void tanker_explosion_camera_front_cb(Ovl09717Obj *obj)
{
    float m0[16];
    float m1[16];
    float v[4];
    float f;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(obj->m80, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(obj->pos, obj->m80, v);
    obj->pos[3] = 1.0f;
    f = effect_camera_get_depth_scale() * 0.01f;
    obj->f6C = f;
    obj->f68 = f;
    obj->f64 = f;
    obj->f60 = f;
}

void tanker_explosion_start_white_flash(void)
{
    Ovl09717Work *w;
    ColorTrack *fl;

    w = g_scene_work;
    w->objs[0].p104 = tanker_explosion_camera_front_cb;
    w->objs[0].b126 = 2;

    fl = &w->flashes[0];
    fl->start[0] = fl->start[1] = fl->start[2] = 0xFF;
    fl->start[3] = 0;
    fl->end[0] = 0xFF;
    fl->end[1] = 0xFF;
    fl->end[2] = 0xFF;
    fl->end[3] = 0x80;
    fl->delay = 4;
    fl->blend = 0x48;
    fl->fix = 0;
    effect_color_flash_start(fl, 6);

    fl = &w->flashes[1];
    fl->start[0] = fl->start[1] = fl->start[2] = 0xFF;
    fl->start[3] = 0x80;
    fl->end[0] = 0xFF;
    fl->end[1] = 0xFF;
    fl->end[2] = 0xFF;
    fl->end[3] = 0;
    fl->delay = 10;
    fl->blend = 0x48;
    fl->fix = 0;
    effect_color_flash_start(fl, 15);
}

void tanker_explosion_start_afterglow_flash(void)
{
    ColorTrack *fl;

    fl = &g_scene_work->flashes[2];
    fl->start[0] = fl->start[1] = fl->start[2] = 0x80;
    fl->start[3] = 0x80;
    fl->end[0] = 0x80;
    fl->end[1] = 0x80;
    fl->end[2] = 0x80;
    fl->end[3] = 0;
    fl->delay = 0;
    fl->blend = 0x48;
    fl->fix = 0;
    effect_color_flash_start(fl, 45);
}

void tanker_explosion_particle_fade_step(Ovl09717Obj *obj, int n)
{
    int t;
    int v;

    t = --obj->w120;
    if (t < n) {
        if (t > 0) {
            v = (t << 12) / n;
            obj->h76 = v;
            obj->h74 = v;
            obj->h72 = v;
            obj->h70 = v;
        } else {
            obj->h124 |= 0x4000;
        }
    }
}

void tanker_explosion_fade_64f_cb(Ovl09717Obj *obj)
{
    tanker_explosion_particle_fade_step(obj, 64);
}

void tanker_explosion_start_fading_particle(int idx)
{
    Ovl09717Obj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->p104 = tanker_explosion_fade_64f_cb;
    obj->w120 = 0x90;
}

void tanker_explosion_start_scaled_fading_particle(int idx)
{
    Ovl09717Obj *obj;
    float f;

    obj = tanker_explosion_start_table_particle(idx);
    f = (op_random_p(0.5f) + 1.0f) * 0.6f;
    obj->f6C = f;
    obj->f68 = f;
    obj->f64 = f;
    obj->f60 = f;
    obj->p104 = tanker_explosion_fade_64f_cb;
    obj->w120 = 0x90;
}

void tanker_explosion_start_blast_cluster_a(void)
{
    tanker_explosion_start_fading_particle(3);
    tanker_explosion_start_fading_particle(4);
    tanker_explosion_start_fading_particle(5);
    tanker_explosion_start_fading_particle(6);
    tanker_explosion_start_scaled_fading_particle(7);
    tanker_explosion_start_scaled_fading_particle(8);
    tanker_explosion_start_scaled_fading_particle(9);
}

void tanker_explosion_start_blast_cluster_b(void)
{
    tanker_explosion_start_fading_particle(11);
    tanker_explosion_start_fading_particle(12);
}

void tanker_explosion_sync_scroll_cb(Ovl09717Obj *obj)
{
    obj->fE4 = g_scene_work->f5EC0;
}

void tanker_explosion_start_scroll_particle(int idx)
{
    Ovl09717Obj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->p104 = tanker_explosion_sync_scroll_cb;
}

void tanker_explosion_start_long_fading_particle(int idx)
{
    Ovl09717Obj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->p104 = tanker_explosion_fade_64f_cb;
    obj->w120 = 0xC2;
}

void tanker_explosion_start_main_blast_wave(void)
{
    tanker_explosion_start_long_fading_particle(15);
    tanker_explosion_start_long_fading_particle(16);
    tanker_explosion_start_scroll_particle(19);
    tanker_explosion_start_scroll_particle(20);
    tanker_explosion_start_scroll_particle(21);
    tanker_explosion_start_scroll_particle(22);
    tanker_explosion_start_scroll_particle(23);
    tanker_explosion_start_scroll_particle(24);
    tanker_explosion_start_scroll_particle(25);
    tanker_explosion_start_scroll_particle(26);
    tanker_explosion_start_scroll_particle(27);
    tanker_explosion_start_scroll_particle(28);
}

void tanker_explosion_sync_scroll_fade_16f_cb(Ovl09717Obj *obj)
{
    obj->fE4 = g_scene_work->f5EC0;
    tanker_explosion_particle_fade_step(obj, 16);
}

void tanker_explosion_evt_spawn_burst_pair(OvlEvt *e)
{
    Ovl09717Obj *obj;
    float *pos;
    int idx;
    int k;
    float f;

    idx = e->w34;
    k = idx * 2;
    obj = &g_scene_work->objs2[k];
    pos = g_burst_positions[idx];
    f = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 5, 0, 0, 0, f);
    MMI_COPY_VEC_A3(obj->pos, pos);
    obj++;
    f = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 7, 30, 0, 0, f);
    MMI_COPY_VEC_A3(obj->pos, pos);
    obj->p104 = tanker_explosion_sync_scroll_fade_16f_cb;
    obj->w120 = 36;
}

void tanker_explosion_evt_start_shake(OvlEvt *e)
{
    ParticleShake *lt;
    OvlTblD00 *t;
    int idx;

    idx = e->w38;
    lt = &g_scene_work->lights[idx];
    t = &g_screen_shake_params[idx];
    effect_screen_shake_start(lt, t->w18);
    lt->curve[0][0] = t->f00;
    lt->delay = t->w1C;
    lt->curve[0][1] = t->f04;
    lt->flags |= 3;
    lt->curve[0][2] = t->f08;
    lt->curve[1][0] = t->f0C;
    lt->curve[1][1] = t->f10;
    lt->curve[1][2] = t->f14;
}

void tanker_explosion_start_zoom_blur(void)
{
    OvlFadeObj *f;

    f = &g_scene_work->fade;
    f->bF0 = 0x80;
    f->bF1 = 0x80;
    f->bF2 = 0x80;
    f->bF3 = 0x30;
    f->w114 = 0x100;
    f->w118 = 0xD0;
    f->h124 = 0;
    f->w110 = 0;
    f->wF8 = 0;
    f->f100 = f->fFC = 0.06f;
    effect_zoom_blur_start(f, 0x82);
}

void tanker_explosion_start_blur_fade_out(void)
{
    BlurTrack *b = &g_scene_work->blur0;
    b->onFinish = 0;
    b->start = 80;
    b->end = 0;
    b->delay = 0;
    effect_screen_blur_start(b, 60);
}

void tanker_explosion_start_blur_fade_in(void)
{
    BlurTrack *b = &g_scene_work->blur1;
    b->onFinish = 0;
    b->start = 0;
    b->end = 60;
    b->delay = 0;
    effect_screen_blur_start(b, 45);
}

void tanker_explosion_scroll_reset(void)
{
    g_scene_work->f5EC0 = 0.0f;
}

void tanker_explosion_scroll_step(void)
{
    g_scene_work->f5EC0 += 0.2f;
}

void tanker_explosion_scroll_set_60(void)
{
    g_scene_work->f5EC0 = 60.0f;
}

void tanker_explosion_scroll_set_78(void)
{
    g_scene_work->f5EC0 = 78.0f;
}
