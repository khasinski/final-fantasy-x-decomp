/* Effect 09392 (Metamorphosis): the whole scene around the caster, driven by an effect script. The party is hidden
 * and the map dimmed; with a white flash the triangles of a mesh from the effect's archive rise, spin and fade, while
 * a moving texture covers the caster and slowly disappears. Particles on five bones, an earthquake and changing light
 * follow. At the end light, map and party are restored. */
#include "ffx/model_work.h"
#include "ffx/oef2.h"
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/light/light_mgr.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_shake.h"
#include "shared/color/color_track.h"
#include "shared/task/task_vector.h"
#include "shared/battle/effect_types.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

typedef struct {
    P8PObj parts[11];        /* 0x0000 */
    float casterPitch;                /* 0x0D10 */
    float casterYaw;         /* 0x0D14 */
    float casterRoll;                /* 0x0D18 */
    float casterRotW;                /* 0x0D1C */
    P8Vec casterPos;         /* 0x0D20 */
    u8 triParticles[0xC600]; /* 0x0D30 */
    ColorTrack flash;        /* 0xD330 */
    u8 padD3D0[0xD8];
    ParticleShake shake;     /* 0xD4A8 */
    u8 padD4D8[0x38];
    P8Fade fades[2];         /* 0xD510 */
    LightMgr lightMgr;       /* 0xD590 */
    float uvScroll;          /* 0xD800 */
    int uvFadeDuration;      /* 0xD804 */
    int uvFadeFrames;        /* 0xD808 */
    int done;                /* 0xD80C */
} Metamorphosis1Work;

#if defined(__R5900__)
typedef char check_09392_layout[
    offsetof(Metamorphosis1Work, casterYaw) == 0x0D14 &&
    offsetof(Metamorphosis1Work, casterPos) == 0x0D20 &&
    offsetof(Metamorphosis1Work, flash) == 0xD330 &&
    offsetof(Metamorphosis1Work, shake) == 0xD4A8 &&
    offsetof(Metamorphosis1Work, fades) == 0xD510 &&
    offsetof(Metamorphosis1Work, lightMgr) == 0xD590 &&
    offsetof(Metamorphosis1Work, uvScroll) == 0xD800 &&
    offsetof(Metamorphosis1Work, done) == 0xD80C ? 1 : -1];
#endif

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern int g_spark_bone_ids[];
extern int g_spark_start_frames[];
extern EffectScriptWord g_scene_script_code[];
extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern Metamorphosis1Work *g_scene_work;
extern u8 *g_caster_mdc;
extern struct Oef2Hdr g_effect_oef2_data;

struct Chr;
extern void triangle_particles_gs_setup(void);
extern int triangle_particles_update_draw(void *, void *, void *, int);
extern void triangle_particles_gs_restore(void);
extern void triangle_particles_init_from_mesh(void *, void *);
extern void pppFpIDdispOff(int);

void metamorphosis1_script_task(P8Task *task);
void metamorphosis1_particles_task(P8Task *);
void metamorphosis1_work_init(void);
void metamorphosis1_cleanup(void);
void metamorphosis1_build_mdc(void);
void metamorphosis1_uv_shell_task(P8Task *task);
void metamorphosis1_shatter_draw_task(P8Task *task);
void metamorphosis1_snap_bone_pos_cb(P8PObj *particle);

int metamorphosis1_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *particles;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = base + 0x140000;
    g_scene_work = (Metamorphosis1Work *)(base + 0x190000);
    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, base, 0x40000);
    metamorphosis1_work_init();
    metamorphosis1_build_mdc();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(metamorphosis1_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(&g_scene_work->lightMgr);

    task = effect_task_alloc(metamorphosis1_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void metamorphosis1_script_task(P8Task *task)
{
    Metamorphosis1Work *work = g_scene_work;
    int scriptDone = effect_script_run(&g_scene_script);
    int motionDone = effect_motion_seq_update(&g_caster_motion_seq);

    if (scriptDone == 1 && motionDone == 1) {
        work->done = 1;
        metamorphosis1_cleanup();
        effect_task_free(task);
    }
}

void metamorphosis1_particles_task(P8Task *task)
{
    Metamorphosis1Work *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void metamorphosis1_work_init(void)
{
    Metamorphosis1Work *work = g_scene_work;

    effect_set_party_visible(0);
    work->casterPitch = 0.0f;
    work->casterYaw = effect_target_get_yaw(-1);
    work->casterRoll = 0.0f;
    work->casterRotW = 0.0f;
    effect_target_get_pos(-1, &work->casterPos, 3);
    work->done = 0;
    g_caster_motion_seq_done = 1;
}

void metamorphosis1_cleanup(void)
{
    effect_light_mgr_restore(&g_scene_work->lightMgr);
    effect_set_party_visible(1);
}

void metamorphosis1_build_mdc(void)
{
    struct Chr *chr = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, chr, 1, 0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}

void metamorphosis1_intro_aura_start(void)
{
    float v3[4];
    float zero;
    Metamorphosis1Work *work = g_scene_work;

    particle_mgr_start(&g_particle_mgr, &work->parts[0], 0, 0.12f, 0, 0, 0);
    P8CopyTaskVector(&work->parts[0].trans.q, &work->casterPos.q);
    work->parts[0].trans.v.y -= 1.5f;
    work->parts[0].rot.v.y = work->casterYaw;
    zero = 0.0f;
    v3[2] = zero;
    v3[1] = zero;
    v3[0] = zero;
    effect_light_mgr_set_color(&work->lightMgr, 3, v3, 30);
    effect_screen_fade_gray_start(&work->fades[0], 1.0f, 0.5f, 30, 0);
}

void metamorphosis1_quake_start(void)
{
    Metamorphosis1Work *work = g_scene_work;
    P8PObj *particle = &work->parts[2];
    ParticleShake *shake;
    float tmp;

    particle_mgr_start(&g_particle_mgr, particle, 2, 0.24f, 0, 0, 0);
    P8CopyTaskVector(&particle->trans.q, &work->casterPos.q);
    tmp = particle->trans.v.y - 0.2f;
    particle->rot.v.y = work->casterYaw;
    particle->trans.v.y = tmp;
    shake = &work->shake;
    effect_screen_shake_start(shake, 0x8C);
    shake->curve[0][1] = 0.2f;
    shake->delay = 30;
    shake->curve[1][1] = 5.0f;
    shake->flags |= 3;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 0.0f;
    shake->curve[1][2] = 0.0f;
    shake->curve[0][0] = 0.0f;
}

void metamorphosis1_uv_shell_task(P8Task *task)
{
    float root[4][4];
    float uvMatrix[4][4];
    Metamorphosis1Work *work = g_scene_work;
    int alpha;
    struct Chr *chr;
    unsigned long tex0;

    if (work->uvFadeFrames <= 0) {
        effect_task_free(task);
        return;
    }

    work->uvFadeFrames--;
    alpha = (work->uvFadeFrames * 80) / work->uvFadeDuration;
    work->uvScroll -= 0.015f;
    if (work->uvScroll < 0.0f) {
        work->uvScroll += 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    chr = effect_target_get_handle(-1);
#ifdef FFX_EFFECT_JP
    tex0 = ((Oef2Texture *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 2))->header.tex0;
#else
    tex0 = ((Oef2Texture *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 6))->header.tex0;
#endif
    sceVu0UnitMatrix(uvMatrix);
    effect_target_get_root_mtx(-1, root);
    mesh_draw_animated_uv(chr, g_caster_mdc, root, uvMatrix, tex0, 0.0f, work->uvScroll, alpha);
    effect_gs_restore_test_zbuf();
}

void metamorphosis1_shatter_draw_task(P8Task *task)
{
    float mat[4][4];
    Metamorphosis1Work *work = g_scene_work;
    void *p;
    int r;

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.025f;
    mat[1][1] = 0.025f;
    mat[0][0] = 0.025f;
    P8CopyTaskVector(mat[3], &work->casterPos.q);
    mat[3][1] -= 1.5f;
    triangle_particles_gs_setup();
    p = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0);
    r = triangle_particles_update_draw(p, work->triParticles, mat, 0x80);
    triangle_particles_gs_restore();
    if (r == 0) {
        effect_task_free(task);
    }
}

void metamorphosis1_shatter_init(void)
{
    Metamorphosis1Work *work = g_scene_work;

    triangle_particles_init_from_mesh(op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0), work->triParticles);
}

void metamorphosis1_flash_shatter_start(void)
{
    Metamorphosis1Work *work = g_scene_work;
    ColorTrack *flash;

    pppFpIDdispOff(0x5A);
    flash = &work->flash;
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 30);
    work->uvScroll = 0.0f;
    work->uvFadeFrames = 250;
    work->uvFadeDuration = 250;
    effect_task_enqueue(effect_task_alloc(metamorphosis1_uv_shell_task));
    effect_task_enqueue(effect_task_alloc(metamorphosis1_shatter_draw_task));
}

void metamorphosis1_snap_bone_pos_cb(P8PObj *particle)
{
    effect_target_get_bone_pos(-1, particle->param.chr, 0, &particle->trans.q);
    particle->on_tick = 0;
}

void metamorphosis1_bone_sparks_start(void)
{
    float v3[4];
    float angles[2];
    Metamorphosis1Work *work = g_scene_work;
    P8PObj *slot = &work->parts[6];
    LightMgr *lights;
    int i;

    for (i = 0; i < 5; i++, slot++) {
        float yaw;
        particle_mgr_start(&g_particle_mgr, slot, 4, 0.12f, g_spark_start_frames[i] - 45, 0, 0);
        yaw = work->casterYaw;
        slot->on_tick = metamorphosis1_snap_bone_pos_cb;
        slot->param.chr = g_spark_bone_ids[i];
        slot->rot.v.y = yaw;
    }

    lights = &work->lightMgr;
    lights->dir[2].cur[0] = 2.79252696f;
    lights->dir[2].cur[1] = 0.0f;
    angles[0] = 0.6981315613f;
    angles[1] = 0.0f;
    effect_light_mgr_set_dir(lights, 2, angles, 100);

    v3[0] = 0.0f;
    v3[1] = 0.0f;
    v3[2] = 0.0f;
    effect_light_mgr_set_color(lights, 0, v3, 30);
    effect_light_mgr_set_color(lights, 1, v3, 30);

    v3[0] = 1.5f;
    v3[1] = 1.4f;
    v3[2] = 1.3f;
    effect_light_mgr_set_color(lights, 2, v3, 100);
    effect_target_set_effect_level(-1, 0);
}

void metamorphosis1_finale_restore_start(void)
{
    Metamorphosis1Work *work = g_scene_work;
    P8PObj *particle = &work->parts[3];
    LightMgr *lights;
    float tmp;

    particle_mgr_start(&g_particle_mgr, particle, 3, 0.28f, 0, 0, 0);
    P8CopyTaskVector(&particle->trans.q, &work->casterPos.q);
    tmp = particle->trans.v.y - 1.0f;
    particle->rot.v.y = work->casterYaw;
    particle->trans.v.y = tmp;

    lights = &work->lightMgr;
    effect_light_mgr_set_dir(lights, 0, lights->orig_angles[0], 80);
    effect_light_mgr_set_dir(lights, 1, lights->orig_angles[1], 80);
    effect_light_mgr_set_dir(lights, 2, lights->orig_angles[2], 80);
    effect_light_mgr_set_color(lights, 0, lights->orig_col[0], 80);
    effect_light_mgr_set_color(lights, 1, lights->orig_col[1], 80);
    effect_light_mgr_set_color(lights, 2, lights->orig_col[2], 80);
    effect_light_mgr_set_color(lights, 3, lights->orig_col[3], 80);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 80, 0);
    effect_target_set_effect_level(-1, 2);
}
