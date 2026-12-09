/* tu_330 0x2b4ff8-0x2b6b50: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: resource loader wrappers (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w10.h"

void func_002B4FF8(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B4FF8);

void func_002B50E0(void *dst, void *src, float angle);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B50E0);

void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", op_rot_m_z);

void func_002B52C0(void *a, void *b, void *c);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B52C0);

void func_002B5318(Vec4 *dst, const Vec4 *src, const Vec4 *translation)
{
    register u_long128 x __asm__("$7"); /* DEBT(REG): x in $7 holds the source matrix row retained for its aligned quadword copy. */
    register u_long128 y __asm__("$8"); /* DEBT(REG): y in $8 holds the source matrix row retained for its aligned quadword copy. */
    register u_long128 z __asm__("$9"); /* DEBT(REG): z in $9 holds the source matrix row retained for its aligned quadword copy. */
    VU0_LQC2(31, 0, translation);
    VU0_LQC2(30, 0x30, src);
    MMI_LQV(x, 0, src);
    MMI_LQV(y, 0x10, src);
    MMI_LQV(z, 0x20, src);
    VU0_OP("vadd.xyz $vf30, $vf30, $vf31");
    MMI_SQV(x, 0, dst);
    MMI_SQV(y, 0x10, dst);
    MMI_SQV(z, 0x20, dst);
    VU0_SQC2(30, 0x30, dst);
}

void func_002B5348(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B5348);

void func_002B53D0(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B53D0);

void func_002B5458(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B5458);

void op_rt_m_yxz(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", op_rt_m_yxz);

void func_002B5568(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B5568);

void func_002B55F0(void *a, void *b, void *c, void *d);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B55F0);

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
    VU0_LQC2(28, 0, a);
    VU0_LQC2(29, 0x10, a);
    VU0_LQC2(30, 0x20, a);
    if (affine) {
        VU0_LQC2(31, 0x30, a);
    }
    VU0_LQC2(24, 0, b);
    VU0_LQC2(25, 0x10, b);
    VU0_LQC2(26, 0x20, b);
    VU0_LQC2(27, 0x30, b);
    OP_MULTIPLY_COLUMN(24, affine);
    OP_MULTIPLY_COLUMN(25, affine);
    OP_MULTIPLY_COLUMN(26, affine);
    if (affine) {
        OP_MULTIPLY_COLUMN(27, 1);
    }
    VU0_SQC2(24, 0, dst);
    VU0_SQC2(25, 0x10, dst);
    VU0_SQC2(26, 0x20, dst);
    VU0_SQC2(27, 0x30, dst);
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

    MMI_SQ_ZERO(0x0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    ((int *)m)[5] = one;
    ((int *)m)[10] = one;
    ((int *)m)[15] = one;
    ((int *)m)[0] = one;
}

/* DEBT(FAKE) */
void op_unit_m_scale(float *m, float a)
{
    register int one __asm__("$2") = 0x3F800000;
    __asm__ volatile("" : "+r"(one));
    MMI_SQ_ZERO(0x0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    m[5] = a;
    m[10] = a;
    m[0] = a;
    __asm__ volatile("" : : : "memory");
    ((int *)m)[15] = one;
}

/* DEBT(FAKE) */
void op_unit_m_scale2(int *m, int *s)
{
    register int one __asm__("$2") = 0x3F800000;
    register int s0 __asm__("$8");
    register int s1 __asm__("$9");
    register int s2 __asm__("$10");
    __asm__ volatile("" : "+r"(one));
    s1 = s[1];
    s2 = s[2];
    s0 = s[0];
    __asm__ volatile("" : "+r"(s0), "+r"(s1), "+r"(s2));
    MMI_SQ_ZERO(0x0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    m[5] = s1;
    m[10] = s2;
    m[15] = one;
    m[0] = s0;
}

void op_m_copy(void *dst_, void *src_)
{
    volatile u_long128 *dst = dst_, *src = src_;
    u_long128 a = src[0], b = src[1], c = src[2], d = src[3];
    dst[0] = a;
    dst[1] = b;
    dst[2] = c;
    dst[3] = d;
}

static inline void opTransformVector(const Vec4 *matrix, const Vec4 *src, int translate)
{
    VU0_LQC2(27, 0, src);
    VU0_LQC2(28, 0, matrix);
    VU0_LQC2(29, 0x10, matrix);
    VU0_LQC2(30, 0x20, matrix);
    if (translate) {
        VU0_LQC2(31, 0x30, matrix);
    }
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    if (translate) {
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
        VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
    } else {
        VU0_OP("vmaddz.xyzw $vf26, $vf30, $vf27z");
    }
}

void func_002B5858(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 0);
    VU0_SQC2(26, 0, dst);
}

void func_002B5880(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 1);
    VU0_SQC2(26, 0, dst);
}

void func_002B58B0(u_long128 *dst, const Vec4 *matrix, const Vec4 *src)
{
    opTransformVector(matrix, src, 1);
    VU0_OP("vdiv Q, $vf0w, $vf26w");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf26, $vf26, Q");
    VU0_OP("vftoi4.xyzw $vf27, $vf26");
    VU0_SQC2(27, 0, dst);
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
    register u32 bits __asm__("$3"); /* DEBT(REG): bits in $3 holds the scalar float bits transferred to the vector unit. */
    register u64 xyz __asm__("$2"); /* DEBT(REG): xyz in $2 holds the vector-unit result before extracting its scalar component. */
    register u32 z __asm__("$2"); /* DEBT(REG): z in $2 holds the packed component selected from the vector result. */
    VU0_LQC2(30, 0, src);
    MIPS_MFC1(bits, scale);
    VU0_QMTC2_NI(31, bits);
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf31x");
    VU0_QMFC2_NI(xyz, 30);
    *(u64 *)dst = xyz;
    MMI_OP2("pexew", z, xyz);
    *(u32 *)(dst + 2) = z;
}

void func_002B59A0(Vec4 *dst, const Vec4 *src, float scale)
{
    register u32 bits __asm__("$3"); /* DEBT(REG): bits in $3 holds the scalar float bits transferred to the vector unit. */
    VU0_LQC2(30, 0, src);
    MIPS_MFC1(bits, scale);
    VU0_QMTC2_NI(31, bits);
    VU0_OP("vmulx.xyzw $vf30, $vf30, $vf31x");
    VU0_SQC2(30, 0, dst);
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

void op_spline_xyz(float *dst, float *pts, float *tbl, int n, float t)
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

    idx = *(s8 *)&D_004F3F80; /* DEBT(TYPE): read and written as signed here, declared u8 */
    nxt = idx + 1;
    buf = (float *)(&D_00703F20)[idx];
    (&D_00703F20)[nxt] = (u32)(buf + ((n + 3) & 0xFC));
    *(s8 *)&D_004F3F80 = nxt;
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
    p += 1; /* DEBT(ORDER): set in two steps; p = pts + 1 is hoisted above the first loop */
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[1] = func_002B5EC0(t, buf, tbl, my, n);
    p = pts;
    p += 2; /* DEBT(ORDER): as above */
    q = buf;
    for (i = 0; i < n; i++) {
        *q = *p;
        q++;
        p += 4;
    }
    dst[2] = func_002B5EC0(t, buf, tbl, mz, n);
    top = *(s8 *)&D_004F3F80;
    *(s8 *)&D_004F3F80 = top - 1;
}

double func_002E9290(double);
double func_002E8C28(double, double);

float op_deg_get(float *dist, float x0, float y0, float x1, float y1);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", op_deg_get);

extern float D_004F4120[4];
extern float D_004F4130[4];
void func_002DCE80(void *a, void *b, void *c);

int func_002B6278(float *a, void *b, float *c);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", func_002B6278);

int func_002B6358(float *a, void *b, void *c)
{
    int tmp[4];

    register s32 one __asm__("$2"); /* DEBT(REG): one in $2 holds the 1.0f bit pattern for initializing the vector or matrix. */
    __asm__ volatile("lui %0, 0x3f80" : "=r"(one) : "r"(tmp), "r"(b), "r"(c) : "memory");
    VU0_LQC2(31, 0, b);
    VU0_LQC2(30, 0, c);
    VU0_OP("vsub.xyzw $vf31, $vf30, $vf31");
    VU0_SQC2(31, 0, tmp);
    tmp[3] = one;
    return func_002B6278(a, b, (float *)tmp);
}

/* DEBT(FAKE) */
int op_deg_in_check(float v, float lo, float hi) {
    register int temp_3 __asm__("$3");
    register int temp_5 __asm__("$5");
    register int temp_4 __asm__("$4");
    int var_2;

    temp_3 = (int)lo;
    temp_5 = (int)hi;
    temp_4 = (int)v;
    temp_3 &= 0xFFF;
    temp_5 &= 0xFFF;
    temp_4 &= 0xFFF;
    if (temp_5 < temp_3) {
        if ((temp_4 >= temp_3) || (temp_5 >= temp_4)) {
            __asm__ volatile("" : "+r"(temp_3));
            return 1;
        }
        __asm__ volatile("" : "+r"(temp_4), "+r"(temp_5));
        return 0;
    }
    var_2 = 0;
    if (temp_4 >= temp_3) {
        var_2 = temp_5 >= temp_4;
        __asm__ volatile("" : "+r"(temp_4), "+r"(temp_5));
    }
    return var_2;
}

/* distance between the xyz of two points */
float op_length_get(const Vec4 *a, const Vec4 *b)
{
    u_long128 p;
    u_long128 q;
    u32 bits;
    float r;

    p = *(volatile const u_long128 *)a; /* DEBT(ORDER): volatile keeps the two loads in source order */
    q = *(volatile const u_long128 *)b;

    VU0_QMTC2_NI(30, p);
    VU0_QMTC2_NI(31, q);
    VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
    VU0_OP("vmul.xyz $vf31, $vf31, $vf31");
    VU0_OP("vaddy.x $vf31, $vf31, $vf31y");
    VU0_OP("vaddz.x $vf31, $vf31, $vf31z");
    VU0_OP(".word 0x4A1F03BD"); /* vsqrt Q, $vf31x */
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf31, $vf0, Q");
    VU0_QMFC2_NI(bits, 31);
    MIPS_ASM_MTC1(r, bits);
    MIPS_NOP(); /* DEBT(ORDER): delay slot of jr $ra */
    return r;
}

void func_002B50E0(void *dst, void *src, float angle);

void func_002B6440(void *a, void *b, float angle)
{
    int m[4][4];
    volatile int (*diagonal)[4] = m;
    register unsigned int one __asm__("$2"); /* DEBT(REG): one in $2 holds the 1.0f bit pattern for initializing the vector or matrix. */

    __asm__ volatile("lui %0, 0x3f80" : "=r"(one));
    MMI_SQ_ZERO(0x0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    diagonal[0][0] = one;
    diagonal[1][1] = one;
    diagonal[2][2] = one;
    diagonal[3][3] = one;
    /* Complete the identity matrix before passing it to the rotation routine. */
    __asm__ volatile("" : : "r"(m) : "memory"); /* DEBT(ORDER): Keep m live here before func_002B50E0. */
    func_002B50E0(m, m, angle);
    func_002B5880((Vec4 *)a, (Vec4 *)m, (Vec4 *)b);
}

void func_002B64B0(void *a, void *origin, void *target, float angle)
{
    int tmp[4];
    int save[8];
    register void *b __asm__("$18") = origin; /* DEBT(REG): b in $18 holds the endpoint address retained while the direction is computed from origin and target. */
    register void *c __asm__("$17") = target; /* DEBT(REG): c in $17 holds the endpoint address retained while the direction is computed from origin and target. */

    __asm__ volatile("" : : "r"(tmp), "r"(save), "r"(b), "r"(c)); /* DEBT(ORDER): Keep tmp, save, b, c live here before VU0_SQC2. */
    VU0_SQC2(30, 0, save);
    VU0_SQC2(31, 0x10, save);
    VU0_LQC2(30, 0, b);
    VU0_LQC2(31, 0, c);
    VU0_OP("vsub.xz $vf31, $vf30, $vf31");
    VU0_SQC2(31, 0, tmp);
    func_002B6440(tmp, tmp, angle);
    __asm__ volatile("" : : "r"(tmp), "r"(save), "r"(b), "r"(a), "r"(c)); /* DEBT(ORDER): Keep tmp, save, b, a, c live here before VU0_LQC2. */
    VU0_LQC2(30, 0, b);
    VU0_LQC2(31, 0, tmp);
    VU0_OP("vadd.xz $vf30, $vf30, $vf31");
    VU0_SQC2(30, 0, a);
    VU0_LQC2(31, 0x10, save);
    VU0_LQC2(30, 0, save);
}

int func_002B69A8(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1);
float _op_deg_get(float x0, float y0, float x1, float y1, float *dist) __asm__("op_deg_get");

int op_point_get_line_circle(float *out0, float *out1, float cx, float cy, float r, float x0, float y0, float x1, float y1);
INCLUDE_ASM("build/ee_asm/game/op/op_2B4FF8", op_point_get_line_circle);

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

void func_002B68D0(float *px, float *py, float x0, float y0, float angle, float x1, float y1)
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
void _func_002B68D0(float x0, float y0, float angle, float x1, float y1, float *px, float *py) __asm__("func_002B68D0");

int func_002B69A8(float *rx, float *ry, float cx, float cy, float r, float x0, float y0, float x1, float y1)
{
    float lx, ly;
    float angle;
    double dly;
    float dx;

    angle = func_002B6768(x0, y0, x1, y1);
    _func_002B68D0(0.0f, 0.0f, -angle, cx - x0, cy - y0, &lx, &ly);
    dly = func_002ED038(ly);
    if (func_002EC198(dly, 0.0) < 0) {
        dly = func_002EBC08(0.0, dly);
    }
    if (func_002EC198(dly, func_002ED038(r)) > 0) {
        return 0;
    }
    func_002ED038(r * r - ly * ly);
    dx = func_002EC440(func_002E9290(func_002ED038(r * r - ly * ly)));
    _func_002B68D0(cx, cy, angle, cx + dx, cy - ly, rx, ry);
    if (dx == 0.0f) {
        return 1;
    }
    _func_002B68D0(cx, cy, angle, cx - dx, cy - ly, rx + 1, ry + 1);
    return 2;
}
