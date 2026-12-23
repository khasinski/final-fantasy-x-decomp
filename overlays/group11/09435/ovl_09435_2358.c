#include "p8_motion.h"
#include "p8_types.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    P8PObj parts[6];
    float v720[4];
    float v730[4];
    u8 pad740[0x60];
    float v7A0[4];
    float v7B0[4];
    float v7C0[4];
    u8 sub7D0[6][0x40];
    u8 pad950[0x04];
    int f954;
    int f958;
    u8 pad95C[0x04];
    int f960;
    int f964;
    u8 pad968[0x1C];
    u8 b984[16];
} Sub2358;

extern u8 D_01B00610[];
extern const P8MotCmd D_01B00660[];
extern const P8MotCmd D_01B00678[];
extern const P8MotCmd D_01B00690[];
extern const P8MotCmd D_01B006A8[];
extern u8 particle_apply_damage[];
extern u8 D_01B09180[];
extern P8Motion D_01B09228;

extern void slice_dice_compute_dash_path(Sub2358 *);
extern int effect_target_get_chr_id(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);

void slice_dice_strike_start(Sub2358 *s)
{
    int flag = s->f954;
    float ang;
    const P8MotCmd *tbl;
    float scale;
    int idx;
    P8PObj *p;
    u8 *sub;

    slice_dice_compute_dash_path(s);
    ang = angle_unwrap_signed(s->v720[1], s->v730[1]);
    if (flag == 0) {
        if (s->v720[1] <= ang) {
            tbl = D_01B00660;
        } else {
            tbl = D_01B00690;
        }
    } else {
        if (s->v720[1] <= ang) {
            tbl = D_01B00678;
        } else {
            tbl = D_01B006A8;
        }
    }
    effect_motion_seq_init(-1, &D_01B09228, tbl);

    scale = (op_random(0.2f) + 1.0f) * 0.35f;
    idx = s->f958 - 1;
    p = &s->parts[idx];
    particle_mgr_start(D_01B09180, p, 1, 3, 0, particle_apply_damage, scale);
    effect_target_get_pos(s->b984[idx], p->trans.f, 4);
    p->rot.v.y = s->v720[1];
    p->param.chr = effect_target_get_chr_id(s->b984[idx]);
    sub = s->sub7D0[idx];
    effect_sound_seq_init(sub, D_01B0ED00, D_01B00610);
    p->attachment = sub;
    effect_vibrate_stream_play(D_01B0ED00, 1, 0);
    effect_target_get_pos(-1, s->v7B0, 0);
    copy_vec4_a3(s->v7C0, s->v7A0);
    s->f964 = 0x24;
    s->f960 = 0x24;
}
