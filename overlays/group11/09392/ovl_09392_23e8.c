/* Effect 09392 (Metamorphosis): the whole scene around the caster, driven by an effect script. The party is hidden
 * and the map dimmed; with a white flash the triangles of a mesh from the effect's archive rise, spin and fade, while
 * a moving texture covers the caster and slowly disappears. Particles on five bones, an earthquake and changing light
 * follow. At the end light, map and party are restored. */
#include "ffx/model_work.h"
#include "ffx/oef2.h"
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "particle_shake.h"
#include "color_track.h"
#include "p8_task_vector.h"
#include "p8_types.h"

#include "ovl_resident.h"
typedef struct Slot9392 {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    union {
        u_long128 q;
        struct {
            float x;
            float y;
            float z;
            float w;
        } v;
    } pos;
    u8 padE0[0x24];
    void (*p104)(struct Slot9392 *);
    u8 pad108[0x18];
    int w120;
    u8 pad124[0xC];
} Slot9392;

typedef struct {
    u8 pad000[0x80];
    float f80;
    int w84;
    u8 pad088[0x138];
    u8 sub1C0[0x10];
    u8 sub1D0[0x10];
    u8 sub1E0[0x40];
    u8 sub220[0x10];
    u8 sub230[0x10];
    u8 sub240[0x10];
    u8 sub250[0x20];
} SubD590_9392;

typedef struct {
    Slot9392 slots[11];
    int wD10;
    float fD14;
    int wD18;
    int wD1C;
    u_long128 qD20;
    u8 subD30[0xC600];
    ColorTrack subD330;
    u8 padD3D0[0xD8];
    ParticleShake subD4A8;
    u8 padD4D8[0x38];
    u8 subD510[0x40];
    u8 subD550[0x40];
    SubD590_9392 subD590;
    float fD800;
    int wD804;
    int wD808;
    int wD80C;
} Obj9392;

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
extern Obj9392 *g_scene_work;
extern u8 *g_caster_mdc;
extern struct Oef2Hdr g_effect_oef2_data;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_init(void *);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void effect_set_party_visible(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_light_mgr_restore(void *);
struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_light_mgr_set_color(void *, int, void *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_gs_set_overlay_blend_state(void);
extern void effect_target_get_root_mtx(int, void *);
extern void mesh_draw_animated_uv(struct Chr *, void *, void *, void *, unsigned long, float, int, float);
extern void effect_gs_restore_test_zbuf(void);
extern void triangle_particles_gs_setup(void);
extern int triangle_particles_update_draw(void *, void *, void *, int);
extern void triangle_particles_gs_restore(void);
extern void triangle_particles_init_from_mesh(void *, void *);
extern void pppFpIDdispOff(int);
extern void effect_color_flash_start(void *, int);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_light_mgr_set_dir(void *, int, void *, int);
extern void effect_target_set_effect_level(int, int);

void metamorphosis1_script_task(P8Task *a0);
void metamorphosis1_particles_task(P8Task *);
void metamorphosis1_work_init(void);
void metamorphosis1_cleanup(void);
void metamorphosis1_build_mdc(void);
void metamorphosis1_uv_shell_task(P8Task *a0);
void metamorphosis1_shatter_draw_task(P8Task *a0);
void metamorphosis1_snap_bone_pos_cb(Slot9392 *a0);

int metamorphosis1_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = base + 0x140000;
    g_scene_work = (Obj9392 *)(base + 0x190000);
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

    effect_light_mgr_init(&g_scene_work->subD590);

    task = effect_task_alloc(metamorphosis1_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void metamorphosis1_script_task(P8Task *a0)
{
    Obj9392 *s1 = g_scene_work;
    int s0 = effect_script_run(&g_scene_script);
    int v1 = effect_motion_seq_update(&g_caster_motion_seq);

    if (s0 == 1 && v1 == 1) {
        s1->wD80C = 1;
        metamorphosis1_cleanup();
        effect_task_free(a0);
    }
}

void metamorphosis1_particles_task(P8Task *task)
{
    Obj9392 *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->wD80C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void metamorphosis1_work_init(void)
{
    Obj9392 *s0 = g_scene_work;

    effect_set_party_visible(0);
    s0->wD10 = 0;
    s0->fD14 = effect_target_get_yaw(-1);
    s0->wD18 = 0;
    s0->wD1C = 0;
    effect_target_get_pos(-1, &s0->qD20, 3);
    s0->wD80C = 0;
    g_caster_motion_seq_done = 1;
}

void metamorphosis1_cleanup(void)
{
    effect_light_mgr_restore(&g_scene_work->subD590);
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
    Obj9392 *s0 = g_scene_work;

    particle_mgr_start(&g_particle_mgr, &s0->slots[0], 0, 0, 0, 0, 0.12f);
    P8CopyTaskVector(&s0->slots[0].pos, &s0->qD20);
    s0->slots[0].pos.v.y -= 1.5f;
    s0->slots[0].fC4 = s0->fD14;
    zero = 0.0f;
    v3[2] = zero;
    v3[1] = zero;
    v3[0] = zero;
    effect_light_mgr_set_color(&s0->subD590, 3, v3, 30);
    effect_screen_fade_gray_start(s0->subD510, 30, 0, 1.0f, 0.5f);
}

void metamorphosis1_quake_start(void)
{
    Obj9392 *s1 = g_scene_work;
    Slot9392 *s2 = &s1->slots[2];
    ParticleShake *s0;
    float tmp;

    particle_mgr_start(&g_particle_mgr, s2, 2, 0, 0, 0, 0.24f);
    P8CopyTaskVector(&s2->pos, &s1->qD20);
    tmp = s2->pos.v.y - 0.2f;
    s2->fC4 = s1->fD14;
    s2->pos.v.y = tmp;
    s0 = &s1->subD4A8;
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

void metamorphosis1_uv_shell_task(P8Task *a0)
{
    float mat1[4][4];
    float mat2[4][4];
    Obj9392 *s3 = g_scene_work;
    int s4;
    struct Chr *s2;
    unsigned long s1;

    if (s3->wD808 <= 0) {
        effect_task_free(a0);
        return;
    }

    s3->wD808--;
    s4 = (s3->wD808 * 80) / s3->wD804;
    s3->fD800 -= 0.015f;
    if (s3->fD800 < 0.0f) {
        s3->fD800 += 1.0f;
    }

    effect_gs_set_overlay_blend_state();
    s2 = effect_target_get_handle(-1);
    s1 = ((Oef2Texture *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 6))->header.tex0;
    sceVu0UnitMatrix(mat2);
    effect_target_get_root_mtx(-1, mat1);
    mesh_draw_animated_uv(s2, g_caster_mdc, mat1, mat2, s1, 0.0f, s4, s3->fD800);
    effect_gs_restore_test_zbuf();
}

void metamorphosis1_shatter_draw_task(P8Task *a0)
{
    float mat[4][4];
    Obj9392 *s0 = g_scene_work;
    void *p;
    int r;

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.025f;
    mat[1][1] = 0.025f;
    mat[0][0] = 0.025f;
    P8CopyTaskVector(mat[3], &s0->qD20);
    mat[3][1] -= 1.5f;
    triangle_particles_gs_setup();
    p = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0);
    r = triangle_particles_update_draw(p, s0->subD30, mat, 0x80);
    triangle_particles_gs_restore();
    if (r == 0) {
        effect_task_free(a0);
    }
}

void metamorphosis1_shatter_init(void)
{
    Obj9392 *s0 = g_scene_work;

    triangle_particles_init_from_mesh(op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0), s0->subD30);
}

void metamorphosis1_flash_shatter_start(void)
{
    Obj9392 *s0 = g_scene_work;
    ColorTrack *v0;

    pppFpIDdispOff(0x5A);
    v0 = &s0->subD330;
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
    s0->fD800 = 0.0f;
    s0->wD808 = 250;
    s0->wD804 = 250;
    effect_task_enqueue(effect_task_alloc(metamorphosis1_uv_shell_task));
    effect_task_enqueue(effect_task_alloc(metamorphosis1_shatter_draw_task));
}

void metamorphosis1_snap_bone_pos_cb(Slot9392 *a0)
{
    effect_target_get_bone_pos(-1, a0->w120, 0, &a0->pos);
    a0->p104 = 0;
}

void metamorphosis1_bone_sparks_start(void)
{
    float v3[4];
    float v2[2];
    Obj9392 *s2 = g_scene_work;
    Slot9392 *slot = &s2->slots[6];
    SubD590_9392 *s0;
    int i;

    for (i = 0; i < 5; i++, slot++) {
        particle_mgr_start(&g_particle_mgr, slot, 4, g_spark_start_frames[i] - 45, 0, 0, 0.12f);
        slot->p104 = metamorphosis1_snap_bone_pos_cb;
        slot->w120 = g_spark_bone_ids[i];
        slot->fC4 = s2->fD14;
    }

    s0 = &s2->subD590;
    s0->f80 = 2.79252696f;
    s0->w84 = 0;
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
    Obj9392 *s2 = g_scene_work;
    Slot9392 *s1 = &s2->slots[3];
    SubD590_9392 *s0;
    float tmp;

    particle_mgr_start(&g_particle_mgr, s1, 3, 0, 0, 0, 0.28f);
    P8CopyTaskVector(&s1->pos, &s2->qD20);
    tmp = s1->pos.v.y - 1.0f;
    s1->fC4 = s2->fD14;
    s1->pos.v.y = tmp;

    s0 = &s2->subD590;
    effect_light_mgr_set_dir(s0, 0, s0->sub1C0, 80);
    effect_light_mgr_set_dir(s0, 1, s0->sub1D0, 80);
    effect_light_mgr_set_dir(s0, 2, s0->sub1E0, 80);
    effect_light_mgr_set_color(s0, 0, s0->sub220, 80);
    effect_light_mgr_set_color(s0, 1, s0->sub230, 80);
    effect_light_mgr_set_color(s0, 2, s0->sub240, 80);
    effect_light_mgr_set_color(s0, 3, s0->sub250, 80);
    effect_screen_fade_gray_start(s2->subD550, 80, 0, 0.5f, 1.0f);
    effect_target_set_effect_level(-1, 2);
}
