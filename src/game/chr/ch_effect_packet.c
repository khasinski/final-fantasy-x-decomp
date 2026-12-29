/* tu_020 0x113938-0x113ff8: low; ~Ch (config/tu_map.tsv) */
/* Builds the effect packet of a character model: a list of its triangles with vertex and normal numbers and texture
 * coordinates, grouped by texture and material, for the particle effects in opu_battle.c. The build runs twice,
 * started in ch_draw.c: first without a buffer, to count the size and the polygons, then with a buffer, to write
 * the data. Ch_EffectPacketStoreStrip in sg_mfifo.c feeds it triangles from strips. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

void Ch_EffectPacketStoreTEX(s16 v)
{
    g_EffectPacketTexIdx = v;
}

void Ch_EffectPacketStoreMAT(s16 v)
{
    g_EffectPacketMat = v;
}

void Ch_EffectPacketStorePRG(s16 v)
{
    g_EffectPacketPrg = v;
}

void Ch_EffectPacketStoreTexAttr(s16 v)
{
    Ch_EffectTexAttr = v;
}

/* The header behind the last group: type -1, as at the end of an OMD model. */
void Ch_EffectPacketStoreEND(void)
{
    OmdPrimH *end = (OmdPrimH *)g_EffectPacketWritePtr;

    if (end != 0) {
        end->flag = 0;
        end->ptype = -1;
        end->tex0.words[1] = 0;
        DISC_SET(void, end->tex0.words[0], 0);
        end->pc = 0;
        g_EffectPacketWritePtr += 0x10;
    } else {
        g_EffectPacketSize += 0x10;
    }
}

/* Header of a group of triangles with the same texture and material: an OmdPrimH with a color, then ALPHA_1. */
typedef struct {
    u8 flag;
    u8 type;
    u16 count;
    u8 color[4];
    u32 tex0[2];
    u8 alpha, alphaFix;         /* 0x10 */
    u8 pad12[0xE];
} EffectPolyHdr;

typedef struct {
    u16 v0, v1, v2;             /* position numbers */
    u16 pad06;
    u16 u0, t0, u1, t1, u2, t2; /* 4096 is the width or height of the texture */
    u16 n0, n1, n2;             /* normal numbers */
    u16 pad1A;
} EffectPolyEnt;

extern EffectPolyHdr *g_EffectPolyHdr;
extern ChrTextureInfo *g_EffectPacketTexInfo;
extern s32 g_EffectPacketPolyCount;
extern s32 g_EffectPacketMaxVtx;
extern s32 g_EffectPacketMaxNorm;
extern s16 g_EffectPacketPrevTexIdx;
extern s16 g_EffectPacketPrevMat;
extern s16 g_EffectPacketPrevPrg;
extern s16 Ch_EffectPrevTexAttr;

#define EFF_MAX(a, b) ((a) > (b) ? (a) : (b))

/* GS UV with four fraction bits to a coordinate relative to the texture size */
#define EFF_TEXCOORD(value, size) ((s32)((value * 4096.0f) / (size * 16.0f)))

void Ch_EffectPacketStorePoly(EffectVtx *v0, EffectVtx *v1, EffectVtx *v2, int unusedCount)
{
    if (g_EffectPacketTexIdx != g_EffectPacketPrevTexIdx || g_EffectPacketMat != g_EffectPacketPrevMat ||
        g_EffectPacketPrg != g_EffectPacketPrevPrg || Ch_EffectTexAttr != Ch_EffectPrevTexAttr) {
        g_EffectPacketPrevTexIdx = g_EffectPacketTexIdx;
        g_EffectPacketPrevMat = g_EffectPacketMat;
        g_EffectPacketPrevPrg = g_EffectPacketPrg;
        Ch_EffectPrevTexAttr = Ch_EffectTexAttr;
        if (g_EffectPacketWritePtr != 0) {
            g_EffectPacketTexInfo = g_ChrCurTextureLinks != 0 ? g_ChrCurTextureLinks + g_EffectPacketTexIdx : 0;
            g_EffectPolyHdr = (EffectPolyHdr *)g_EffectPacketWritePtr;
            g_EffectPolyHdr->flag = 0;
            g_EffectPolyHdr->count = 0;
            g_EffectPolyHdr->type = 0x10;
            g_EffectPolyHdr->color[0] = 0xC0;
            g_EffectPolyHdr->color[1] = 0xC0;
            g_EffectPolyHdr->color[2] = 0xC0;
            g_EffectPolyHdr->color[3] = 0x7F;
            if (g_EffectPacketTexInfo != 0) {
                g_EffectPolyHdr->tex0[0] = g_EffectPacketTexInfo->tex0.words[0];
                g_EffectPolyHdr->tex0[1] = g_EffectPacketTexInfo->tex0.words[1];
                g_EffectPolyHdr->alpha = g_EffectPacketTexInfo->alphaMode;
                g_EffectPolyHdr->alphaFix = g_EffectPacketTexInfo->alphaFix;
            } else {
                g_EffectPolyHdr->tex0[1] = 0;
                g_EffectPolyHdr->tex0[0] = 0;
                g_EffectPolyHdr->alpha = 0x44;
                g_EffectPolyHdr->alphaFix = 0x80;
            }
            g_EffectPacketWritePtr += sizeof(EffectPolyHdr);
        } else {
            g_EffectPacketSize += sizeof(EffectPolyHdr);
        }
    }
    if (g_EffectPacketWritePtr != 0) {
        EffectPolyEnt *e = (EffectPolyEnt *)g_EffectPacketWritePtr;

        e->pad06 = 0;
        e->v0 = v0->v;
        e->v1 = v1->v;
        e->v2 = v2->v;
        e->n0 = v0->n;
        e->n1 = v1->n;
        e->n2 = v2->n;
        if (g_EffectPacketTexInfo != 0) {
            ChrTextureInfo *tex = g_EffectPacketTexInfo;
            e->u0 = EFF_TEXCOORD(v0->u, tex->width);
            e->t0 = EFF_TEXCOORD(v0->t, tex->height);
            e->u1 = EFF_TEXCOORD(v1->u, tex->width);
            e->t1 = EFF_TEXCOORD(v1->t, tex->height);
            e->u2 = EFF_TEXCOORD(v2->u, tex->width);
            e->t2 = EFF_TEXCOORD(v2->t, tex->height);
        }
        g_EffectPacketWritePtr += sizeof(EffectPolyEnt);
        g_EffectPolyHdr->count++;
    } else {
        g_EffectPacketSize += sizeof(EffectPolyEnt);
        g_EffectPacketMaxVtx = EFF_MAX(EFF_MAX(EFF_MAX(v0->v, v1->v), v2->v), g_EffectPacketMaxVtx);
        g_EffectPacketMaxNorm = EFF_MAX(EFF_MAX(EFF_MAX(v0->n, v1->n), v2->n), g_EffectPacketMaxNorm);
        g_EffectPacketPolyCount++;
    }
}

sptr Ch_EffectPacketGetCurPtr(void)
{
    return g_EffectPacketWritePtr;
}

/* The words hold offsets from the start of the packet. */
typedef struct EffectPacketHdr {
    s32 w00;
    s32 groups;    /* EffectPolyHdr, each followed by its triangles */
    s32 positions; /* this and normals point outside the packet, into the character */
    s32 normals;
    u16 triangleCount;
    u16 positionCount;
    u16 normalCount;
    char b16;
    char b17;
} EffectPacketHdr;

extern EffectPacketHdr *g_EffectPacketHdr;
sptr sg_getvtex(void);
sptr sg_getnorm(void);

void Ch_EffectPacketSetPtr(sptr v)
{
    g_EffectPacketWritePtr = v;
    g_EffectPacketPrevTexIdx = -1;
    g_EffectPacketPrevMat = -1;
    g_EffectPacketPrevPrg = -1;
    Ch_EffectPrevTexAttr = -1;
    if (v != 0) {
        sptr next = g_EffectPacketWritePtr + 0x20;

        DISC_SET(EffectPacketHdr, ((EffectPacketHdr *)v)->groups, next - v);
        g_EffectPacketWritePtr = next;
        ((EffectPacketHdr *)v)->w00 = 0;
        g_EffectPacketHdr = (EffectPacketHdr *)v;
        g_EffectPacketHdr->positions = sg_getvtex() - (sptr)g_EffectPacketHdr;
        g_EffectPacketHdr->normals = sg_getnorm() - (sptr)g_EffectPacketHdr;
        g_EffectPacketHdr->triangleCount = g_EffectPacketPolyCount;
        g_EffectPacketHdr->positionCount = g_EffectPacketMaxVtx + 1;
        g_EffectPacketHdr->normalCount = g_EffectPacketMaxNorm + 1;
        g_EffectPacketHdr->b16 = 0;
        g_EffectPacketHdr->b17 = 0;
    } else {
        g_EffectPacketSize = 0x20;
        g_EffectPacketPolyCount = 0;
        g_EffectPacketMaxVtx = 0;
        g_EffectPacketMaxNorm = 0;
    }
}

s32 Ch_EffectPacketGetSize(void)
{
    return g_EffectPacketSize;
}
