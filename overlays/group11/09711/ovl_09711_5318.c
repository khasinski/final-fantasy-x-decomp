#include "common.h"
#include "ovl_resident.h"


typedef struct {
    u_long128 pts[4];
    float spline_table[16];
    void *tex;
    u8 count;
    u8 samples;
    u8 mode;
    u8 pad87;
    s16 frame;
    s16 duration;
    int color;
    int color_step;
    float scale;
    float scale_step;
    float scale_accel;
    float spacing;
} Obj5318;

void scene_curve_init(Obj5318 *curve, u_long128 *pts, int count, int duration, int mode, int rev,
                   u8 *tex, int color, float scale, float scale_step, float scale_accel, int color_step, int samples)
{
    int i;

    curve->tex = tex + *(s16 *)(tex + 0x10);
    curve->mode = mode;
    curve->duration = duration;
    curve->samples = samples;
    curve->scale = scale;
    curve->scale_step = scale_step;
    curve->scale_accel = scale_accel;
    curve->spacing = 0.005f;
    curve->color = color;
    curve->color_step = color_step;
    curve->count = count;
    curve->frame = 0;

    count--;
    i = count;
    do {
        if (rev == 0) {
            curve->pts[i] = pts[i];
        } else {
            curve->pts[i] = pts[count - i];
        }
        i--;
    } while (i != -1);

    op_spline_xyz_table(curve->spline_table, (float *)curve->pts, count + 1);
}
