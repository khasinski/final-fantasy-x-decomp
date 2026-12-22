#ifndef VU0_MATH_H
#define VU0_MATH_H

/* Plain C meaning of the VU0/MMI helpers, used by vu0.h and the other helper headers for every compiler but ee-gcc.
 * A port that wants SIMD replaces the functions in this file. The PS2 build never sees it.
 *
 * What is kept from the hardware:
 *   - all inputs are read before the result is stored, so dst may be one of the inputs
 *   - an operation "on xyz" stores the w of its first source, because the asm stores the whole register. Where the asm
 *     stores a register whose w is left over from earlier code, the helper says so and the C version also uses the
 *     first source
 *   - sums run in the order of the ACC chain: ((x + y) + z) + w
 *   - x / 0 is the largest float with the sign of x / 0, scaling by it stays finite, the square root ignores the sign.
 *     Other sums and products are not clamped: the VU never produces Inf or NaN, these can if their inputs are huge
 *   - float -> int cuts towards zero and saturates
 * What is not kept: the VU rounds towards zero and has no denormals, so the last bit of a result can differ.
 * Unlike lqc2/sqc2, which drop the low four bits of an address, the C versions read and write where they are told. */

typedef union Vu0Vec {
    float f[4];
    s32 i[4];
    u32 u[4];
} Vu0Vec;

/* Registers that carry values from one helper to the next. The port defines vu0_regs in one source file and
 * initialises it with VU0_REGS_INIT (vf[0] is the constant vector). Per thread, if several threads use the helpers. */
typedef struct Vu0Regs {
    Vu0Vec vf[32];
    Vu0Vec gpr[32]; /* 128-bit GPRs named by the split lq/sq helpers */
    float q;
    float i;
    s32 mac;        /* see VU0_GET_MAC_FLAGS */
    u32 r;          /* random number generator, 23 bits */
    u32 status, clip; /* only stored by VU0_SET_CONTROL, no helper sets them */
    u16 vi[16];
} Vu0Regs;
#define VU0_REGS_INIT { { { { 0.0f, 0.0f, 0.0f, 1.0f } } } }
extern Vu0Regs vu0_regs;
extern Vu0Vec vu0_data_mem[256]; /* VU0 data memory (VU0_DATA_MEM), defined by the port as well */

#define VU0_FLT_MAX 3.40282346638528859812e+38f

static inline Vu0Vec vu0m_load(const void *p)
{
    Vu0Vec v;

    __builtin_memcpy(&v, p, sizeof(v));
    return v;
}

static inline void vu0m_store(void *p, Vu0Vec v)
{
    __builtin_memcpy(p, &v, sizeof(v));
}

static inline Vu0Vec vu0m_vec(float x, float y, float z, float w)
{
    Vu0Vec v;

    v.f[0] = x;
    v.f[1] = y;
    v.f[2] = z;
    v.f[3] = w;
    return v;
}

static inline s32 vu0m_bits(float f)
{
    s32 i;

    __builtin_memcpy(&i, &f, sizeof(i));
    return i;
}

static inline float vu0m_float(s32 i)
{
    float f;

    __builtin_memcpy(&f, &i, sizeof(f));
    return f;
}

/* A 4-byte value that a helper passes through a GPR: a float, or an integer that holds the bits of one */
#define VU0M_RAW(x) ({ __typeof__(x) _raw = (x); float _f; __builtin_memcpy(&_f, &_raw, 4); _f; })
#define VU0M_SET_RAW(x, val) ((x) = ({ __typeof__(val) _val = (val); __typeof__(x) _out; __builtin_memcpy(&_out, &_val, 4); _out; }))

static inline float vu0m_div(float a, float b)
{
    if (b == 0.0f) {
        return (vu0m_bits(a) ^ vu0m_bits(b)) < 0 ? -VU0_FLT_MAX : VU0_FLT_MAX;
    }
    return a / b;
}

/* a product with a clamped 1 / 0 can overflow: keep it finite as the VU does */
static inline float vu0m_clamp(float x)
{
    return x > VU0_FLT_MAX ? VU0_FLT_MAX : x < -VU0_FLT_MAX ? -VU0_FLT_MAX : x;
}

static inline float vu0m_sqrt(float x)
{
    return __builtin_sqrtf(x < 0.0f ? -x : x);
}

static inline s32 vu0m_ftoi(float f)
{
    if (f < 2147483648.0f && f > -2147483648.0f) {
        return (s32)f;
    }
    return vu0m_bits(f) < 0 ? -0x7FFFFFFF - 1 : 0x7FFFFFFF; /* also for bits that are no number elsewhere */
}

/* ---- on registers (values) ---- */

/* the first n lanes of a + b, a - b, a * b, a * s; the other lanes are those of a */
static inline Vu0Vec vu0m_addv(Vu0Vec a, Vu0Vec b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.f[i] += b.f[i];
    }
    return a;
}

static inline Vu0Vec vu0m_subv(Vu0Vec a, Vu0Vec b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.f[i] -= b.f[i];
    }
    return a;
}

static inline Vu0Vec vu0m_mulv(Vu0Vec a, Vu0Vec b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.f[i] *= b.f[i];
    }
    return a;
}

static inline Vu0Vec vu0m_scalev(Vu0Vec a, float s, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.f[i] = vu0m_clamp(a.f[i] * s);
    }
    return a;
}

static inline float vu0m_dot3v(Vu0Vec a, Vu0Vec b)
{
    return (a.f[0] * b.f[0] + a.f[1] * b.f[1]) + a.f[2] * b.f[2];
}

static inline float vu0m_len3v(Vu0Vec a)
{
    return vu0m_sqrt(vu0m_dot3v(a, a));
}

/* row[0] * x + row[1] * y + row[2] * z + row[3] * w */
static inline Vu0Vec vu0m_xform(const Vu0Vec *row, float x, float y, float z, float w)
{
    Vu0Vec r;
    int i;

    for (i = 0; i < 4; i++) {
        r.f[i] = ((row[0].f[i] * x + row[1].f[i] * y) + row[2].f[i] * z) + row[3].f[i] * w;
    }
    return r;
}

/* the first n lanes as integers with `frac` fraction bits, and back */
static inline Vu0Vec vu0m_ftoiv(Vu0Vec a, int frac, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.i[i] = vu0m_ftoi(a.f[i] * (float)(1 << frac));
    }
    return a;
}

static inline Vu0Vec vu0m_itofv(Vu0Vec a, int frac, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a.f[i] = (float)a.i[i] / (float)(1 << frac);
    }
    return a;
}

static inline Vu0Vec vu0m_crossv(Vu0Vec a, Vu0Vec b)
{
    return vu0m_vec(a.f[1] * b.f[2] - b.f[1] * a.f[2], a.f[2] * b.f[0] - b.f[2] * a.f[0],
                    a.f[0] * b.f[1] - b.f[0] * a.f[1], 0.0f);
}

/* Screen test of the packet builders: p is the projected point before (w) and after (x, y) the divide. True if
 * w <= 1, x <= 0, y <= 0, x >= limit.x or y >= limit.y (the asm collects the sticky zero and sign flags). */
static inline int vu0m_off_screen(float x, float y, float w, const Vu0Vec *limit)
{
    return !(w > 1.0f && x > 0.0f && y > 0.0f && x < limit->f[0] && y < limit->f[1]);
}

/* ---- on memory ---- */

static inline void vu0m_load4(Vu0Vec *row, const void *m)
{
    __builtin_memcpy(row, m, 4 * sizeof(*row));
}

static inline void vu0m_copy(void *d, const void *a) { vu0m_store(d, vu0m_load(a)); }
static inline void vu0m_zero(void *d, u32 size) { __builtin_memset(d, 0, size); }
static inline void vu0m_unit_w(void *d) { vu0m_store(d, vu0m_vec(0.0f, 0.0f, 0.0f, 1.0f)); }
static inline void vu0m_add(void *d, const void *a, const void *b, int n) { vu0m_store(d, vu0m_addv(vu0m_load(a), vu0m_load(b), n)); }
static inline void vu0m_sub(void *d, const void *a, const void *b, int n) { vu0m_store(d, vu0m_subv(vu0m_load(a), vu0m_load(b), n)); }
static inline void vu0m_mul(void *d, const void *a, const void *b, int n) { vu0m_store(d, vu0m_mulv(vu0m_load(a), vu0m_load(b), n)); }
static inline void vu0m_scale(void *d, const void *a, float s, int n) { vu0m_store(d, vu0m_scalev(vu0m_load(a), s, n)); }
static inline float vu0m_dot3(const void *a, const void *b) { return vu0m_dot3v(vu0m_load(a), vu0m_load(b)); }
static inline float vu0m_len3(const void *a) { return vu0m_len3v(vu0m_load(a)); }
static inline float vu0m_dist2(const void *a, const void *b)
{
    Vu0Vec d = vu0m_subv(vu0m_load(b), vu0m_load(a), 3);

    return vu0m_dot3v(d, d);
}
static inline void vu0m_store_ftoi(void *d, const void *a, int frac) { vu0m_store(d, vu0m_ftoiv(vu0m_load(a), frac, 4)); }

/* d = m * v, with v.w replaced by 1 for a point */
static inline void vu0m_apply(void *d, const void *m, const void *v)
{
    Vu0Vec row[4], a = vu0m_load(v);

    vu0m_load4(row, m);
    vu0m_store(d, vu0m_xform(row, a.f[0], a.f[1], a.f[2], a.f[3]));
}

static inline void vu0m_apply_point(void *d, const void *m, const void *v)
{
    Vu0Vec row[4], a = vu0m_load(v);

    vu0m_load4(row, m);
    vu0m_store(d, vu0m_xform(row, a.f[0], a.f[1], a.f[2], 1.0f));
}

/* d = m * a: row i of the result is m applied to row i of a */
static inline void vu0m_mul_matrix(void *d, const void *m, const void *a)
{
    Vu0Vec row[4], in[4];
    int i;

    vu0m_load4(row, m);
    vu0m_load4(in, a);
    for (i = 0; i < 4; i++) {
        in[i] = vu0m_xform(row, in[i].f[0], in[i].f[1], in[i].f[2], in[i].f[3]);
    }
    __builtin_memcpy(d, in, sizeof(in));
}

/* d[i] = low byte of (a[i] * b[i]) >> 19, a and b four signed halfwords each */
static inline void vu0m_mul_color(void *d, const void *a, const void *b)
{
    s16 x[4], y[4];
    u8 out[4];
    int i;

    __builtin_memcpy(x, a, sizeof(x));
    __builtin_memcpy(y, b, sizeof(y));
    for (i = 0; i < 4; i++) {
        out[i] = (u8)((u32)(x[i] * y[i]) >> 19);
    }
    __builtin_memcpy(d, out, sizeof(out));
}

/* d[i] = a[i] + b[i], wrapping */
static inline void vu0m_add_s32x4(void *d, const void *a, const void *b)
{
    Vu0Vec x = vu0m_load(a), y = vu0m_load(b);
    int i;

    for (i = 0; i < 4; i++) {
        x.u[i] += y.u[i];
    }
    vu0m_store(d, x);
}

static inline void vu0m_add_s16x4(void *d, const void *a, const void *b)
{
    u16 x[4], y[4];
    int i;

    __builtin_memcpy(x, a, sizeof(x));
    __builtin_memcpy(y, b, sizeof(y));
    for (i = 0; i < 4; i++) {
        x[i] = (u16)(x[i] + y[i]);
    }
    __builtin_memcpy(d, x, sizeof(x));
}

/* next number of the VU0 generator after R ^= -1, as a float in [0, 1) */
static inline float vu0m_rand_unit(void)
{
    u32 r = vu0_regs.r ^ 0x7FFFFF;

    r = ((r << 1) ^ ((r >> 4) & 1) ^ ((r >> 22) & 1)) & 0x7FFFFF;
    vu0_regs.r = r;
    return vu0m_float((s32)(r | 0x3F800000)) - 1.0f;
}

/* ---- added with the conversion of src/game/op/opp, src/game/op/opu, src/game/abm and src/game/particle ---- */

/* the four bytes of v as four words, lowest first */
static inline u_long128 vu0m_expand_u8x4(u32 v)
{
    u32 w[4];
    u_long128 q;
    int i;

    for (i = 0; i < 4; i++) {
        w[i] = v >> (i * 8) & 0xFF;
    }
    __builtin_memcpy(&q, w, sizeof(q));
    return q;
}

/* v.xyz / length, w kept */
static inline Vu0Vec vu0m_normalizev(Vu0Vec v)
{
    return vu0m_scalev(v, vu0m_div(1.0f, vu0m_len3v(v)), 3);
}

/* the first n lanes limited to lo..hi */
static inline Vu0Vec vu0m_clampv(Vu0Vec v, float lo, float hi, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        v.f[i] = v.f[i] < hi ? v.f[i] : hi;
        v.f[i] = v.f[i] > lo ? v.f[i] : lo;
    }
    return v;
}

/* next number of the VU0 generator, in [1, 2) */
static inline float vu0m_rand_next(void)
{
    u32 r = vu0_regs.r;

    r = ((r << 1) ^ ((r >> 4) & 1) ^ ((r >> 22) & 1)) & 0x7FFFFF;
    vu0_regs.r = r;
    return vu0m_float((s32)(r | 0x3F800000));
}

/* four bytes as four words, and the low bytes of four words */
static inline Vu0Vec vu0m_unpack_u8x4(u32 bytes)
{
    Vu0Vec v;
    int i;

    for (i = 0; i < 4; i++) {
        v.u[i] = bytes >> (i * 8) & 0xFF;
    }
    return v;
}

static inline u32 vu0m_pack_u8x4(Vu0Vec v)
{
    return (v.u[0] & 0xFF) | (v.u[1] & 0xFF) << 8 | (v.u[2] & 0xFF) << 16 | (v.u[3] & 0xFF) << 24;
}

/* a colour of four floats 0..255 as four bytes */
static inline u32 vu0m_pack_color(Vu0Vec color)
{
    return vu0m_pack_u8x4(vu0m_ftoiv(vu0m_clampv(color, 0.0f, 255.0f, 4), 0, 4));
}

/* next number of the VU0 generator, in [1, 2). The generator is then seeded with the mantissa of that number - 1.8872... */
static inline float vu0m_rand_reseed(void)
{
    float next = vu0m_rand_next();

    vu0_regs.r = (u32)vu0m_bits(next - vu0m_float(0x3FF19120)) & 0x7FFFFF;
    return next;
}

/* d.xyz = a.xyz, d.w stays */
static inline void vu0m_store3(void *d, Vu0Vec a)
{
    __builtin_memcpy(d, &a, 12);
}

/* d.xy = a.xy, d.zw stay */
static inline void vu0m_store2(void *d, Vu0Vec a)
{
    __builtin_memcpy(d, &a, 8);
}

/* |v.xy| */
static inline float vu0m_len_xy(Vu0Vec v)
{
    return vu0m_sqrt(v.f[0] * v.f[0] + v.f[1] * v.f[1]);
}

static inline float vu0m_max(float a, float b) { return a > b ? a : b; }

/* d = the 16 bytes of a, for a variable d of 128 bits; a shorter d gets the first bytes */
#define VU0M_SET_VEC(d, a) \
    ((d) = ({ Vu0Vec _a = (a); __typeof__(d) _d; __builtin_memcpy(&_d, &_a, sizeof(_d)); _d; }))

/* ---- added with the conversion of src/game/op ---- */

/* 4x4 matrix with x, y, z, 1 on its diagonal */
static inline void vu0m_diagonal(void *m, float x, float y, float z)
{
    Vu0Vec row[4];

    row[0] = vu0m_vec(x, 0.0f, 0.0f, 0.0f);
    row[1] = vu0m_vec(0.0f, y, 0.0f, 0.0f);
    row[2] = vu0m_vec(0.0f, 0.0f, z, 0.0f);
    row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 1.0f);
    __builtin_memcpy(m, row, sizeof(row));
}

/* ---- added with the C versions of the handwritten functions ---- */

/* d = R * a, R being the rotation about an axis (0 = x, 1 = y, 2 = z) by the angle with the given sine and cosine */
static inline void vu0m_rotate(void *d, const void *a, int axis, float sine, float cosine)
{
    Vu0Vec row[4];
    int i = (axis + 1) % 3;
    int j = (axis + 2) % 3;

    vu0m_diagonal(row, 1.0f, 1.0f, 1.0f);
    row[i].f[i] = cosine;
    row[i].f[j] = sine;
    row[j].f[i] = 0.0f - sine;
    row[j].f[j] = cosine;
    vu0m_mul_matrix(d, row, a);
}

#endif /* VU0_MATH_H */
