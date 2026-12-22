#include "scene.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void reels_attack_ball_flight_task_underwater(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);

extern void vec3_add_rotated_offset(float *dst, float *a1, float *a2);

void reels_attack_throw_step_selected(EffectScript *a0)
{
    float v00[4];
    float v10[4];
    float v20[4];
    Scene9688 *g = D_01B0DCA8;
    BurstGroup *subC = &g->subC;
    SceneMotion *ent;
    s32 target;
    s32 frames;
    P8Task *t;

    if (subC->delay > 0) {
        subC->delay--;
        return;
    }

    if (subC->mode == 0) {
        COPY_VEC(v00, g->origin);
    } else {
        effect_caster_weapon_get_pos(v00);
    }

    ent = &subC->entries[subC->next];
    v10[0] = 0.0f;
    v10[1] = g->heading;
    v10[2] = 0.0f;
    v10[3] = 0.0f;
    v20[0] = 0.0f;
    v20[1] = 0.0f;
    v20[2] = 0.0f;
    v20[3] = 1.0f;
    if (subC->mode == 0) {
        v20[0] = op_random(5.0f);
        v20[1] = op_random(2.0f) + -16.0f;
        vec3_add_rotated_offset(v10, v00, v20);
    }

    COPY_VEC(ent->start, v00);
    target = g->cur_slot->targets[subC->next];
    effect_target_get_pos(target, ent->end, 4);
    if (subC->mode == 0) {
        ent->end[0] += op_random(4.0f);
        ent->end[1] += op_random(4.0f);
        ent->end[2] += op_random(4.0f);
    }

    vec3_dir_to_pitch_yaw(ent->rotation, ent->start, ent->end);
    frames = (s32)(vec3_distance(ent->start, ent->end) / 10.0f) + 1;
    ent->remaining = frames;
    if (frames < 0) {
        ent->remaining = 1;
    }
    ent->duration = ent->remaining;
    ent->target = target;
    t = effect_task_alloc(reels_attack_ball_flight_task_underwater);
    t->arg.work = ent;
    effect_task_enqueue(t);

    subC->delay = (MsRnd() % 8) + 4;
    subC->next++;
    if (subC->next >= subC->count) {
        P8PObj *it = &g->items[15];
        it->on_tick = particle_fade_out_60f_tick;
        it->param.countdown = 0x3C;
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_attack_wait_done(EffectScript *a0)
{
    BurstGroup *subC = &D_01B0DCA8->subC;
    if (subC->count == subC->completed) {
        subC->done = 1;
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}
