#include "vu0.h"
#include "shape_draw.h"
#include "transform_point.h"

typedef struct {
    float end[4], start[4];
    void *shape;
    int count, frame, duration;
    u32 color;
    float scale;
    u8 pad38[8];
} Trail;

extern Trail D_01B10B90[512];
extern float D_006A3970[4][4], D_006A3A70[4][4];
extern void *func_002CD590(void *, ShapeDraw *);
extern void func_002DD128(void *);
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
    Trail *trail = D_01B10B90;
    int i = 512;
    /* DEBT(REG): Keep the projected matrix address in s7 across trail draw calls. */
    register float (*out)[4] __asm__("$23") = projected;
    draw.flags = 4;
    draw.matrix = out;
    draw.matrix1C = depth;
    draw.flags08 = 0;
    draw.flags18 = 0;
    func_002DD128(model);
    MMI_SQ_ZERO(0, depth);
    MMI_SQ_ZERO(16, depth);
    MMI_SQ_ZERO(32, depth);
    MMI_SQ_ZERO(48, depth);
    for (; i != 0; trail++, i--) {
        if (trail->shape) {
            int n;
            float step, t;
            /* DEBT(REG): Keep count in $f1 for the assignment to n. */
            register float count __asm__("$f1");
            /* DEBT(REG): Keep at in $f2 for the assignment from (float)trail->frame. */
            register float at __asm__("$f2");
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
                TRANSFORM_POINT(model[3], D_006A3970, point);
                VU0_ABM_MUL_MATRIX(out, D_006A3A70, model);
                depth[3][2] = projected[3][2] + 10000000.0f;
                depth[3][3] = projected[3][3];
                func_002CD590(trail->shape, &draw);
                t += step;
                if (func_002EC198(t, 1.0) > 0) t -= 1.0;
            }
        }
    }
}
