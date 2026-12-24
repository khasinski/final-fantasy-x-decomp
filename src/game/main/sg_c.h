#ifndef FFX_SG_C_H
#define FFX_SG_C_H

/* C versions of the handwritten loops of the Sg model library, for compilers that do not target the EE. Used by
 * sg_1238B0.c (vertices) and chr_124058.c (normals). */
#include "vu0.h"
#include "ffx/chr_cmd.h"

/* ---- expansion of indexed vertices into packets for VU1 ---- */

/* One vertex of the source: indices into the two tables, or with bit 15 the distance back in the packet, both in
 * quadwords, and the texture coordinates */
typedef struct {
    u16 position, normal;
    u16 s, t;
} SgPackedVertex;

/* One vertex of the packet. count is only written for the first vertex of a strip. */
typedef struct {
    u32 s, t;
    u32 unused;
    u32 count;
    Vu0Vec normal, position;
} SgExpandedVertex;

#define SG_VERTEX_REPEAT 0x8000

static inline void sgExpandVertex(SgExpandedVertex *out, const SgPackedVertex *in)
{
    const Vu0Vec *position = (const Vu0Vec *)g_SgVtexTable + in->position;
    const Vu0Vec *normal = (const Vu0Vec *)g_SgNormTable + in->normal;
    Vu0Vec p, n;

    if (in->position & SG_VERTEX_REPEAT) {
        position = &out->position - (in->position & 0x7FFF);
    }
    if (in->normal & SG_VERTEX_REPEAT) { /* counted from the start of this vertex */
        normal = (const Vu0Vec *)out - (in->normal & 0x7FFF);
    }
    p = vu0m_load(position);
    n = vu0m_load(normal);
    out->position = p;
    out->normal = n;
    out->s = in->s;
    out->t = in->t;
}

/* ---- skinning: one bone of an envelope ---- */

/* m * v without the translation (point = 0) or with it, and w = 1. In the original the w of an unweighted normal, and the
 * factor of the translation of an unweighted point with 8-bit weights, are left over in registers; both are 1 there. */
static inline Vu0Vec sgEnvelopeTransform(const Vu0Vec *row, const u16 *v, int point)
{
    Vu0Vec r = vu0m_xform(row, (float)(s16)v[0], (float)(s16)v[1], (float)(s16)v[2], point ? 1.0f : 0.0f);

    r.f[3] = 1.0f;
    return r;
}

/* *dst = r.xyz * weight, or *dst += it; w = 1 */
static inline void sgEnvelopeStore(Vec4 *dst, Vu0Vec r, float weight, int add)
{
    r = vu0m_scalev(r, weight, 3);
    if (add) {
        r = vu0m_addv(r, vu0m_load(dst), 3);
    }
    vu0m_store(dst, r);
}

/* Records with 8-bit weights. First a count and the vertices of this bone alone: x, y, z, index. Then blocks for the
 * vertices that this bone starts, up to the count 0xFFFF, and blocks for those that it adds to. A block has a count, a
 * page of 256 vertices, and entries x, y, z, index << 8 | weight. */
static inline void sgEnvelope8(const u16 *records, Vec4 *dst, const Vec4 *matrix, int point)
{
    Vu0Vec row[4];
    int count;
    int add;

    __builtin_memcpy(row, matrix, (point ? 4 : 3) * sizeof(Vu0Vec));
    if (!point) {
        row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    }
    count = records[0];
    for (records += 2; count != 0; count--, records += 4) {
        vu0m_store(&dst[records[3]], sgEnvelopeTransform(row, records, point));
    }
    for (add = 0; add < 2; add++) {
        while (records[0] != 0xFFFF) {
            Vec4 *page = dst + records[1] * 256;

            count = records[0];
            records += 2;
            if (count == 0) { /* also ends the list */
                break;
            }
            for (; count != 0; count--, records += 4) {
                sgEnvelopeStore(&page[records[3] >> 8], sgEnvelopeTransform(row, records, point),
                                (float)(records[3] & 0xFF) / 255.0f, add);
            }
        }
        records += 2;
    }
}

/* Records with 16-bit weights in 1/10000. The three lists have one count each. The entries of the last two have five
 * halfwords: x, y, z, and index and weight, which are the other way round for normals. */
static inline void sgEnvelope16(const u16 *records, Vec4 *dst, const Vec4 *matrix, int point)
{
    int indexAt = point ? 3 : 4;
    int weightAt = point ? 4 : 3;
    Vu0Vec row[4];
    int count;
    int add;

    __builtin_memcpy(row, matrix, (point ? 4 : 3) * sizeof(Vu0Vec));
    if (!point) {
        row[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    }
    count = records[0];
    for (records += 2; count != 0; count--, records += 4) {
        vu0m_store(&dst[records[3]], sgEnvelopeTransform(row, records, point));
    }
    for (add = 0; add < 2; add++) {
        count = *records++;
        for (; count != 0; count--, records += 5) {
            sgEnvelopeStore(&dst[records[indexAt]], sgEnvelopeTransform(row, records, point),
                            (float)records[weightAt] * 0.0001f, add);
        }
    }
}

#endif
