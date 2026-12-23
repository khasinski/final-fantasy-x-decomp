#include "scene.h"
#include "externs.h"
#include "vu0.h"

extern const P8MotCmd g_data_620[];
extern const P8MotCmd g_data_630[];
extern P8Motion g_state_9078;

extern void slice_dice_compute_dash_path(TargetMotion_09492 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

static __inline__ void copy_vec4(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void slice_dice_return_start(TargetMotion_09492 *s)
{
    float ang;
    const P8MotCmd *tbl;

    slice_dice_compute_dash_path(s);
    ang = angle_unwrap_signed(s->initialRotation[1], s->targetRotation[1]);
    if (s->initialRotation[1] <= ang) {
        tbl = g_data_620;
    } else {
        tbl = g_data_630;
    }
    effect_motion_seq_init(-1, &g_state_9078, tbl);
    effect_target_get_pos(-1, s->start, 0);
    copy_vec4(s->end, s->pivot);
    s->duration = 0x1A;
    s->remaining = 0x1A;
}
