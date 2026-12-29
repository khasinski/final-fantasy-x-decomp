/* Effect 09717: Scene of particles, white flashes, screen shakes and blur, run by two effect scripts. The main script
 * starts the parts in order, most of the particles at places from a table; the other one only drives a scroll value
 * that some of the particles read. Small sprites fly up from bone 10 of the caster. The effect ends when the main
 * script is done and all particles are gone. */
#include "shared/script/effect_script.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/particle/particle_shake.h"
#include "shared/color/color_track.h"
#include "shared/draw/screen/screen_projection.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/battle/effect_types.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"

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
extern void *animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int particle_mgr_free_all(void *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, int);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);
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
    u8 *mem = g_work_mem;
    P8PppMgr *mgr;
    P8Task *task;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x100000;
    g_shape_packet_buf = mem + 0x200000;
    g_scene_work = (TankerExplosionWork *)(mem + 0x230000);
    g_targets.chr = 20;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x100000);
    tanker_explosion_reset_done_flag();
    effect_script_start(&g_offset_y_script, g_offset_y_script_code);
    effect_script_start(&g_scene_script, g_scene_script_code);
    task = effect_task_alloc(tanker_explosion_script_update_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(mem + 0x220000, 0x200);
    task = effect_task_alloc(tanker_explosion_particle_update_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void tanker_explosion_script_update_task(P8Task *task)
{
    TankerExplosionWork *work = g_scene_work;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    effect_script_run(&g_offset_y_script);
    if (effect_script_run(&g_scene_script)) {
        work->finished = 1;
        tanker_explosion_free_all_particles();
        effect_task_free(task);
    }
}

void tanker_explosion_particle_update_task(P8Task *task)
{
    TankerExplosionWork *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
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
    AnimatedParticleSlot *debris = animated_particle_pool_alloc();

    if (debris != 0) {
        shape_player_init(&debris->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        effect_target_get_bone_pos(-1, 10, 0, debris);
        debris->pos[0] += op_random(2.0f);
        debris->pos[2] += op_random(2.0f);
        debris->velocity[0] = op_random(0.1f);
        debris->velocity[1] = op_random(0.2f);
        debris->velocity[2] = op_random(0.1f);
        debris->angle = op_random(3.1415927f);
        debris->acceleration[0] = 0.0f;
        debris->acceleration[1] = -0.005f;
        debris->acceleration[2] = 0.0f;
        debris->accelerationScale = 1.0f;
        debris->baseScale = (op_random(0.5f) + 1.0f) * 0.5f;
        debris->life = -1;
        debris->colorDuration = 0;
    }
}

P8PObj *tanker_explosion_start_table_particle(int index)
{
    ParticleParams *params = &g_particle_params[index];
    P8PObj *obj = &g_scene_work->objects[index];

    particle_mgr_start(&g_particle_mgr, obj, params->index, params->scale, 0, 0, 0);
    MMI_COPY_VEC_A3(obj->trans.f, params->position);
    obj->rot.f[1] = params->heading;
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

static inline void set_scale(P8PObj *obj, float scale)
{
    obj->scale.f[3] = scale;
    obj->scale.f[2] = scale;
    obj->scale.f[1] = scale;
    obj->scale.f[0] = scale;
}

/* Keeps the particle five units in front of the camera, with the same size on the screen. */
void tanker_explosion_camera_front_cb(P8PObj *obj)
{
    float screen[16];
    float camera[16];
    float ahead[4];
    float scale;

    effect_copy_screen_camera_mtx(screen, camera);
    sceVu0InversMatrix(obj->basis.matrix, camera);
    ahead[0] = 0.0f;
    ahead[1] = 0.0f;
    ahead[2] = 5.0f;
    ahead[3] = 1.0f;
    sceVu0ApplyMatrix(obj->trans.f, obj->basis.matrix, ahead);
    obj->trans.f[3] = 1.0f;
    scale = effect_camera_get_depth_scale() * 0.01f;
    set_scale(obj, scale);
}

/* A flash in one shade of grey whose alpha goes from fromAlpha to toAlpha. */
static inline void set_flash(ColorTrack *flash, int grey, int fromAlpha, int toAlpha, int delay)
{
    flash->start[2] = grey;
    flash->start[1] = grey;
    flash->start[0] = grey;
    flash->start[3] = fromAlpha;
    flash->end[0] = grey;
    flash->end[1] = grey;
    flash->end[2] = grey;
    flash->end[3] = toAlpha;
    flash->delay = delay;
    flash->blend = 0x48;
    flash->fix = 0;
}

void tanker_explosion_start_white_flash(void)
{
    TankerExplosionWork *work = g_scene_work;
    ColorTrack *flash;

    work->objects[0].on_tick = tanker_explosion_camera_front_cb;
    work->objects[0].mode = 2;

    flash = &work->flashes[0];
    set_flash(flash, 0xFF, 0, 0x80, 4);
    effect_color_flash_start(flash, 6);

    flash = &work->flashes[1];
    set_flash(flash, 0xFF, 0x80, 0, 10);
    effect_color_flash_start(flash, 15);
}

void tanker_explosion_start_afterglow_flash(void)
{
    ColorTrack *flash = &g_scene_work->flashes[2];

    set_flash(flash, 0x80, 0x80, 0, 0);
    effect_color_flash_start(flash, 45);
}

/* Counts down; in the last fadeFrames frames all four channels go from 0x1000 to 0, then the particle ends. */
void tanker_explosion_particle_fade_step(P8PObj *obj, int fadeFrames)
{
    int left = --obj->param.countdown;
    int level;

    if (left < fadeFrames) {
        if (left > 0) {
            level = (left << 12) / fadeFrames;
            obj->channels[3] = level;
            obj->channels[2] = level;
            obj->channels[1] = level;
            obj->channels[0] = level;
        } else {
            obj->flags |= 0x4000;
        }
    }
}

void tanker_explosion_fade_64f_cb(P8PObj *obj)
{
    tanker_explosion_particle_fade_step(obj, 64);
}

void tanker_explosion_start_fading_particle(int index)
{
    P8PObj *obj = tanker_explosion_start_table_particle(index);

    obj->on_tick = tanker_explosion_fade_64f_cb;
    obj->param.countdown = 0x90;
}

void tanker_explosion_start_scaled_fading_particle(int index)
{
    P8PObj *obj = tanker_explosion_start_table_particle(index);
    float scale;

    scale = (op_random_p(0.5f) + 1.0f) * 0.6f;
    set_scale(obj, scale);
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

void tanker_explosion_start_scroll_particle(int index)
{
    P8PObj *obj = tanker_explosion_start_table_particle(index);

    obj->on_tick = tanker_explosion_sync_scroll_cb;
}

void tanker_explosion_start_long_fading_particle(int index)
{
    P8PObj *obj = tanker_explosion_start_table_particle(index);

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
    float *position;
    int index = script->reg[2].number;
    int first = index * 2;
    float scale;

    obj = &g_scene_work->bursts[first];
    position = g_burst_positions[index];
    scale = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 5, scale, 0, 0, 0);
    MMI_COPY_VEC_A3(obj->trans.f, position);
    obj++;
    scale = (op_random(0.1f) + 1.0f) * 0.3f;
    particle_mgr_start(&g_particle_mgr, obj, 7, scale, 30, 0, 0);
    MMI_COPY_VEC_A3(obj->trans.f, position);
    obj->on_tick = tanker_explosion_sync_scroll_fade_16f_cb;
    obj->param.countdown = 36;
}

void tanker_explosion_evt_start_shake(EffectScript *script)
{
    int index = script->reg[3].number;
    ParticleShake *shake = &g_scene_work->shakes[index];
    ShakeParams *params = &g_screen_shake_params[index];

    effect_screen_shake_start(shake, params->duration);
    shake->curve[0][0] = params->curve[0][0];
    shake->delay = params->delay;
    shake->curve[0][1] = params->curve[0][1];
    shake->flags |= 3;
    shake->curve[0][2] = params->curve[0][2];
    shake->curve[1][0] = params->curve[1][0];
    shake->curve[1][1] = params->curve[1][1];
    shake->curve[1][2] = params->curve[1][2];
}

void tanker_explosion_start_zoom_blur(void)
{
    ScreenProjection *blur = &g_scene_work->zoomBlur;

    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x30;
    blur->screenX = 0x100;
    blur->screenY = 0xD0;
    blur->mode = 0;
    blur->startDelay = 0;
    blur->params[0] = 0.0f;
    blur->params[2] = blur->params[1] = 0.06f;
    effect_zoom_blur_start(blur, 0x82);
}

void tanker_explosion_start_blur_fade_out(void)
{
    BlurTrack *blur = &g_scene_work->fadeOutBlur;

    blur->onFinish = 0;
    blur->start = 80;
    blur->end = 0;
    blur->delay = 0;
    effect_screen_blur_start(blur, 60);
}

void tanker_explosion_start_blur_fade_in(void)
{
    BlurTrack *blur = &g_scene_work->fadeInBlur;

    blur->onFinish = 0;
    blur->start = 0;
    blur->end = 60;
    blur->delay = 0;
    effect_screen_blur_start(blur, 45);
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
