#include "effect_script.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "color_track.h"
#include "screen_projection.h"
#include "p8_particle_setup.h"
#include "animated_particle_slot.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    P8PObj objects[46];         /* started from g_particle_params, same index */
    P8PObj bursts[28];          /* 0x36A0 two for each entry of g_burst_positions */
    ColorTrack flashes[3];      /* 0x57E0 */
    BlurTrack fadeOutBlur;      /* 0x59C0 */
    BlurTrack fadeInBlur;       /* 0x59DC */
    ParticleShake shakes[10];   /* 0x59F8 */
    u8 pad5BD8[0x1A8];
    ScreenProjection zoomBlur;  /* 0x5D80 */
    float offsetY;              /* 0x5EC0 of the particles that scroll */
    int finished;               /* 0x5EC4 the script has ended */
} TankerExplosionWork;

typedef struct {
    float position[4];
    float scale;
    float heading;
    int index;                  /* 0x18 of the particle in the configuration */
    int pad1C;                  /* 0 in all 46 rows */
} ParticleParams;

typedef struct {
    float curve[2][3];
    int duration;
    int delay;
} ShakeParams;

extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_offset_y_script;
extern EffectScript g_scene_script;
extern TankerExplosionWork *g_scene_work;
extern void *g_shape_packet_buf;
extern u8 g_work_mem[];
extern P8Targets g_targets;
extern void *g_shape_packet_ptr;
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_offset_y_script_code[];
extern EffectScriptWord g_scene_script_code[];
extern ParticleParams g_particle_params[];
extern float g_burst_positions[][4];
extern ShakeParams g_screen_shake_params[];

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
extern int particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, int, float);
extern void particle_mgr_free(P8PppMgr *, P8PObj *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_zoom_blur_start(ScreenProjection *, int);
extern void effect_screen_blur_start(BlurTrack *, int);

void tanker_explosion_script_update_task(P8Task *task);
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
    g_scene_work = (TankerExplosionWork *)(p + 0x230000);
    g_targets.chr = 20;
    g_targets.count = 0;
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

void tanker_explosion_script_update_task(P8Task *task)
{
    TankerExplosionWork *w;

    w = g_scene_work;
    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    effect_script_run(&g_offset_y_script);
    if (effect_script_run(&g_scene_script)) {
        w->finished = 1;
        tanker_explosion_free_all_particles();
        effect_task_free(task);
    }
}

void tanker_explosion_particle_update_task(P8Task *task)
{
    TankerExplosionWork *w;

    w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void tanker_explosion_reset_done_flag(void)
{
    g_scene_work->finished = 0;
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

P8PObj *tanker_explosion_start_table_particle(int idx)
{
    ParticleParams *t;
    P8PObj *obj;

    t = &g_particle_params[idx];
    obj = &g_scene_work->objects[idx];
    particle_mgr_start(&g_particle_mgr, obj, t->index, 0, 0, 0, t->scale);
    MMI_COPY_VEC_A3(obj->trans.f, t->position);
    obj->rot.f[1] = t->heading;
    return obj;
}

void tanker_explosion_evt_start_particle(EffectScript *script)
{
    tanker_explosion_start_table_particle(script->reg[0].number);
}

void tanker_explosion_evt_free_particle(EffectScript *script)
{
    particle_mgr_free(&g_particle_mgr, &g_scene_work->objects[script->reg[1].number]);
}

void tanker_explosion_camera_front_cb(P8PObj *obj)
{
    float m0[16];
    float m1[16];
    float v[4];
    float f;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(obj->basis.matrix, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(obj->trans.f, obj->basis.matrix, v);
    obj->trans.f[3] = 1.0f;
    f = effect_camera_get_depth_scale() * 0.01f;
    obj->scale.f[3] = f;
    obj->scale.f[2] = f;
    obj->scale.f[1] = f;
    obj->scale.f[0] = f;
}

void tanker_explosion_start_white_flash(void)
{
    TankerExplosionWork *w;
    ColorTrack *fl;

    w = g_scene_work;
    w->objects[0].on_tick = tanker_explosion_camera_front_cb;
    w->objects[0].mode = 2;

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

void tanker_explosion_particle_fade_step(P8PObj *obj, int n)
{
    int t;
    int v;

    t = --obj->param.countdown;
    if (t < n) {
        if (t > 0) {
            v = (t << 12) / n;
            obj->channels[3] = v;
            obj->channels[2] = v;
            obj->channels[1] = v;
            obj->channels[0] = v;
        } else {
            obj->flags |= 0x4000;
        }
    }
}

void tanker_explosion_fade_64f_cb(P8PObj *obj)
{
    tanker_explosion_particle_fade_step(obj, 64);
}

void tanker_explosion_start_fading_particle(int idx)
{
    P8PObj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->on_tick = tanker_explosion_fade_64f_cb;
    obj->param.countdown = 0x90;
}

void tanker_explosion_start_scaled_fading_particle(int idx)
{
    P8PObj *obj;
    float f;

    obj = tanker_explosion_start_table_particle(idx);
    f = (op_random_p(0.5f) + 1.0f) * 0.6f;
    obj->scale.f[3] = f;
    obj->scale.f[2] = f;
    obj->scale.f[1] = f;
    obj->scale.f[0] = f;
    obj->on_tick = tanker_explosion_fade_64f_cb;
    obj->param.countdown = 0x90;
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

void tanker_explosion_sync_scroll_cb(P8PObj *obj)
{
    obj->offset.f[1] = g_scene_work->offsetY;
}

void tanker_explosion_start_scroll_particle(int idx)
{
    P8PObj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->on_tick = tanker_explosion_sync_scroll_cb;
}

void tanker_explosion_start_long_fading_particle(int idx)
{
    P8PObj *obj;

    obj = tanker_explosion_start_table_particle(idx);
    obj->on_tick = tanker_explosion_fade_64f_cb;
    obj->param.countdown = 0xC2;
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

void tanker_explosion_sync_scroll_fade_16f_cb(P8PObj *obj)
{
    obj->offset.f[1] = g_scene_work->offsetY;
    tanker_explosion_particle_fade_step(obj, 16);
}

void tanker_explosion_evt_spawn_burst_pair(EffectScript *script)
{
    P8PObj *obj;
    float *pos;
    int idx;
    int k;
    float f;

    idx = script->reg[2].number;
    k = idx * 2;
    obj = &g_scene_work->bursts[k];
    pos = g_burst_positions[idx];
    f = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 5, 0, 0, 0, f);
    MMI_COPY_VEC_A3(obj->trans.f, pos);
    obj++;
    f = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 7, 30, 0, 0, f);
    MMI_COPY_VEC_A3(obj->trans.f, pos);
    obj->on_tick = tanker_explosion_sync_scroll_fade_16f_cb;
    obj->param.countdown = 36;
}

void tanker_explosion_evt_start_shake(EffectScript *script)
{
    ParticleShake *shake;
    ShakeParams *t;
    int idx;

    idx = script->reg[3].number;
    shake = &g_scene_work->shakes[idx];
    t = &g_screen_shake_params[idx];
    effect_screen_shake_start(shake, t->duration);
    shake->curve[0][0] = t->curve[0][0];
    shake->delay = t->delay;
    shake->curve[0][1] = t->curve[0][1];
    shake->flags |= 3;
    shake->curve[0][2] = t->curve[0][2];
    shake->curve[1][0] = t->curve[1][0];
    shake->curve[1][1] = t->curve[1][1];
    shake->curve[1][2] = t->curve[1][2];
}

void tanker_explosion_start_zoom_blur(void)
{
    ScreenProjection *blur;

    blur = &g_scene_work->zoomBlur;
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x30;
    blur->screenX = 0x100;
    blur->screenY = 0xD0;
    blur->mode = 0;
    blur->w110 = 0;
    blur->params[0] = 0.0f;
    blur->params[2] = blur->params[1] = 0.06f;
    effect_zoom_blur_start(blur, 0x82);
}

void tanker_explosion_start_blur_fade_out(void)
{
    BlurTrack *b = &g_scene_work->fadeOutBlur;
    b->onFinish = 0;
    b->start = 80;
    b->end = 0;
    b->delay = 0;
    effect_screen_blur_start(b, 60);
}

void tanker_explosion_start_blur_fade_in(void)
{
    BlurTrack *b = &g_scene_work->fadeInBlur;
    b->onFinish = 0;
    b->start = 0;
    b->end = 60;
    b->delay = 0;
    effect_screen_blur_start(b, 45);
}

void tanker_explosion_scroll_reset(void)
{
    g_scene_work->offsetY = 0.0f;
}

void tanker_explosion_scroll_step(void)
{
    g_scene_work->offsetY += 0.2f;
}

void tanker_explosion_scroll_set_60(void)
{
    g_scene_work->offsetY = 60.0f;
}

void tanker_explosion_scroll_set_78(void)
{
    g_scene_work->offsetY = 78.0f;
}
