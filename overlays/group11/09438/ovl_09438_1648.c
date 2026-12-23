#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09438 (0x01B01648..0x01B01D98)
 * .text: 9 functions (1,872 bytes)
 */
#include "effect_script.h"
#include "common.h"
#include "scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
extern void *D_01B00764;
extern int D_01B08F88;
extern int D_01B0904C;
extern EffectScript D_01B08FD8;
extern P8Motion D_01B09038;
extern u8 D_01B00428[];

void shape_draw_work_reset(void);
int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
int particle_mgr_update(P8PppMgr *a0, void *a1);
void effect_target_get_pos(int a0, void *a1, int a2);
float effect_target_get_yaw(int a0);
float effect_target_get_width(int a0);
void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
void effect_overdrive_slot_reset(void);
void *effect_target_get_handle(int a0);
void effect_target_set_pos(int a0, void *a1);
float vec3_distance_xz(void *a0, void *a1);
void effect_sound_follower_start(SceneEffect *a0, void *a1, void *a2, int a3);
ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *a0, int a1);
AnimatedParticleSlot *animated_particle_pool_alloc(void);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
float curve_blend_5pt(float f0, float f1, float f2, float f3, float f4, float f5);

void effect_clear_pause(void);

void shooting_star_script_task(P8Task *a0)
{
    SceneWork_09438 *w = D_01B09058;
    int r;

    shape_draw_work_reset();
    D_01B00764 = D_01B09060;
    r = effect_script_run(&D_01B08FD8);
    if (Sg_GetPause() == 0) {
        int r2 = effect_motion_seq_update(&D_01B09038);
        if (r != 0 && r2 != 0) {
            w->ready = 1;
            effect_clear_pause();
            effect_task_free(a0);
        }
    }
}

void shooting_star_particle_task(P8Task *task)
{
    SceneWork_09438 *w = D_01B09058;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&D_01B08F90, D_01B08FD4);
    } else {
        r = 0;
    }
    if (r == 1 && w->ready == 1) {
        MsEffectTerminate(D_01B08F88);
    }
}

void shooting_star_init_state(void)
{
    float rot[4];
    float ofs[4];
    SceneWork_09438 *w = D_01B09058;
    float *p;

    effect_target_get_pos(-1, w->origin, 0);
    p = w->target;
    w->yaw = effect_target_get_yaw(-1);
    effect_target_get_pos(0, p, 0);
    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = effect_target_get_width(0) + 10.0f;
    ofs[3] = 1.0f;
    vec3_add_rotated_offset(rot, p, ofs);
    w->ready = 0;
    w->characterKey = -1;
    D_01B0904C = 1;
    effect_overdrive_slot_reset();
}

void effect_clear_pause(void)
{
    Sg_SetPause(0);
}

void shooting_star_afterimage_start(void)
{
    SceneWork_09438 *w = D_01B09058;

    w->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void shooting_star_afterimage_fade(void)
{
    SceneWork_09438 *w = D_01B09058;

    op_et_weapon_afterimage_fade(w->characterKey);
    w->characterKey = -1;
}

void shooting_star_dash_step(EffectScript *command)
{
    float pos[4];
    float rot[4];
    float ofs[4];
    SceneWork_09438 *w = D_01B09058;

    effect_target_get_pos(-1, pos, 0);
    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -3.0f;
    ofs[3] = 1.0f;
    vec3_add_rotated_offset(rot, pos, ofs);
    effect_target_set_pos(-1, pos);
    if (vec3_distance_xz(pos, w->target) < 30.0f) {
        float *dst = w->returnPoint;
        SceneEffect *effect;
        MMI_COPY_VEC_A3(dst, pos);
        w->moveFrames = 0x15;
        effect = &w->effect;
        effect_sound_follower_start(effect, &D_01B0F660, D_01B00428, 1);
        effect->word54 = -1;
        command->state = EFFECT_SCRIPT_RUNNING;
    }
}

void shooting_star_emit_skid_dust(void)
{
    float pos[4];
    ShapeAnimation *animation;
    AnimatedParticleSlot *slot;
    int i;

    effect_target_get_pos(-1, pos, 3);
    pos[1] -= 2.0f;
    animation = *particle_mgr_get_shape_anim(&D_01B08F90, 4);
    for (i = 0; i < 2; i++) {
        slot = animated_particle_pool_alloc();
        if (slot == 0) {
            return;
        }
        shape_player_init(&slot->animation, animation);
        slot->pos[0] = pos[0] + op_random(5.0f);
        slot->pos[1] = pos[1];
        slot->pos[2] = pos[2] + op_random(5.0f);
        slot->pos[3] = 1.0f;
        slot->velocity[0] = op_random(0.25f);
        slot->velocity[1] = -op_random_p(0.25f);
        slot->velocity[2] = op_random(0.25f);
        slot->angle = op_random(3.1415927f);
        slot->acceleration[0] = 0.0f;
        slot->acceleration[1] = 0.01f;
        slot->acceleration[2] = 0.0f;
        slot->accelerationScale = 1.0f;
        slot->baseScale = (op_random(0.2f) + 1.0f) * 0.4f;
        slot->life = 0x20;
        slot->colorDuration = 0x10;
        slot->colorFrame = -0x10;
        slot->endColor.rgba[3] = 0;
    }
    animation = op_oef2_a_get(&D_01B0F660, 9, 0);
    slot = animated_particle_pool_alloc();
    if (slot != 0) {
        shape_player_init(&slot->animation, animation);
        slot->pos[0] = pos[0] + op_random(5.0f);
        slot->pos[1] = pos[1];
        slot->pos[2] = pos[2] + op_random(5.0f);
        slot->pos[3] = 1.0f;
        slot->velocity[0] = op_random(1.0f);
        slot->velocity[1] = -(op_random_p(0.5f) + 1.0f);
        slot->velocity[2] = op_random(1.0f);
        slot->angle = op_random(3.1415927f);
        slot->acceleration[0] = 0.0f;
        slot->acceleration[1] = 0.1f;
        slot->acceleration[2] = 0.0f;
        slot->accelerationScale = 1.0f;
        slot->baseScale = (op_random_p(0.2f) + 1.0f) * 0.012f;
        slot->life = 0x14;
        slot->colorDuration = 0x14;
        slot->endColor.rgba[3] = 0;
    }
}

void shooting_star_skid_step(EffectScript *command)
{
    float pos[4];
    SceneWork_09438 *w = D_01B09058;
    float *p1;
    float *p0;
    float t;
    int i;

    if (w->moveFrames > 0) {
        w->moveFrames--;
    }
    t = (float)w->moveFrames / 21.0f;
    p1 = w->target;
    p0 = w->returnPoint;
    for (i = 0; i < 3; i++) {
        float d = p1[i] - p0[i];
        pos[i] = p0[i] + curve_blend_5pt(d, d, d * 1.2f, d * 0.5f, 0.0f, t);
    }
    effect_target_set_pos(-1, pos);
    if (w->moveFrames < 0xF) {
        shooting_star_emit_skid_dust();
    }
    if (w->moveFrames <= 0) {
        command->state = EFFECT_SCRIPT_RUNNING;
    }
}
