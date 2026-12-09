/* Construct a disc-shaped OMD model with 32 angular sectors and 32 radial bands. */
#include "vu0.h"
#include "ring_mesh.h"

extern float eff_sin_t[];

void func_002B56D8(Vec4 *dst, const Vec4 *a, const Vec4 *b);
void func_002B58B0(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

static inline void set_ring_vertex_xy(Vec4 *position, Vec4 *normal, int sineIndex, int cosineIndex, float radius)
{
    float x, y;
    normal->x = eff_sin_t[cosineIndex];
    normal->y = eff_sin_t[sineIndex];
    x = eff_sin_t[cosineIndex] * radius;
    y = eff_sin_t[sineIndex] * radius;
    position->x = x;
    position->y = y;
}

static inline void set_ring_depth(Vec4 *p, float depth)
{
    int j;
    for (j = 0; j < 33 * 33; j += 33) {
        p[j].z = depth;
        p[j].w = 1.0f;
    }
}

static inline void set_ring_normals(Vec4 *p, float sn, float cs)
{
    int j;
    for (j = 0; j < 33 * 33; j += 33) {
        p[j].z = cs;
        p[j].x *= sn;
        p[j].y *= sn;
    }
}

static inline int ring_texcoord(float component, float stretch, float origin, float scale)
{
    float coordinate = component * stretch;
#ifdef RING_MESH_TWIST
    coordinate *= scale;
#endif
    return (int)((coordinate + origin) * 4096.0f);
}

void *RING_MESH_FUNCTION(const P2Wave *wv, const P2Ring *rg, const P2Texture *tex, P2Mesh *out, const Vec4 *m0, const Vec4 *m1,
                     const Vec4 *m2)
{
    Vec4 m[4] __attribute__((aligned(16)));
    union {
        u_long128 packed;
        int xyzw[4];
    } projected;
    Vec4 point __attribute__((aligned(16)));
    P2PrimHdr *hdr;
    int vertexOffset;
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
    float initialRadiusStep;
    float ang;
    float t;
    float rEnd;
    float aEnd;
    float sn;
    float cs;
    float deg;
    float R;
    float ox;
    float oy;
    float x0;
    float horizontalExtent;
    float y0;
    float y1;
    float ky;
    float sc;
    float s0;
    float c0;
    float s1;
    float c1;

    hdr = &out->hdr;
    out->primitiveCount = 0x400;
    out->vertexOffset = 0xc040;
    out->normalOffset = 0x10450;
    out->normalCount = 0x441;
    out->vertexCount = 0x441;
    out->flags = 0x10;
    out->primitiveOffset = 0x20;
    hdr->type = 7;
    hdr->tex = tex->tex0;
    hdr->count = out->primitiveCount;
    np = (Vec4 *)((u8 *)out + out->normalOffset);
    vertexOffset = out->vertexOffset;
    positions = (Vec4 *)((u8 *)out + vertexOffset);
    vp = positions;
    for (i = 0; i < 33; i++) {
        r = wv->r;
        t = 0.0f;
        ang = t;
        for (j = 32; j >= 0; j--) {
#ifdef RING_MESH_TWIST
            a = (int)(i * 128.0f + ang) & 0xFFF;
#else
            /* Sector 32 reads the sine table at 4096 for the closing seam. */
            a = i * 128;
#endif
            c = (a + 0x400) & 0xFFF;
            set_ring_vertex_xy(vp, np, a, c, t);
            np++;
            vp++;
            r += wv->dr;
#ifdef RING_MESH_TWIST
            ang += rg->step;
#endif
            t += r;
        }
    }

    /* Integrate the radial profile, then write each band across all sectors. */
    ang = rg->a;
    r = rg->r;
    t = rg->da;
    initialRadiusStep = rg->dr;
    dr = initialRadiusStep;
    for (i = 32; i >= 0; i--) {
        dr += rg->ddr;
        t += rg->dda;
        r += dr;
        ang += t;
    }
    rEnd = r;
    aEnd = ang;
    ang = rg->a;
    t = rg->da;
    r = rg->r;
    dr = initialRadiusStep;
    for (i = 0; i < 33; i++) {
        float height;
        Vec4 *p = &out->vertices[i];

        a = (int)(aEnd - ang) & 0xFFF;
        height = eff_sin_t[a] * (rEnd - r);
        if (a < 0x800) {
            h = a / 2;
        } else {
            h = (a - 0x800) / 2;
        }
        cs = eff_sin_t[h + 0x200];
        /* The retail routine computes this VU magnitude and discards the result. */
        VU0_SQRT(cs, cs * cs);
        /* DEBT(ORDER): The retail VU square root transfers its unused result back to the FPU. */
        __asm__ volatile("" : : "f"(cs));
        set_ring_depth(p, height);
        dr += rg->ddr;
        t += rg->dda;
        r += dr;
        ang += t;
    }

    {
        Vec4 *p = positions;

        deg = op_deg_get(0, p[0].x, p[0].z, p[1].x, p[1].z);
    }
    prev = (int)deg;
    prev = ((u32)prev - 0x400U) & 0xFFFU;
    for (i = 0; i < 33; i++) {
        Vec4 *p;

        if (i == 0) {
            cur = prev;
        } else if (i == 32) {
            cur = (int)deg;
            cur = ((u32)cur - 0x400U) & 0xFFFU;
        } else {
            p = (Vec4 *)((u8 *)out + out->vertexOffset) + i;
            deg = op_deg_get(0, p[1].x, p[1].z, p[0].x, p[0].z);
            cur = (int)deg;
            cur = ((u32)cur - 0x400U) & 0xFFFU;
        }
        if (cur >= 0x800) {
            cur -= 0x1000;
        }
        if (prev >= 0x800) {
            prev -= 0x1000;
        }
        prev = ((cur + prev) / 2) & 0xFFF;
        p = (Vec4 *)((u8 *)out + out->normalOffset) + i;
        sn = eff_sin_t[prev];
        cs = eff_sin_t[(prev + 0x400) & 0xFFF];
        set_ring_normals(p, sn, cs);
    }

    /* Project the center and the four extrema to scale the screen-space UVs. */
    R = 0.0f;
    r = wv->r;
    for (i = 32; i >= 0; i--) {
        r += wv->dr;
        R += r;
    }
    func_002B56D8(m, m1, m0);
    func_002B56D8(m, m2, m);
    MMI_SQ_ZERO(0, &point);
    func_002B58B0(&projected.packed, m, &point);
    point.x = R;
    ox = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    oy = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    func_002B58B0(&projected.packed, m, &point);
    x0 = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    point.x = -R;
    func_002B58B0(&projected.packed, m, &point);
    horizontalExtent = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    MMI_SQ_ZERO(0, &point);
    point.y = R;
    func_002B58B0(&projected.packed, m, &point);
    y0 = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    point.y = -R;
    func_002B58B0(&projected.packed, m, &point);
    y1 = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    x0 = x0 - ox;
    if (x0 < 0.0f) {
        x0 = 0.0f - x0;
    }
    horizontalExtent = horizontalExtent - ox;
    if (horizontalExtent < 0.0f) {
        horizontalExtent = 0.0f - horizontalExtent;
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
    horizontalExtent = (x0 + horizontalExtent) / (R + R);
#ifdef RING_MESH_TWIST
    sc = rg->scale * (1.0f / 256.0f);
#else
    sc = 1.0f;
#endif

    for (i = 0; i < 32; i++) {
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
        c0 = eff_sin_t[c];
        c1 = eff_sin_t[(c + 0x80) & 0xFFF];
        s0 = eff_sin_t[a];
        s1 = eff_sin_t[(a + 0x80) & 0xFFF];
        t = 0.0f;
        r = wv->r;
        k = i * 33;
        for (j = 0; j < 32; j++, k++) {
            P2Prim *pr = &out->prim[i * 32 + j];

            pr->vertex[0] = pr->normal[0] = k;
            pr->vertex[1] = pr->normal[1] = k + 1;
            pr->vertex[2] = pr->normal[2] = k + 33;
            pr->vertex[3] = pr->normal[3] = k + 34;
            /* The retail loop discards its radial alpha before the four stores. */
            pr->rgba[0] = 0x80808080;
            pr->rgba[1] = 0x80808080;
            pr->rgba[2] = 0x80808080;
            pr->rgba[3] = 0x80808080;
            {
                float u0, v0, u1, v1, u2, v2, u3, v3;
                u2 = c1 * t;
                v2 = s1 * t;
                u0 = c0 * t;
                v0 = s0 * t;
                r += wv->dr;
                t += r;
                u3 = c1 * t;
                v3 = s1 * t;
                u1 = c0 * t;
                v1 = s0 * t;
                pr->uv[0][0] = ring_texcoord(u0, horizontalExtent, ox, sc);
                pr->uv[0][1] = ring_texcoord(v0, ky, oy, sc);
                pr->uv[2][0] = ring_texcoord(u2, horizontalExtent, ox, sc);
                pr->uv[1][0] = ring_texcoord(u1, horizontalExtent, ox, sc);
                pr->uv[2][1] = ring_texcoord(v2, ky, oy, sc);
                pr->uv[1][1] = ring_texcoord(v1, ky, oy, sc);
                pr->uv[3][0] = ring_texcoord(u3, horizontalExtent, ox, sc);
                pr->uv[3][1] = ring_texcoord(v3, ky, oy, sc);
            }
        }
    }
    out->end.type = -1;
    return (u8 *)out + out->normalOffset + out->normalCount * 16;
}
