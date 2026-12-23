#include "p8_motion.h"
#include "common.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x720];
    float v720[4];
    float v730[4];
    u8 pad740[0x60];
    float v7A0[4];
    float v7B0[4];
    float v7C0[4];
    u8 pad7D0[0x190];
    int f960;
    int f964;
} Sub2500;

extern const P8MotCmd D_01B006C0[];
extern const P8MotCmd D_01B006D0[];
extern P8Motion D_01B09228;

extern void slice_dice_compute_dash_path(Sub2500 *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern float angle_unwrap_signed(float, float);

void slice_dice_return_start(Sub2500 *s)
{
    float ang;
    const P8MotCmd *tbl;

    slice_dice_compute_dash_path(s);
    ang = angle_unwrap_signed(s->v720[1], s->v730[1]);
    if (s->v720[1] <= ang) {
        tbl = D_01B006C0;
    } else {
        tbl = D_01B006D0;
    }
    effect_motion_seq_init(-1, &D_01B09228, tbl);
    effect_target_get_pos(-1, s->v7B0, 0);
    copy_vec4_a3(s->v7C0, s->v7A0);
    s->f964 = 0x1A;
    s->f960 = 0x1A;
}
