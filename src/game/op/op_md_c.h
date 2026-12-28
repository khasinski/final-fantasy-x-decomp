#ifndef FFX_OP_MD_C_H
#define FFX_OP_MD_C_H

/* C versions of the macros in op_md_vu0.h, for compilers that do not target the EE. The asm there is one written-out
 * loop per primitive type; here one face reader and one packet writer serve all of them, selected by the MD_ flags.
 *
 * Common to all drawers: the clip bounds are in $vf27-$vf29 (OP_MD_LOAD_CLIP_BOUNDS), vtx holds a projected vertex
 * (x / w, y / w, z / w, 1 / w) per index, and the packets are built in two scratchpad buffers behind the
 * ModelRenderScratch, one filled while the other is sent. */
#include "vu0.h"
#include "op_vu0.h"
#include "op_md_scratch.h"
#include "ffx/dma_channel.h"
#include "ffx/model_draw.h"

enum {
    MD_QUAD = 0x1,          /* four vertices; the first two get the "no drawing kick" bit */
    MD_TEX = 0x2,           /* texture coordinates */
    MD_NORMAL = 0x4,        /* the record has normal indices */
    MD_LIT = MD_NORMAL | 0x8, /* rows[normal index] = light colour */
    MD_FOG = 0x10,          /* rows[vertex index].z = colour scale, .w = fog value */
    MD_ENV = MD_NORMAL | MD_TEX | 0x20, /* texture coordinates from the reflection map table */
    MD_FLAT = 0x40,         /* OmdFlatTriangle records, which have no colours */
    MD_PRIM_COLOR = 0x80,   /* colour of the primitive from OP_MD_UNPACK_PRIM_COLOR (else 0x80 for MD_FLAT) */
    MD_CLOCKWISE = 0x100,   /* the visible side is the other one */
    MD_WIDE_VERTEX = 0x200, /* vertices of OP_MD_TRANSFORM_VERTS: 0x20 bytes, with the fog value */
    MD_FACE20 = 0x400,      /* OmdTriangle20 records, 9 quadwords of packet per face */
    MD_OVERLAY = 0x800,     /* second quadword of the projected vertex holds UV offsets */
};

#define MD_BATCH_FACES 8
#define MD_BATCH_CLIP_VERTICES 20
#define MD_ONE8_CHAIN_LIMIT 0xF0000 /* start another DMA tag when a chain reaches this size */
#define MD_NO_KICK 0x8000
#define MD_TAG_EOP 0x8000 /* end of packet, above the number of loops in a GIF tag */
#define MD_BUCKET_DEPTH 0x3000 /* depth of one bucket of the ordering table, 28.4 */

/* CHCR of a DMA channel */
#define MD_DMA_START 0x100
#define MD_DMA_SEND_CHAIN (MD_DMA_START | 0x5) /* from memory, tags in the packet */

/* Scratchpad behind the ModelRenderScratch: the table of MD_ENV and two packet buffers */
#define MD_ENV_TABLE 0x400
#define MD_BUFFERS 0x800
#define MD_BUFFER_SIZE 0x800
#define MD_BUFFER_SIZE_OT 0x1000 /* ordering table and one8 */

/* One face of any record type */
typedef struct {
    u32 color[4];
    u32 uv[4]; /* u in the low half, v in the high half */
    u16 v[4], n[4];
} OpMdFace;

/* ---- DMA ---- */

/* Waits until the channel is idle and returns its CHCR */
static inline u32 opMdWaitDma(DmaChannel *channel)
{
    u32 control;

    do {
        control = channel->chcr.word;
    } while (control & MD_DMA_START);
    return control;
}

/* control is the value from opMdWaitDma. The strip ends with a chain in main memory. */
static inline void opMdStartGifChain(u32 address, u32 control)
{
    if (DMA_GIF_CHANNEL->tadr != 0xFFFFFFFFU) {
        DMA_GIF_CHANNEL->tadr = address;
    }
    DMA_GIF_CHANNEL->qwc = 0;
    DMA_GIF_CHANNEL->chcr.word = (control & ~0xCU) | MD_DMA_SEND_CHAIN;
}

static inline void opMdStartGif(const void *chain, u32 control)
{
    opMdStartGifChain(DMA_SCRATCHPAD_ADDR(chain), control);
}

/* Copies qwc quadwords from the scratchpad to memory. The transfer runs on after the return. */
static inline void opMdCopyFromSpr(const void *scratch, void *memory, u32 qwc)
{
    opMdWaitDma(DMA_FROM_SPR_CHANNEL);
    DMA_FROM_SPR_CHANNEL->sadr = (u32)(uptr)scratch;
    DMA_FROM_SPR_CHANNEL->madr = (u32)(uptr)memory;
    DMA_FROM_SPR_CHANNEL->qwc = qwc;
    DMA_FROM_SPR_CHANNEL->chcr.word = MD_DMA_START;
}

/* Bucket of the ordering table for a depth: 0..0xFFF */
static inline OpChain10 *opMdBucket(void *table, s32 depth)
{
    return (OpChain10 *)table + (depth < 0 ? 0 : depth > 0xFFF ? 0xFFF : depth);
}

/* Appends to the bucket a packet that starts with its own DMA tag. The packet can still be in the scratchpad: written
 * is where it is now, address where it will be. */
static inline void opMdLinkPacket(OpChain10 *bucket, void *written, void *address)
{
    OpChain10 *last = bucket->last;

    bucket->last = address;
    last->next = address;
    __builtin_memcpy((u8 *)written + __builtin_offsetof(OpChain10, next), &(void *){ bucket + 1 }, sizeof(void *));
}

/* ---- faces ---- */

/* Reads one record and returns the next one */
static inline const u8 *opMdReadFace(const u8 *record, int form, OpMdFace *face)
{
    int corners = form & MD_QUAD ? 4 : 3;

    if (form & MD_FLAT) {
        const OmdFlatTriangle *flat = (const OmdFlatTriangle *)record;

        __builtin_memcpy(face->v, flat->v, 3 * sizeof(u16));
        __builtin_memcpy(face->uv, flat->uv, 3 * sizeof(u32));
        __builtin_memcpy(face->n, flat->n, 3 * sizeof(u16));
        return record + sizeof(OmdFlatTriangle);
    }
    /* all others start with the vertex colours */
    __builtin_memcpy(face->color, record, corners * sizeof(u32));
    if (form & MD_QUAD) {
        if (form & MD_TEX) {
            const OmdGT4 *quad = (const OmdGT4 *)record;

            __builtin_memcpy(face->v, quad->v, sizeof(quad->v));
            __builtin_memcpy(face->uv, quad->uv, sizeof(quad->uv));
            if (form & MD_NORMAL) {
                __builtin_memcpy(face->n, ((const OmdGT4L *)record)->normal, 4 * sizeof(u16));
                return record + sizeof(OmdGT4L);
            }
            return record + sizeof(OmdGT4);
        }
        __builtin_memcpy(face->v, ((const OmdG4 *)record)->v, 4 * sizeof(u16));
        if (form & MD_NORMAL) {
            __builtin_memcpy(face->n, ((const OmdG4L *)record)->n, 4 * sizeof(u16));
            return record + sizeof(OmdG4L);
        }
        return record + sizeof(OmdG4);
    }
    if (form & MD_TEX) {
        const OmdGT3 *triangle = (const OmdGT3 *)record;

        __builtin_memcpy(face->v, triangle->v, 3 * sizeof(u16));
        __builtin_memcpy(face->uv, triangle->st, 3 * sizeof(u32));
        if (form & MD_NORMAL) {
            __builtin_memcpy(face->n, ((const OmdGT3L *)record)->ni, 3 * sizeof(u16));
            return record + sizeof(OmdGT3L);
        }
        return record + sizeof(OmdGT3);
    }
    __builtin_memcpy(face->v, ((const OmdG3 *)record)->v, 3 * sizeof(u16));
    if (form & MD_NORMAL) {
        __builtin_memcpy(face->n, ((const OmdG3L *)record)->n, 3 * sizeof(u16));
        return record + sizeof(OmdG3L);
    }
    return record + (form & MD_FACE20 ? sizeof(OmdTriangle20) : sizeof(OmdG3));
}

/* True for the back side of the triangle p[0..2] if the request drops it */
static inline int opMdBackFace(const ModelRenderScratch *scratch, int form, const Vu0Vec *p)
{
    s32 side;

    if (!(scratch->state.request.flags & MODEL_REQ_CULL_BACK)) {
        return 0;
    }
    side = vu0m_ftoi(((p[0].f[0] - p[1].f[0]) * (p[2].f[1] - p[1].f[1]) -
                      (p[2].f[0] - p[1].f[0]) * (p[0].f[1] - p[1].f[1])) * 16.0f);
    return form & MD_CLOCKWISE ? side <= 0 : side >= 0;
}

/* True if the box around the points is completely outside of one side of the view: bounds[0].xyz is the centre,
 * bounds[1].w and bounds[2].w are half the width and height of the area in x and y, bounds[0].w is the one in z. */
static inline int opMdOutside(const Vu0Vec *p, int n, const Vu0Vec *bounds)
{
    Vu0Vec lo = vu0m_subv(p[0], bounds[0], 3), hi = lo;
    float inner = __builtin_fabsf(bounds[1].f[3]), outer = __builtin_fabsf(bounds[2].f[3]), depth = __builtin_fabsf(bounds[0].f[3]);
    int i, k;

    for (i = 1; i < n; i++) {
        Vu0Vec d = vu0m_subv(p[i], bounds[0], 3);

        for (k = 0; k < 3; k++) {
            lo.f[k] = d.f[k] < lo.f[k] ? d.f[k] : lo.f[k];
            hi.f[k] = d.f[k] > hi.f[k] ? d.f[k] : hi.f[k];
        }
    }
    for (k = 0; k < 2; k++) {
        if (hi.f[k] < -inner || lo.f[k] > inner || hi.f[k] > outer || lo.f[k] < -outer) {
            return 1;
        }
    }
    return hi.f[2] < -depth || lo.f[2] > depth;
}

static inline Vu0Vec opMdBytes(u32 v)
{
    return vu0m_vec((float)(v & 0xFF), (float)(v >> 8 & 0xFF), (float)(v >> 16 & 0xFF), (float)(v >> 24));
}

/* Colour of corner k, limited to (0, 0, 0, 1)..255 */
static inline Vu0Vec opMdFaceColor(const ModelRenderScratch *scratch, int form, const OpMdFace *face, int k, const Vu0Vec *rows)
{
    Vu0Vec color;

    if (form & MD_PRIM_COLOR) {
        color = vu0m_load(&scratch->adTag);
    } else {
        color = opMdBytes(form & MD_FLAT ? 0x80808080U : face->color[k]);
    }
    if ((form & MD_LIT) == MD_LIT) {
        color = vu0m_mulv(color, rows[face->n[k]], 3);
    }
    color = vu0m_mulv(color, vu0m_load(&scratch->state.shading.color), 4);
    if (form & MD_FOG) {
        color = vu0m_scalev(color, rows[face->v[k]].f[2], 4);
    }
    color = vu0m_clampv(vu0m_addv(color, vu0m_load(&scratch->state.shading.specular), 4), 0.0f, 255.0f, 4);
    color.f[3] = color.f[3] < 1.0f ? 1.0f : color.f[3];
    return color;
}

/* Texture coordinates of corner k with the scroll offset, before the division by w: (u, v, 1) */
static inline Vu0Vec opMdFaceUv(const ModelRenderScratch *scratch, int form, const OpMdFace *face, int k, int isSigned)
{
    const s32 *scroll = scratch->state.shading.uvScroll;
    Vu0Vec uv;

    if ((form & MD_ENV) == MD_ENV) {
        const Vu0Vec *table = *(const Vu0Vec *const *)((const u8 *)scratch + MD_ENV_TABLE);

        /* the original gives the fourth corner of a quad the coordinates of the third */
        uv = vu0m_load(&table[face->n[k == 3 ? 2 : k]]);
    } else if (isSigned) {
        uv.i[0] = (s16)face->uv[k];
        uv.i[1] = (s16)(face->uv[k] >> 16);
    } else {
        uv.i[0] = (u16)face->uv[k];
        uv.i[1] = (u16)(face->uv[k] >> 16);
    }
    uv.i[0] += scroll[0];
    uv.i[1] += scroll[1];
    uv.i[2] = 0x1000 + scroll[2];
    uv.i[3] = 0;
    return vu0m_itofv(uv, 12, 3);
}

/* Reads the record at *record and writes the packet of the face behind out, unless the face is not visible: per
 * corner [texture coordinates,] colour and position as 28.4 fixed point. Returns the end of the packet, or 0.
 * *depth = sum of the z of all corners, 28.4. */
static inline u8 *opMdWriteFace(u8 *out, const u8 **record, const ModelRenderScratch *scratch, const u8 *vtx, const Vu0Vec *rows,
                                int form, s32 *depth)
{
    const Vu0Vec *bounds = &vu0_regs.vf[27];
    int corners = form & MD_QUAD ? 4 : 3;
    OpMdFace face;
    Vu0Vec p[4];
    int k;

    *record = opMdReadFace(*record, form, &face);
    for (k = 0; k < corners; k++) {
        p[k] = vu0m_load(vtx + face.v[k] * (form & (MD_WIDE_VERTEX | MD_OVERLAY) ? 0x20 : 0x10));
    }
    if (opMdBackFace(scratch, form, p) || opMdOutside(p, corners, bounds)) {
        return 0;
    }
    *depth = 0;
    for (k = 0; k < corners; k++) {
        Vu0Vec xyz = vu0m_ftoiv(p[k], 4, 3);

        *depth = (s32)((u32)*depth + (u32)xyz.i[2]);
        if (form & MD_TEX) {
            Vu0Vec uv = opMdFaceUv(scratch, form, &face, k, 1);

            if (form & MD_OVERLAY) {
                Vu0Vec offset = vu0m_load(vtx + face.v[k] * 0x20 + 0x10);
                uv = vu0m_addv(uv, offset, 2);
            }
            vu0m_store(out, vu0m_scalev(uv, p[k].f[3], 3));
            out += 0x10;
        }
        vu0m_store(out, vu0m_ftoiv(opMdFaceColor(scratch, form, &face, k, rows), 0, 4));
        xyz.i[3] = 0;
        if (form & MD_FOG) {
            xyz.i[3] = vu0m_ftoi(rows[face.v[k]].f[3] * 16.0f);
        } else if (form & MD_WIDE_VERTEX) {
            __builtin_memcpy(&xyz.i[3], vtx + face.v[k] * 0x20 + 0x1C, sizeof(s32));
        }
        if ((form & MD_ENV) == MD_ENV) {
            xyz.i[2] += 0x4000;
        } else if ((form & MD_QUAD) && k < 2) {
            xyz.i[3] |= MD_NO_KICK;
        }
        vu0m_store(out + 0x10, xyz);
        out += 0x20;
    }
    return out + (form & MD_FACE20 ? 0x30 : 0);
}

static inline s32 *opMdDrawnCount(ModelRenderScratch *scratch, int form)
{
    return form & MD_QUAD ? &scratch->quads : &scratch->triangles;
}

/* Registers per loop of a GIF tag (NREG) */
static inline int opMdTagRegisters(const void *tag)
{
    return ((const u8 *)tag)[7] >> 4;
}

/* packetQwords, packetBytes = size of one face: the registers of its GIF tag plus extra quadwords */
static inline void opMdSetPacketSize(ModelRenderScratch *scratch, int extra)
{
    scratch->packetQwords = opMdTagRegisters(&scratch->primitiveTag) + extra;
    scratch->packetBytes = scratch->packetQwords * 16;
}

/* ---- drawers: all return the record behind the last face ---- */

/* Straight to the GIF, up to eight faces per packet */
static inline const u8 *opMdDrawDirect(const void *prim, s32 count, void *spr, const void *vtx, const void *rows, int form)
{
    ModelRenderScratch *scratch = spr;
    const u8 *record = prim;
    int buffer = 0;

    opMdSetPacketSize(scratch, 2);
    while (count > 0) {
        u8 *base, *out;
        int faces = 0;
        u32 control, tag[4] = { 0, 0, 0, 0 };
        s32 depth;

        buffer ^= 1;
        base = (u8 *)spr + MD_BUFFERS + buffer * MD_BUFFER_SIZE;
        out = base + 0x20;
        vu0m_copy(base + 0x10, &scratch->primitiveTag);
        do {
            u8 *end = opMdWriteFace(out, &record, scratch, vtx, rows, form, &depth);

            if (end != 0) {
                out = end;
                faces++;
            }
            count--;
        } while (faces < MD_BATCH_FACES && count > 0);
        *opMdDrawnCount(scratch, form) += faces;
        if (faces == 0) {
            continue;
        }
        control = opMdWaitDma(DMA_GIF_CHANNEL);
        base[0x10] = faces;
        tag[0] = DMA_TAG_END(opMdTagRegisters(base + 0x10) * faces + 1);
        __builtin_memcpy(base, tag, sizeof(tag));
        opMdStartGif(base, control);
    }
    return record;
}

/* The strip uses scratchpad bytes 0x1A0..0x1D7 in front of the counters. */
typedef struct {
    Vu0Vec last, before;
    u32 lastFlags, beforeFlags;
    u16 noKick;
    u8 pad[2];
    u8 restart, winding, reserved[2];
    u64 continuation;
} OpMdStripState;

static inline u32 opMdClipXY(Vu0Vec d, float limit)
{
    return (d.f[0] > limit) | (d.f[0] < -limit) << 1 | (d.f[1] > limit) << 2 | (d.f[1] < -limit) << 3;
}

/* A strip record is one colour, a vertex index with the no-kick bit and two unused bytes.
 * Keep the previous two vertices across packets. A vertex outside the outer box is absent
 * from the packet, so the two vertices after it must start a new strip. */
static inline const u8 *opMdDrawDirectStrip(const void *prim, s32 count, void *spr, const u8 *vtx, const void *endPacket)
{
    ModelRenderScratch *scratch = spr;
    const Vu0Vec *bounds = &vu0_regs.vf[27];
    const u8 *record = prim;
    float inner = __builtin_fabsf(bounds[1].f[3]), outer = __builtin_fabsf(bounds[2].f[3]);
    float depth = __builtin_fabsf(bounds[0].f[3]);
    OpMdStripState *strip = (OpMdStripState *)((u8 *)spr + 0x1A0);
    int buffer = 0;

    opMdSetPacketSize(scratch, 2);
    while (count > 0) {
        u8 *base, *out;
        u32 vertices = 0, control, tag[4] = { 0, 0, 0, 0 };

        buffer ^= 1;
        base = (u8 *)spr + MD_BUFFERS + buffer * MD_BUFFER_SIZE;
        out = base + 0x20;
        vu0m_copy(base + 0x10, &scratch->primitiveTag);
        do {
            u16 index = *(const u16 *)(record + 4);
            u32 noKick = index & MD_NO_KICK;
            Vu0Vec p = vu0m_load(vtx + (index & 0x7FFF) * 16);
            Vu0Vec d = vu0m_subv(p, bounds[0], 3);
            /* Three vclipw results, six bits each. Retain the previous Z result above them. */
            u32 flags = ((strip->lastFlags & 63) << 18) | (opMdClipXY(d, inner) << 12) | (opMdClipXY(d, outer) << 6) |
                        ((d.f[2] > depth) << 4) | ((d.f[2] < -depth) << 5);
            u32 sameSide = flags & strip->lastFlags & strip->beforeFlags & 0xF000;
            OpMdFace face;
            Vu0Vec xyz;

            if (scratch->state.request.flags & MODEL_REQ_CULL_BACK) {
                Vu0Vec last = strip->last, before = strip->before;
                int winding = noKick ? 0 : strip->winding & 1;
                s32 side = vu0m_ftoi(((p.f[0] - last.f[0]) * (before.f[1] - last.f[1]) -
                                      (before.f[0] - last.f[0]) * (p.f[1] - last.f[1])) * 16.0f);
                strip->winding = winding + 1;
                if (winding ? side < 0 : side > 0) {
                    noKick = MD_NO_KICK;
                }
            }
            strip->before = strip->last;
            strip->last = p;
            strip->beforeFlags = strip->lastFlags;
            strip->lastFlags = flags;
            strip->noKick = noKick;
            __builtin_memcpy(&face.color[0], record, sizeof(u32));
            record += 8;
            count--;
            if (flags & 0x3F0) {
                strip->restart = 3; /* suppress the next two drawing kicks */
                continue;
            }
            if (sameSide || strip->restart) {
                strip->noKick = MD_NO_KICK;
                strip->restart >>= 1;
            }
            vu0m_store(out, vu0m_ftoiv(opMdFaceColor(scratch, 0, &face, 0, 0), 0, 4));
            xyz = vu0m_ftoiv(p, 4, 3);
            xyz.i[3] = strip->noKick;
            vu0m_store(out + 0x10, xyz);
            if (!strip->noKick) {
                scratch->triangles++;
            }
            out += 0x20;
            vertices++;
        } while (vertices < MD_BATCH_FACES && count > 0);
        if (!vertices) {
            continue;
        }
        control = opMdWaitDma(DMA_GIF_CHANNEL);
        __builtin_memcpy(base + 0x10, &vertices, sizeof(vertices));
        /* Only the first packet of the strip sets PRIM. */
        scratch->primitiveTag.control = strip->continuation;
        tag[0] = DMA_TAG_END(opMdTagRegisters(base + 0x10) * vertices + 1);
        __builtin_memcpy(base, tag, sizeof(tag));
        opMdStartGif(base, control);
    }
    opMdStartGifChain((u32)(uptr)endPacket, opMdWaitDma(DMA_GIF_CHANNEL));
    return record;
}

/* Into the ordering table: each face is a packet of its own with DMA tag, GIF tag and settings, sorted by its depth.
 * Up to eight are built in the scratchpad and copied to request.packet. */
static inline const u8 *opMdDrawSorted(const void *prim, s32 count, void *spr, const void *vtx, const void *rows, int form)
{
    ModelRenderScratch *scratch = spr;
    const u8 *record = prim;
    int buffer = 0;

    opMdSetPacketSize(scratch, 2);
    while (count > 0) {
        u8 *base = (u8 *)spr + MD_BUFFERS + buffer * MD_BUFFER_SIZE_OT, *out = base;
        OpChain10 *bucket[MD_BATCH_FACES];
        u8 *packet = scratch->state.request.packet;
        int faces = 0, i;

        do {
            u8 *face = out + (form & MD_TEX ? 0x50 : 0x40);
            s32 depth;
            u8 *end = opMdWriteFace(face, &record, scratch, vtx, rows, form, &depth);

            if (end != 0) {
                vu0m_copy(out, MODEL_DRAW(spr)->dma);
                vu0m_copy(out + 0x10, &scratch->primitiveTag);
                if (form & MD_TEX) {
                    vu0m_copy(out + 0x20, &MODEL_DRAW(spr)->tex0);
                }
                vu0m_copy(face - 0x20, &MODEL_DRAW(spr)->blend);
                vu0m_copy(face - 0x10, &MODEL_FULL(spr)->clamp);
                bucket[faces] = opMdBucket(scratch->orderingTable, depth / ((form & MD_QUAD ? 4 : 3) * MD_BUCKET_DEPTH));
                /* While the batch is built, the last packet of the bucket is the one in the scratchpad, so that the
                 * next face can still write its link; the address in memory replaces it below. */
                opMdLinkPacket(bucket[faces], out, packet + scratch->packetBytes * faces);
                bucket[faces]->last = (OpChain10 *)out;
                out = end;
                faces++;
            }
            count--;
        } while (faces < MD_BATCH_FACES && count > 0);
        *opMdDrawnCount(scratch, form) += faces;
        if (faces == 0) {
            continue;
        }
        for (i = 0; i < faces; i++) {
            bucket[i]->last = (OpChain10 *)(packet + scratch->packetBytes * i);
        }
        opMdCopyFromSpr(base, packet, scratch->packetQwords * faces);
        scratch->state.request.packet = packet + scratch->packetQwords * faces * 16;
        opMdWaitDma(DMA_FROM_SPR_CHANNEL);
        buffer ^= 1;
    }
    return record;
}

/* Closes the primitive at primitiveStart: GIF tag with the number of faces up to request.packet. Returns that number. */
static inline s32 opMdOne8ClosePrimitive(ModelRenderScratch *scratch)
{
    s32 faces = (s32)(scratch->state.request.packet - scratch->primitiveStart) / scratch->packetBytes;

    if (faces != 0) {
        u32 loops = (u32)faces | MD_TAG_EOP;

        opMdWaitDma(DMA_FROM_SPR_CHANNEL);
        vu0m_copy(scratch->primitiveStart, &scratch->primitiveTag);
        __builtin_memcpy(scratch->primitiveStart, &loops, sizeof(loops));
    }
    return faces;
}

/* Writes the DMA tag at dmaStart for the data up to request.packet and appends it to the bucket of the model */
static inline void opMdOne8CloseChain(ModelRenderScratch *scratch)
{
    u8 *start = scratch->dmaStart;
    u32 tag[4] = { 0, 0, 0, 0 };

    tag[0] = DMA_TAG_NEXT((u16)((scratch->state.request.packet - start) / 16 - 1));
    __builtin_memcpy(start, tag, sizeof(tag));
    opMdLinkPacket((OpChain10 *)scratch->bucket, start, start);
}

/* All faces of the model in one packet in memory, with one depth. OP_MD_INIT_ONE8_OT starts the packet and
 * OP_MD_FLUSH_ONE8_OT links it.
 * Not as in the original: when the packet reaches MD_ONE8_CHAIN_LIMIT the asm starts a new DMA tag but no new GIF tag
 * and goes on with the buffer it has just sent. Here the rest of the primitive starts a new packet with both. */
static inline const u8 *opMdDrawOne8(const void *prim, s32 count, void *spr, const void *vtx, const void *rows, int form)
{
    ModelRenderScratch *scratch = spr;
    const u8 *record = prim;
    u8 *packet = scratch->state.request.packet;
    int buffer = 0;

    opMdSetPacketSize(scratch, 0);
    if (form & MD_TEX) {
        vu0m_copy(packet, &scratch->adTag);
        vu0m_copy(packet + 0x10, &MODEL_DRAW(spr)->tex0);
        packet += 0x20;
    }
    scratch->primitiveStart = packet;
    scratch->state.request.packet = packet + 0x10;
    while (count > 0) {
        u8 *base = (u8 *)spr + MD_BUFFERS + buffer * MD_BUFFER_SIZE_OT, *out = base;
        int faces = 0;
        s32 depth;

        do {
            u8 *end = opMdWriteFace(out, &record, scratch, vtx, rows, form, &depth);

            if (end != 0) {
                out = end;
                faces++;
            }
            count--;
        } while (faces < MD_BATCH_FACES && count > 0);
        *opMdDrawnCount(scratch, form) += faces;
        if (faces == 0) {
            continue;
        }
        opMdCopyFromSpr(base, scratch->state.request.packet, scratch->packetQwords * faces);
        scratch->state.request.packet += scratch->packetQwords * faces * 16;
        buffer ^= 1;
        if (scratch->state.request.packet - scratch->dmaStart >= MD_ONE8_CHAIN_LIMIT) {
            opMdOne8ClosePrimitive(scratch);
            opMdOne8CloseChain(scratch);
            scratch->dmaStart = scratch->state.request.packet;
            scratch->primitiveStart = scratch->dmaStart + 0x10;
            scratch->state.request.packet = scratch->dmaStart + 0x20;
        }
    }
    if (opMdOne8ClosePrimitive(scratch) == 0) {
        scratch->state.request.packet = scratch->primitiveStart;
    }
    return record;
}

/* Corner of a polygon that crosses the edge of the view */
typedef struct {
    Vu0Vec clip, view, color, uv;
} OpMdCorner;

/* Cuts the polygon in at one side of the view: the part with side * p[axis] > |w| goes away. Returns the number of
 * corners in out, at most one more than n. */
static inline int opMdCutPolygon(OpMdCorner *out, const OpMdCorner *in, int n, int axis, float side)
{
    int i, k, m = 0;

    for (i = 0; i < n; i++) {
        const OpMdCorner *a = &in[i], *b = &in[i + 1 < n ? i + 1 : 0];
        float da = a->clip.f[axis] - side * a->clip.f[3], db = b->clip.f[axis] - side * b->clip.f[3];
        int aOut = side * a->clip.f[axis] > __builtin_fabsf(a->clip.f[3]);
        int bOut = side * b->clip.f[axis] > __builtin_fabsf(b->clip.f[3]);

        if (!aOut) {
            out[m++] = *a;
        }
        if (aOut != bOut) {
            float t = __builtin_fabsf(vu0m_div(da, db - da));
            const Vu0Vec *from = &a->clip, *to = &b->clip;
            Vu0Vec *cut = &out[m++].clip;

            for (k = 0; k < 4; k++) {
                cut[k] = vu0m_addv(vu0m_scalev(vu0m_subv(to[k], from[k], 4), t, 4), from[k], 4);
            }
        }
    }
    return m;
}

/* Writes the number of loops of the GIF tag at tag, whose data ends at end. An empty tag stays as it is. */
static inline void opMdCloseTag(u8 *tag, const u8 *end)
{
    s32 bytes = (s32)(end - tag) - 0x10;

    if (bytes > 0) {
        tag[0] = bytes / (opMdTagRegisters(tag) * 16);
    }
}

/* Triangle fan of the part of the face inside the view: sets the number of corners and returns the end of the packet.
 * scratch->clip and scratch->vertices hold the vertices in clip space and before the transform by modelMatrix. */
static inline u8 *opMdWriteClipped(u8 *out, ModelRenderScratch *scratch, const OpMdFace *face, int form, int *corners)
{
    static const struct { s8 axis, side; } cut[] = { { 2, -1 }, { 0, -1 }, { 0, 1 }, { 1, -1 }, { 1, 1 } };
    OpMdCorner polygon[2][4 + 5 + 1];
    Vu0Vec matrix[4];
    int n = form & MD_QUAD ? 4 : 3, now = 0, k;

    for (k = 0; k < n; k++) {
        /* a quad is a strip: its corners go around in the order 0, 1, 3, 2 */
        int from = n == 4 && k >= 2 ? 5 - k : k;
        OpMdCorner *corner = &polygon[0][k];

        corner->clip = vu0m_load((const Vu0Vec *)scratch->clip + face->v[from]);
        corner->view = vu0m_load((const Vu0Vec *)scratch->vertices + face->v[from]);
        corner->color = opMdFaceColor(scratch, form, face, from, 0);
        if (form & MD_TEX) {
            corner->uv = opMdFaceUv(scratch, form, face, from, 0);
        } else {
            corner->uv = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
    for (k = 0; k < 5 && n > 0; k++) {
        n = opMdCutPolygon(polygon[now ^ 1], polygon[now], n, cut[k].axis, cut[k].side);
        now ^= 1;
    }
    opMdCloseTag((u8 *)scratch->activeTag, out);
    vu0m_copy(out, &scratch->clipTag);
    out[0] = n;
    out += 0x10;
    vu0m_load4(matrix, &scratch->modelMatrix);
    for (k = 0; k < n; k++) {
        const OpMdCorner *corner = &polygon[now][k];
        Vu0Vec p = vu0m_xform(matrix, corner->view.f[0], corner->view.f[1], corner->view.f[2], corner->view.f[3]);
        float q = vu0m_div(1.0f, p.f[3]);

        if (form & MD_TEX) {
            vu0m_store(out, vu0m_scalev(corner->uv, q, 3));
            out += 0x10;
        }
        vu0m_store(out, vu0m_ftoiv(corner->color, 0, 4));
        p = vu0m_ftoiv(vu0m_scalev(p, q, 3), 4, 3);
        p.i[3] = k < 2 ? MD_NO_KICK : 0;
        vu0m_store(out + 0x10, p);
        out += 0x20;
    }
    vu0m_copy(out, &scratch->primitiveTag);
    scratch->activeTag = (ModelGifTag *)out;
    *corners = n;
    return out + 0x10;
}

/* True if all n corners are outside of the same side of the view */
static inline int opMdSameSideOut(const Vu0Vec *p, int n)
{
    int axis, k;

    for (axis = 0; axis < 3; axis++) {
        int below = 0, above = 0;

        for (k = 0; k < n; k++) {
            float limit = __builtin_fabsf(p[k].f[3]);

            above += p[k].f[axis] > limit;
            below += p[k].f[axis] < -limit;
        }
        if (above == n || below == n) {
            return 1;
        }
    }
    return 0;
}

/* Straight to the GIF, with faces that leave the guard band cut at the edges of the view. A batch ends at 20 corners,
 * and the drawn counter counts corners. */
static inline const u8 *opMdDrawClipped(const void *prim, s32 count, void *spr, const void *vtx, int form)
{
    ModelRenderScratch *scratch = spr;
    const Vu0Vec *bounds = &vu0_regs.vf[27];
    const u8 *record = prim;
    int corners = form & MD_QUAD ? 4 : 3, buffer = 0;

    opMdSetPacketSize(scratch, 2);
    while (count > 0) {
        u8 *base, *out;
        int written = 0;
        u32 control;

        buffer ^= 1;
        base = (u8 *)spr + MD_BUFFERS + buffer * MD_BUFFER_SIZE;
        out = base + 0x20;
        vu0m_copy(base + 0x10, &scratch->primitiveTag);
        scratch->activeTag = (ModelGifTag *)(base + 0x10);
        do {
            OpMdFace face;
            Vu0Vec p[4], clip[4];
            int k, crosses = 0;

            record = opMdReadFace(record, form, &face);
            count--;
            for (k = 0; k < corners; k++) {
                p[k] = vu0m_load((const Vu0Vec *)vtx + face.v[k]);
                clip[k] = vu0m_load((const Vu0Vec *)scratch->clip + face.v[k]);
            }
            if (opMdBackFace(scratch, form, p) || opMdSameSideOut(clip, corners)) {
                continue;
            }
            for (k = 0; k < corners; k++) {
                Vu0Vec d = vu0m_subv(p[k], bounds[0], 3);

                crosses |= __builtin_fabsf(d.f[0]) > __builtin_fabsf(bounds[1].f[3]) ||
                           __builtin_fabsf(d.f[1]) > __builtin_fabsf(bounds[1].f[3]) ||
                           __builtin_fabsf(d.f[2]) > __builtin_fabsf(bounds[0].f[3]);
            }
            if (crosses) {
                int cutCorners;

                out = opMdWriteClipped(out, scratch, &face, form, &cutCorners);
                written += cutCorners;
            } else {
                for (k = 0; k < corners; k++) {
                    Vu0Vec xyz = vu0m_ftoiv(p[k], 4, 3);

                    if (form & MD_TEX) {
                        vu0m_store(out, vu0m_scalev(opMdFaceUv(scratch, form, &face, k, 1), p[k].f[3], 3));
                        out += 0x10;
                    }
                    vu0m_store(out, vu0m_ftoiv(opMdFaceColor(scratch, form, &face, k, 0), 0, 4));
                    xyz.i[3] = (form & MD_QUAD) && k < 2 ? MD_NO_KICK : 0;
                    vu0m_store(out + 0x10, xyz);
                    out += 0x20;
                }
                written += corners;
            }
        } while (written < MD_BATCH_CLIP_VERTICES && count > 0);
        *opMdDrawnCount(scratch, form) += written;
        if (written == 0) {
            continue;
        }
        control = opMdWaitDma(DMA_GIF_CHANNEL);
        opMdCloseTag((u8 *)scratch->activeTag, out);
        *(u16 *)base = (out - base) / 16 - 1;
        base[3] = 0x70;
        opMdStartGif(base, control);
    }
    return record;
}

/* prim and count advance as in the asm: prim to the next primitive, count to 0 */
#define OP_MD_RUN(prim, count, call) ((prim) = (void *)(uptr)(call), (count) = 0)
#define OP_MD_DIRECT(prim, count, spr, vtx, rows, form) OP_MD_RUN(prim, count, opMdDrawDirect(prim, count, spr, vtx, rows, form))
#define OP_MD_SORTED(prim, count, spr, vtx, rows, form) OP_MD_RUN(prim, count, opMdDrawSorted(prim, count, spr, vtx, rows, form))
#define OP_MD_ONE8(prim, count, spr, vtx, rows, form) OP_MD_RUN(prim, count, opMdDrawOne8(prim, count, spr, vtx, rows, form))
#define OP_MD_CLIPPED(prim, count, spr, vtx, form) OP_MD_RUN(prim, count, opMdDrawClipped(prim, count, spr, vtx, form))

#define OP_MD_DRAW_TRI_UNLIT(prim, count, spr, vtx) \
    OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_FLAT | MD_TEX | MD_PRIM_COLOR | MD_CLOCKWISE | MD_WIDE_VERTEX)
#define OP_MD_DRAW_TRI_LIT(prim, count, spr, vtx, rows) \
    OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_FLAT | MD_TEX | MD_LIT | MD_PRIM_COLOR | MD_CLOCKWISE | MD_WIDE_VERTEX)
#define OP_MD_DRAW_ENV_TRI_FLAT(prim, count, spr, vtx, rows) \
    OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_FLAT | MD_ENV | MD_CLOCKWISE)
#define OP_MD_DRAW_ENV_TRI_VCOL(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_ENV)
#define OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_ENV | MD_QUAD)

#define OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, 0)
#define OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_TEX)
#define OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_QUAD)
#define OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_QUAD | MD_TEX)

#define OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, 0)
#define OP_MD_DRAW_DIRECT_STRIP(prim, count, spr, vtx, endPacket) \
    OP_MD_RUN(prim, count, opMdDrawDirectStrip(prim, count, spr, vtx, endPacket))
#define OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_TEX)
#define OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_QUAD)
#define OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_QUAD | MD_TEX)
#define OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr, vtx) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_FACE20)
#define OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, 0, MD_TEX)
#define OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_LIT)
#define OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr, vtx, rows) OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_LIT | MD_TEX)
#define OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr, vtx, rows) \
    OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_LIT | MD_QUAD)
#define OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr, vtx, rows) \
    OP_MD_DIRECT(prim, count, spr, vtx, rows, MD_LIT | MD_QUAD | MD_TEX)

#define OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr, vtx, fog) OP_MD_DIRECT(prim, count, spr, vtx, fog, MD_FOG)
#define OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr, vtx, fog) OP_MD_DIRECT(prim, count, spr, vtx, fog, MD_FOG | MD_TEX)
#define OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr, vtx, fog) OP_MD_DIRECT(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD)
#define OP_MD_DRAW_FOG_QUAD_TEX(prim, count, spr, vtx, fog) OP_MD_DIRECT(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD | MD_TEX)

#define OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr, vtx) OP_MD_SORTED(prim, count, spr, vtx, 0, 0)
#define OP_MD_DRAW_OT_TRI_TEX(prim, count, spr, vtx) OP_MD_SORTED(prim, count, spr, vtx, 0, MD_TEX)
#define OP_MD_DRAW_OT_QUAD_UNTEX(prim, count, spr, vtx) OP_MD_SORTED(prim, count, spr, vtx, 0, MD_QUAD)
#define OP_MD_DRAW_OT_QUAD_TEX(prim, count, spr, vtx) OP_MD_SORTED(prim, count, spr, vtx, 0, MD_QUAD | MD_TEX)
#define OP_MD_DRAW_OT_TRI_UNTEX_LIT(prim, count, spr, vtx, rows) OP_MD_SORTED(prim, count, spr, vtx, rows, MD_LIT)
#define OP_MD_DRAW_OT_TRI_TEX_LIT(prim, count, spr, vtx, rows) OP_MD_SORTED(prim, count, spr, vtx, rows, MD_LIT | MD_TEX)
#define OP_MD_DRAW_OT_QUAD_UNTEX_LIT(prim, count, spr, vtx, rows) OP_MD_SORTED(prim, count, spr, vtx, rows, MD_LIT | MD_QUAD)
#define OP_MD_DRAW_OT_QUAD_TEX_LIT(prim, count, spr, vtx, rows) \
    OP_MD_SORTED(prim, count, spr, vtx, rows, MD_LIT | MD_QUAD | MD_TEX)
#define OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr, vtx, fog) OP_MD_SORTED(prim, count, spr, vtx, fog, MD_FOG)
#define OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr, vtx, fog) OP_MD_SORTED(prim, count, spr, vtx, fog, MD_FOG | MD_TEX)
#define OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr, vtx, fog) OP_MD_SORTED(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD)
#define OP_MD_DRAW_OT_FOG_QUAD_TEX(prim, count, spr, vtx, fog) \
    OP_MD_SORTED(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD | MD_TEX)

#define OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr, vtx, rows) OP_MD_ONE8(prim, count, spr, vtx, rows, 0)
#define OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr, vtx, rows) OP_MD_ONE8(prim, count, spr, vtx, rows, MD_TEX)
#define OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr, vtx, rows) OP_MD_ONE8(prim, count, spr, vtx, rows, MD_QUAD)
#define OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr, vtx, rows) \
    OP_MD_ONE8(prim, count, spr, vtx, rows, MD_QUAD | MD_TEX)
#define OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr, vtx, fog) OP_MD_ONE8(prim, count, spr, vtx, fog, MD_FOG)
#define OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr, vtx, fog) OP_MD_ONE8(prim, count, spr, vtx, fog, MD_FOG | MD_TEX)
#define OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr, vtx, fog) OP_MD_ONE8(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD)
#define OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr, vtx, fog) \
    OP_MD_ONE8(prim, count, spr, vtx, fog, MD_FOG | MD_QUAD | MD_TEX)

#define OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr, vtx) OP_MD_CLIPPED(prim, count, spr, vtx, 0)
#define OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr, vtx) OP_MD_CLIPPED(prim, count, spr, vtx, MD_TEX)
#define OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr, vtx) OP_MD_CLIPPED(prim, count, spr, vtx, MD_QUAD)
#define OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr, vtx) OP_MD_CLIPPED(prim, count, spr, vtx, MD_QUAD | MD_TEX)

/* Start of the packet of OP_MD_DRAW_ONE8_*: copies the seven quadwords of settings and picks the bucket from the depth of
 * the origin of the model */
static inline void OP_MD_INIT_ONE8_OT(void *spr)
{
    ModelRenderScratch *scratch = spr;
    u8 *packet = scratch->state.request.packet;
    const Vu0Vec *matrix = scratch->state.request.secondMatrix;

    opMdCopyFromSpr(MODEL_DRAW(spr)->dma, packet, 7);
    scratch->dmaStart = packet;
    scratch->primitiveStart = 0;
    scratch->state.request.packet = packet + 7 * 16;
    scratch->bucket = (u8 *)opMdBucket(scratch->orderingTable,
                                       vu0m_ftoi(matrix[3].f[2] * vu0m_div(1.0f, matrix[3].f[3]) * 16.0f) / MD_BUCKET_DEPTH);
}

/* Links the packet if its last primitive is not empty */
static inline void OP_MD_FLUSH_ONE8_OT(void *spr)
{
    ModelRenderScratch *scratch = spr;

    if ((scratch->state.request.packet - scratch->primitiveStart) / scratch->packetBytes != 0) {
        opMdWaitDma(DMA_FROM_SPR_CHANNEL);
        opMdOne8CloseChain(scratch);
    }
}

/* ---- setup ---- */

/* The EE copies the request in five quadwords, row 0..4. With wider pointers they do not cover it, so the first step
 * copies all of it, up to the members that the scratchpad does not keep. */
#define OP_MD_COPY_REQUEST(dst, src, row) \
    ((row) == 0 ? (void)__builtin_memcpy(dst, src, MODEL_REQUEST_PREFIX) : (void)(src))

/* color / 128 as four floats in $vf31 */
#define OP_MD_UNPACK_COLOR(color) (vu0_regs.vf[31] = vu0m_scalev(opMdBytes(color), 1.0f / 128.0f, 4))
#define OP_MD_STORE_COLOR(spr) vu0m_store(&((ModelRenderScratch *)(spr))->state.shading.color, vu0_regs.vf[31])
#define OP_MD_UNPACK_COLOR_STORE(color, spr) (OP_MD_UNPACK_COLOR(color), OP_MD_STORE_COLOR(spr))
#define OP_MD_UNPACK_SPECULAR(word, spr) \
    vu0m_store(&((ModelRenderScratch *)(spr))->state.shading.specular, opMdBytes(*(const u32 *)(word)))
#define OP_MD_UNPACK_COLOR_SPECULAR(req, rgba, spr) \
    (OP_MD_UNPACK_COLOR(rgba), OP_MD_STORE_COLOR(spr), OP_MD_UNPACK_SPECULAR(&(req)->specular, spr))
#define OP_MD_UNPACK_PRIM_COLOR(prim, spr) \
    vu0m_store(&((ModelRenderScratch *)(spr))->adTag, opMdBytes(((const u32 *)(prim))[1]))

/* specular = *specular * (1 - alpha / 128) + fog * alpha / 128 */
static inline void OP_MD_INIT_FOG_SPECULAR(const void *specular, s32 alpha, u32 fog, void *spr)
{
    float a = (float)alpha * (1.0f / 128.0f);

    vu0m_store(&((ModelRenderScratch *)spr)->state.shading.specular,
               vu0m_addv(vu0m_scalev(opMdBytes(*(const u32 *)specular), 1.0f - a, 4), vu0m_scalev(opMdBytes(fog), a, 4), 4));
}

#define OP_MD_LOAD_CLIP_BOUNDS(clip) \
    (vu0_regs.vf[27] = vu0m_load(&(clip)->bounds[0]), vu0_regs.vf[28] = vu0m_load(&(clip)->bounds[1]), \
     vu0_regs.vf[29] = vu0m_load(&(clip)->bounds[2]))

/* Texture scroll of the request in texels, 4.12 fixed point. The size of the texture comes from the TEX0
 * register of the settings. */
static inline s32 opMdScroll(s32 scroll, s32 size)
{
    return (scroll % (size << 16) >> 4) / size;
}

static inline void OP_MD_OT_UV_SCROLL(void *spr, const u32 *sizes, s32 u, s32 v)
{
    s32 *out = ((ModelRenderScratch *)spr)->state.shading.uvScroll;
    u64 tex0;

    __builtin_memcpy(&tex0, &MODEL_DRAW(spr)->tex0, sizeof(tex0));
    out[0] = opMdScroll(u, sizes[tex0 >> 26 & 0xF]);
    out[1] = opMdScroll(v, sizes[tex0 >> 30 & 0xF]);
    out[2] = out[3] = 0;
}

/* Sends the settings, the chain of ModelDrawScratch */
#define OP_MD_KICK_STATE(spr) opMdStartGif(MODEL_DRAW(spr)->dma, opMdWaitDma(DMA_GIF_CHANNEL))
#define OP_MD_ENV_UV_SCROLL_AND_KICK(spr, sizes, u, v) (OP_MD_OT_UV_SCROLL(spr, sizes, u, v), OP_MD_KICK_STATE(spr))
#define OP_MD_UV_SCROLL_AND_KICK_STATE(req, spr) \
    OP_MD_ENV_UV_SCROLL_AND_KICK(spr, g_OpTexSizeTable, (req)->uv.offset.u, (req)->uv.offset.v)

#define OP_MD_WAIT_GIF_DMA() ((void)opMdWaitDma(DMA_GIF_CHANNEL))
#define OP_MD_WAIT_SPR_DMA(dep) ((void)opMdWaitDma(DMA_FROM_SPR_CHANNEL))
#define OP_MD_RESTORE_S012(spr) ((void)0) /* the drawers above use no fixed registers */

/* ---- vertices ---- */

/* Vector i of a table of rows, or of a packed table of s16[3] */
static inline Vu0Vec opMdPoint(const void *table, int i, int packed)
{
    const s16 *v = (const s16 *)table + i * 3;
    Vu0Vec p;

    if (packed) {
        return vu0m_vec(v[0], v[1], v[2], 1.0f);
    }
    p = vu0m_load((const Vu0Vec *)table + i);
    p.f[3] = 1.0f;
    return p;
}

static inline float opMdLimit(float v, float hi, float lo)
{
    v = v < hi ? v : hi;
    return v > lo ? v : lo;
}

/* scratch->vertices[i] = (x / w, y / w, z / w, 1 / w) of the vertex times request.matrix; (0, 0, 0, 1) if w <= 0.
 * With a secondMatrix the z is the one of that projection; without, it is set to matrix.
 * fog = the rows of g_OpFogParam: scratch->fog[i] = { -, -, colour scale, fog value } from the depth. The flags of the request select one of two
 * curves for each. */
static inline void opMdTransform(const OmdH *omd, OpMdDrawReq *req, ModelRenderScratch *scratch, int packed, const Vu0Vec *fog)
{
    const void *points = req->geometry.points;
    Vu0Vec *out = (Vu0Vec *)scratch->vertices, *fogOut = (Vu0Vec *)scratch->fog;
    const Vu0Vec *depthMatrix = req->secondMatrix;
    Vu0Vec matrix[4], second[4], value, scale;
    int i;

    vu0m_load4(matrix, req->matrix);
    if (depthMatrix != 0) {
        vu0m_load4(second, depthMatrix);
    } else {
        req->secondMatrix = req->matrix;
    }
    if (fog != 0) {
        value = vu0m_load(&fog[req->flags & MODEL_REQ_FOG_VALUE ? 1 : 3]);
        scale = vu0m_load(&fog[req->flags & MODEL_REQ_FOG_SCALE ? 2 : 4]);
    }
    for (i = 0; i < (u16)omd->vc; i++) {
        Vu0Vec v = opMdPoint(points, i, packed);
        Vu0Vec p = vu0m_xform(matrix, v.f[0], v.f[1], v.f[2], v.f[3]), screen;

        if (!(p.f[3] > 0.0f)) {
            vu0m_unit_w(&out[i]);
            continue;
        }
        screen = vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
        screen.f[3] = vu0m_div(1.0f, p.f[3]);
        if (depthMatrix != 0) {
            Vu0Vec d = vu0m_xform(second, v.f[0], v.f[1], v.f[2], v.f[3]);

            screen.f[2] = d.f[2] * vu0m_div(1.0f, d.f[3]);
        }
        vu0m_store(&out[i], screen);
        if (fog != 0) {
            fogOut[i].f[2] = opMdLimit(p.f[3] * scale.f[0] + scale.f[2], scale.f[3], 0.0f) * (1.0f / 128.0f);
            fogOut[i].f[3] = opMdLimit(p.f[3] * value.f[0] + value.f[3], value.f[3], value.f[1]);
        }
    }
}
#define OP_MD_TRANSFORM_VERTS_DUAL(omd, req, spr) \
    opMdTransform(omd, (OpMdDrawReq *)(req), (ModelRenderScratch *)(spr), 0, 0)
#define OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, req, spr) \
    opMdTransform(omd, (OpMdDrawReq *)(req), (ModelRenderScratch *)(spr), 1, 0)
#define OP_MD_TRANSFORM_VERTS_ONE8(omd, req, spr) OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, req, spr)
#define OP_MD_TRANSFORM_VERTS_S16_FOG(omd, req, spr, fogParam) \
    opMdTransform(omd, (OpMdDrawReq *)(req), (ModelRenderScratch *)(spr), 1, (const Vu0Vec *)(fogParam))

/* The same for the wide vertices of OP_MD_DRAW_TRI_*: a second row with the fog value, 28.4, in its last word */
static inline void opMdTransformWide(const OmdH *omd, OpMdDrawReq *req, ModelRenderScratch *scratch)
{
    extern u8 g_OpFogParamScale[];
    struct { Vu0Vec screen, fog; } *out = (void *)scratch->vertices;
    Vu0Vec matrix[4], curve = vu0m_load(g_OpFogParamScale);
    int i;

    vu0m_load4(matrix, req->matrix);
    req->secondMatrix = req->matrix;
    for (i = 0; i < (u16)omd->vc; i++) {
        Vu0Vec v = opMdPoint(req->geometry.points, i, 0);
        Vu0Vec p = vu0m_xform(matrix, v.f[0], v.f[1], v.f[2], v.f[3]);

        if (!(p.f[3] > 0.0f)) {
            vu0m_unit_w(&out[i].screen);
            continue;
        }
        out[i].fog.i[3] = vu0m_ftoi(opMdLimit(p.f[3] * curve.f[0] + curve.f[3], curve.f[3], curve.f[1]) * 16.0f);
        v = vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
        v.f[3] = vu0m_div(1.0f, p.f[3]);
        out[i].screen = v;
    }
}
#define OP_MD_TRANSFORM_VERTS(omd, req, spr) opMdTransformWide(omd, (OpMdDrawReq *)(req), (ModelRenderScratch *)(spr))

/* One vertex for the clipping drawers: raw = the vertex, clip = in clip space, screen = projected with an offset on z,
 * or (0, 0, 0, 1) if w <= 0 */
#define OP_MD_LOAD_CLIP_MTX(projection, clipMatrix, zOffset) \
    (vu0m_load4(&vu0_regs.vf[24], projection), vu0m_load4(&vu0_regs.vf[20], clipMatrix), \
     vu0_regs.vf[19].f[0] = VU0M_RAW(zOffset))
static inline void opMdTransformClip(Vu0Vec v, void *screen, void *raw, void *clip)
{
    Vu0Vec p = vu0m_xform(&vu0_regs.vf[24], v.f[0], v.f[1], v.f[2], v.f[3]);

    vu0m_store(raw, v);
    vu0m_store(clip, vu0m_xform(&vu0_regs.vf[20], v.f[0], v.f[1], v.f[2], v.f[3]));
    if (!(p.f[3] > 0.0f)) {
        vu0m_unit_w(screen);
        return;
    }
    v = vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
    v.f[2] += vu0_regs.vf[19].f[0];
    v.f[3] = vu0m_div(1.0f, p.f[3]);
    vu0m_store(screen, v);
}
#define OP_MD_TRANSFORM_CLIP_VERT_F32(src, screen, raw, clip) opMdTransformClip(vu0m_load(src), screen, raw, clip)
#define OP_MD_TRANSFORM_CLIP_VERT_S16(src, screen, raw, clip) opMdTransformClip(opMdPoint(src, 0, 1), screen, raw, clip)

/* ---- lights ---- */

/* max(colours * max(directions * n, 0), 0) for four lights: directions in $vf20-$vf23, colours in $vf24-$vf27 */
static inline Vu0Vec opMdLight(const Vu0Vec *direction, const Vu0Vec *color, Vu0Vec n)
{
    Vu0Vec v = vu0m_clampv(vu0m_xform(direction, n.f[0], n.f[1], n.f[2], 1.0f), 0.0f, VU0_FLT_MAX, 4);

    return vu0m_clampv(vu0m_xform(color, v.f[0], v.f[1], v.f[2], v.f[3]), 0.0f, VU0_FLT_MAX, 4);
}
#define OP_MD_LOAD_LIGHT_MATRICES(directions, req) \
    (vu0m_load4(&vu0_regs.vf[20], directions), vu0m_load4(&vu0_regs.vf[24], ((const OpMdDrawReq *)(req))->lightColors))
#define OP_MD_LIGHT_NORMAL_S16(normal, out) \
    vu0m_store(out, opMdLight(&vu0_regs.vf[20], &vu0_regs.vf[24], vu0m_scalev(opMdPoint(normal, 0, 1), 1.0f / 4096.0f, 3)))

/* Vertices and four point lights of a model with shared vertices. Behind the omd->nc source normal numbers at omd->vna
 * stands a list per vertex: count, normal indices. A vertex without normals is skipped. */
static inline void opMdTransformAndLight(const OpMdDrawReq *req, const OmdH *omd, int count, Vu0Vec *light, Vu0Vec *out)
{
    const u16 *source = (const u16 *)((const u8 *)omd + omd->vna + 0x10), *list = source + omd->nc;
    const Vu0Vec *points = (const Vu0Vec *)req->geometry.points, *normals = (const Vu0Vec *)req->geometry.normals;
    Vu0Vec projection[4], color[4], position[4], local[4], axis[3];
    int i, k, r;

    vu0m_load4(projection, req->matrix);
    vu0m_load4(color, req->lightColors);
    vu0m_load4(position, req->lightPositions);
    vu0m_load4(local, req->localMatrix);
    for (r = 0; r < 3; r++) {
        axis[r] = vu0m_normalizev(local[r]);
    }
    for (i = 0; i < count; i++) {
        int n = *list++;
        Vu0Vec p, v, direction[4];

        if (n == 0) {
            continue;
        }
        vu0m_apply(&p, local, &points[i]);
        for (k = 0; k < 4; k++) {
            Vu0Vec d = vu0m_subv(position[k], p, 3);

            d = vu0m_scalev(vu0m_scalev(d, position[k].f[3], 3), vu0m_div(1.0f, vu0m_dot3v(d, d)), 3);
            for (r = 0; r < 3; r++) {
                direction[r].f[k] = vu0m_dot3v(d, axis[r]);
            }
            direction[3].f[k] = 0.0f;
        }
        vu0m_apply(&p, projection, &points[i]);
        v = vu0m_scalev(p, vu0m_div(1.0f, p.f[3]), 3);
        v.f[3] = vu0m_div(1.0f, p.f[3]);
        vu0m_store(&out[i], v);
        for (; n > 0; n--) {
            int index = *list++;

            vu0m_store(&light[index], opMdLight(direction, color, vu0m_load(&normals[source[index]])));
        }
    }
}
#define OP_MD_SKIN_TRANSFORM_AND_LIGHT(req, omd, count, light, out) \
    opMdTransformAndLight(req, omd, count, (Vu0Vec *)(light), (Vu0Vec *)(out))

#endif
