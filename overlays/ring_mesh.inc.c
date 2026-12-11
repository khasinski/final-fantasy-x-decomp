/* Construct a disc-shaped OMD model with 32 angular sectors and 32 radial bands. */
#include "vu0.h"
#include "ring_mesh.h"

extern float eff_sin_t[];

void func_002B56D8(Vec4 *dst, const Vec4 *a, const Vec4 *b);
void func_002B58B0(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

static inline void set_ring_vertex_xy(Vec4 *position, Vec4 *normal, int sineIndex, int cosineIndex, float radius)
{
    float x;
    register float y __asm__("$f2"); /* DEBT(REG): the scaled sine lands in $f2 */
    register float s __asm__("$f1"); /* DEBT(REG): the reloaded sine lands in $f1 */
    normal->x = eff_sin_t[cosineIndex];
    normal->y = eff_sin_t[sineIndex];
#ifdef RING_MESH_TWIST
    s = eff_sin_t[sineIndex];
    y = s * radius;
    x = eff_sin_t[cosineIndex] * radius;
    position->y = y;
    position->x = x;
#else
    x = eff_sin_t[cosineIndex] * radius;
    s = eff_sin_t[sineIndex];
    y = s * radius;
    position->x = x;
    position->y = y;
#endif
}

/* Register pins: the twisted and the untwisted variant allocate some temporaries differently. */
#ifdef RING_MESH_TWIST
#define RING_PIN(twisted, untwisted) __asm__(twisted)
#else
#define RING_PIN(twisted, untwisted) __asm__(untwisted)
#endif
#ifdef RING_MESH_TWIST
#define RING_PIN_U(untwisted)
#else
#define RING_PIN_U(untwisted) __asm__(untwisted)
#endif

/* Only the twisted variant scales its texture coordinates by the ring's texture scale. */
#ifdef RING_MESH_TWIST
#define RING_UV_SCALE(v) ((v) * sc)
#else
#define RING_UV_SCALE(v) (v)
#endif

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
    int i;
    register int j RING_PIN_U("$11"); /* DEBT(REG): the untwisted loops count in $11 */
    int a;
    int c;
    int cur;
    int n;
    int q;
    float r;
    float dr;
    register float te __asm__("$f11"); /* DEBT(REG): the outer radius of the band sweep lives in $f11 */
    float ang;
    float t;
    float rEnd;
    float cs;
    float ox;
    float oy;
    float x0;
    float horizontalExtent;
    float y0;
    float y1;
#ifdef RING_MESH_TWIST
    register float sc __asm__("$f9"); /* DEBT(REG): the texture scale lives in $f9 */
#else
    float sc;
#endif
    float s1;
    register float height __asm__("$f3"); /* DEBT(REG): the twist offset lives in $f3 */
    float height2;
    float g;

    hdr = &out->hdr;
    out->flags = 0x10;
    out->primitiveCount = 0x400;
    out->normalCount = out->vertexCount = 0x441;
    out->primitiveOffset = 0x20;
    out->vertexOffset = 0xc040;
    out->normalOffset = 0x10450;
    hdr->type = 7;
    mesh = out;
    {
        u64 tex0 = tex->tex0;
        hdr->count = out->primitiveCount;
        hdr->tex = tex0;
    }
    np = (Vec4 *)((u8 *)mesh + mesh->normalOffset);
    vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset);
    for (i = 0; i < 33; i++) {
#ifdef RING_MESH_TWIST
        r = wv->r;
        t = 0.0f;
        height = t;
#else
        t = 0.0f;
        r = wv->r;
        /* Sector 32 reads the sine table at 4096 for the closing seam. */
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
#endif
        for (j = 32; j >= 0; j--) {
#ifdef RING_MESH_TWIST
            a = (int)(i * 128.0f + height) & 0xFFF;
            c = (a + 0x400) & 0xFFF;
#endif
            set_ring_vertex_xy(vp, np, a, c, t);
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
    te = t;
    ox = ang;
    t = rg->r;
    r = rg->dr;
    ang = rg->a;
    g = rg->da;
    for (i = 0; i < 33; i++) {
        register Vec4 *p RING_PIN("$5", "$7"); /* DEBT(REG): the vertex column pointer lives in $5 */
        register int off __asm__("$2"); /* DEBT(REG): the column byte offset is formed in $2 */
        register int w __asm__("$6"); /* DEBT(REG): the wrapped twist angle lives in $6 */
        register float hz __asm__("$f1"); /* DEBT(REG): the band height lives in $f1 */

        off = i * 16;
        p = (Vec4 *)((u8 *)mesh + mesh->vertexOffset + off);
        w = (int)(ox - ang) & 0xFFF;
        hz = te - t;
        hz = eff_sin_t[w] * hz;
        if (w < 0x800) {
            k = w / 2;
        } else {
            k = w - 0x800;
            k = k / 2;
        }
        k += 0x200;
        cs = eff_sin_t[k];
        {
            register float sq __asm__("$f0"); /* DEBT(REG): the squared cosine is formed in $f0 */
            register float root __asm__("$f12"); /* DEBT(REG): the unused root lands in $f12 */
            sq = cs * cs;
            VU0_SQRT(root, sq);
            /* DEBT(ORDER): The retail VU square root transfers its unused result back to the FPU. */
            __asm__ volatile("" : : "f"(root));
        }
        for (j = 32; j >= 0; j--) {
            p->z = hz;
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
        register Vec4 *p __asm__("$6"); /* DEBT(REG): the normal column pointer lives in $6 */
        register int kk __asm__("$11"); /* DEBT(REG): the band counter lives in $11 */

        if (i == 0) {
            cur = n;
        } else {
            if (i == 32) {
                /* DEBT(ORDER): the closing sector keeps its own block so it jumps into the shared angle conversion. */
                __asm__ volatile("");
            } else {
                vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset) + i;
                ang = op_deg_get(0, vp[1].x, vp[1].z, vp[0].x, vp[0].z);
            }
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
        {
            register Vec4 *q __asm__("$3"); /* DEBT(REG): the normal block base is formed in $3 */
            q = (Vec4 *)((u8 *)mesh + mesh->normalOffset);
            p = q + i;
        }
        horizontalExtent = eff_sin_t[n];
        cs = eff_sin_t[(n + 0x400) & 0xFFF];
        for (kk = 32; kk >= 0; kk--) {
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
#ifdef RING_MESH_TWIST
    {
        register float ys __asm__("$f3"); /* DEBT(REG): the vertical stretch sum lives in $f3 */
        ys = y0 + y1;
        y0 = ys / (s1 + s1);
        x0 = (x0 + horizontalExtent) / (s1 + s1);
    }
#else
    x0 = (x0 + horizontalExtent) / (s1 + s1);
    y0 = (y0 + y1) / (s1 + s1);
#endif
#ifdef RING_MESH_TWIST
    {
        register float unit __asm__("$f0"); /* DEBT(REG): the 1/256 scale constant is loaded into $f0 */
        register float scale __asm__("$f1"); /* DEBT(REG): the ring scale is loaded into $f1 */
        scale = rg->scale;
        unit = 1.0f / 256.0f;
        sc = scale * unit;
    }
#else
    sc = 1.0f;
#endif

    pr = mesh->prim;
    rEnd = wv->r;
    dr = wv->dr;
    for (i = 0; i < 32; i++) {
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
        t = 0.0f;
        r = rEnd;
        k = i * 33;
        for (j = 0; j < 32; j++) {
            float x, y, ax, ay, bx, by, cx, cy, dx, dy;
            register int n1 __asm__("$2"); /* DEBT(REG): the corner indices live in $2, $3 and $4 */
            register int n33 __asm__("$3"); /* DEBT(REG): see n1 */
            register int n34 __asm__("$4"); /* DEBT(REG): see n1 */
            int a4;
            q = k + j;
            a4 = j * 4;
            n34 = q + 34;
            /* DEBT(ORDER): the far corner index is formed before the near ones. */
            __asm__("" : "+r"(q) : "r"(n34));
            n1 = q + 1;
            n33 = q + 33;
            pr->vertex[0] = q;
            pr->normal[0] = q;
            pr->vertex[1] = n1;
            /* DEBT(ORDER): the first three index stores precede the alpha ramp. */
            __asm__ volatile("");
            q = 128 - a4;
            /* DEBT(FAKE): keeps the alpha ramp in its own register instead of folding it into the shift. */
            __asm__("" : "+r"(q));
            /* DEBT(ORDER): the alpha ramp is formed before the remaining index stores. */
            __asm__ volatile("");
            pr->normal[2] = n33;
            pr->normal[3] = n34;
            pr->vertex[2] = n33;
            pr->vertex[3] = n34;
            pr->normal[1] = n1;
            /* DEBT(ORDER): the index stores finish before the alpha color is built. */
            __asm__ volatile("");
            {
                register u64 al __asm__("$6"); /* DEBT(REG): the shifted alpha lives in $6 */
                register u64 cc __asm__("$2"); /* DEBT(REG): the alpha color is built in $2 */
                al = (u8)q;
                al <<= 24;
                /* DEBT(ORDER): the alpha shift precedes the grey constant. */
                __asm__ volatile("");
                cc = 0x808080;
                /* DEBT(FAKE): keeps the grey constant from folding into the OR. */
                __asm__("" : "+r"(cc));
                cc |= al;
                /* DEBT(FAKE): keeps the discarded alpha color alive; the retail code computes it without a use. */
                __asm__ volatile("" : : "r"(cc));
            }
            {
                register u32 w __asm__("$2"); /* DEBT(REG): the white color reuses $2 */
                w = 0x80808080;
                pr->rgba[1] = w;
                pr->rgba[2] = w;
                pr->rgba[3] = w;
                pr->rgba[0] = w;
            }
            /* DEBT(ORDER): the texture coordinates are computed after the color stores. */
            __asm__ volatile("");
            x = eff_sin_t[c] * t;
            y = eff_sin_t[a] * t;
            r += dr;
            ax = x * x0;
            ay = y * y0;
            x = eff_sin_t[(c + 0x80) & 0xFFF] * t;
            y = eff_sin_t[(a + 0x80) & 0xFFF] * t;
            t += r;
            bx = x * x0;
            by = y * y0;
            x = eff_sin_t[c] * t;
            y = eff_sin_t[a] * t;
            cx = x * x0;
            cy = y * y0;
            x = eff_sin_t[(c + 0x80) & 0xFFF] * t;
            y = eff_sin_t[(a + 0x80) & 0xFFF] * t;
            dx = x * x0;
            dy = y * y0;
            pr->uv[0][0] = (int)((RING_UV_SCALE(ax) + height2) * 4096.0f);
            pr->uv[0][1] = (int)((RING_UV_SCALE(ay) + oy) * 4096.0f);
            pr->uv[2][0] = (int)((RING_UV_SCALE(bx) + height2) * 4096.0f);
            pr->uv[2][1] = (int)((RING_UV_SCALE(by) + oy) * 4096.0f);
            pr->uv[1][0] = (int)((RING_UV_SCALE(cx) + height2) * 4096.0f);
            pr->uv[1][1] = (int)((RING_UV_SCALE(cy) + oy) * 4096.0f);
            pr->uv[3][0] = (int)((RING_UV_SCALE(dx) + height2) * 4096.0f);
            pr->uv[3][1] = (int)((RING_UV_SCALE(dy) + oy) * 4096.0f);
            pr++;
        }
    }
    ((P2PrimHdr *)pr)->type = -1;
    return (u8 *)mesh + mesh->normalOffset + mesh->normalCount * 16;
}
