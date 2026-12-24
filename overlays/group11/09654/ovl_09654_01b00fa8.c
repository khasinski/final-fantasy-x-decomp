#include "ffx/model_work.h"
#include "vu0.h"

#include "ffx/mdc_model.h"

#include "ovl_resident.h"
#include "p1_overlay.h"
#include "../../textured_mesh_geometry.h"

/* A triangle of the halves: three colors, then the first 20 bytes of a Triangle */
typedef struct {
    u32 col[3];
    u16 vertex[3];
    u16 unused12;
    u32 uv[3];
} CutTriangle;

struct Chr;
extern s32 mesh_light_project_bounds(MdcHdr *, void *, void *, float *, float *, void *, void *);
extern void vu0_transform_points(void *, void *, s32);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline u8 *copy_words(u8 *dst, void *src, s32 count)
{
    u32 *to = (u32 *)dst;
    u32 *from = (u32 *)src;
    s32 i;
    for (i = 0; i < count; i++) {
        *to++ = *from++;
    }
    return (u8 *)to;
}

/* The colors, then the vertex numbers and texture coordinates */
static inline u8 *copy_triangle(u8 *dst, u8 *colors, Triangle *tri)
{
    dst = copy_words(dst, colors, 3);
    return copy_words(dst, tri, 5);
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
    float low, high;

    if (p1[0] < p2[0]) {
        low = p1[0];
        high = p2[0];
    } else {
        low = p2[0];
        high = p1[0];
    }
    if (pt[0] < low) {
        return 0;
    }
    if (pt[0] > high) {
        return 0;
    }

    if (p1[1] < p2[1]) {
        low = p1[1];
        high = p2[1];
    } else {
        low = p2[1];
        high = p1[1];
    }
    if (pt[1] < low) {
        return 0;
    }
    if (pt[1] > high) {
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

/* (a * weight + b * (whole - weight)) / whole */
static inline s32 blend(s32 a, s32 b, s32 weight, s32 whole)
{
    return (a * weight + b * (whole - weight)) / whole;
}

#define BLEND_UV(out, a, b, weight, whole) \
    (out)[0] = blend((a)[0], (b)[0], weight, whole); \
    (out)[1] = blend((a)[1], (b)[1], weight, whole)

/* Of the corners a and b of the triangle; the alpha stays 0x80. */
#define BLEND_COLOR(out, colors, a, b, weight, whole) \
    (out)[0] = blend((colors)[(a) * 4], (colors)[(b) * 4], weight, whole); \
    (out)[1] = blend((colors)[(a) * 4 + 1], (colors)[(b) * 4 + 1], weight, whole); \
    (out)[2] = blend((colors)[(a) * 4 + 2], (colors)[(b) * 4 + 2], weight, whole)

#define HALF_HEADER_SIZE 0x20    /* a Submesh and padding, the groups follow */

void *zanmato_slice_target_mesh(
    void *chr,
    void *matrix,
    void *lightMatrix,
    Submesh *outMesh,
    float **vertexBuffer,
    Submesh **upperMesh,
    Submesh **lowerMeshOut,
    float *planeY,
    float *height)
{
    float minV[4];
    float maxV[4];
    float triA[4];
    float triB[4];
    float triC[4];
    float cutPoint0[4];
    float cutPoint1[4];
    float cutPoint2[4];
    u16 cutUv0[2];
    u16 cutUv1[2];
    u16 cutUv2[2];
    u8 cutColor0[4];
    u8 cutColor1[4];
    u8 cutColor2[4];
    s32 hit[3];
    float cutPlace0;    /* of the cut on edge 0-1, 0 at corner 0 and 1 at corner 1 */
    float cutPlace1;
    float cutPlace2;

    MdcModelEntry *entry;
    MdcHdr *mdc;
    Group *group;
    u8 *upperGroup;
    u8 *lowerGroup;
    u8 *lowerEnd;
    float *vertices;
    float *vertexEnd;
    u8 *lowerMesh;
    s32 facesLeft;
    s32 points;
    s32 upperFaces;
    s32 lowerFaces;
    s32 upperCount;
    s32 lowerCount;
    s32 triIndex;
    s32 above0, above1, above2;
    u8 *colors;
    float halfHeight, halfGap, midY, cutFrom, cutTo;
    s32 partIndex;

    upperGroup = (u8 *)outMesh + HALF_HEADER_SIZE;
    mdc = Sg_PacketGetPtr();
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    upperFaces = 0;
    above0 = 1;
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    above1 = 1;
    op_mdc_all_make_delhide(mdc, chr, 1, 0);
    above2 = 1;

    vertices = *vertexBuffer;
    lowerMesh = (u8 *)mdc + 0x50000;
    colors = (u8 *)mdc + 0xA0000;
    points = mesh_light_project_bounds(mdc, matrix, vertices, minV, maxV, lightMatrix, colors);

    halfHeight = (maxV[1] - minV[1]) * 0.5f;
    vertexEnd = vertices + points * 4;
    lowerGroup = lowerMesh;
    lowerFaces = 0;
    halfGap = op_random_p(halfHeight * 0.3f) + 10.0f + halfHeight * 0.05f;
    cutColor0[3] = 0x80;
    cutColor1[3] = 0x80;
    cutColor2[3] = 0x80;

    midY = minV[1] + halfHeight;
    *planeY = -(minV[1] + halfHeight * 0.5f);
    *height = midY;
    cutFrom = midY - halfGap;
    cutTo = midY + halfGap;
    triA[0] = minV[0];
    triA[1] = cutFrom;
    triB[0] = maxV[0];
    triB[1] = cutFrom;
    triC[0] = minV[0];
    triC[1] = cutTo;

    entry = mdc->entries;
    for (partIndex = 0; partIndex < (s32)mdc->count; entry++, partIndex++) {
        Submesh *part = (Submesh *)entry->pkt;
        group = (Group *)((u8 *)part + part->group_offset);
        facesLeft = part->faces;

        while (facesLeft > 0) {
            u8 *upperEnd;
            Triangle *tri;

            upperEnd = copy_words(upperGroup, group, 8);
            lowerEnd = copy_words(lowerGroup, group, 8);

            tri = (Triangle *)(group + 1);
            upperCount = 0;
            lowerCount = 0;
            if (group->kind == 0x10) {
                for (triIndex = 0; triIndex < group->count; triIndex++) {
                    s32 whole = 1024;
                    float *corner0 = vertices + tri->vertex[0] * 4;
                    float *corner1 = vertices + tri->vertex[1] * 4;
                    float *corner2 = vertices + tri->vertex[2] * 4;
                    s32 inUpper0 = (corner0[1] <= cutFrom);
                    s32 inUpper1 = (corner1[1] <= cutFrom);
                    s32 inUpper2 = (corner2[1] <= cutFrom);
                    s32 inLower0 = (corner0[1] >= cutTo);
                    s32 inLower1 = (corner1[1] >= cutTo);
                    s32 inLower2 = (corner2[1] >= cutTo);
                    s32 state = 0;      /* 0: cut in two, 1: in the upper half, 2: in the lower half */

                    if (inUpper0 == 1 && inUpper1 == 1 && inUpper2 == 1) {
                        state = 1;
                    }
                    if (inLower0 == 1 && inLower1 == 1 && inLower2 == 1) {
                        state = 2;
                    }
                    if (state == 0) {
                        above0 = 1;
                        above1 = 1;
                        above2 = 1;
                        if (inUpper0 == 0) {
                            above0 = in_tri(corner0, triA, triB, triC);
                        }
                        if (inUpper1 == 0) {
                            above1 = in_tri(corner1, triA, triB, triC);
                        }
                        if (inUpper2 == 0) {
                            above2 = in_tri(corner2, triA, triB, triC);
                        }
                        if (above0 == 1) {
                            if (above1 == 1) {
                                if (above2 == 1) {
                                    state = 1;
                                }
                            }
                        } else {
                            if (above1 == 0) {
                                if (above2 == 0) {
                                    state = 2;
                                }
                            }
                        }
                    }

                    switch (state) {
                    case 0:
                    {
                        s32 weight0, weight1, weight2;
                        CutTriangle *pairFirst, *pairSecond;   /* of the half with two corners */
                        CutTriangle *single;                   /* of the other half */
                        hit[0] = intersect_edge(corner0, corner1, triB, triC, cutPoint0, &cutPlace0);
                        hit[1] = intersect_edge(corner1, corner2, triB, triC, cutPoint1, &cutPlace1);
                        hit[2] = intersect_edge(corner2, corner0, triB, triC, cutPoint2, &cutPlace2);
                        if (hit[0] + hit[1] + hit[2] != 2) {
                            upperEnd = copy_triangle(upperEnd, colors, tri);
                            upperCount++;
                        } else if (hit[0] == 0) {
                            weight1 = (s32)(cutPlace1 * 1024.0f);
                            weight2 = (s32)(cutPlace2 * 1024.0f);

                            BLEND_UV(cutUv1, tri->uv[2], tri->uv[1], weight1, whole);
                            BLEND_UV(cutUv2, tri->uv[0], tri->uv[2], weight2, whole);
                            BLEND_COLOR(cutColor1, colors, 2, 1, weight1, whole);
                            BLEND_COLOR(cutColor2, colors, 0, 2, weight2, whole);

                            copy_vec(vertexEnd, cutPoint1);
                            copy_vec(vertexEnd + 4, cutPoint2);

                            if (above0 == 1) {
                                pairFirst = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                pairSecond = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                single = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                upperCount += 2;
                                lowerCount += 1;
                            } else {
                                pairFirst = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                pairSecond = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                single = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                upperCount += 1;
                                lowerCount += 2;
                            }
                            vertexEnd += 8;
                            pairFirst->vertex[2] = points;
                            pairFirst->uv[2] = *(u32 *)cutUv1;
                            pairFirst->col[2] = *(u32 *)cutColor1;
                            pairSecond->vertex[1] = points;
                            pairSecond->vertex[2] = points + 1;
                            pairSecond->uv[1] = *(u32 *)cutUv1;
                            pairSecond->uv[2] = *(u32 *)cutUv2;
                            pairSecond->col[1] = *(u32 *)cutColor1;
                            pairSecond->col[2] = *(u32 *)cutColor2;
                            single->vertex[1] = points;
                            single->vertex[0] = points + 1;
                            single->uv[0] = *(u32 *)cutUv2;
                            single->uv[1] = *(u32 *)cutUv1;
                            single->col[0] = *(u32 *)cutColor2;
                            single->col[1] = *(u32 *)cutColor1;
                            points += 2;
                        } else if (hit[1] == 0) {
                            weight0 = (s32)(cutPlace0 * 1024.0f);
                            weight2 = (s32)(cutPlace2 * 1024.0f);

                            BLEND_UV(cutUv0, tri->uv[1], tri->uv[0], weight0, whole);
                            BLEND_UV(cutUv2, tri->uv[0], tri->uv[2], weight2, whole);
                            BLEND_COLOR(cutColor0, colors, 1, 0, weight0, whole);
                            BLEND_COLOR(cutColor2, colors, 0, 2, weight2, whole);

                            copy_vec(vertexEnd, cutPoint2);
                            copy_vec(vertexEnd + 4, cutPoint0);

                            if (above1 == 1) {
                                pairFirst = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                pairSecond = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                single = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                upperCount += 2;
                                lowerCount += 1;
                            } else {
                                pairFirst = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                pairSecond = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                single = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                upperCount += 1;
                                lowerCount += 2;
                            }
                            vertexEnd += 8;
                            pairFirst->vertex[0] = points;
                            pairFirst->uv[0] = *(u32 *)cutUv2;
                            pairFirst->col[0] = *(u32 *)cutColor2;
                            pairSecond->vertex[2] = points;
                            pairSecond->vertex[0] = points + 1;
                            pairSecond->uv[0] = *(u32 *)cutUv0;
                            pairSecond->uv[2] = *(u32 *)cutUv2;
                            pairSecond->col[0] = *(u32 *)cutColor0;
                            pairSecond->col[2] = *(u32 *)cutColor2;
                            single->vertex[2] = points;
                            single->vertex[1] = points + 1;
                            single->uv[1] = *(u32 *)cutUv0;
                            single->uv[2] = *(u32 *)cutUv2;
                            single->col[1] = *(u32 *)cutColor0;
                            single->col[2] = *(u32 *)cutColor2;
                            points += 2;
                        } else {
                            weight0 = (s32)(cutPlace0 * 1024.0f);
                            weight1 = (s32)(cutPlace1 * 1024.0f);

                            BLEND_UV(cutUv0, tri->uv[1], tri->uv[0], weight0, whole);
                            BLEND_UV(cutUv1, tri->uv[2], tri->uv[1], weight1, whole);
                            BLEND_COLOR(cutColor0, colors, 1, 0, weight0, whole);
                            BLEND_COLOR(cutColor1, colors, 2, 1, weight1, whole);

                            copy_vec(vertexEnd, cutPoint0);
                            copy_vec(vertexEnd + 4, cutPoint1);

                            if (above2 == 1) {
                                pairFirst = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                pairSecond = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                single = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                upperCount += 2;
                                lowerCount += 1;
                            } else {
                                pairFirst = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                pairSecond = (CutTriangle *)lowerEnd;
                                lowerEnd = copy_triangle(lowerEnd, colors, tri);

                                single = (CutTriangle *)upperEnd;
                                upperEnd = copy_triangle(upperEnd, colors, tri);

                                upperCount += 1;
                                lowerCount += 2;
                            }
                            vertexEnd += 8;
                            pairFirst->vertex[1] = points;
                            pairFirst->uv[1] = *(u32 *)cutUv0;
                            pairFirst->col[1] = *(u32 *)cutColor0;
                            pairSecond->vertex[0] = points;
                            pairSecond->vertex[1] = points + 1;
                            pairSecond->uv[0] = *(u32 *)cutUv0;
                            pairSecond->uv[1] = *(u32 *)cutUv1;
                            pairSecond->col[0] = *(u32 *)cutColor0;
                            pairSecond->col[1] = *(u32 *)cutColor1;
                            single->vertex[0] = points;
                            single->vertex[2] = points + 1;
                            single->uv[0] = *(u32 *)cutUv0;
                            single->uv[2] = *(u32 *)cutUv1;
                            single->col[0] = *(u32 *)cutColor0;
                            single->col[2] = *(u32 *)cutColor1;
                            points += 2;
                        }
                        break;
                    }

                    case 1:
                        upperEnd = copy_triangle(upperEnd, colors, tri);
                        upperCount++;
                        break;

                    case 2:
                        lowerEnd = copy_triangle(lowerEnd, colors, tri);
                        lowerCount++;
                        break;
                    }

                    tri++;
                    colors += 0x0C;
                }
            }

            ((Group *)upperGroup)->count = upperCount;
            upperFaces += upperCount;
            ((Group *)lowerGroup)->count = lowerCount;
            upperGroup = upperEnd;
            lowerFaces += lowerCount;
            lowerGroup = lowerEnd;
            facesLeft -= group->count;
            group = (Group *)tri;
        }
    }

    {
        s32 lowerWords = (s32)(lowerGroup - lowerMesh) / 4;
        u32 *dst;
        u32 *src;
        s32 k;

        outMesh->faces = upperFaces;
        outMesh->group_offset = HALF_HEADER_SIZE;
        *upperMesh = outMesh;

        ((Submesh *)upperGroup)->group_offset = HALF_HEADER_SIZE;
        ((Submesh *)upperGroup)->faces = lowerFaces;
        dst = (u32 *)(upperGroup + HALF_HEADER_SIZE);
        src = (u32 *)lowerMesh;
        for (k = 0; k < lowerWords; k++) {
            *dst++ = *src++;
        }
        *lowerMeshOut = (Submesh *)upperGroup;
        lowerMesh = (u8 *)dst;
    }

    *vertexBuffer = vertexEnd;
    sceVu0InversMatrix(matrix, matrix);
    vu0_transform_points(matrix, vertices, points);
    return lowerMesh;
}