#include "vu0.h"
#include "effect_script.h"
#include "p8_types.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B01D50..0x01B02324)
 * .text: 7 functions (1,492 bytes)
 */
#include "model_trail.h"

#include "ovl_resident.h"

extern FadeScene *g_scene_work;
extern u8 g_particle_mgr[];
extern int g_wing_trail_bone_ids[];

void effect_target_get_bone_pos(int idx, int bone, int offset, void *out);
void model_trail_draw(void *trail, void *basis, void *curPos);
void op_et_tex_load_triger(int on);
int MsPauseChrEffectAll(int on);
void op_et_notice3_origin_off(void);
void effect_color_flash_start(void *flash, int duration);
void **particle_mgr_get_shape_anim(void *mgr, int index);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void bahamut_summon_back_color_lerp_start(void *color, int frames);
void bahamut_summon_draw_fading_model(void);
void particle_mgr_free(void *mgr, void *particle);
void particle_mgr_start(void *mgr, void *particle, int index, int delay, int trigger, void *onFrame, float scale);
void effect_target_make_scale_rot_mtx(int idx, void *dst, void *angles);

void bahamut_summon_wing_trails_task(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    FadeScene *scene = g_scene_work;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(basis);
    trail = scene->set.trails;
    basis[0][0] = basis[1][1] = basis[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, g_wing_trail_bone_ids[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, basis, pos);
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
    FadeScene *scene;
    ColorTrack *flash;
    void *shape;
    ModelTrail *trail;
    int i;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    scene = g_scene_work;
    flash = &scene->flashes[0];
    flash->start[3] = 0x80;
    flash->start[0] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[2] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[2] = 0xFF;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    shape = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, shape);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    if (scene->set.updateTask == 0) {
        P8Task *task = effect_task_alloc(bahamut_summon_wing_trails_task);
        effect_task_enqueue(task);
        scene->set.updateTask = task;
    }
}

void bahamut_summon_set_back_color_from_script(EffectScript *script)
{
    int color[4];

    color[0] = script->reg[0].number;
    color[1] = script->reg[1].number;
    color[2] = script->reg[2].number;
    color[3] = 0x80;
    bahamut_summon_back_color_lerp_start(color, script->reg[3].number);
}

void bahamut_summon_fade_wing_trails(void)
{
    g_scene_work->set.enabled = 0;
}

void bahamut_summon_fading_model_task(P8Task *task)
{
    FadeScene *scene = g_scene_work;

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
