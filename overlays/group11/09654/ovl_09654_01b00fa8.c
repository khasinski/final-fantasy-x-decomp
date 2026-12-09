#include "vu0.h"

#include "ffx/mdc_model.h"

typedef struct {
    u8 pad00[4];
    u32 offset;
    u8 pad08[8];
    s16 num_tris;
    u8 pad12[14];
} PartHdr;

typedef struct {
    u8 f00;
    s8 f01;
    s16 count;
    u8 pad04[0x1C];
} PrimHdr;

typedef struct {
    u16 idx[3];
    u16 pad06;
    u16 uv[3][2];
    u8 pad14[8];
} TriSrc;

typedef struct {
    u32 col[3];
    u16 idx[3];
    u16 pad12;
    u32 uv[3];
} TriDst;

extern MdcHdr *Sg_PacketGetPtr(void);
extern void Ch_TextureSetImageBase(void *, s32, s32);
extern void Ch_TextureSetClutBase(void *, s32, s32);
extern void func_002A7308(void *, void *, s32, s32);
extern s32 g_fn_2f90(MdcHdr *, void *, void *, float *, float *, void *, void *);
extern float func_002B3DF8(float);
extern void func_002DCF48(void *, void *);
extern void g_fn_34f0(void *, void *, s32);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

static inline u8 *copy_words(u8 *dst, void *src, s32 n)
{
    u32 *d = (u32 *)dst;
    u32 *s = (u32 *)src;
    s32 i;
    for (i = 0; i < n; i++) {
        *d++ = *s++;
    }
    return (u8 *)d;
}

static inline double my_fabs(double x)
{
    if (x < 0.0) {
        x = 0.0 - x;
    }
    return x;
}

static inline s32 cross_pos(float *p, float *a, float *b)
{
    float dx1 = b[0] - a[0];
    float dy1 = b[1] - a[1];
    float dx2 = p[0] - a[0];
    float dy2 = p[1] - a[1];
    return (dy1 * dx2 - dx1 * dy2 > 0.0f);
}

static inline s32 in_tri(float *p, float *a, float *b, float *c)
{
    if (cross_pos(p, a, b) == 1) {
        return 0;
    }
    if (cross_pos(p, b, c) == 1) {
        return 0;
    }
    if (cross_pos(p, c, a) == 1) {
        return 0;
    }
    return 1;
}

static inline s32 in_seg_box(float *pt, float *p1, float *p2)
{
    float min_v, max_v;

    if (p1[0] < p2[0]) {
        min_v = p1[0];
        max_v = p2[0];
    } else {
        min_v = p2[0];
        max_v = p1[0];
    }
    if (pt[0] < min_v) {
        return 0;
    }
    if (pt[0] > max_v) {
        return 0;
    }

    if (p1[1] < p2[1]) {
        min_v = p1[1];
        max_v = p2[1];
    } else {
        min_v = p2[1];
        max_v = p1[1];
    }
    if (pt[1] < min_v) {
        return 0;
    }
    if (pt[1] > max_v) {
        return 0;
    }
    return 1;
}

static inline s32 intersect_edge(float *p1, float *p2, float *q1, float *q2, float *out_v, float *out_t)
{
    float b1 = p2[0] - p1[0];
    float b2 = q2[0] - q1[0];
    float a1 = p1[1] - p2[1];
    float a2 = q1[1] - q2[1];
    float det = b2 * a1 - b1 * a2;
    float c1, c2, t;

    if (det == 0.0f) {
        return 0;
    }

    c1 = p1[0] * p2[1] - p2[0] * p1[1];
    c2 = q1[0] * q2[1] - q2[0] * q1[1];
    out_v[0] = (b1 * c2 - b2 * c1) / det;
    out_v[1] = (a1 * c2 - a2 * c1) / (b1 * a2 - b2 * a1);

    if (in_seg_box(out_v, p1, p2) == 1 && in_seg_box(out_v, q1, q2) == 1) {
        if (b1 != 0.0f) {
            t = (float)(my_fabs((double)(out_v[0] - p1[0])) / my_fabs((double)b1));
            out_v[2] = p1[2] * (1.0f - t) + p2[2] * t;
        } else {
            out_v[2] = p1[2];
            t = 1.0f;
        }
        *out_t = t;
        out_v[3] = 1.0f;
        return 1;
    }
    return 0;
}

void *ovl_09654_01b00fa8(
    void *a0,
    void *a1,
    void *a2,
    PartHdr *a3,
    float **p_vtx_io,
    PartHdr **p_out_upper,
    PartHdr **p_out_lower,
    float *p_out_y1,
    float *p_out_y2)
{
    float minV[4];
    float maxV[4];
    float triA[4];
    float triB[4];
    float triC[4];
    float iv0[4];
    float iv1[4];
    float iv2[4];
    u16 uv0[2];
    u16 uv1[2];
    u16 uv2[2];
    u8 col0[4];
    u8 col1[4];
    u8 col2[4];
    s32 hit[3];
    float t0_val;
    float t1_val;
    float t2_val;

    MdcModelEntry *ent;
    MdcHdr *pkt;
    u8 *cur_in;
    u8 *up_hdr;
    u8 *lo_hdr;
    u8 *lo_ptr;
    float *vtx_base;
    float *vtx_cur;
    u8 *lo_buf;
    s32 rem_tris;
    s32 num_vtx;
    s32 tot_up;
    s32 tot_lo;
    s32 cnt_up;
    s32 cnt_lo;
    s32 i_tri;
    s32 in0, in1, in2;
    u8 *col_src;
    float half_h, r, mid_y, y_lo, y_hi;
    s32 i_mesh;

    up_hdr = (u8 *)a3 + 0x20;
    pkt = Sg_PacketGetPtr();
    Ch_TextureSetImageBase(a0, -1, 0x3C00);
    tot_up = 0;
    in0 = 1;
    Ch_TextureSetClutBase(a0, -1, 0x2EE0);
    in1 = 1;
    func_002A7308(pkt, a0, 1, 0);
    in2 = 1;

    vtx_base = *p_vtx_io;
    lo_buf = (u8 *)pkt + 0x50000;
    col_src = (u8 *)pkt + 0xA0000;
    num_vtx = g_fn_2f90(pkt, a1, vtx_base, minV, maxV, a2, col_src);

    half_h = (maxV[1] - minV[1]) * 0.5f;
    vtx_cur = vtx_base + num_vtx * 4;
    lo_hdr = lo_buf;
    tot_lo = 0;
    r = func_002B3DF8(half_h * 0.3f) + 10.0f + half_h * 0.05f;
    col0[3] = 0x80;
    col1[3] = 0x80;
    col2[3] = 0x80;

    mid_y = minV[1] + half_h;
    *p_out_y1 = -(minV[1] + half_h * 0.5f);
    *p_out_y2 = mid_y;
    y_lo = mid_y - r;
    y_hi = mid_y + r;
    triA[0] = minV[0];
    triA[1] = y_lo;
    triB[0] = maxV[0];
    triB[1] = y_lo;
    triC[0] = minV[0];
    triC[1] = y_hi;

    ent = pkt->entries;
    for (i_mesh = 0; i_mesh < (s32)pkt->count; ent++, i_mesh++) {
        PartHdr *part = (PartHdr *)ent->pkt;
        cur_in = (u8 *)part + part->offset;
        rem_tris = part->num_tris;

        while (rem_tris > 0) {
            u8 *up_ptr;
            TriSrc *tri_src;

            up_ptr = copy_words(up_hdr, cur_in, 8);
            lo_ptr = copy_words(lo_hdr, cur_in, 8);

            tri_src = (TriSrc *)(cur_in + 0x20);
            cnt_up = 0;
            cnt_lo = 0;
            if (((PrimHdr *)cur_in)->f01 == 0x10) {
                for (i_tri = 0; i_tri < ((PrimHdr *)cur_in)->count; i_tri++) {
                    s32 denom = 1024;
                    float *v0 = vtx_base + tri_src->idx[0] * 4;
                    float *v1 = vtx_base + tri_src->idx[1] * 4;
                    float *v2 = vtx_base + tri_src->idx[2] * 4;
                    s32 le0 = (v0[1] <= y_lo);
                    s32 le1 = (v1[1] <= y_lo);
                    s32 le2 = (v2[1] <= y_lo);
                    s32 ge0 = (v0[1] >= y_hi);
                    s32 ge1 = (v1[1] >= y_hi);
                    s32 ge2 = (v2[1] >= y_hi);
                    s32 state = 0;

                    if (le0 == 1 && le1 == 1 && le2 == 1) {
                        state = 1;
                    }
                    if (ge0 == 1 && ge1 == 1 && ge2 == 1) {
                        state = 2;
                    }
                    if (state == 0) {
                        in0 = 1;
                        in1 = 1;
                        in2 = 1;
                        if (le0 == 0) {
                            in0 = in_tri(v0, triA, triB, triC);
                        }
                        if (le1 == 0) {
                            in1 = in_tri(v1, triA, triB, triC);
                        }
                        if (le2 == 0) {
                            in2 = in_tri(v2, triA, triB, triC);
                        }
                        if (in0 == 1) {
                            if (in1 == 1) {
                                if (in2 == 1) {
                                    state = 1;
                                }
                            }
                        } else {
                            if (in1 == 0) {
                                if (in2 == 0) {
                                    state = 2;
                                }
                            }
                        }
                    }

                    switch (state) {
                    case 0:
                    {
                        s32 iwA, w0, w1, w2;
                        register s32 iwB __asm__("$5");
                        TriDst *t0, *t1, *t2;
                        hit[0] = intersect_edge(v0, v1, triB, triC, iv0, &t0_val);
                        hit[1] = intersect_edge(v1, v2, triB, triC, iv1, &t1_val);
                        hit[2] = intersect_edge(v2, v0, triB, triC, iv2, &t2_val);
                        if (hit[0] + hit[1] + hit[2] != 2) {
                            up_ptr = copy_words(up_ptr, col_src, 3);
                            up_ptr = copy_words(up_ptr, tri_src, 5);
                            cnt_up++;
                        } else if (hit[0] == 0) {
                            w1 = (s32)(t1_val * 1024.0f);
                            iwA = denom - w1;
                            w2 = (s32)(t2_val * 1024.0f);
                            iwB = denom - w2;

                            uv1[0] = (tri_src->uv[2][0] * w1 + tri_src->uv[1][0] * iwA) / denom;
                            uv1[1] = (tri_src->uv[2][1] * w1 + tri_src->uv[1][1] * iwA) / denom;
                            uv2[0] = (tri_src->uv[0][0] * w2 + tri_src->uv[2][0] * iwB) / denom;
                            uv2[1] = (tri_src->uv[0][1] * w2 + tri_src->uv[2][1] * iwB) / denom;
                            col1[0] = (col_src[8] * w1 + col_src[4] * iwA) / denom;
                            col1[1] = (col_src[9] * w1 + col_src[5] * iwA) / denom;
                            col1[2] = (col_src[10] * w1 + col_src[6] * iwA) / denom;
                            col2[0] = (col_src[0] * w2 + col_src[8] * iwB) / denom;
                            col2[1] = (col_src[1] * w2 + col_src[9] * iwB) / denom;
                            col2[2] = (col_src[2] * w2 + col_src[10] * iwB) / denom;

                            copy_vec(vtx_cur, iv1);
                            copy_vec(vtx_cur + 4, iv2);

                            if (in0 == 1) {
                                t0 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t1 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t2 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                cnt_up += 2;
                                cnt_lo += 1;
                            } else {
                                t0 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t1 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t2 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                cnt_up += 1;
                                cnt_lo += 2;
                            }
                            vtx_cur += 8;
                            t0->idx[2] = num_vtx;
                            t0->uv[2] = *(u32 *)uv1;
                            t0->col[2] = *(u32 *)col1;
                            t1->idx[1] = num_vtx;
                            t1->idx[2] = num_vtx + 1;
                            t1->uv[1] = *(u32 *)uv1;
                            t1->uv[2] = *(u32 *)uv2;
                            t1->col[1] = *(u32 *)col1;
                            t1->col[2] = *(u32 *)col2;
                            t2->idx[1] = num_vtx;
                            t2->idx[0] = num_vtx + 1;
                            t2->uv[0] = *(u32 *)uv2;
                            t2->uv[1] = *(u32 *)uv1;
                            t2->col[0] = *(u32 *)col2;
                            t2->col[1] = *(u32 *)col1;
                            num_vtx += 2;
                        } else if (hit[1] == 0) {
                            w0 = (s32)(t0_val * 1024.0f);
                            iwA = denom - w0;
                            w2 = (s32)(t2_val * 1024.0f);
                            iwB = denom - w2;

                            uv0[0] = (tri_src->uv[1][0] * w0 + tri_src->uv[0][0] * iwA) / denom;
                            uv0[1] = (tri_src->uv[1][1] * w0 + tri_src->uv[0][1] * iwA) / denom;
                            uv2[0] = (tri_src->uv[0][0] * w2 + tri_src->uv[2][0] * iwB) / denom;
                            uv2[1] = (tri_src->uv[0][1] * w2 + tri_src->uv[2][1] * iwB) / denom;
                            col0[0] = (col_src[4] * w0 + col_src[0] * iwA) / denom;
                            col0[1] = (col_src[5] * w0 + col_src[1] * iwA) / denom;
                            col0[2] = (col_src[6] * w0 + col_src[2] * iwA) / denom;
                            col2[0] = (col_src[0] * w2 + col_src[8] * iwB) / denom;
                            col2[1] = (col_src[1] * w2 + col_src[9] * iwB) / denom;
                            col2[2] = (col_src[2] * w2 + col_src[10] * iwB) / denom;

                            copy_vec(vtx_cur, iv2);
                            copy_vec(vtx_cur + 4, iv0);

                            if (in1 == 1) {
                                t0 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t1 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t2 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                cnt_up += 2;
                                cnt_lo += 1;
                            } else {
                                t0 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t1 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t2 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                cnt_up += 1;
                                cnt_lo += 2;
                            }
                            vtx_cur += 8;
                            t0->idx[0] = num_vtx;
                            t0->uv[0] = *(u32 *)uv2;
                            t0->col[0] = *(u32 *)col2;
                            t1->idx[2] = num_vtx;
                            t1->idx[0] = num_vtx + 1;
                            t1->uv[0] = *(u32 *)uv0;
                            t1->uv[2] = *(u32 *)uv2;
                            t1->col[0] = *(u32 *)col0;
                            t1->col[2] = *(u32 *)col2;
                            t2->idx[2] = num_vtx;
                            t2->idx[1] = num_vtx + 1;
                            t2->uv[1] = *(u32 *)uv0;
                            t2->uv[2] = *(u32 *)uv2;
                            t2->col[1] = *(u32 *)col0;
                            t2->col[2] = *(u32 *)col2;
                            num_vtx += 2;
                        } else {
                            w0 = (s32)(t0_val * 1024.0f);
                            iwA = denom - w0;
                            w1 = (s32)(t1_val * 1024.0f);
                            iwB = denom - w1;

                            uv0[0] = (tri_src->uv[1][0] * w0 + tri_src->uv[0][0] * iwA) / denom;
                            uv0[1] = (tri_src->uv[1][1] * w0 + tri_src->uv[0][1] * iwA) / denom;
                            uv1[0] = (tri_src->uv[2][0] * w1 + tri_src->uv[1][0] * iwB) / denom;
                            uv1[1] = (tri_src->uv[2][1] * w1 + tri_src->uv[1][1] * iwB) / denom;
                            col0[0] = (col_src[4] * w0 + col_src[0] * iwA) / denom;
                            col0[1] = (col_src[5] * w0 + col_src[1] * iwA) / denom;
                            col0[2] = (col_src[6] * w0 + col_src[2] * iwA) / denom;
                            col1[0] = (col_src[8] * w1 + col_src[4] * iwB) / denom;
                            col1[1] = (col_src[9] * w1 + col_src[5] * iwB) / denom;
                            col1[2] = (col_src[10] * w1 + col_src[6] * iwB) / denom;

                            copy_vec(vtx_cur, iv0);
                            copy_vec(vtx_cur + 4, iv1);

                            if (in2 == 1) {
                                t0 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t1 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                t2 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                cnt_up += 2;
                                cnt_lo += 1;
                            } else {
                                t0 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t1 = (TriDst *)lo_ptr;
                                lo_ptr = copy_words(lo_ptr, col_src, 3);
                                lo_ptr = copy_words(lo_ptr, tri_src, 5);

                                t2 = (TriDst *)up_ptr;
                                up_ptr = copy_words(up_ptr, col_src, 3);
                                up_ptr = copy_words(up_ptr, tri_src, 5);

                                cnt_up += 1;
                                cnt_lo += 2;
                            }
                            vtx_cur += 8;
                            t0->idx[1] = num_vtx;
                            t0->uv[1] = *(u32 *)uv0;
                            t0->col[1] = *(u32 *)col0;
                            t1->idx[0] = num_vtx;
                            t1->idx[1] = num_vtx + 1;
                            t1->uv[0] = *(u32 *)uv0;
                            t1->uv[1] = *(u32 *)uv1;
                            t1->col[0] = *(u32 *)col0;
                            t1->col[1] = *(u32 *)col1;
                            t2->idx[0] = num_vtx;
                            t2->idx[2] = num_vtx + 1;
                            t2->uv[0] = *(u32 *)uv0;
                            t2->uv[2] = *(u32 *)uv1;
                            t2->col[0] = *(u32 *)col0;
                            t2->col[2] = *(u32 *)col1;
                            num_vtx += 2;
                        }
                        break;
                    }

                    case 1:
                        up_ptr = copy_words(up_ptr, col_src, 3);
                        up_ptr = copy_words(up_ptr, tri_src, 5);
                        cnt_up++;
                        break;

                    case 2:
                        lo_ptr = copy_words(lo_ptr, col_src, 3);
                        lo_ptr = copy_words(lo_ptr, tri_src, 5);
                        cnt_lo++;
                        break;
                    }

                    tri_src++;
                    col_src += 0x0C;
                }
            }

            ((PrimHdr *)up_hdr)->count = cnt_up;
            tot_up += cnt_up;
            ((PrimHdr *)lo_hdr)->count = cnt_lo;
            up_hdr = up_ptr;
            tot_lo += cnt_lo;
            lo_hdr = lo_ptr;
            rem_tris -= ((PrimHdr *)cur_in)->count;
            cur_in = (u8 *)tri_src;
        }
    }

    {
        s32 lo_words = (s32)(lo_hdr - lo_buf) / 4;
        u32 *dst;
        u32 *src;
        s32 k;

        a3->num_tris = tot_up;
        a3->offset = 0x20;
        *p_out_upper = a3;

        ((PartHdr *)up_hdr)->offset = 0x20;
        ((PartHdr *)up_hdr)->num_tris = tot_lo;
        dst = (u32 *)(up_hdr + 0x20);
        src = (u32 *)lo_buf;
        for (k = 0; k < lo_words; k++) {
            *dst++ = *src++;
        }
        *p_out_lower = (PartHdr *)up_hdr;
        lo_buf = (u8 *)dst;
    }

    *p_vtx_io = vtx_cur;
    func_002DCF48(a1, a1);
    g_fn_34f0(a1, vtx_base, num_vtx);
    return lo_buf;
}
