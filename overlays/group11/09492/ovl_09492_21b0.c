#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

extern u8 g_data_540[];
extern const P8MotCmd g_data_5a0[];
extern const P8MotCmd g_data_5c0[];
extern const P8MotCmd g_data_5e0[];
extern const P8MotCmd g_data_600[];
extern void particle_apply_damage(P8PObj *);
extern P8PppMgr g_env_8fd0;
extern P8Motion g_state_9078;
extern u8 g_buf_ea20[];

extern void slice_dice_compute_dash_path(TargetMotion_09492 *);
extern int effect_target_get_chr_id(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);

static __inline__ void copy_vec4(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void slice_dice_strike_start(TargetMotion_09492 *s)
{
    int flag = s->side;
    float ang;
    const P8MotCmd *tbl;
    float scale;
    int idx;
    P8PObj *p;
    u8 *sub;

    slice_dice_compute_dash_path(s);
    ang = angle_unwrap_signed(s->initialRotation[1], s->targetRotation[1]);
    if (flag == 0) {
        if (s->initialRotation[1] <= ang) {
            tbl = g_data_5a0;
        } else {
            tbl = g_data_5e0;
        }
    } else {
        if (s->initialRotation[1] <= ang) {
            tbl = g_data_5c0;
        } else {
            tbl = g_data_600;
        }
    }
    effect_motion_seq_init(-1, &g_state_9078, tbl);

    scale = (op_random(0.2f) + 1.0f) * 0.35f;
    idx = s->next - 1;
    p = &s->parts[idx];
    particle_mgr_start(&g_env_8fd0, p, 0, 3, 0, particle_apply_damage, scale);
    effect_target_get_pos(s->targets[idx], p->trans.f, 4);
    p->rot.v.y = s->initialRotation[1];
    p->param.chr = effect_target_get_chr_id(s->targets[idx]);
    sub = s->attachments[idx];
    effect_sound_seq_init(sub, g_buf_ea20, g_data_540);
    p->attachment = sub;
    effect_vibrate_stream_play(g_buf_ea20, 1, 0);
    effect_target_get_pos(-1, s->start, 0);
    copy_vec4(s->end, s->pivot);
    s->duration = 0x24;
    s->remaining = 0x24;
}
