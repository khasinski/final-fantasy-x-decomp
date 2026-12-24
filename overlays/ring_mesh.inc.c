/* Construct a disc-shaped OMD model with 32 angular sectors and 32 radial bands. */
#include "vu0.h"
#include "ring_mesh.h"

extern float eff_sin_t[];

void op_mul_m(Vec4 *dst, const Vec4 *a, const Vec4 *b);
void op_rtp_w1(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);

/* Only the twisted variant scales its texture coordinates by the ring's texture scale. */
#ifdef RING_MESH_TWIST
#define RING_UV_SCALE(v) ((v) * sc)
#else
#define RING_UV_SCALE(v) (v)
#endif

void *RING_MESH_FUNCTION(const P2Wave *wv, const P2Ring *rg, const P2Texture *tex, P2Mesh *out, const Vec4 *m0, const Vec4 *m1,
                     const Vec4 *m2)
{
    register float c_f0_0 __asm__("$f0"); /* DEBT(REG): VU0_SQRT("0") otherwise ties y*y to root ($f12); also holds 1/256 in twist */
    register float r_f1 __asm__("$f1"); /* DEBT(REG): keeps wave z in $f1 (mul.s operand order and $f5-$f7 save order) and rg->scale in twist */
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
    int j;
    int index;
    int a;
    int c;
    int n;
    float r;
    float te;
    float ang;
    float t;
    float x;
    float y;
    float ox;
    float oy;
    float x0;
    float horizontalExtent;
    float y0;
    float y1;
#ifdef RING_MESH_TWIST
    register float sc __asm__("$f9"); /* DEBT(REG): t (refs=62/len=388) barely beats sc (refs=25/len=129) for $f9 without pin */
#else
    float sc;
#endif
    float s1;
    float height;
    float height2;
    float g;

    hdr = &out->hdr;
    out->flags = 0x10;
    out->primitiveCount = 0x400;
    out->normalCount = out->vertexCount = 0x441;
    out->primitiveOffset = 0x20;
    out->vertexOffset = 0xc040;
    out->normalOffset = 0x10450;
    hdr->type = OMD_GT4L;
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
        r = wv->params[0].xyz[0];
        t = 0.0f;
        height = t;
#else
        t = 0.0f;
        r = wv->params[0].xyz[0];
        /* Sector 32 reads the sine table at 4096 for the closing seam. */
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
#endif
        for (j = 0; j < 33; j++) {
#ifdef RING_MESH_TWIST
            a = (int)(i * 128.0f + height) & 0xFFF;
            c = (a + 0x400) & 0xFFF;
#endif
            np->x = eff_sin_t[c];
            np->y = eff_sin_t[a];
            x = eff_sin_t[c] * t;
            y = eff_sin_t[a] * t;
            vp->x = x;
            vp->y = y;
            np++;
            vp++;
            r += wv->params[0].xyz[1];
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
    for (i = 0; i < 33; i++) {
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
        vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset) + i;
        index = (int)(ox - ang);
        index &= 0xFFF;
        r_f1 = te - t;
        r_f1 = eff_sin_t[index] * r_f1;
        if (index < 0x800) {
            k = index / 2;
            k += 0x200;
        } else {
            k = index - 0x800;
            k = k / 2;
            k += 0x200;
        }
        y = eff_sin_t[k];
        {
            register float root __asm__("$f12"); /* DEBT(REG): the unused root lands in $f12 */
            c_f0_0 = y * y;
            VU0_SQRT(root, c_f0_0);
            /* DEBT(ORDER): The retail VU square root transfers its unused result back to the FPU. */
            __asm__("" : : "f"(root));
        }
        for (j = 0; j < 33; j++) {
            vp->z = r_f1;
            vp->w = 1.0f;
            vp += 33;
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
        int cur;
        if (i == 0) {
            cur = n;
        } else {
            if (i == 32) {
                cur = (int)ang;
            } else {
                vp = (Vec4 *)((u8 *)mesh + mesh->vertexOffset) + i;
                ang = op_deg_get(0, vp[1].x, vp[1].z, vp[0].x, vp[0].z);
                cur = (int)ang;
            }
            cur = (cur - 0x400) & 0xFFF;
        }
        if (cur >= 0x800) {
            cur -= 0x1000;
        }
        if (n >= 0x800) {
            n -= 0x1000;
        }
        n = ((cur + n) / 2) & 0xFFF;
        np = (Vec4 *)((u8 *)mesh + mesh->normalOffset) + i;
        horizontalExtent = eff_sin_t[n];
        y = eff_sin_t[(n + 0x400) & 0xFFF];
        for (j = 0; j < 33; j++) {
            np->z = y;
            np->x *= horizontalExtent;
            np->y *= horizontalExtent;
            np += 33;
        }
    }

    s1 = 0.0f;
    r = wv->params[0].xyz[0];
    for (i = 0; i < 33; i++) {
        r += wv->params[0].xyz[1];
        s1 += r;
    }
    op_mul_m(m, m1, m0);
    op_mul_m(m, m2, m);
    MMI_SQ_ZERO(0, &point);
    op_rtp_w1(&projected.packed, m, &point);
    point.x = s1;
    height2 = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    oy = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    op_rtp_w1(&projected.packed, m, &point);
    x0 = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    point.x = -s1;
    op_rtp_w1(&projected.packed, m, &point);
    horizontalExtent = (s32)((u32)projected.xyzw[0] - 0x7000U) * (1.0f / 8192.0f);
    MMI_SQ_ZERO(0, &point);
    point.y = s1;
    op_rtp_w1(&projected.packed, m, &point);
    y0 = (s32)((u32)projected.xyzw[1] - 0x7300U) * (1.0f / 8192.0f);
    point.y = -s1;
    op_rtp_w1(&projected.packed, m, &point);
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
    x0 = (x0 + horizontalExtent) / (s1 + s1);
    y0 = (y0 + y1) / (s1 + s1);
#ifdef RING_MESH_TWIST
    {
        r_f1 = rg->scale;
        c_f0_0 = 1.0f / 256.0f;
        sc = r_f1 * c_f0_0;
    }
#else
    sc = 1.0f;
#endif

    pr = mesh->prim;
    for (i = 0; i < 32; i++) {
        a = i * 128;
        c = (a + 0x400) & 0xFFF;
        t = 0.0f;
        r = wv->params[0].xyz[0];
        k = i * 33;
        for (j = 0; j < 32; j++) {
            float ax, ay, bx, by, cx, cy, dx, dy;
            index = k + j;
            pr->normal[0] = index;
            pr->vertex[0] = index;
            pr->normal[1] = index + 1;
            pr->normal[2] = index + 33;
            pr->normal[3] = index + 34;
            pr->vertex[1] = index + 1;
            pr->vertex[2] = index + 33;
            pr->vertex[3] = index + 34;
            index = 128 - (j * 4);
            /* DEBT(ORDER): the index stores end before the alpha ramp. */
            __asm__ volatile("" : "+r"(index));
            {
                register u64 alpha __asm__("$6"); /* DEBT(REG): the shifted alpha lives in $6 */
                u64 color;

                alpha = (u64)(u8)index << 24;
                /* DEBT(ORDER): the alpha shift precedes the grey constant. */
                __asm__("");
                color = 0x808080;
                /* DEBT(FAKE): keeps the grey constant in the loop and first in the OR. */
                __asm__("" : "+r"(color));
                color |= alpha;
                /* DEBT(FAKE): the original computes this color with the alpha ramp and then does not use it. */
                __asm__("" : : "r"(color));
            }
            {
                register int rgba __asm__("$2") = (int)0x80808080; /* DEBT(REG): keeps 0x80808080 in $2 inside the loop */
                pr->rgba[1] = (u32)rgba;
                pr->rgba[2] = (u32)rgba;
                pr->rgba[3] = (u32)rgba;
                pr->rgba[0] = (u32)rgba;
            }
            /* DEBT(ORDER): the texture coordinates are computed after the color stores. */
            __asm__("");
            x = eff_sin_t[c] * t;
            y = eff_sin_t[a] * t;
            r += wv->params[0].xyz[1];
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
