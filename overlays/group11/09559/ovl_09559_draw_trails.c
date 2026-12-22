#include "vu0.h"
#include "shape_draw.h"
#include "transform_point.h"

#include "ovl_resident.h"
typedef struct {
    float end[4], start[4];
    void *shape;
    int count, frame, duration;
    u32 color;
    float scale;
    u8 pad38[8];
} Trail_09559;

extern Trail_09559 D_01B10B90[512];
extern float g_pppCameraMatrix[4][4], g_pppScreenMatrix[4][4];
extern int func_002EC198(double, double);

/* Interpolate the xyz coordinates of two trail endpoints. */
#define LERP_POINT(dst, start, end, t) \
    __asm__ volatile ("lqc2 $vf9, 0(%1)\n\tlqc2 $vf10, 0(%2)\n\t" \
        "qmtc2 %3, $vf11\n\tvsub.xyz $vf10, $vf10, $vf9\n\t" \
        "vmulx.xyz $vf10, $vf10, $vf11x\n\tvadd.xyz $vf10, $vf10, $vf9\n\t" \
        "sqc2 $vf10, 0(%0)" : : "r"(dst), "r"(start), "r"(end), "r"(t) : "memory")

void func_01B05C68(void)
{
    ShapeDraw draw;
    float model[4][4], projected[4][4], depth[4][4], point[4];
    Trail_09559 *trail = D_01B10B90;
    int i = 512;
    draw.flags = 4;
    draw.matrix = projected;
    draw.matrix1C = depth;
    draw.flags08 = 0;
    draw.flags18 = 0;
    sceVu0UnitMatrix(model);
    MMI_ZERO_MAT4(depth);
    for (; i != 0; trail++, i--) {
        if (trail->shape) {
            int n;
            float step, t;
            float count;
            float at;
            float duration;
            n = trail->count;
            draw.color = trail->color;
            count = (float)n;
            at = (float)trail->frame;
            duration = (float)trail->duration;
            step = 1.0f / count;
            t = at / duration;
            while (n--) {
                LERP_POINT(point, trail->start, trail->end, t);
                point[3] = 1.0f;
                model[0][0] = model[1][1] = model[2][2] = trail->scale;
                TRANSFORM_POINT(model[3], g_pppCameraMatrix, point);
                VU0_ABM_MUL_MATRIX(projected, g_pppScreenMatrix, model);
                depth[3][2] = projected[3][2] + 10000000.0f;
                depth[3][3] = projected[3][3];
                op_shape_draw(trail->shape, &draw);
                t += step;
                if (func_002EC198(t, 1.0) > 0) t -= 1.0;
            }
        }
    }
}
