/* tu_020 0x113938-0x113ff8: low; ~Ch (config/tu_map.tsv) */
/* Builds the effect packet of a character model: a list of its triangles with vertex and normal numbers and texture
 * coordinates, grouped by texture and material, for the particle effects in opu_2A6FE8.c. The build runs twice,
 * started in ch_10AD70.c: first without a buffer, to count the size and the polygons, then with a buffer, to write
 * the data. Ch_EffectPacketStoreStrip in sg_10DE98.c feeds it triangles from strips. */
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
    u16 v0;
    u16 v1;
    u16 v2;
    u16 pad06;
    u16 u0;
    u16 t0;
    u16 u1;
    u16 t1;
    u16 u2;
    u16 t2;
    u16 n0;
    u16 n1;
    u16 n2;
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

void Ch_EffectPacketStorePoly(EffectVtx *a0, EffectVtx *a1, EffectVtx *a2, int unusedCount)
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
            g_EffectPacketWritePtr += 0x20;
        } else {
            g_EffectPacketSize += 0x20;
        }
    }
    if (g_EffectPacketWritePtr != 0) {
        EffectPolyEnt *e = (EffectPolyEnt *)g_EffectPacketWritePtr;

        e->pad06 = 0;
        e->v0 = a0->v;
        e->v1 = a1->v;
        e->v2 = a2->v;
        e->n0 = a0->n;
        e->n1 = a1->n;
        e->n2 = a2->n;
        if (g_EffectPacketTexInfo != 0) {
            ChrTextureInfo *tex = g_EffectPacketTexInfo;
            e->u0 = (s32)((a0->u * 4096.0f) / (tex->width * 16.0f));
            e->t0 = (s32)((a0->t * 4096.0f) / (tex->height * 16.0f));
            e->u1 = (s32)((a1->u * 4096.0f) / (tex->width * 16.0f));
            e->t1 = (s32)((a1->t * 4096.0f) / (tex->height * 16.0f));
            e->u2 = (s32)((a2->u * 4096.0f) / (tex->width * 16.0f));
            e->t2 = (s32)((a2->t * 4096.0f) / (tex->height * 16.0f));
        }
        g_EffectPacketWritePtr += 0x1C;
        g_EffectPolyHdr->count++;
    } else {
        g_EffectPacketSize += 0x1C;
        g_EffectPacketMaxVtx = EFF_MAX(EFF_MAX(EFF_MAX(a0->v, a1->v), a2->v), g_EffectPacketMaxVtx);
        g_EffectPacketMaxNorm = EFF_MAX(EFF_MAX(EFF_MAX(a0->n, a1->n), a2->n), g_EffectPacketMaxNorm);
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
    s32 w04;
    s32 w08;
    s32 w0C;
    u16 h10;
    u16 h12;
    u16 h14;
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

        DISC_SET(EffectPacketHdr, ((EffectPacketHdr *)v)->w04, next - v);
        g_EffectPacketWritePtr = next;
        ((EffectPacketHdr *)v)->w00 = 0;
        g_EffectPacketHdr = (EffectPacketHdr *)v;
        g_EffectPacketHdr->w08 = sg_getvtex() - (sptr)g_EffectPacketHdr;
        g_EffectPacketHdr->w0C = sg_getnorm() - (sptr)g_EffectPacketHdr;
        g_EffectPacketHdr->h10 = g_EffectPacketPolyCount;
        g_EffectPacketHdr->h12 = g_EffectPacketMaxVtx + 1;
        g_EffectPacketHdr->h14 = g_EffectPacketMaxNorm + 1;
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
