/* Construct a disc-shaped OMD model with 32 angular sectors and 32 radial bands. */
#include "vu0.h"
#include "ffx/types.h"

typedef struct P2Prim {
    u32 rgba[4];       /* 0x00 */
    s16 vertex[4];        /* 0x10 */
    s16 uv[4][2];      /* 0x18 */
    s16 normal[4];       /* 0x28 */
} P2Prim;

typedef struct P2PrimHdr {
    u8 flags;
    s8 type;           /* 0x1 */
    u16 count;         /* 0x2 */
    u8 pad4[4];
    u64 tex;           /* 0x8 */
} P2PrimHdr;

typedef struct P2Mesh {
    int flags;         /* 0x00 */
    int primitiveOffset; /* 0x04 */
    int vertexOffset;       /* 0x08 */
    int normalOffset;       /* 0x0C */
    u16 primitiveCount; /* 0x10 */
    s16 vertexCount;    /* 0x12 */
    s16 normalCount;    /* 0x14 */
    u8 pad16[0xA];
    P2PrimHdr hdr;     /* 0x20 */
    P2Prim prim[32 * 32];
    P2PrimHdr end;
    Vec4 vertices[33 * 33];
    Vec4 normals[33 * 33];
} P2Mesh;

typedef struct P2Wave {
    u8 pad00[0x30];
    float r;           /* 0x30 */
    float dr;          /* 0x34 */
} P2Wave;

typedef struct P2Ring {
    u8 pad00[0x30];
    float a;           /* 0x30 */
    float da;          /* 0x34 */
    float dda;         /* 0x38 */
    float scale;       /* 0x3C */
    float r;           /* 0x40 */
    float dr;          /* 0x44 */
    float ddr;         /* 0x48 */
    float step;        /* 0x4C */
} P2Ring;

extern float eff_sin_t[];

void func_002B56D8(Vec4 *dst, const Vec4 *a, const Vec4 *b);
void func_002B58B0(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

void *func_01B03C28(const P2Wave *wv, const P2Ring *rg, const u64 *tex, P2Mesh *out, const Vec4 *m0, const Vec4 *m1,
                     const Vec4 *m2)
{
    Vec4 m[4] __attribute__((aligned(16)));
    union {
        u_long128 packed;
        int xyzw[4];
    } projected;
    Vec4 point __attribute__((aligned(16)));
    u8 *primitiveCursor;
    P2PrimHdr *hdr;
    Vec4 *positions;
    Vec4 *vp;
    Vec4 *np;
    int k;
    int i;
    int j;
    int a;
    int c;
    int h;
    int prev;
    int cur;
    float r;
    float dr;
    float ang;
    float t;
    float rEnd;
    float aEnd;
    float r0;
    float dr0;
    float a0;
    float da0;
    float sn;
    float cs;
    float deg;
    float R;
    float ox;
    float oy;
    float x0;
    float x1;
    float y0;
    float y1;
    float kx;
    float ky;
    float sc;
    float s0;
    float c0;
    float s1;
    float c1;

    primitiveCursor = (u8 *)out + 0x30;
    hdr = &out->hdr;
    out->primitiveCount = 0x400;
    out->vertexOffset = 0xc040;
    out->normalOffset = 0x10450;
    out->normalCount = 0x441;
    out->vertexCount = 0x441;
    out->flags = 0x10;
    out->primitiveOffset = 0x20;
    hdr->type = 7;
    hdr->tex = *tex;
    hdr->count = out->primitiveCount;
    np = (Vec4 *)((u8 *)out + out->normalOffset);
    positions = (Vec4 *)((u8 *)out + out->vertexOffset);
    vp = positions;
    for (i = 0; i < 33; i++) {
        r = wv->r;
        t = 0.0f;
        ang = t;
        for (j = 0; j < 33; j++) {
            a = (int)(i * 128.0f + ang) & 0xFFF;
            c = (a + 0x400) & 0xFFF;
            np->x = eff_sin_t[c];
            np->y = eff_sin_t[a];
            np++;
            sn = eff_sin_t[a] * t;
            cs = eff_sin_t[c] * t;
            vp->y = sn;
            vp->x = cs;
            vp++;
            r += wv->dr;
            ang += rg->step;
            t += r;
        }
    }

    /* Integrate the radial profile, then write each band across all sectors. */
    r = rg->r;
    dr = rg->dr;
    ang = rg->a;
    t = rg->da;
    r0 = r;
    dr0 = dr;
    a0 = ang;
    da0 = t;
    for (j = 0; j < 33; j++) {
        dr += rg->ddr;
        t += rg->dda;
        r += dr;
        ang += t;
    }
    rEnd = r;
    aEnd = ang;
    r = r0;
    dr = dr0;
    ang = a0;
    t = da0;
    for (i = 0; i < 33; i++) {
        Vec4 *p = positions + i;

        a = (int)(aEnd - ang) & 0xFFF;
        sn = eff_sin_t[a] * (rEnd - r);
        if (a < 0x800) {
            h = a / 2;
        } else {
            h = (a - 0x800) / 2;
        }
        cs = eff_sin_t[h + 0x200];
        /* The retail routine computes this VU magnitude and discards the result. */
        VU0_SQRT(cs, cs * cs);
        for (j = 0; j < 33 * 33; j += 33) {
            p[j].z = sn;
            p[j].w = 1.0f;
        }
        dr += rg->ddr;
        t += rg->dda;
        r += dr;
        ang += t;
    }

    {
        Vec4 *p = positions;

        deg = op_deg_get(0, p[0].x, p[0].z, p[1].x, p[1].z);
    }
    prev = ((int)deg - 0x400) & 0xFFF;
    for (i = 0; i < 33; i++) {
        Vec4 *p;

        if (i == 0) {
            cur = prev;
        } else if (i == 32) {
            cur = ((int)deg - 0x400) & 0xFFF;
        } else {
            p = (Vec4 *)((u8 *)out + out->vertexOffset) + i;
            deg = op_deg_get(0, p[1].x, p[1].z, p[0].x, p[0].z);
            cur = ((int)deg - 0x400) & 0xFFF;
        }
        if (prev >= 0x800) {
            prev -= 0x1000;
        }
        if (cur >= 0x800) {
            cur -= 0x1000;
        }
        prev = ((cur + prev) / 2) & 0xFFF;
        p = (Vec4 *)((u8 *)out + out->normalOffset) + i;
        sn = eff_sin_t[prev];
        cs = eff_sin_t[(prev + 0x400) & 0xFFF];
        for (j = 0; j < 33 * 33; j += 33) {
            p[j].z = cs;
            p[j].x *= sn;
            p[j].y *= sn;
        }
    }

    /* Project the center and the four extrema to scale the screen-space UVs. */
    R = 0.0f;
    r = wv->r;
    for (j = 0; j < 33; j++) {
        r += wv->dr;
        R += r;
    }
    func_002B56D8(m, m1, m0);
    func_002B56D8(m, m2, m);
    MMI_SQ_ZERO(0, &point);
    func_002B58B0(&projected.packed, m, &point);
    point.x = R;
    ox = (projected.xyzw[0] - 0x7000) * (1.0f / 8192.0f);
    oy = (projected.xyzw[1] - 0x7300) * (1.0f / 8192.0f);
    func_002B58B0(&projected.packed, m, &point);
    x0 = (projected.xyzw[0] - 0x7000) * (1.0f / 8192.0f);
    point.x = -R;
    func_002B58B0(&projected.packed, m, &point);
    x1 = (projected.xyzw[0] - 0x7000) * (1.0f / 8192.0f);
    MMI_SQ_ZERO(0, &point);
    point.y = R;
    func_002B58B0(&projected.packed, m, &point);
    y0 = (projected.xyzw[1] - 0x7300) * (1.0f / 8192.0f);
    point.y = -R;
    func_002B58B0(&projected.packed, m, &point);
    y1 = (projected.xyzw[1] - 0x7300) * (1.0f / 8192.0f);
    x0 = x0 - ox;
    if (x0 < 0.0f) {
        x0 = 0.0f - x0;
    }
    x1 = x1 - ox;
    if (x1 < 0.0f) {
        x1 = 0.0f - x1;
    }
    y0 = y0 - oy;
    if (y0 < 0.0f) {
        y0 = 0.0f - y0;
    }
    y1 = y1 - oy;
    if (y1 < 0.0f) {
        y1 = 0.0f - y1;
    }
    ky = (y0 + y1) / (R + R);
    kx = (x0 + x1) / (R + R);
    sc = rg->scale * (1.0f / 256.0f);

    for (i = 0; i < 32; i++) {
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
        s0 = eff_sin_t[a];
        c0 = eff_sin_t[c];
        s1 = eff_sin_t[(a + 0x80) & 0xFFF];
        c1 = eff_sin_t[(c + 0x80) & 0xFFF];
        t = 0.0f;
        r = wv->r;
        k = i * 33;
        for (j = 0; j < 32; j++, k++) {
            P2Prim *pr = (P2Prim *)primitiveCursor;

            pr->normal[0] = k;
            pr->vertex[0] = k;
            pr->vertex[1] = k + 1;
            pr->vertex[2] = k + 33;
            pr->vertex[3] = k + 34;
            pr->normal[1] = k + 1;
            pr->normal[2] = k + 33;
            pr->normal[3] = k + 34;
            /* The retail loop discards its radial alpha before the four stores. */
            pr->rgba[0] = 0x80808080;
            pr->rgba[1] = 0x80808080;
            pr->rgba[2] = 0x80808080;
            pr->rgba[3] = 0x80808080;
            pr->uv[0][0] = (int)((c0 * t * kx * sc + ox) * 4096.0f);
            pr->uv[0][1] = (int)((s0 * t * ky * sc + oy) * 4096.0f);
            pr->uv[2][0] = (int)((c1 * t * kx * sc + ox) * 4096.0f);
            pr->uv[2][1] = (int)((s1 * t * ky * sc + oy) * 4096.0f);
            r += wv->dr;
            t += r;
            pr->uv[1][0] = (int)((c0 * t * kx * sc + ox) * 4096.0f);
            pr->uv[1][1] = (int)((s0 * t * ky * sc + oy) * 4096.0f);
            pr->uv[3][0] = (int)((c1 * t * kx * sc + ox) * 4096.0f);
            pr->uv[3][1] = (int)((s1 * t * ky * sc + oy) * 4096.0f);
            primitiveCursor += sizeof(P2Prim);
        }
    }
    ((P2PrimHdr *)primitiveCursor)->type = -1;
    return (u8 *)out + out->normalOffset + out->normalCount * 16;
}
