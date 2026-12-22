#include "p8_motion.h"
#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}


static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern u8 D_01B17B30[];
extern u8 D_01BFC030[];
extern s32 D_01B00DB0[];
extern float D_01B00DC8[];
extern P8Motion D_01B0DC88;
extern const P8MotCmd D_01B00FB8[];

void effect_caster_weapon_get_pos(void *a0);
void effect_target_get_pos(u32 a0, void *a1, s32 a2);
void vec3_dir_to_pitch_yaw(void *a0, void *a1, void *a2);
float vec3_distance(void *a0, void *a1);
void reels_status_ball_aura_start(void *a0, s32 a1);
void reels_status_ball_flight_task_underwater(P8Task *);
void effect_caster_weapon_hide(void);
void *effect_caster_weapon_get_handle(void);
s32 effect_target_get_chr_id(s32 a0);
s32 MsGetSaveChrWeaponModel(s32 a0);
void particle_apply_damage(P8PObj *);
void effect_vibrate_stream_play(void *a0, s32 a1, s32 a2);
void effect_se_3d_play(void *a0, s32 a1, void *a2, s32 a3);
void blitz_weapon_draw_mdc_underwater(void *a0, void *a1, s32 a2);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_caster_weapon_show(void);
float bezier_eval_quad(float f0, float f1, float f2, float f3);
void effect_target_get_opt_pos(s32 a0, s32 a1, void *a2);
void effect_color_flash_start(ColorTrack *a0, s32 a1);
void vec3_add_rotated_offset(void *a0, void *a1, void *a2);

void reels_attack_ball_drift_task_underwater(P8Task *task);
void reels_attack_ball_return_task_underwater(P8Task *task);

void reels_status_throw_selected_targets(void)
{
    float v0[4];
    Scene9688 *base = D_01B0DCA8;
    DirectGroup *group = &base->subB;
    SceneMotion *sub = group->entries;
    s32 cnt;
    s32 i;

    cnt = base->cur_slot->count;
    effect_caster_weapon_get_pos(v0);
    for (i = 0; i < cnt; i++, sub++) {
        u8 id = base->cur_slot->targets[i];
        copy_vec(sub->start, v0);
        effect_target_get_pos(id, sub->end, 4);
        vec3_dir_to_pitch_yaw(sub->rotation, sub->start, sub->end);
        sub->remaining = (s32)(vec3_distance(sub->start, sub->end) * 0.125f);
        if (sub->remaining < 0) {
            sub->remaining = 1;
        }
        sub->duration = sub->remaining;
        reels_status_ball_aura_start(sub, group->mode);
        copy_vec(&sub->object.rot.q, sub->rotation);
        sub->index = i;
        sub->target = id;
        {
            P8Task *t = effect_task_alloc(reels_status_ball_flight_task_underwater);
            t->arg.work = sub;
            effect_task_enqueue(t);
        }
    }
    group->count = cnt;
    group->completed = 0;
    particle_mgr_free(&D_01B0DBE0, group->source);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_status_wait_done(EffectScript *task)
{
    DirectGroup *group = &D_01B0DCA8->subB;

    if (group->count == group->completed) {
        group->done = 1;
        task->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_attack_aura_start(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PObj *w = &base->items[15];

    particle_mgr_start(&D_01B0DBE0, w, 15, 0, 0, 0, 0.5f);
    {
        u8 *hi;
        copy_vec(&w->trans.q, base->origin);
        hi = (u8 *)base + 0x8000;
        *(s32 *)(hi + (((u8 *)&base->subC.mode - (u8 *)base) - 0x8000)) = 0;
        w->rot.v.y = *(float *)(hi + (((u8 *)&base->heading - (u8 *)base) - 0x8000));
    }
}

void reels_attack_hit_start_with_se(SceneMotion *sub, float *ang)
{
    P8PObj *w = &sub->impact;
    s32 idx;
    s32 id;

    idx = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 16425;
    particle_mgr_start(&D_01B0DBE0, w, D_01B00DB0[idx], 0, 0, particle_apply_damage, D_01B00DC8[idx]);
    copy_vec(&w->trans.q, sub->end);
    *w->rot.f = ang[0];
    *(w->rot.f + 1) = ang[1];
    {
        s32 p120 = effect_target_get_chr_id(sub->target);
        Scene9688 *base;
        s32 flag;
        /* DEBT(ORDER): Form the vector pointer separately from the v1 temporary. */
        w->param.chr = p120;
        base = D_01B0DCA8;
        /* DEBT(ORDER): Adjust the work base before accessing the next field. */
        flag = base->subC.mode;
        if (flag == 0) {
            id = 13;
            effect_vibrate_stream_play(D_01B17B30, 1, 0);
        } else {
            id = 11;
            effect_vibrate_stream_play(D_01B17B30, 1, 1);
        }
    }
    effect_se_3d_play(D_01BFC030, id, &w->trans.q, 256);
}

void reels_attack_ball_drift_task_underwater(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float a;
    s32 alpha;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    {
        float *pos = sub->start;
        float *vel;
        copy_vec(tmp, pos);
        vel = sub->velocity;
        sub->velocity[1] += 0.05f;
        VU0_ADD_XYZ_INPLACE(pos, vel);
    }

    wrap_angle(&sub->rotation[0], sub->spin[0]);
    wrap_angle(&sub->rotation[1], sub->spin[2]);

    alpha = 128;
    if (sub->remaining < 20) {
        alpha = (sub->remaining * 128) / 20;
    }
    blitz_weapon_draw_mdc_underwater(sub->rotation, sub->start, alpha);
    if (sub->remaining <= 0) {
        group->completed += 1;
        effect_task_free(task);
    }
}

void reels_attack_ball_return_task_underwater(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float t;
    float omt;
    s32 i;

    if (sub->remaining > 0) {
        sub->remaining--;
        if (sub->remaining == 8) {
            effect_motion_seq_init(-1, &D_01B0DC88, D_01B00FB8);
            group->delay = 39;
        }
        if (sub->remaining == 0) {
            effect_caster_weapon_show();
        }
    }

    t = (float)sub->remaining / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->start[i] * omt + sub->end[i] * t;
    }
    tmp[1] = bezier_eval_quad(sub->start[1], sub->start[1] - 15.0f, sub->end[1], t);
    tmp[3] = 1.0f;

    if (sub->remaining <= 0) {
        group->delay -= 1;
        effect_target_get_opt_pos(-1, 5, tmp);
    }
    if (sub->remaining > 0) {
        blitz_weapon_draw_mdc_underwater(sub->rotation, tmp, 128);
    }
    if (sub->remaining <= 0 && group->delay <= 0) {
        group->completed += 1;
        effect_task_free(task);
    }
}

void reels_attack_ball_flight_task_underwater(P8Task *task)
{
    float tmp[4];
    float v1[4];
    float v2[4];
    SceneMotion *sub = task->arg.work;
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;
    s32 rem;
    float t;
    float omt;
    s32 i;

    rem = sub->remaining;
    if (rem > 0) {
        rem--;
        sub->remaining = rem;
    }

    t = (float)rem / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->end[i] * omt + sub->start[i] * t;
    }
    tmp[3] = 1.0f;
    blitz_weapon_draw_mdc_underwater(sub->rotation, tmp, 128);

    if (sub->remaining <= 0) {
        reels_attack_hit_start_with_se(sub, sub->rotation);
        if (group->mode == 1) {
            ColorTrack *p = &base->flash;
            s32 next_t;
            p->blend = 72;
            p->start[3] = 128;
            p->start[2] = 128;
            p->start[1] = 128;
            p->start[0] = 128;
            p->end[0] = 128;
            p->end[1] = 128;
            p->end[2] = 128;
            p->end[3] = 0;
            p->delay = 0;
            p->fix = 0;
            effect_color_flash_start(p, 20);
            next_t = sub->duration + 8;
            sub->duration = next_t;
            sub->remaining = next_t;
            effect_target_get_opt_pos(-1, 11, sub->start);
            task->top->fn = reels_attack_ball_return_task_underwater;
        } else {
            float *v2a0;
            float *v2b0;
            MMI_COPY_VEC_A3(sub->start, tmp);
            v2a0 = sub->velocity;
            v2[0] = 0.0f;
            v2[1] = 0.0f;
            v2[2] = 0.0f;
            v2[3] = 1.0f;
            MMI_COPY_VEC_A3(v2a0, v2);
            tmp[0] = op_random(0.5f);
            tmp[1] = -(op_random(0.5f) + 1.0f);
            t = op_random(0.05f) + 0.05f;
            if (t < 0.025f && t > -0.025f) {
                t = 0.05f;
            }
            {
                float c10 = 10.0f;
                float *p0;
                float *p1;
                float *p2;
                float one;
                float prod;
                p0 = sub->rotation;
                one = 1.0f;
                p1 = v2a0;
                prod = t * c10;
                p2 = tmp;
                /* DEBT(ORDER): Finish the product and third argument before the vector stores. */
                tmp[3] = one;
                /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                tmp[2] = -prod;
                vec3_add_rotated_offset(p0, p1, p2);
                vec3_dir_to_pitch_yaw(v1, v2, tmp);
                {
                    float nz = -0.7f;
                    v2b0 = sub->v2B0;
                    /* DEBT(ORDER): Prepare the second output vector before the component stores. */
                    tmp[3] = one;
                    /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                    tmp[2] = nz;
                    tmp[0] = 0.0f;
                    tmp[1] = 0.0f;
                }
            }
            MMI_COPY_VEC_A3(v2b0, v2);
            vec3_add_rotated_offset(v1, v2b0, tmp);
            MMI_COPY_VEC_A3(sub->end, v2a0);
            {
                float len;
                __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                                 "vmul.xyz $vf1, $vf1, $vf1\n"
                                 "vaddy.x  $vf1x, $vf1x, $vf1y\n"
                                 "vaddz.x  $vf1x, $vf1x, $vf1z\n"
                                 "vsqrt    Q, $vf1x\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf1x, $vf0x, Q\n"
                                 "qmfc2    $7, $vf1\n"
                                 "mtc1     $7, %0"
                                 : "=f"(len)
                                 : "r"(v2a0)
                                 : "$7", "memory");
                sub->end[3] = len;
            }
            sub->spin[0] = (op_random(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[1] = -(op_random_p(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[2] = 0.0f;
            sub->remaining = 40;
            task->top->fn = reels_attack_ball_drift_task_underwater;
        }
    }
}

void reels_attack_volley_init_selected(void)
{
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;

    if (group->mode == 1) {
        effect_caster_weapon_hide();
        group->delay = 0;
    } else {
        group->delay = 0;
    }
    {
        SceneSlot *slot = base->cur_slot;
        group->next = 0;
        group->count = slot->count;
    }
    group->completed = 0;
}
