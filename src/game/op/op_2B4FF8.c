/* tu_330 0x2b4ff8-0x2b6b50: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: resource loader wrappers (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"

void func_002B4FF8(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B4FF8);

void func_002B50E0(void *dst, void *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B50E0);

void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_HASM("game/op/op_2B4FF8", op_rot_m_z);

void func_002B52C0(void *a, void *b, void *c);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B52C0);

void func_002B5318(Vec4 *dst, const Vec4 *src, const Vec4 *translation)
{
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0x30(%1)\n"
                     "lq       $7, 0(%1)\n"
                     "lq       $8, 0x10(%1)\n"
                     "lq       $9, 0x20(%1)\n"
                     "vadd.xyz $vf30, $vf30, $vf31\n"
                     "sq       $7, 0(%2)\n"
                     "sq       $8, 0x10(%2)\n"
                     "sq       $9, 0x20(%2)\n"
                     "sqc2     $vf30, 0x30(%2)"
                     :
                     : "r"(translation), "r"(src), "r"(dst)
                     : "$7", "$8", "$9", "memory");
}

void func_002B5348(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B5348);

void func_002B53D0(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B53D0);

void func_002B5458(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B5458);

void op_rt_m_yxz(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", op_rt_m_yxz);

void func_002B5568(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B5568);

void func_002B55F0(void *a, void *b, void *c, void *d);
INCLUDE_HASM("game/op/op_2B4FF8", func_002B55F0);

void op_rt_m_6(void *a, void *b, void *c, void *d, int sel)
{
    switch (sel) {
    case 0:
        func_002B5348(a, b, c, d);
        break;
    case 1:
        func_002B53D0(a, b, c, d);
        break;
    case 2:
        func_002B5458(a, b, c, d);
        break;
    case 3:
        op_rt_m_yxz(a, b, c, d);
        break;
    case 4:
        func_002B5568(a, b, c, d);
        break;
    case 5:
        func_002B55F0(a, b, c, d);
        break;
    }
}

#define OP_MULTIPLY_COLUMN(v, affine) do { \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf" #v "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf" #v "y"); \
    if (affine) { \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf" #v "z"); \
        VU0_OP("vmaddw.xyzw $vf" #v ", $vf31, $vf" #v "w"); \
    } else { \
        VU0_OP("vmaddz.xyzw $vf" #v ", $vf30, $vf" #v "z"); \
    } \
} while (0)

static inline void opMultiplyMatrices(Vec4 *dst, const Vec4 *a, const Vec4 *b, int affine)
{
    __asm__ volatile("lqc2     $vf28, 0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)"
                     :
                     : "r"(a)
                     : "memory");
    if (affine) {
        __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(a) : "memory");
    }
    __asm__ volatile("lqc2     $vf24, 0(%0)\n"
                     "lqc2     $vf25, 0x10(%0)\n"
                     "lqc2     $vf26, 0x20(%0)\n"
                     "lqc2     $vf27, 0x30(%0)"
                     :
                     : "r"(b)
                     : "memory");
    OP_MULTIPLY_COLUMN(24, affine);
    OP_MULTIPLY_COLUMN(25, affine);
    OP_MULTIPLY_COLUMN(26, affine);
    if (affine) {
        OP_MULTIPLY_COLUMN(27, 1);
    }
    __asm__ volatile("sqc2     $vf24, 0(%0)\n"
                     "sqc2     $vf25, 0x10(%0)\n"
                     "sqc2     $vf26, 0x20(%0)\n"
                     "sqc2     $vf27, 0x30(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

void func_002B56D8(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    opMultiplyMatrices(dst, a, b, 1);
}

void func_002B5750(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    opMultiplyMatrices(dst, a, b, 0);
}

void op_unit_m(float *m)
{
    int one = 0x3F800000;

    __asm__ volatile("sq       $0, 0x0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)"
                     :
                     : "r"(m)
                     : "memory");
    ((int *)m)[5] = one;
    ((int *)m)[10] = one;
    ((int *)m)[15] = one;
    ((int *)m)[0] = one;
}

void op_unit_m_scale(float *m, float a)
{
    __asm__ volatile("lui      $2, 0x3f80\n"
                     "sq       $0, 0x0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)\n"
                     "swc1     %1, 0x0(%0)\n"
                     "swc1     %1, 0x14(%0)\n"
                     "swc1     %1, 0x28(%0)\n"
                     "sw       $2, 0x3c(%0)"
                     :
                     : "r"(m), "f"(a)
                     : "$2", "memory");
}

void op_unit_m_scale2(int *m, int *s)
{
    __asm__ volatile("lui      $2, 0x3f80\n"
                     "lw       $8, 0x0(%1)\n"
                     "lw       $9, 0x4(%1)\n"
                     "lw       $10, 0x8(%1)\n"
                     "sq       $0, 0x0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)\n"
                     "sw       $8, 0x0(%0)\n"
                     "sw       $9, 0x14(%0)\n"
                     "sw       $10, 0x28(%0)\n"
                     "sw       $2, 0x3c(%0)"
                     :
                     : "r"(m), "r"(s)
                     : "$2", "$8", "$9", "$10", "memory");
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

static inline void opTransformVector(const Vec4 *matrix, const Vec4 *src, int translate)
{
    __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                     "lqc2     $vf28, 0(%1)\n"
                     "lqc2     $vf29, 0x10(%1)\n"
                     "lqc2     $vf30, 0x20(%1)"
                     :
                     : "r"(src), "r"(matrix)
                     : "memory");
    if (translate) {
        __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(matrix) : "memory");
    }
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf27x\n"
                     "vmadday.xyzw ACC, $vf29, $vf27y");
    if (translate) {
        __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                         "vmaddw.xyzw $vf26, $vf31, $vf0w");
    } else {
        __asm__ volatile("vmaddz.xyzw $vf26, $vf30, $vf27z");
    }
}

void func_002B5858(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 0);
    __asm__ volatile("sqc2 $vf26, 0(%0)" : : "r"(dst) : "memory");
}

void func_002B5880(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 1);
    __asm__ volatile("sqc2 $vf26, 0(%0)" : : "r"(dst) : "memory");
}

void func_002B58B0(u_long128 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 1);
    __asm__ volatile("vdiv     Q, $vf0w, $vf26w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf26, $vf26, Q\n"
                     "vftoi4.xyzw $vf27, $vf26\n"
                     "sqc2     $vf27, 0(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

#define OP_NORMALIZE_BASIS(offset) do { \
    VU0_LQC2(31, offset, src); \
    VU0_OP("vmul.xyz $vf28, $vf31, $vf31"); \
    VU0_OP("vaddy.x $vf28, $vf28, $vf28y"); \
    VU0_OP("vaddz.x $vf28, $vf28, $vf28z"); \
    VU0_OP("vsqrt Q, $vf28x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vaddq.x $vf28, $vf0, Q"); \
    VU0_OP("vdiv Q, $vf0w, $vf28x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf31, $vf31, Q"); \
    VU0_SQC2(31, offset, dst); \
} while (0)

void func_002B58F0(Vec4 *dst, const Vec4 *src)
{
    OP_NORMALIZE_BASIS(0);
    OP_NORMALIZE_BASIS(0x10);
    OP_NORMALIZE_BASIS(0x20);
}

void func_002B5978(float *dst, const Vec4 *src, float scale)
{
    __asm__ volatile("lqc2     $vf30, 0(%1)\n"
                     "mfc1     $3, %2\n"
                     "qmtc2.ni $3, $vf31\n"
                     "vmulx.xyz $vf30, $vf30, $vf31x\n"
                     "qmfc2.ni $2, $vf30\n"
                     "sd       $2, 0(%0)\n"
                     "pexew    $2, $2\n"
                     "sw       $2, 8(%0)"
                     :
                     : "r"(dst), "r"(src), "f"(scale)
                     : "$2", "$3", "memory");
}

void func_002B59A0(Vec4 *dst, const Vec4 *src, float scale)
{
    __asm__ volatile("lqc2     $vf30, 0(%1)\n"
                     "mfc1     $3, %2\n"
                     "qmtc2.ni $3, $vf31\n"
                     "vmulx.xyzw $vf30, $vf30, $vf31x\n"
                     "sqc2     $vf30, 0(%0)"
                     :
                     : "r"(dst), "r"(src), "f"(scale)
                     : "$3", "memory");
}

void func_002B59B8(float *m, float *x, float *y, int n)
{
    int stride = (n + 3) & 0xFC;
    int sz = stride * 8;
    float *h = func_002B3888(sz);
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
    func_002B39C0(sz);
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
    buf = func_002B3888(sz);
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
    func_002B59B8(mx, tbl, buf, n);
    p = pts;
    p += 1;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    func_002B59B8(my, tbl, buf, n);
    p = pts;
    p += 2;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    func_002B59B8(mz, tbl, buf, n);
    func_002B39C0(sz);
}

float func_002B5EC0(float t, float *y, float *x, float *m, int n)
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

    idx = D_004F3F80;
    nxt = idx + 1;
    buf = D_00703F20.samples[idx];
    D_00703F20.samples[nxt] = buf + ((n + 3) & 0xFC);
    D_004F3F80 = nxt;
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
    dst[0] = func_002B5EC0(t, buf, tbl, mx, n);
    p = pts;
    p += 1;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[1] = func_002B5EC0(t, buf, tbl, my, n);
    p = pts;
    p += 2;
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[2] = func_002B5EC0(t, buf, tbl, mz, n);
    top = D_004F3F80;
    D_004F3F80 = top - 1;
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

extern float D_004F4120[4];
extern float D_004F4130[4];
void func_002DCE80(void *a, void *b, void *c);

void func_002DD080(void *dst, void *a, void *b);

/* Builds a frame whose third row is c and multiplies it into b. */
int func_002B6278(float *a, void *b, float *c)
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
        __asm__ volatile("nop");
        __asm__("" : "+r"(nz));
        nz++;
    }
    __asm__ volatile("nop");
    if (nz) {
        func_002DCE80(t, D_004F4120, c);
    } else {
        func_002DCE80(t, D_004F4130, c);
    }
    func_002DD128(m);
    func_002DCEC8(m[0], t);
    func_002DCEC8(m[2], c);
    func_002DCE80(m[1], m[2], m[0]);
    /* DEBT(TYPE): Callers read an int result, but the original leaves v0 from the multiply. */
    func_002DD080(pa, m, pb);
}

int func_002B6358(float *a, void *b, void *c)
{
    int tmp[4];

    __asm__ volatile("lui      $2, 0x3f80\n"
                     "lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vsub.xyzw $vf31, $vf30, $vf31\n"
                     "sqc2     $vf31, 0(%2)\n"
                     "sw       $2, 12(%2)"
                     :
                     : "r"(b), "r"(c), "r"(tmp)
                     : "$2", "memory");
    return func_002B6278(a, b, (float *)tmp);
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
    u_long128 p;
    u_long128 q;
    u32 bits;
    float r;

    p = *(const u_long128 *)a;
    q = *(const u_long128 *)b;

    /* vsqrt Q, $vf31x */
    __asm__ volatile("qmtc2.ni %2, $vf30\n"
                     "qmtc2.ni %3, $vf31\n"
                     "vsub.xyz $vf31, $vf31, $vf30\n"
                     "vmul.xyz $vf31, $vf31, $vf31\n"
                     "vaddy.x  $vf31, $vf31, $vf31y\n"
                     "vaddz.x  $vf31, $vf31, $vf31z\n"
                     ".word    0x4A1F03BD\n"
                     "vwaitq\n"
                     "vaddq.x  $vf31, $vf0, Q\n"
                     "qmfc2.ni %0, $vf31\n"
                     "mtc1     %0, %1\n"
                     "nop"
                     : "=r"(bits), "=f"(r)
                     : "r"(p), "r"(q));
    return r;
}

void func_002B50E0(void *dst, void *src, float angle);

void func_002B6440(void *a, void *b, float angle)
{
    int m[4][4];

    __asm__ volatile("lui      $2, 0x3f80\n"
                     "sq       $0, 0x0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)\n"
                     "sw       $2, 0x0(%0)\n"
                     "sw       $2, 0x14(%0)\n"
                     "sw       $2, 0x28(%0)\n"
                     "sw       $2, 0x3c(%0)"
                     :
                     : "r"(m)
                     : "$2", "memory");
    func_002B50E0(m, m, angle);
    func_002B5880((Vec4 *)a, (Vec4 *)m, (Vec4 *)b);
}

void func_002B64B0(void *a, void *origin, void *target, float angle)
{
    int tmp[4];
    int save[8];
    void *b = origin;
    register void *c __asm__("$17") = target; /* DEBT(REG): c in $17 holds the endpoint address retained while the direction is computed from origin and target. */

    __asm__ volatile("sqc2     $vf30, 0(%0)\n"
                     "sqc2     $vf31, 0x10(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "vsub.xz  $vf31, $vf30, $vf31\n"
                     "sqc2     $vf31, 0(%3)"
                     :
                     : "r"(save), "r"(b), "r"(c), "r"(tmp)
                     : "memory");
    func_002B6440(tmp, tmp, angle);
    __asm__ volatile("lqc2     $vf30, 0(%0)\n"
                     "lqc2     $vf31, 0(%1)\n"
                     "vadd.xz  $vf30, $vf30, $vf31\n"
                     "sqc2     $vf30, 0(%2)\n"
                     "lqc2     $vf31, 0x10(%3)\n"
                     "lqc2     $vf30, 0(%3)"
                     :
                     : "r"(b), "r"(tmp), "r"(a), "r"(save)
                     : "memory");
}

int func_002B69A8(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1);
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

    n = func_002B69A8(rx, ry, cx, cy, r, sx0, sy0, sx1, sy1);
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
float func_002B6768(float x0, float y0, float x1, float y1)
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
    __asm__(".set mips4");
    if (dx < dy) {
        double r;
        __asm__(".set mips3");
        r = func_002E76D0(func_002ED038(dx / dy));
        __asm__ volatile(".set noat; lui $1, %%hi(D_00575CB8); ld %0, %%lo(D_00575CB8)($1); .set at" : "=r"(d));
        a = func_002EC440(func_002EBC08(d, r));
    } else {
        a = func_002EC440(func_002E76D0(func_002ED038(dy / dx)));
    }
    da = func_002ED038(a);
    dq = func_002EC1E8(quad);
    __asm__ volatile(".set noat; lui $1, %%hi(D_00575CC0); ld %0, %%lo(D_00575CC0)($1); .set at" : "=r"(d));
    return func_002EC440(func_002EBBB0(da, func_002EBC70(dq, d)));
}

double func_002E7B28(double);
double func_002E8278(double);

void func_002B68D0(float x0, float y0, float angle, float x1, float y1, float *px, float *py)
{
    float a = -angle;
    float c = func_002EC440(func_002E7B28(func_002ED038(a)));
    float dx = x1 - x0;
    float dy = y1 - y0;
    float s = func_002EC440(func_002E8278(func_002ED038(a)));

    *px = dx * c + dy * s + x0;
    *py = -dx * s + dy * c + y0;
}

float func_002B6768(float x0, float y0, float x1, float y1);

int func_002B69A8(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1)
{
    float lx, ly;
    float angle;
    double dly;
    float dx;

    angle = func_002B6768(x0, y0, x1, y1);
    func_002B68D0(0.0f, 0.0f, -angle, cx - x0, cy - y0, &lx, &ly);
    dly = func_002ED038(ly);
    if (func_002EC198(dly, 0.0) < 0) {
        dly = func_002EBC08(0.0, dly);
    }
    if (func_002EC198(dly, func_002ED038(r)) > 0) {
        return 0;
    }
    func_002ED038(r * r - ly * ly);
    dx = func_002EC440(func_002E9290(func_002ED038(r * r - ly * ly)));
    func_002B68D0(cx, cy, angle, cx + dx, cy - ly, rx, ry);
    if (dx == 0.0f) {
        return 1;
    }
    func_002B68D0(cx, cy, angle, cx - dx, cy - ly, rx + 1, ry + 1);
    return 2;
}
