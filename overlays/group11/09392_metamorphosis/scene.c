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
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = base + 0x140000;
    g_scene_work = (Metamorphosis1Work *)(base + 0x190000);
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, base, 0x40000);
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
    Metamorphosis1Work *s1 = g_scene_work;
    int s0 = effect_script_run(&g_scene_script);
    int v1 = effect_motion_seq_update(&g_caster_motion_seq);

    if (s0 == 1 && v1 == 1) {
        s1->done = 1;
        metamorphosis1_cleanup();
        effect_task_free(task);
    }
}

void metamorphosis1_particles_task(P8Task *task)
{
    Metamorphosis1Work *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void metamorphosis1_work_init(void)
{
    Metamorphosis1Work *s0 = g_scene_work;

    effect_set_party_visible(0);
    s0->casterPitch = 0.0f;
    s0->casterYaw = effect_target_get_yaw(-1);
    s0->casterRoll = 0.0f;
    s0->casterRotW = 0.0f;
    effect_target_get_pos(-1, &s0->casterPos, 3);
    s0->done = 0;
    g_caster_motion_seq_done = 1;
}

void metamorphosis1_cleanup(void)
{
    effect_light_mgr_restore(&g_scene_work->lightMgr);
    effect_set_party_visible(1);
}

void metamorphosis1_build_mdc(void)
{
    struct Chr *s0 = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
}

void metamorphosis1_intro_aura_start(void)
{
    float v3[4];
    float zero;
    Metamorphosis1Work *s0 = g_scene_work;

    particle_mgr_start(&g_particle_mgr, &s0->parts[0], 0, 0.12f, 0, 0, 0);
    P8CopyTaskVector(&s0->parts[0].trans.q, &s0->casterPos.q);
    s0->parts[0].trans.v.y -= 1.5f;
    s0->parts[0].rot.v.y = s0->casterYaw;
    zero = 0.0f;
    v3[2] = zero;
    v3[1] = zero;
    v3[0] = zero;
    effect_light_mgr_set_color(&s0->lightMgr, 3, v3, 30);
    effect_screen_fade_gray_start(&s0->fades[0], 1.0f, 0.5f, 30, 0);
}

void metamorphosis1_quake_start(void)
{
    Metamorphosis1Work *s1 = g_scene_work;
    P8PObj *s2 = &s1->parts[2];
    ParticleShake *s0;
    float tmp;

    particle_mgr_start(&g_particle_mgr, s2, 2, 0.24f, 0, 0, 0);
    P8CopyTaskVector(&s2->trans.q, &s1->casterPos.q);
    tmp = s2->trans.v.y - 0.2f;
    s2->rot.v.y = s1->casterYaw;
    s2->trans.v.y = tmp;
    s0 = &s1->shake;
    effect_screen_shake_start(s0, 0x8C);
    s0->curve[0][1] = 0.2f;
    s0->delay = 30;
    s0->curve[1][1] = 5.0f;
    s0->flags |= 3;
    s0->curve[0][2] = 0.0f;
    s0->curve[1][0] = 0.0f;
    s0->curve[1][2] = 0.0f;
    s0->curve[0][0] = 0.0f;
}

void metamorphosis1_uv_shell_task(P8Task *task)
{
    float mat1[4][4];
    float mat2[4][4];
    Metamorphosis1Work *s3 = g_scene_work;
    int s4;
    struct Chr *s2;
    unsigned long s1;

    if (s3->uvFadeFrames <= 0) {
        effect_task_free(task);
        return;
    }

    s3->uvFadeFrames--;
    s4 = (s3->uvFadeFrames * 80) / s3->uvFadeDuration;
    s3->uvScroll -= 0.015f;
    if (s3->uvScroll < 0.0f) {
        s3->uvScroll += 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    s2 = effect_target_get_handle(-1);
#ifdef FFX_EFFECT_JP
    s1 = ((Oef2Texture *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 2))->header.tex0;
#else
    s1 = ((Oef2Texture *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 6))->header.tex0;
#endif
    sceVu0UnitMatrix(mat2);
    effect_target_get_root_mtx(-1, mat1);
    mesh_draw_animated_uv(s2, g_caster_mdc, mat1, mat2, s1, 0.0f, s3->uvScroll, s4);
    effect_gs_restore_test_zbuf();
}

void metamorphosis1_shatter_draw_task(P8Task *task)
{
    float mat[4][4];
    Metamorphosis1Work *s0 = g_scene_work;
    void *p;
    int r;

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.025f;
    mat[1][1] = 0.025f;
    mat[0][0] = 0.025f;
    P8CopyTaskVector(mat[3], &s0->casterPos.q);
    mat[3][1] -= 1.5f;
    triangle_particles_gs_setup();
    p = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0);
    r = triangle_particles_update_draw(p, s0->triParticles, mat, 0x80);
    triangle_particles_gs_restore();
    if (r == 0) {
        effect_task_free(task);
    }
}

void metamorphosis1_shatter_init(void)
{
    Metamorphosis1Work *s0 = g_scene_work;

    triangle_particles_init_from_mesh(op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0), s0->triParticles);
}

void metamorphosis1_flash_shatter_start(void)
{
    Metamorphosis1Work *s0 = g_scene_work;
    ColorTrack *v0;

    pppFpIDdispOff(0x5A);
    v0 = &s0->flash;
    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[0] = 0xFF;
    v0->end[1] = 0xFF;
    v0->end[2] = 0xFF;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 30);
    s0->uvScroll = 0.0f;
    s0->uvFadeFrames = 250;
    s0->uvFadeDuration = 250;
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
    float v2[2];
    Metamorphosis1Work *s2 = g_scene_work;
    P8PObj *slot = &s2->parts[6];
    LightMgr *s0;
    int i;

    for (i = 0; i < 5; i++, slot++) {
        float yaw;
        particle_mgr_start(&g_particle_mgr, slot, 4, 0.12f, g_spark_start_frames[i] - 45, 0, 0);
        yaw = s2->casterYaw;
        slot->on_tick = metamorphosis1_snap_bone_pos_cb;
        slot->param.chr = g_spark_bone_ids[i];
        slot->rot.v.y = yaw;
    }

    s0 = &s2->lightMgr;
    s0->dir[2].cur[0] = 2.79252696f;
    s0->dir[2].cur[1] = 0.0f;
    v2[0] = 0.6981315613f;
    v2[1] = 0.0f;
    effect_light_mgr_set_dir(s0, 2, v2, 100);

    v3[0] = 0.0f;
    v3[1] = 0.0f;
    v3[2] = 0.0f;
    effect_light_mgr_set_color(s0, 0, v3, 30);
    effect_light_mgr_set_color(s0, 1, v3, 30);

    v3[0] = 1.5f;
    v3[1] = 1.4f;
    v3[2] = 1.3f;
    effect_light_mgr_set_color(s0, 2, v3, 100);
    effect_target_set_effect_level(-1, 0);
}

void metamorphosis1_finale_restore_start(void)
{
    Metamorphosis1Work *s2 = g_scene_work;
    P8PObj *s1 = &s2->parts[3];
    LightMgr *s0;
    float tmp;

    particle_mgr_start(&g_particle_mgr, s1, 3, 0.28f, 0, 0, 0);
    P8CopyTaskVector(&s1->trans.q, &s2->casterPos.q);
    tmp = s1->trans.v.y - 1.0f;
    s1->rot.v.y = s2->casterYaw;
    s1->trans.v.y = tmp;

    s0 = &s2->lightMgr;
    effect_light_mgr_set_dir(s0, 0, s0->orig_angles[0], 80);
    effect_light_mgr_set_dir(s0, 1, s0->orig_angles[1], 80);
    effect_light_mgr_set_dir(s0, 2, s0->orig_angles[2], 80);
    effect_light_mgr_set_color(s0, 0, s0->orig_col[0], 80);
    effect_light_mgr_set_color(s0, 1, s0->orig_col[1], 80);
    effect_light_mgr_set_color(s0, 2, s0->orig_col[2], 80);
    effect_light_mgr_set_color(s0, 3, s0->orig_col[3], 80);
    effect_screen_fade_gray_start(&s2->fades[1], 0.5f, 1.0f, 80, 0);
    effect_target_set_effect_level(-1, 2);
}
