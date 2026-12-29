#include "shared/motion/motion_sequence.h"
/* EE Battle-Effect Overlay: group 0x11, file 09438 (0x01B01648..0x01B01D98)
 * .text: 9 functions (1,872 bytes)
 */
#include "shared/script/effect_script.h"
#include "common.h"
#include "families/bushido/overdrive_blade_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"

#include "shared/battle/resident_api.h"
#include "families/bushido/blade_packet_globals.h"
#include "vu0.h"
extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern int g_caster_motion_seq_done;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern u8 g_skid_sound_cmds[];

void shape_draw_work_reset(void);
int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
int particle_mgr_update(P8PppMgr *mgr, void *packet);
void effect_target_get_pos(int actor_idx, void *pos, int mode);
float effect_target_get_yaw(int idx);
float effect_target_get_width(int idx);
void vec3_add_rotated_offset(void *rot, void *pos, void *ofs);
void effect_overdrive_slot_reset(void);
void *effect_target_get_handle(int idx);
void effect_target_set_pos(int idx, void *pos);
float vec3_distance_xz(void *a, void *b);
void effect_sound_follower_start(SceneEffect *, void *, void *, int);
ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *mgr, int idx);
AnimatedParticleSlot *animated_particle_pool_alloc(void);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
float curve_blend_5pt(float a, float b, float c, float d, float e, float t);

void effect_clear_pause(void);

void shooting_star_script_task(P8Task *task)
{
    SceneWork_09438 *w = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    if (Sg_GetPause() == 0) {
        int motionDone = effect_motion_seq_update(&g_caster_motion_seq);
        if (r != 0 && motionDone != 0) {
            w->ready = 1;
            effect_clear_pause();
            effect_task_free(task);
        }
    }
}

void shooting_star_particle_task(P8Task *task)
{
    SceneWork_09438 *w = g_scene_work;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        r = 0;
    }
    if (r == 1 && w->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void shooting_star_init_state(void)
{
    float rot[4];
    float ofs[4];
    SceneWork_09438 *w = g_scene_work;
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
    g_caster_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}

void effect_clear_pause(void)
{
    Sg_SetPause(0);
}

void shooting_star_afterimage_start(void)
{
    SceneWork_09438 *w = g_scene_work;

    w->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void shooting_star_afterimage_fade(void)
{
    SceneWork_09438 *w = g_scene_work;

    op_et_weapon_afterimage_fade(w->characterKey);
    w->characterKey = -1;
}

void shooting_star_dash_step(EffectScript *command)
{
    float pos[4];
    float rot[4];
    float ofs[4];
    SceneWork_09438 *w = g_scene_work;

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
        effect_sound_follower_start(effect, &g_effect_oef2_data, g_skid_sound_cmds, 1);
        effect->target = -1;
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
    animation = *particle_mgr_get_shape_anim(&g_particle_mgr, 4);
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
    animation = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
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
    SceneWork_09438 *w = g_scene_work;
    float *endPos;
    float *startPos;
    float t;
    int i;

    if (w->moveFrames > 0) {
        w->moveFrames--;
    }
    t = (float)w->moveFrames / 21.0f;
    endPos = w->target;
    startPos = w->returnPoint;
    for (i = 0; i < 3; i++) {
        float d = endPos[i] - startPos[i];
        pos[i] = startPos[i] + curve_blend_5pt(d, d, d * 1.2f, d * 0.5f, 0.0f, t);
    }
    effect_target_set_pos(-1, pos);
    if (w->moveFrames < 0xF) {
        shooting_star_emit_skid_dust();
    }
    if (w->moveFrames <= 0) {
        command->state = EFFECT_SCRIPT_RUNNING;
    }
}
