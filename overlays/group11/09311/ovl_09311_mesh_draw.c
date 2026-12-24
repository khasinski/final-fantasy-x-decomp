#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned long u64;

typedef struct {
    u8 pad00[0xC];
    u16 vi[3];
    u16 pad12;
    u16 ni[3];
    u16 pad1A;
} MeshTri; /* size 0x1C */

typedef struct {
    u8 pad00;
    s8 type;
    s16 ntris;
    u8 pad04[0xC];
    MeshTri tris[1];
} MeshGroup;

typedef struct {
    u8 pad00[4];
    s32 groups;
    s32 verts;
    s32 norms;
    s16 nprims;
    s16 nverts;
    s16 nnorms;
} Mesh_09311;

extern u64 g_GsEnvInitPacket[];

extern void *sceDmaGetChan(s32);
extern void sceDmaSend(void *, void *);
extern void vu0_project_points_both(float *, float *, int, float *, float *);
extern void effect_copy_screen_camera_mtx(float *, float *);
extern float bezier_eval_quad(float, float, float, float);
extern double fabs(double);

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#define CORNER(k, vf)                                                                              \
    {                                                                                              \
        float x;                                                                                   \
        float y;                                                                                   \
        float u;                                                                                   \
        float v;                                                                                   \
                                                                                                   \
        p += 3;                                                                                    \
        nv = norm_buf[tri->ni[k]];                                                                 \
        pv = view_buf[tri->vi[k]];                                                                 \
        x = pv[0];                                                                                 \
        y = pv[1];                                                                                 \
        x = x * bezier_eval_quad(0.5f, 1.0f, 1.0f, nv[0]) - min_x;                                    \
        y = y * bezier_eval_quad(0.5f, 1.0f, 1.0f, nv[1]) - min_y;                                    \
        u = x / width;                                                                             \
        v = y / height;                                                                            \
        st[0] = s_min * (1.0f - u) + s_max * u;                                                    \
        st[1] = t_min * (1.0f - v) + t_max * v;                                                    \
        OVL_PUT_STQ(vf, p, st); \
        OVL_PUT_XYZ(vf, p + 2);                                                             \
    }

void mesh_draw_lit_dual_mode(Mesh_09311 *mesh, float *view, float *light, u32 fix, int mode)
{
    float m00[16];
    float m40[16];
    float m80[16];
    float mC0[16];
    float st[4];
    float nrm[4];
    u32 color[4];
    float face[4];
    float *nv;
    float *pv;
    s32 info;
    void *ch;
    s16 *nsrc;
    float (*proj_buf)[4];
    float (*view_buf)[4];
    float (*norm_buf)[4];
    MeshGroup *grp;
    int cnt;
    Qword *p;
    Qword *pkt;
    u64 alpha;
    int next_x;
    int j;
    int i = 0;
    /* DEBT(REG): retail keeps the triangle cursor in s0 and the normal pointer in s1. */
    register MeshTri *tri __asm__("$16");
    s16 *src;
    float *dst;
    float (*vert_buf)[4];
    float (*uv_buf)[4];
    float min_x, max_x, min_y, max_y;
    float s_min, s_max, t_min, t_max;
    float width, height;
    int remaining;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000013;
    p++;

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;
        s32 tbp;

        p->q = 0;
        p->d[0] = 0xB08B400000008001ULL;
        p->d[1] = 0x0EEE535136EEULL;
        p++;

        p->d[0] = 0x0A0800D0ULL;
        p->d[1] = 0x4CULL;
        p++;

        p->d[0] = 0x0003000DULL;
        p->d[1] = 0x47ULL;
        p++;

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->d[0] = (u64)(tbp | (8 << 14) | (9 << 26)) | ((u64)9 << 30);
        p++;
    }

    p->w[0] = 0;
    p->w[1] = 0;
    p++;

    p->w[0] = 0x80;
    p->w[1] = 0x80;
    p->w[2] = 0x80;
    p->w[3] = 0x80;
    p++;

    p->w[0] = 0x6FF8;
    p->w[1] = 0x72F8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0x2000;
    p->w[1] = 0x1A00;
    p++;

    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->d[0] = 0;
    p->d[1] = 0x3FULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[4];
    p->d[1] = 0x4CULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008006ULL;
    p->d[1] = 0xE;
    p++;
    p->d[0] = 0x50000;
    p->d[1] = 0x47;
    p++;
    p->d[0] = 0x21;
    p->d[1] = 0x14;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 0x4E;
    p++;
    p->d[0] = 0x067C007FC00AULL;
    p->d[1] = 8;
    p++;
    p->d[0] = 0x8000008080ULL;
    p->d[1] = 0x3B;
    p++;
    p->d[0] = 1;
    p->d[1] = 0x45;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    alpha = (u64)fix << 32;
    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x80;
    for (; i < 2; i = next_x) {
        next_x = i + 1;
        p = (i & 1) == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
        p->q = 0;
        p->w[0] = 0x7000000C;
        p++;
        /* One packet bank per pass; retail counts the bank loop down to -1. */
        for (j = 0; j >= 0; j--) {
            u64 giftag = 0xB02DC00000008001ULL;
            u64 regs = 0x05125125126EULL;
            u64 alphareg = 0x42;
            u64 rgbaq = 0x664A21A00ULL;
            u32 *c = color;

            p->q = 0;
            p->d[0] = giftag;
            p->d[1] = regs;
            p++;
            p->d[0] = alpha | 0x64;
            p->d[1] = alphareg;
            p++;
            p->d[0] = rgbaq;
            p++;
            copy_qword(&p[1], c);
            copy_qword(&p[4], c);
            copy_qword(&p[7], c);
            p += 9;
        }
    }

    ch = sceDmaGetChan(2);
    cnt = 0;
    effect_copy_screen_camera_mtx(m00, m40);
    info = 0;
    st[2] = 1.0f;
    st[3] = 0.0f;
    nrm[3] = 1.0f;
    /* DEBT(ORDER): retail builds I = 255.0f in a3 right before the ctc2. */
    VU0_SET_I_255();
    OVL_ZERO_VF21();
    VU0_SET_GUARD_BAND(20);
    VU0_LQC2(5, 0, light);
    VU0_LQC2(6, 16, light);
    VU0_LQC2(7, 32, light);
    VU0_LQC2(8, 48, light);
    grp = (MeshGroup *)((u8 *)mesh + mesh->groups);
    src = (s16 *)((u8 *)mesh + mesh->verts);
    {
        nsrc = (s16 *)((u8 *)mesh + mesh->norms);

        pkt = (Qword *)0x70000100;
        p = (Qword *)0x70000110;
        OVL_MUL_MATRIX_VF31(mC0, m40, view);
        OVL_MUL_MATRIX_VF31(m80, m00, mC0);
        VU0_LOAD_MATRIX_ROWS(m80);
        mC0[12] = 0.0f;
        mC0[13] = 0.0f;
        mC0[14] = 0.0f;
        proj_buf = (void *)Sg_PacketGetPtr();
        view_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x10000);
        vert_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x20000);
        uv_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x30000);
        norm_buf = (float (*)[4])((u8 *)Sg_PacketGetPtr() + 0x40000);
        if (mode == 1) {
            pv = vert_buf[0];
            for (i = 0; i < mesh->nverts; i++) {
                pv[0] = src[i * 3 + 0];
                pv[1] = src[i * 3 + 1];
                pv[2] = src[i * 3 + 2];
                pv[3] = 1.0f;
                pv += 4;
            }
            vu0_project_points_both(vert_buf[0], proj_buf[0], mesh->nverts, view_buf[0], mC0);
            nrm[3] = 1.0f;
            dst = norm_buf[0];
            for (i = 0; i < mesh->nnorms; i++) {
                s16 *nv = &nsrc[i * 3];

                nrm[0] = nv[0] * (1.0f / 4096.0f);
                nrm[1] = nv[1] * (1.0f / 4096.0f);
                nrm[2] = nv[2] * (1.0f / 4096.0f);
                OVL_XFORM_VF18(dst, nrm);
                dst[0] = fabs(dst[0]);
                dst[1] = fabs(dst[1]);
                dst += 4;
            }
        }
    }

    min_x = 100000.0f;
    max_x = -100000.0f;
    min_y = 100000.0f;
    max_y = -100000.0f;
    {
    pv = view_buf[0];
    for (i = 0; i < mesh->nverts; i++) {
        float vx = pv[0];
        float vy = pv[1];

        if (vx < min_x) {
            min_x = vx;
        }
        if (max_x < vx) {
            max_x = vx;
        }
        if (vy < min_y) {
            min_y = vy;
        }
        if (max_y < vy) {
            max_y = vy;
        }
        pv += 4;
    }
    }
    width = max_x - min_x;
    height = max_y - min_y;
    {
        float *ps = proj_buf[0];
        float *pd = uv_buf[0];

        s_min = t_min = 1.0f;
        s_max = t_max = -1.0f;
        for (i = 0; i < mesh->nverts; i++) {
            float ux = (ps[0] - 1792.0f) * (1.0f / 512.0f);
            float uy = (ps[1] - 1840.0f) * (1.0f / 512.0f);

            pd[0] = ux;
            pd[1] = uy;
            if (ux < s_min) {
                s_min = ux;
            }
            if (s_max < ux) {
                s_max = ux;
            }
            if (uy < t_min) {
                t_min = uy;
            }
            if (t_max < uy) {
                t_max = uy;
            }
            ps += 4;
            pd += 4;
        }
    }

    for (remaining = mesh->nprims; remaining > 0; remaining -= grp->ntris, grp = (MeshGroup *)tri) {
        tri = grp->tris;
        if (grp->type == 1) {
            for (i = 0; i < grp->ntris; i++, tri++) {
                /* DEBT(ORDER): pointer indexing (&proj_buf[tri->vi[k]]) flips addu operand order with sll. */
                OVL_FACE_NORMAL(face, tri->vi[0] * 16 + (uptr)proj_buf, tri->vi[1] * 16 + (uptr)proj_buf, tri->vi[2] * 16 + (uptr)proj_buf);
                if (face[2] < 0.0f) {
                    continue;
                }
                {
                    u32 clipped;

                    OVL_OFF_SCREEN_BLOCK(clipped);
                    if (clipped != 0) {
                        continue;
                    }
                }
                CORNER(0, 22);
                CORNER(1, 23);
                CORNER(2, 24);
                p += 3;
                if (++cnt >= 1) {
                    sceGsSyncPath(0, 0);
                    sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
                    cnt = 0;
                    info = (info + 1) & 1;
                    p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
                    pkt = p;
                    p->q = 0;
                    p->w[0] = 0x7000000C;
                    p++;
                }
            }
        }
        if (cnt != 0) {
            pkt->q = 0;
            pkt->w[0] = (cnt * 12) | 0x70000000;
            cnt = 0;
            sceGsSyncPath(0, 0);
            sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
            info = (info + 1) & 1;
            p = info == 0 ? (Qword *)0x70000100 : (Qword *)0x70002100;
            pkt = p;
            p->q = 0;
            p->w[0] = 0x7000000C;
            p++;
        }
    }

    sceGsSyncPath(0, 0);
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xE;
    p++;
    p->d[0] = 0;
    p->d[1] = 0x45;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
