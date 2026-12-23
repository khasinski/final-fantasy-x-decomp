/* Two-pass environment-mapped mesh renderer for one model part: back-face and guard-band culls each triangle on
 * VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. The first pass maps the texture by
 * the direction from the model origin to each vertex and shades it by the length of the lit normal; the second pass
 * maps a second texture by the squared view-space normal. */
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];

#include "../../textured_mesh_geometry.h"

extern void *sceDmaGetChan(int);
extern void sceDmaSend(void *, void *);
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
extern void vu0_project_points(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

#include "ovl_qword.h"
#include "ovl_resident.h"

#define WRITE_VERTEX(vf, k) \
    VU0_LQC2(18, 0, normals[tri->normal[k]]); \
    OVL_ENV_DIRECTION(tmp, vertices[tri->vertex[k]]); \
    OVL_NORMALIZE_VF29(tmp); \
    OVL_PUT_ENV_CORNER(vf, p, tmp); \
    p += 2; \
    OVL_PUT_XYZF_AND(vf, p, 160); \
    p++

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void zanmato_draw_blade_reflection(int unused, Entry *entry, Matrix normalMatrix, Matrix model, Matrix envMatrix, Matrix texture,
                   u64 tex0, int alpha, float shade)
{
    Matrix view, screen, camera, transform;
    Vec v, scale, tmp;
    u32 color[4];
    Vec normal;
    void *ch;
    Vec *vertices, *normals, *projected;
    Qword *p;
    Qword *pkt;
    u64 tex;
    int j, k, left, info, cnt, next;
    int bank = 0;
    float *row2, *origin;
    Submesh *sub;
    Group *grp;
    Triangle *tri;

    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);

    /* Setup packet: ALPHA and the first texture. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p = (Qword *)0x70000010;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;
    p = (Qword *)0x70000020;
    p->d[0] = 0x0000008000000048ULL;
    p->d[1] = 0x42;
    p = (Qword *)0x70000030;
    p->d[0] = tex0;
    p->d[1] = 6;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];
    tex = *(u64 *)op_oef2_a_get(&g_effect_oef2_data, 2, 5);

    /* Prefill both scratchpad banks with 20 two-pass triangle packets. */
    for (; bank < 2; bank = next) {
        /* Loop-invariant: hoisted out of the prefill loop, after the second model row. */
        row2 = model[2];
        origin = model[3];
        next = bank + 1;
        p = (bank & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x700001A4;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0xA02DC00000008002ULL;
            p->d[1] = 0x4124124126ULL;
            p++;
            p->d[0] = tex0;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color);
            copy_qword(&p[4], color);
            copy_qword(&p[7], color);
            p += 9;
            p->d[0] = tex;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color);
            copy_qword(&p[4], color);
            copy_qword(&p[7], color);
            p += 9;
        }
    }

    info = 0;
    sceVu0UnitMatrix(view);
    cnt = 0;
    effect_copy_screen_camera_mtx(screen, camera);
    v[0] = 1.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;
    scale[0] = 2.0f;
    scale[1] = 2.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    VU0_SET_I_255();
    OVL_ZERO_VF21_LOAD_2(25, v, 16, scale);
    VU0_SET_GUARD_BAND(20);

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    sub = entry->submesh;
    grp = (Group *)((u8 *)sub + sub->group_offset);
    vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
    normals = (Vec *)((u8 *)sub + sub->normal_offset);
    MMI_COPY_VEC_A3(transform[0], model[0]);
    MMI_COPY_VEC_A3(transform[1], model[1]);
    MMI_COPY_VEC_A3(transform[2], row2);
    transform[3][0] = 0.0f;
    transform[3][1] = 0.0f;
    transform[3][2] = 0.0f;
    transform[3][3] = 1.0f;
    OVL_PROJECT_ORIGIN(transform, origin);
    multiply_matrix(transform, transform, *entry->matrix);
    OVL_LOAD_ROWS4(5, 6, 7, 8, transform);
    v[0] = 128.0f;
    v[1] = 128.0f;
    v[2] = 128.0f;
    v[3] = shade;
    multiply_matrix(transform, envMatrix, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    OVL_LOAD_ROWS3_AND(9, 10, 11, transform, 19, v);
    multiply_matrix(transform, normalMatrix, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    multiply_matrix(transform, screen, transform);
    OVL_LOAD_ROWS4(1, 2, 3, 4, transform);
    v[0] = 0.5f;
    v[1] = 0.5f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    /* The fourth texture row repeats the third, as in retail. */
    OVL_LOAD_ROWS_0122(12, 13, 14, 15, texture);
    VU0_LQC2(26, 0, v);
    projected = Sg_PacketGetPtr();
    vu0_project_points(vertices, projected, sub->points);
    for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
        tri = (Triangle *)(grp + 1);
        if (grp->kind == 16) {
            for (j = 0; j < grp->count; j++, tri++) {
                /* DEBT(ORDER): pointer indexing (&projected[tri->vertex[k]]) flips addu operand order with sll. */
                OVL_FACE_NORMAL(normal, tri->vertex[0] * 16 + (uptr)projected, tri->vertex[1] * 16 + (uptr)projected,
                            tri->vertex[2] * 16 + (uptr)projected);
                if (normal[2] > 0.0f) {
                    continue;
                }
                {
                    u32 clipped;

                    OVL_OFF_SCREEN_BLOCK(clipped);
                    if (clipped != 0) {
                        continue;
                    }
                }
                p += 2;
                WRITE_VERTEX(22, 0);
                WRITE_VERTEX(23, 1);
                WRITE_VERTEX(24, 2);
                p += 10;
                if (++cnt >= 20) {
                    func_002DA610(0, 0);
                    sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
                    cnt = 0;
                    info ^= 1;
                    p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                    pkt = p;
                    p->q = 0;
                    p->w[0] = 0x700001A4;
                    p++;
                }
            }
        }
        if (cnt != 0) {
            pkt->q = 0;
            pkt->w[0] = (cnt * 21) | 0x70000000;
            cnt = 0;
            func_002DA610(0, 0);
            sceDmaSend(ch, (void *)((uptr)pkt | 0x80000000U));
            info ^= 1;
            p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
            pkt = p;
            p->q = 0;
            p->w[0] = 0x700001A4;
            p++;
        }
    }
    func_002DA610(0, 0);
}
