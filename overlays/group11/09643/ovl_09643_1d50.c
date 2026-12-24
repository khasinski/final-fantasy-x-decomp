#include "vu0.h"
#include "p8_types.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B01D50..0x01B02324)
 * .text: 7 functions (1,492 bytes)
 */
#include "model_trail.h"

#include "ovl_resident.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];
extern int g_wing_trail_bone_ids[];

void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);
void model_trail_draw(void *a0, void *a1, void *a2);
void op_et_tex_load_triger(int a0);
int MsPauseChrEffectAll(int a0);
void op_et_notice3_origin_off(void);
void effect_color_flash_start(void *a0, int a1);
void **particle_mgr_get_shape_anim(void *a0, int a1);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void bahamut_summon_back_color_lerp_start(void *a0, int a1);
void bahamut_summon_draw_fading_model(void);
void particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);

void bahamut_summon_wing_trails_task(P8Task *task)
{
    float m[4][4];
    float pos[4];
    u8 *s3 = g_scene_work;
    FadeScene *scene = (FadeScene *)s3;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(m);
    trail = scene->set.trails;
    m[0][0] = m[1][1] = m[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, g_wing_trail_bone_ids[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, m, pos);
        trail++;
    }
}

void bahamut_summon_pause_chr_effects(void)
{
    op_et_tex_load_triger(0);
    MsPauseChrEffectAll(0);
    op_et_notice3_origin_off();
}

void bahamut_summon_short_intro_trails_start(void)
{
    u8 *s3;
    u8 *v0;
    void *s1;
    ModelTrail *trail;
    int i;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    s3 = g_scene_work;
    v0 = s3 + 0xB00;
    v0[0x83] = 0x80;
    v0[0x80] = 0xFF;
    v0[0x81] = 0xFF;
    v0[0x82] = 0xFF;
    v0[0x84] = 0xFF;
    v0[0x85] = 0xFF;
    v0[0x86] = 0xFF;
    v0[0x98] = 0x48;
    v0[0x87] = 0;
    *(int *)(v0 + 0x88) = 0;
    v0[0x99] = 0;
    effect_color_flash_start(v0, 0x14);
    s1 = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = ((FadeScene *)s3)->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, s1);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    ((FadeScene *)s3)->set.enabled = 1;
    if (((FadeScene *)s3)->set.updateTask == 0) {
        P8Task *t = effect_task_alloc(bahamut_summon_wing_trails_task);
        effect_task_enqueue(t);
        ((FadeScene *)s3)->set.updateTask = t;
    }
}

void bahamut_summon_set_back_color_from_script(u8 *a0)
{
    int c[4];

    c[0] = *(int *)(a0 + 0x2C);
    c[1] = *(int *)(a0 + 0x30);
    c[2] = *(int *)(a0 + 0x34);
    c[3] = 0x80;
    bahamut_summon_back_color_lerp_start(c, *(int *)(a0 + 0x38));
}

void bahamut_summon_fade_wing_trails(void)
{
    ((FadeScene *)g_scene_work)->set.enabled = 0;
}

void bahamut_summon_fading_model_task(P8Task *task)
{
    u8 *w = g_scene_work;
    FadeScene *scene = (FadeScene *)w;

    if (scene->set.fadeFrames > 0) {
        (scene->set.fadeFrames)--;
    }
    bahamut_summon_draw_fading_model();
}

#define SHARED_FN bahamut_summon_start_lit_descent
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_get_shape_anim
#define SHARED_S3 g_particle_mgr
#define SHARED_S4 model_trail_init
#define SHARED_S5 particle_mgr_free
#define SHARED_S6 particle_mgr_start
#define SHARED_S7 effect_target_make_scale_rot_mtx
#define SHARED_S8 effect_task_alloc
#define SHARED_S9 bahamut_summon_fading_model_task
#define SHARED_S10 effect_task_enqueue
#include "shared/func_01B02FA0_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
