/* Natural cubic splines through n points. The parameter t runs from 0 to 1 along the length of the straight lines between the
 * points. z holds one sixth of the second derivative at every point; it comes from a tridiagonal system. */
#include "shared/camera/camera_math.h"

void cubic_spline_1d_solve(float (*pts)[4], float *t, float *z, float *step, float *diagonal, int axis, int n);
float cubic_spline_1d_eval(float u, float (*pts)[4], float *t, float *z, int axis, int n);

void cubic_spline_3d_init(float *work, float (*pts)[4], float *t, float *zx, float *zy, float *zz, int n)
{
    int i;

    t[0] = 0.0f;
    for (i = 1; i < n; i++) {
        float dx = pts[i][0] - pts[i - 1][0];
        float dy = pts[i][1] - pts[i - 1][1];
        float dz = pts[i][2] - pts[i - 1][2];
        double before = t[i - 1];
        t[i] = before + sqrt((double)(dx * dx + dy * dy + dz * dz));
    }
    {
        float total = t[n - 1];
        for (i = 1; i < n; i++) {
            t[i] /= total;
        }
    }
    cubic_spline_1d_solve(pts, t, zx, work, work + n, 0, n);
    cubic_spline_1d_solve(pts, t, zy, work, work + n, 1, n);
    cubic_spline_1d_solve(pts, t, zz, work, work + n, 2, n);
}

void cubic_spline_3d_eval(EffectVec *out, EffectVec *pts, float *t, float *zx, float *zy, float *zz, int n, float u)
{
    out->x = cubic_spline_1d_eval(u, (float (*)[4])pts, t, zx, 0, n);
    out->y = cubic_spline_1d_eval(u, (float (*)[4])pts, t, zy, 1, n);
    out->z = cubic_spline_1d_eval(u, (float (*)[4])pts, t, zz, 2, n);
    out->w = 1.0f;
}

void cubic_spline_1d_solve(float (*pts)[4], float *t, float *z, float *step, float *diagonal, int axis, int n)
{
    int i;
    int last = n - 1;

    z[0] = 0.0f;
    z[last] = 0.0f;
    for (i = 0; i < last; i++) {        /* diagonal holds the slopes until the elimination replaces them */
        step[i] = t[i + 1] - t[i];
        diagonal[i + 1] = (pts[i + 1][axis] - pts[i][axis]) / step[i];
    }
    z[1] = diagonal[2] - diagonal[1];
    diagonal[1] = 2.0f * (t[2] - t[0]);
    for (i = 1; i < n - 2; i++) {
        float factor = step[i] / diagonal[i];
        z[i + 1] = diagonal[i + 2] - diagonal[i + 1] - z[i] * factor;
        diagonal[i + 1] = 2.0f * (t[i + 2] - t[i]) - step[i] * factor;
    }
    z[last - 1] -= step[last - 1] * z[last];
    for (i = n - 2; i > 0; i--) {
        z[i] = (z[i] - step[i] * z[i + 1]) / diagonal[i];
    }
}

float cubic_spline_1d_eval(float u, float (*pts)[4], float *t, float *z, int axis, int n)
{
    int i;
    int high;
    int middle;
    float step;
    float offset;

    i = 0;
    high = n - 1;
    while (i < high) {
        middle = (i + high) / 2;
        if (t[middle] < u) {
            i = middle + 1;
        } else {
            high = middle;
        }
    }
    if (i > 0) {
        i--;
    }
    step = t[i + 1] - t[i];
    offset = u - t[i];
    return (((z[i + 1] - z[i]) * offset / step + z[i] * 3.0f) * offset + ((pts[i + 1][axis] - pts[i][axis]) / step - (z[i] * 2.0f + z[i + 1]) * step)) * offset + pts[i][axis];
}
