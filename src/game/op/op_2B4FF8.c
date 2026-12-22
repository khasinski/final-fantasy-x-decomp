/* tu_330 0x2b4ff8-0x2b6b50: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: resource loader wrappers (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "op_vu0.h"

#if VU0_ASM
void op_rot_m_x(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", op_rot_m_x);

void op_rot_m_y(void *dst, void *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", op_rot_m_y);

void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", op_rot_m_z);

void op_rot_m(void *a, void *b, void *c);
INCLUDE_HASM("game/op/op_2B4FF8", op_rot_m);
#else
#include "op_rot_c.h"
#endif

void op_trans_m(Vec4 *dst, const Vec4 *src, const Vec4 *translation)
{
    vu0_translate_matrix(dst, src, translation);
}

#if VU0_ASM /* otherwise in op_rot_c.h */
void op_rt_m(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m);

void op_rt_m_xyz(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_xyz);

void op_rt_m_xzy(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_xzy);

void op_rt_m_yxz(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_yxz);

void op_rt_m_yzx(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_yzx);

void op_rt_m_zxy(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_zxy);
#endif

void op_rt_m_6(void *a, void *b, void *c, void *d, int sel)
{
    switch (sel) {
    case 0:
        op_rt_m(a, b, c, d);
        break;
    case 1:
        op_rt_m_xyz(a, b, c, d);
        break;
    case 2:
        op_rt_m_xzy(a, b, c, d);
        break;
    case 3:
        op_rt_m_yxz(a, b, c, d);
        break;
    case 4:
        op_rt_m_yzx(a, b, c, d);
        break;
    case 5:
        op_rt_m_zxy(a, b, c, d);
        break;
    }
}

void op_mul_m(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    VU0_ABM_MUL_MATRIX(dst, a, b);
}

void op_mul_m33(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    vu0_mul_matrix33(dst, a, b);
}

void op_unit_m(float *m)
{
    int one = 0x3F800000;

    MMI_ZERO_MAT4(m);
    ((int *)m)[5] = one;
    ((int *)m)[10] = one;
    ((int *)m)[15] = one;
    ((int *)m)[0] = one;
}

void op_unit_m_scale(float *m, float a)
{
    MMI_SCALE_MATRIX(m, a);
}

void op_unit_m_scale2(int *m, int *s)
{
    MMI_SCALE_MATRIX_XYZ(m, s);
}

void op_m_copy(void *dst_, void *src_)
{
    volatile u_long128 *dst = dst_, *src = src_; /* volatile: Square op_m_copy 128-bit quadword copy order */
    u_long128 a = src[0], b = src[1], c = src[2], d = src[3];
    dst[0] = a;
    dst[1] = b;
    dst[2] = c;
    dst[3] = d;
}

void op_apply_m_w0(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    vu0_apply_basis_vf26(dst, matrix, src);
}

void op_apply_m_w1(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    VU0_ABM_APPLY_POINT(dst, matrix, src);
}

void op_rtp_w1(u_long128 *dst, const Vec4 *matrix, const Vec4 *src)
{
    vu0_project_point_ftoi4(dst, matrix, src);
}

void op_m_normalize(Vec4 *dst, const Vec4 *src)
{
    vu0_normalize_basis(dst, src);
}

void op_xyz_scale(float *dst, const Vec4 *src, float scale)
{
    vu0_scale_vec3_vf30(dst, src, scale);
}

void op_xyzw_scale(Vec4 *dst, const Vec4 *src, float scale)
{
    vu0_scale_xyzw_vf30(dst, src, scale);
}

void op_spline_table(float *m, float *x, float *y, int n)
{
    int stride = (n + 3) & 0xFC;
    int sz = stride * 8;
    float *h = op_spr_alloc(sz);
    float *d = h + stride;
    int i;

    m[0] = 0.0f;
    m[n - 1] = 0.0f;
    for (i = 0; i < n - 1; i++) {
        h[i] = x[i + 1] - x[i];
        if (h[i] != 0.0f) {
            d[i + 1] = (y[i + 1] - y[i]) / h[i];
        } else {
            d[i + 1] = 0.0f;
        }
    }
    m[1] = d[2] - d[1] - h[0] * m[0];
    d[1] = 2.0f * (x[2] - x[0]);
    for (i = 1; i < n - 2; i++) {
        float t = h[i] / d[i];
        m[i + 1] = d[i + 2] - d[i + 1] - m[i] * t;
        d[i + 1] = 2.0f * (x[i + 2] - x[i]) - h[i] * t;
    }
    m[n - 2] -= h[n - 2] * m[n - 1];
    for (i = n - 2; i > 0; i--) {
        if (h[i] == 0.0f) {
            m[i] = 0.0f;
        } else {
            m[i] = (m[i] - h[i] * m[i + 1]) / d[i];
        }
    }
    op_spr_free(sz);
}

double func_002E9290(double);

void op_spline_xyz_table(float *tbl, float *pts, int n)
{
    int sz;
    float *buf;
    float *mx;
    float *my;
    float *mz;
    float *p;
    float *q;
    int i;

    sz = ((n + 3) & 0xFC) * 4;
    mx = tbl + n;
    my = mx + n;
    mz = my + n;
    buf = op_spr_alloc(sz);
    tbl[0] = 0.0f;
    p = pts;
    for (i = 1; i < n; i++) {
        float dx = p[4] - p[0];
        float dy = p[5] - p[1];
        float dz = p[6] - p[2];
        double prev = tbl[i - 1];
        p += 4;
        tbl[i] = prev + func_002E9290(dx * dx + dy * dy + dz * dz);
    }
    if (tbl[n - 1] != 0.0f) {
        for (i = 1; i < n; i++) {
            tbl[i] /= tbl[n - 1];
        }
    } else {
        for (i = 1; i < n; i++) {
            tbl[i] = 0.0f;
        }
    }
    p = pts;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    op_spline_table(mx, tbl, buf, n);
    p = pts;
    p += 1;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    op_spline_table(my, tbl, buf, n);
    p = pts;
    p += 2;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    op_spline_table(mz, tbl, buf, n);
    op_spr_free(sz);
}

float op_spline(float t, float *y, float *x, float *m, int n)
{
    int lo;
    int hi;
    float x0;
    float dx;

    if (n == 1) {
        return y[0];
    }
    if (n == 2) {
        dx = y[1] - y[0];
        return y[0] + dx * t;
    }
    lo = 0;
    hi = n - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (x[mid] < t) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    x0 = x[lo];
    dx = x[lo + 1] - x0;
    t -= x0;
    if (dx != 0.0f) {
        return (((m[lo + 1] - m[lo]) * t / dx + m[lo] * 3.0f) * t + ((y[lo + 1] - y[lo]) / dx - (m[lo] * 2.0f + m[lo + 1]) * dx)) * t + y[lo];
    }
    return y[lo];
}

void op_spline_xyz(float *dst, float t, float *pts, float *tbl, int n)
{
    s32 idx;
    float *buf;
    float *mx;
    float *my;
    float *mz;
    int i;
    s32 top;
    float *q;
    s32 nxt;
    float *p;

    idx = g_OpScratchStackIdx;
    nxt = idx + 1;
    buf = g_OpScratchStack.samples[idx];
    g_OpScratchStack.samples[nxt] = buf + ((n + 3) & 0xFC);
    g_OpScratchStackIdx = nxt;
    mx = tbl + n;
    my = mx + n;
    mz = my + n;
    p = pts;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[0] = op_spline(t, buf, tbl, mx, n);
    p = pts;
    p += 1;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[1] = op_spline(t, buf, tbl, my, n);
    p = pts;
    p += 2;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[2] = op_spline(t, buf, tbl, mz, n);
    top = g_OpScratchStackIdx;
    g_OpScratchStackIdx = top - 1;
}

double func_002E9290(double);
double func_002E8C28(double, double);

float op_deg_get(float *dist, float x0, float y0, float x1, float y1)
{
    float dx = x0 - x1;
    float dy = y0 - y1;

    if (dist) {
        float d = dx * dx + dy * dy;
        /* DEBT(FAKE): The original converts d to double once more than it uses; the dead copy keeps that call. */
        double dd = d;
        *dist = func_002E9290(d);
    }
    return (int)(-((float)func_002E8C28(dy, dx) * 2048.0f / 3.141592f) + -1024.0f) & 0xFFF;
}

extern float g_OpAxisYVec[4];
extern float g_OpAxisZVec[4];
void sceVu0OuterProduct(void *a, void *b, void *c);

void sceVu0TransMatrix(void *dst, void *a, void *b);

/* Builds a frame whose third row is c and multiplies it into b. */
int op_vector_m(float *a, void *b, float *c)
{
    float m[4][4];
    float t[4];
    /* DEBT(REG): Count the nonzero test in a3 and keep a and b in s2/s3. */
    register int nz __asm__("$7");
    int x0, x2;
    float *pa = a;
    void *pb = b;

    x0 = ((int *)c)[0];
    x2 = ((int *)c)[2];
    /* DEBT(ORDER): Clear the counter only after both loads. */
    __asm__("");
    nz = 0;
    if (x0 | x2) {
        /* DEBT(FAKE): The two nops and the opaque counter keep the original's explicit flag test. */
        MIPS_NOP();
        __asm__("" : "+r"(nz));
        nz++;
    }
    MIPS_NOP();
    if (nz) {
        sceVu0OuterProduct(t, g_OpAxisYVec, c);
    } else {
        sceVu0OuterProduct(t, g_OpAxisZVec, c);
    }
    sceVu0UnitMatrix(m);
    sceVu0Normalize(m[0], t);
    sceVu0Normalize(m[2], c);
    sceVu0OuterProduct(m[1], m[2], m[0]);
    /* DEBT(TYPE): Callers read an int result, but the original leaves v0 from the multiply. */
    sceVu0TransMatrix(pa, m, pb);
}

int op_vector_m_to(float *a, void *b, void *c)
{
    int tmp[4];

    vu0_direction(tmp, b, c);
    return op_vector_m(a, b, (float *)tmp);
}

int op_deg_in_check(float v, float lo, float hi) {
    int temp_3;
    int temp_5;
    int temp_4;

    temp_3 = (int)lo;
    temp_5 = (int)hi;
    temp_4 = (int)v;
    temp_3 &= 0xFFF;
    temp_5 &= 0xFFF;
    temp_4 &= 0xFFF;
    if (temp_5 < temp_3) {
        if ((temp_4 >= temp_3) || (temp_5 >= temp_4)) {
            return 1;
        }
        return 0;
    }
    if ((temp_4 >= temp_3) && (temp_5 >= temp_4)) {
        return 1;
    }
    return 0;
}

/* distance between the xyz of two points */
float op_length_get(const Vec4 *a, const Vec4 *b)
{
    return vu0_distance_xyz_gpr(a, b);
}

void op_rot_m_y(void *dst, void *src, float angle);

void op_rot_m_y_apply(void *a, void *b, float angle)
{
    int m[4][4];

    MMI_UNIT_MATRIX(m);
    op_rot_m_y(m, m, angle);
    op_apply_m_w1((Vec4 *)a, (Vec4 *)m, (Vec4 *)b);
}

void op_point_mirror_rot_y(void *a, void *origin, void *target, float angle)
{
    int tmp[4];
    int save[8];
    void *b = origin;
    register void *c __asm__("$17") = target; /* DEBT(REG): c in $17 holds the endpoint address retained while the direction is computed from origin and target. */

    OP_MIRROR_BEGIN(tmp, b, c, save);
    op_rot_m_y_apply(tmp, tmp, angle);
    OP_MIRROR_END(a, b, tmp, save);
}

int op_circle_cross(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1);
float _op_deg_get(float x0, float y0, float x1, float y1, float *dist) __asm__("op_deg_get");

int op_point_get_line_circle(Vec4 *out0, Vec4 *out1, float cx, float cy, float r, float x0, float y0, float x1, float y1)
{
    u8 pad[0x10]; /* DEBT(PADDING): preserve original 0xC0 stack frame */
    Vec4 p0;
    Vec4 p1;
    float rx[8];
    float ry[4];
    float dist0;
    float dist1;
    float dist2;
    float sy1 = y1;
    float sy0 = y0;
    register float sx0 __asm__("$f21") = x0;
    register float sx1 __asm__("$f20") = x1;
    int n;
    register Vec4 *pp0 __asm__("$4"); /* DEBT(REG): keep &p0 in $a0 across sq/lq */

    n = op_circle_cross(rx, ry, cx, cy, r, sx0, sy0, sx1, sy1);
    pp0 = &p0;
    MMI_SQ_ZERO(0, pp0);
    __asm__("" : "+r"(pp0)); /* DEBT(ORDER): keep pp0 ($a0) for lq 0($a0) */
    MMI_SQ_ZERO(0, &p1);
    p0.x = rx[0];
    p0.z = ry[0];
    p1.x = rx[1];
    p1.z = ry[1];
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        register u_long128 q __asm__("$2") = *(u_long128 *)pp0; /* DEBT(REG): copy p0 through v0 */
        *(u_long128 *)out0 = q;
        return 1;
    } else {
        float deg0;
        float deg1;
        float deg2;

        {
            float a2 = sx1;
            deg0 = _op_deg_get(sx0, sy0, a2, sy1, &dist0);
        }
        deg1 = _op_deg_get(sx0, sy0, p0.x, p0.z, &dist1);
        deg2 = _op_deg_get(sx0, sy0, p1.x, p1.z, &dist2);
        if (dist2 < dist1) {
            u_long128 tmpP = *(u_long128 *)&p0;
            float tmpD = deg1;
            float tmpDist = dist1;
            *(u_long128 *)&p0 = *(u_long128 *)&p1;
            *(u_long128 *)&p1 = tmpP;
            deg1 = deg2;
            deg2 = tmpD;
            dist1 = dist2;
            dist2 = tmpDist;
        }
        if (dist0 < dist1) {
            return 0;
        }
        if (dist0 < dist2) {
            if (op_deg_in_check(deg1, deg0 - 128.0f, deg0 + 128.0f)) {
                out0->x = p0.x;
                out0->z = p0.z;
                return 1;
            }
            return 0;
        } else {
            register float c __asm__("$f0") = 128.0f; /* DEBT(REG): hold 128.0f in $f0 */
            float hi = deg0 + c;
            sx1 = deg0 - c;
            if (op_deg_in_check(deg1, sx1, hi)) {
                if (op_deg_in_check(deg2, sx1, hi)) {
                    out0->x = p0.x;
                    out0->z = p0.z;
                    out1->x = p1.x;
                    out1->z = p1.z;
                    return 2;
                }
                out0->x = p0.x;
                out0->z = p0.z;
                return 1;
            }
            if (op_deg_in_check(deg2, sx1, hi)) {
                out0->x = p1.x;
                out0->z = p1.z;
                return 1;
            }
            return 0;
        }
    }
}

extern double D_00575CB8;
extern double D_00575CC0;
double func_002E76D0(double);
double func_002EBC70(double, double);

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
float rcAngle2D(float x0, float y0, float x1, float y1)
{
    float dx = x1 - x0;
    float dy = y1 - y0;
    int quad;
    float a;
    double da;
    double dq;
    double d;

    if (func_002EC198(func_002ED038(dx), 0.0) >= 0) {
        quad = 0;
        if (func_002EC198(func_002ED038(dy), 0.0) < 0) {
            float tmp = dx;
            quad = 3;
            dx = -dy;
            dy = tmp;
        }
    } else if (func_002EC198(func_002ED038(dy), 0.0) >= 0) {
        float tmp = dx;
        quad = 1;
        dx = dy;
        dy = -tmp;
    } else {
        dx = -dx;
        quad = 2;
        dy = -dy;
    }
    MIPS_SET_ISA4();
    if (dx < dy) {
        double r;
        MIPS_SET_ISA3();
        r = func_002E76D0(func_002ED038(dx / dy));
        MIPS_LD_CONST(d, D_00575CB8);
        a = func_002EC440(func_002EBC08(d, r));
    } else {
        a = func_002EC440(func_002E76D0(func_002ED038(dy / dx)));
    }
    da = func_002ED038(a);
    dq = func_002EC1E8(quad);
    MIPS_LD_CONST(d, D_00575CC0);
    return func_002EC440(func_002EBBB0(da, func_002EBC70(dq, d)));
}

double func_002E7B28(double);
double func_002E8278(double);

void op_rot_point(float x0, float y0, float angle, float x1, float y1, float *px, float *py)
{
    float a = -angle;
    float c = func_002EC440(func_002E7B28(func_002ED038(a)));
    float dx = x1 - x0;
    float dy = y1 - y0;
    float s = func_002EC440(func_002E8278(func_002ED038(a)));

    *px = dx * c + dy * s + x0;
    *py = -dx * s + dy * c + y0;
}

float rcAngle2D(float x0, float y0, float x1, float y1);

int op_circle_cross(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1)
{
    float lx, ly;
    float angle;
    double dly;
    float dx;

    angle = rcAngle2D(x0, y0, x1, y1);
    op_rot_point(0.0f, 0.0f, -angle, cx - x0, cy - y0, &lx, &ly);
    dly = func_002ED038(ly);
    if (func_002EC198(dly, 0.0) < 0) {
        dly = func_002EBC08(0.0, dly);
    }
    if (func_002EC198(dly, func_002ED038(r)) > 0) {
        return 0;
    }
    func_002ED038(r * r - ly * ly);
    dx = func_002EC440(func_002E9290(func_002ED038(r * r - ly * ly)));
    op_rot_point(cx, cy, angle, cx + dx, cy - ly, rx, ry);
    if (dx == 0.0f) {
        return 1;
    }
    op_rot_point(cx, cy, angle, cx - dx, cy - ly, rx + 1, ry + 1);
    return 2;
}
