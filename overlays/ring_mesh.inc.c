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
    P2Mesh *mesh;
    P2Prim *pr;
    Vec4 *vp;
    Vec4 *np;
    int k;
    u64 col;
    int i;
    int j;
    int a;
    int c;
    int h;
    int prev;
    int cur;
    int n;
    int q;
    int w;
    float r;
    float dr;
    float ang;
    float t;
    float phase;
    float rEnd;
    float aEnd;
    float cs;
    float R;
    float ox;
    float oy;
    float x0;
    float horizontalExtent;
    float y0;
    float y1;
    float sc;
    float s0;
    float c0;
    float s1;
    float c1;
    float height;
    float height2;
    float f;
    float g;
    float e;

    hdr = &out->hdr;
    out->flags = 0x10;
    out->primitiveCount = 0x400;
    out->vertexCount = out->normalCount = 0x441;
    out->primitiveOffset = 0x20;
    out->vertexOffset = 0xc040;
    out->normalOffset = 0x10450;
    hdr->type = 7;
    mesh = out;
    hdr->tex = tex->tex0;
    hdr->count = out->primitiveCount;
    np = (Vec4 *)((u8 *)mesh + mesh->normalOffset);
    vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset);
    for (i = 0; i < 33; i++) {
        r = wv->r;
        t = 0.0f;
        height = t;
        for (j = 32; j >= 0; j--) {
#ifdef RING_MESH_TWIST
            k = (int)(i * 128.0f + height) & 0xFFF;
#else
            /* Sector 32 reads the sine table at 4096 for the closing seam. */
            k = i * 128;
#endif
            c = (k + 0x400) & 0xFFF;
            set_ring_vertex_xy(vp, np, k, c, t);
            np++;
            vp++;
            r += wv->dr;
#ifdef RING_MESH_TWIST
            height += rg->step;
#endif
            t += r;
        }
    }

    t = rg->r;
    r = rg->dr;
    ang = rg->a;
    g = rg->da;
    for (i = 32; i >= 0; i--) {
        r += rg->ddr;
        g += rg->dda;
        t += r;
        ang += g;
    }
    dr = t;
    ox = ang;
    t = rg->r;
    r = rg->dr;
    ang = rg->a;
    g = rg->da;
    for (i = 0; i < 33; i++) {
        Vec4 *p = (Vec4 *)((u8 *)mesh + mesh->vertexOffset) + i;

        a = (int)(ox - ang) & 0xFFF;
        height = eff_sin_t[a] * (dr - t);
        if (a < 0x800) {
            h = a / 2;
        } else {
            h = (a - 0x800) / 2;
        }
        cs = eff_sin_t[h + 0x200];
        sc = cs * cs;
        VU0_SQRT(cs, sc);
        /* DEBT(ORDER): The retail VU square root transfers its unused result back to the FPU. */
        __asm__ volatile("" : : "f"(cs));
        for (j = 32; j >= 0; j--) {
            p->z = height;
            p->w = 1.0f;
            p += 33;
        }
        r += rg->ddr;
        g += rg->dda;
        t += r;
        ang += g;
    }

    vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset);
    ang = op_deg_get(0, vp[0].x, vp[0].z, vp[1].x, vp[1].z);
    n = (int)ang;
    n = ((u32)n - 0x400U) & 0xFFFU;
    for (i = 0; i < 33; i++) {
        Vec4 *p;

        if (i == 0) {
            cur = n;
        } else if (i == 32) {
            cur = (int)ang;
            cur = ((u32)cur - 0x400U) & 0xFFFU;
        } else {
            vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset) + i;
            ang = op_deg_get(0, vp[1].x, vp[1].z, vp[0].x, vp[0].z);
            cur = (int)ang;
            cur = ((u32)cur - 0x400U) & 0xFFFU;
        }
        if (cur >= 0x800) {
            cur -= 0x1000;
        }
        if (n >= 0x800) {
            n -= 0x1000;
        }
        n = ((cur + n) / 2) & 0xFFF;
        p = (Vec4 *)((u8 *)mesh + mesh->normalOffset) + i;
        horizontalExtent = eff_sin_t[n];
        cs = eff_sin_t[(n + 0x400) & 0xFFF];
        for (k = 32; k >= 0; k--) {
            p->z = cs;
            p->x *= horizontalExtent;
            p->y *= horizontalExtent;
            p += 33;
        }
    }

    s1 = 0.0f;
    r = wv->r;
    for (i = 32; i >= 0; i--) {
        r += wv->dr;
        s1 += r;
    }
    func_002B56D8(m, m1, m0);
    func_002B56D8(m, m2, m);
    MMI_SQ_ZERO(0, &point);
    func_002B58B0(&projected.packed, m, &point);
    point.x = s1;
    height2 = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    oy = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    func_002B58B0(&projected.packed, m, &point);
    x0 = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    point.x = -s1;
    func_002B58B0(&projected.packed, m, &point);
    horizontalExtent = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    MMI_SQ_ZERO(0, &point);
    point.y = s1;
    func_002B58B0(&projected.packed, m, &point);
    y0 = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    point.y = -s1;
    func_002B58B0(&projected.packed, m, &point);
    y1 = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    x0 = x0 - height2;
    if (x0 < 0.0f) {
        x0 = 0.0f - x0;
    }
    horizontalExtent = horizontalExtent - height2;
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
    y0 = (y0 + y1) / (s1 + s1);
    x0 = (x0 + horizontalExtent) / (s1 + s1);
#ifdef RING_MESH_TWIST
    sc = rg->scale * (1.0f / 256.0f);
#else
    sc = 1.0f;
#endif

    pr = mesh->prim;
    rEnd = wv->r;
    dr = wv->dr;
    for (i = 0; i < 32; i++) {
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
        c0 = eff_sin_t[c];
        c1 = eff_sin_t[(c + 0x80) & 0xFFF];
        s0 = eff_sin_t[a];
        e = eff_sin_t[(a + 0x80) & 0xFFF];
        t = 0.0f;
        r = rEnd;
        k = i * 33;
        j = 0;
    sector:
        q = k + j;
        /* DEBT(ORDER): volatile keeps the retail index store order (normal 0, vertices, normals 1-3). */
        ((volatile P2Prim *)pr)->normal[0] = q;
        ((volatile P2Prim *)pr)->vertex[0] = q;
        ((volatile P2Prim *)pr)->vertex[1] = q + 1;
        ((volatile P2Prim *)pr)->vertex[2] = q + 33;
        ((volatile P2Prim *)pr)->vertex[3] = q + 34;
        ((volatile P2Prim *)pr)->normal[1] = q + 1;
        ((volatile P2Prim *)pr)->normal[2] = q + 33;
        ((volatile P2Prim *)pr)->normal[3] = q + 34;
        col = 0x808080;
        q = 128 - j * 4;
        col |= (u64)(u8)q << 24;
        /* DEBT(FAKE): keeps the discarded alpha color alive; the retail code computes it without a use. */
        __asm__ volatile("" : : "r"(col));
        h = 0x80808080;
        pr->rgba[0] = h;
        pr->rgba[1] = h;
        pr->rgba[2] = h;
        pr->rgba[3] = h;
        {
            float u0, v0, u1, v1, u2, v2, u3, v3, tn;
            u0 = c0 * t;
            v0 = s0 * t;
            r += dr;
            u2 = c1 * t;
            v2 = e * t;
            tn = t + r;
            u1 = c0 * tn;
            v1 = s0 * tn;
            u3 = c1 * tn;
            v3 = e * tn;
            pr->uv[0][0] = ring_texcoord(u0, x0, height2, sc);
            pr->uv[0][1] = ring_texcoord(v0, y0, oy, sc);
            pr->uv[2][0] = ring_texcoord(u2, x0, height2, sc);
            pr->uv[1][0] = ring_texcoord(u1, x0, height2, sc);
            pr->uv[2][1] = ring_texcoord(v2, y0, oy, sc);
            pr->uv[1][1] = ring_texcoord(v1, y0, oy, sc);
            pr->uv[3][0] = ring_texcoord(u3, x0, height2, sc);
            pr->uv[3][1] = ring_texcoord(v3, y0, oy, sc);
            t = tn;
        }
        j++;
        pr++;
        if (j < 32)
            goto sector;
    }
    ((P2PrimHdr *)pr)->type = -1;
    return (u8 *)mesh + mesh->normalOffset + mesh->normalCount * 16;
}
