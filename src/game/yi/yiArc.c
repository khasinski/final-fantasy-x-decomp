/* tu_128 0x17a9c0-0x17db20: low; unk_17A9C0 (config/tu_map.tsv) */
/* Reads and writes the chunk file format of the maps (version 0x110). The reader is called by the map loader in
 * yiMap.c and fills the map work with objects, their draw packets, textures, palettes, fog, animations and
 * texture swap frames. Texture pixels go to the GS, or, from GS block 0x3C00 on, into a buffer in main memory, where
 * 8-bit images are reordered. The two writers, which save the same chunks to a file, have no caller. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/gs_values.h"
#include "ffx/gs_env.h"
#include "ffx/dma_channel.h"
#include "ffx/vif.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"

void sceVu0UnitMatrix(void *m);

enum {
    YI_ARC_MAGIC = 0x214365,
    YI_ARC_V100 = 0x100,
    YI_ARC_V110 = 0x110,
    YI_TEXTURE_BUFFER_BASE = 0x3C00
};

enum YiChunkType {
    YI_CHUNK_OBJECT = 0,
    YI_CHUNK_PACKET = 1,
    YI_CHUNK_TEXTURE = 2,
    YI_CHUNK_PALETTE = 3,
    YI_CHUNK_FOG = 4,
    YI_CHUNK_ANIM_HEADERS = 5,
    YI_CHUNK_TEX_SWAP = 6,
    YI_CHUNK_VECTORS = 7,
    YI_CHUNK_ANIM_KEYS = 8
};

/* A chunk's size excludes this header. Animation chunks without an index
 * append to the current list. Palette chunks reuse the index for their mode. */
typedef struct {
    u32 indexed;
    union {
        u32 index;
        u32 paletteMode;
    } target;
    u32 keyCount;
    u32 pad0C[5];
} YiChunkInfo;

typedef struct {
    u32 type;
    u32 size;
    u8 pad08[0x18];
    YiChunkInfo info;
} YiChunkHeader;

typedef struct {
    u32 bp, psm, tbw, w, h;
} YiImageTransfer;

void yiObjInit(YiDObj *o)
{
    Blk64 m;
    float v[4];
    int i;

    memset(v, 0, sizeof(v));
    v[3] = 1.0f;
    o->maskBit = 0;
    o->kind = 0;
    o->flags = 0;
    for (i = 0; i < 4; i++) {
        o->rotation[i] = o->translation[i] = o->v70[i] = v[i];
    }
    o->nodeCount = 0;
    o->uvOffset[0] = 0;
    o->rotationOrder = 0;
    o->animCount = 0;
    for (i = 0; i < 4; i++) {
        o->anims[i] = 0;
    }
    o->vifCode[0] = 0;
    o->vifCode[1] = 0;
    o->vifCode[2] = 0;
    o->vifCode[3] = VIF_UNPACK_V4_32_CODE(4, 0x14);
    sceVu0UnitMatrix(&m);
    *o->matrix = m;
}

int yiPacketNodeInit(YiPacketNode *o) {
    o->flags = 0;
    o->h32 = 0;
    o->pass = 0;
    o->qwc = 0;
    o->packet = 0;
    o->link = 0;
    o->prevDrawn = 0;
    o->next = 0;
    o->prev = 0;
    NO_RESULT;
}

typedef struct {
    u16 flags;
    u16 kind;
    u16 maskBit;
    u8 pad06[0x4A];
    float rotation[4];
    float translation[4];
    float v70[4];
} YiWideObject;

typedef struct {
    u16 flags;
    u16 h02;
    s32 pass;
    u8 pad08[8];
    float center[4];
    float v20[4];
    float radius[4];
    float f40;
    float depth;
    u32 pad48;
    s32 qwc;
} YiWidePacketNode;

void yiCopyVec4(void *dst, void *src) {
    float *out = dst;
    float *in = src;
    s32 i = 3;

    do {
        float value = *in++;
        i--;
        *out++ = value;
    } while (i >= 0);
}

void yiObjLoadWideRecord(YiDObj *dst, YiWideObject *src) {
    dst->flags = src->flags;
    dst->kind = src->kind;
    dst->maskBit = src->maskBit;
    yiCopyVec4(dst->rotation, src->rotation);
    yiCopyVec4(dst->translation, src->translation);
    yiCopyVec4(dst->v70, src->v70);
}

void yiObjSaveWideRecord(YiWideObject *dst, YiDObj *src) {
    dst->flags = src->flags;
    dst->kind = src->kind;
    dst->maskBit = src->maskBit;
    yiCopyVec4(dst->rotation, src->rotation);
    yiCopyVec4(dst->translation, src->translation);
    yiCopyVec4(dst->v70, src->v70);
}

void yiPacketNodeLoadWideRecord(YiPacketNode *dst, YiWidePacketNode *src) {
    dst->flags = src->flags;
    dst->h32 = src->h02;
    dst->pass = src->pass;
    dst->f38 = src->f40;
    dst->depth = src->depth;
    dst->qwc = src->qwc;
    yiCopyVec4(dst->center, src->center);
    yiCopyVec4(dst->v10, src->v20);
    yiCopyVec4(dst->radius, src->radius);
}

void yiPacketNodeSaveWideRecord(YiWidePacketNode *dst, YiPacketNode *src) {
    dst->flags = src->flags;
    dst->f40 = src->f38;
    dst->h02 = src->h32;
    dst->depth = src->depth;
    dst->pass = src->pass;
    dst->qwc = src->qwc;
    yiCopyVec4(dst->center, src->center);
    yiCopyVec4(dst->v20, src->v10);
    yiCopyVec4(dst->radius, src->radius);
}

typedef struct YiFogChunk100 {
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    u8 pad10[0x10];
    YiRgba backColor[3];
} YiFogChunk100;

void yiFogLoadWithoutAngles(YiRenderWork *ctx, YiFogChunk100 *record) {
    YiRgba *dst;
    YiRgba *src;
    s32 i;

    ctx->fogColor = record->fogColor;
    ctx->fogLimit = record->fogLimit;
    ctx->fogNear = record->fogNear;
    ctx->fogFar = record->fogFar;
    dst = ctx->backColor;
    src = record->backColor;
    i = 2;
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
}

/* Both uncalled copies use the in-memory offset for d20. The V110
 * texture header below stores that field at 0x38 instead. */
void yiTexPageCopy(YiTexturePage *dst, YiTexturePage *src) {
    dst->used = src->used;
    dst->d20 = src->d20;
    dst->bp = src->bp;
    dst->tbw = src->tbw;
    dst->psm = src->psm;
    dst->w = src->w;
    dst->h = src->h;
}

void yiTexPageCopy2(YiTexturePage *dst, YiTexturePage *src) {
    dst->used = src->used;
    dst->d20 = src->d20;
    dst->bp = src->bp;
    dst->tbw = src->tbw;
    dst->psm = src->psm;
    dst->w = src->w;
    dst->h = src->h;
}

/* DEBT(TYPE): yiObjLoad and yiObjSaveChunk were compiled with a call that has a result in $v0: the first register after
 * the second call is $v1. All other callers end in a tail call (j yiCopyVec4), which the compiler only makes for a void
 * function, like the definition. The original calls yiCopyVec4 itself in all of them. */
#define CALL_yiCopyVec4_INT EE_PROTO(int (*)(void *, void *), yiCopyVec4)

void yiObjLoad(YiDObj *obj, YiDObjChunk *chunk) {
    int i;

    obj->flags = chunk->flags;
    obj->kind = chunk->kind;
    obj->maskBit = (u16) chunk->maskBit;
    obj->rotationOrder = chunk->rotationOrder;
    obj->w88 = chunk->w08;
    CALL_yiCopyVec4_INT(obj->rotation, chunk->rotation);
    CALL_yiCopyVec4_INT(obj->translation, chunk->translation);
    obj->animCount = chunk->animCount;
    for (i = 0; i < 4; i++) {
        obj->anims[i] = chunk->anims[i];
    }
}

void yiObjSaveChunk(YiDObjChunk *chunk, YiDObj *obj)
{
    int i;

    chunk->flags = obj->flags;
    chunk->kind = obj->kind;
    chunk->maskBit = obj->maskBit;
    chunk->rotationOrder = obj->rotationOrder;
    chunk->w08 = obj->w88;
    CALL_yiCopyVec4_INT(chunk->rotation, obj->rotation);
    CALL_yiCopyVec4_INT(chunk->translation, obj->translation);
    chunk->animCount = obj->animCount;
    for (i = 0; i < 4; i++) {
        chunk->anims[i] = obj->anims[i];
    }
}

void yiPacketNodeLoad(YiPacketNode *o, YiPacketNodeChunk *s)
{
    o->flags = s->flags;
    o->qwc = s->qwc;
    o->h32 = s->h02;
    o->f38 = s->f08;
    o->pass = s->pass;
    o->dobj = s->dobj;
    yiCopyVec4(o->center, s->center);
    yiCopyVec4(o->v10, s->v20);
    yiCopyVec4(o->radius, s->radius);
}

void yiPacketNodeSave(YiPacketNodeChunk *s, YiPacketNode *o)
{
    s->flags = o->flags;
    s->qwc = o->qwc;
    s->h02 = o->h32;
    s->f08 = o->f38;
    s->pass = o->pass;
    s->dobj = o->dobj;
    yiCopyVec4(s->center, o->center);
    yiCopyVec4(s->v20, o->v10);
    yiCopyVec4(s->radius, o->radius);
}

typedef struct {
    u32 group;
    u32 animCount;
    u32 anims[4];
    u32 packetQwc;
    u32 h14;
    u32 csa;
    u32 clutQwc;
    u32 clutIndex;
    u32 pad2C[5];
} YiTexSwapChunk;

typedef struct {
    YiRgba backColor[3];
    YiRgba fogColor;
    float fogLimit;
    float fogNear;
    float fogFar;
    float angleX;
    float angleY;
    u8 pad24[0xC];
    float battleCenter[4];
} YiFogChunk;

void yiFogLoad(YiRenderWork *ctx, YiFogChunk *record) {
    float *vector = record->battleCenter;
    YiRgba *dst;
    YiRgba *src;
    s32 i;
    ctx->fogColor = record->fogColor;
    ctx->fogLimit = record->fogLimit;
    ctx->fogNear = record->fogNear;
    ctx->fogFar = record->fogFar;
    ctx->angleX = record->angleX;
    ctx->angleY = record->angleY;
    dst = ctx->backColor;
    src = record->backColor;
    i = 2;
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
    yiCopyVec4(ctx->battleCenter, vector);
}

void yiFogSave(YiFogChunk *record, YiRenderWork *ctx) {
    float *vector = record->battleCenter;
    YiRgba *dst;
    YiRgba *src;
    s32 i;
    record->fogColor = ctx->fogColor;
    record->fogLimit = ctx->fogLimit;
    record->fogNear = ctx->fogNear;
    record->fogFar = ctx->fogFar;
    record->angleX = ctx->angleX;
    record->angleY = ctx->angleY;
    dst = record->backColor;
    src = ctx->backColor;
    i = 2;
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
    yiCopyVec4(vector, ctx->battleCenter);
}

void yiTexHeaderSave(YiTexHeaderChunk *d, YiTexturePage *s) {
    d->used = s->used;
    d->d20 = s->d20;
    d->bp = s->bp;
    d->tbw = s->tbw;
    d->psm = s->psm;
    d->w = s->w;
    d->h = s->h;
}

void yiTexHeaderLoad(YiTexturePage *d, YiTexHeaderChunk *s) {
    d->used = s->used;
    d->d20 = s->d20;
    d->bp = s->bp;
    d->tbw = s->tbw;
    d->psm = s->psm;
    d->w = s->w;
    d->h = s->h;
}

void yiCopyRecordFourVec4(YiAnimInterpKey *d, YiAnimInterpKey *s) {
    d->flags = s->flags;
    d->duration = s->duration;
    d->interpolation = s->interpolation;
    d->w08 = s->w08;
    yiCopyVec4(d->tangentFrom, s->tangentFrom);
    yiCopyVec4(d->tangentTo, s->tangentTo);
    yiCopyVec4(d->from, s->from);
    yiCopyVec4(d->to, s->to);
}

void yiLoadMatrixChunk(YiRenderWork *a, YiVectorChunk *b) {
    int i;
    int j;
    a->vectorCount = b->count;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            a->vectors[i][j] = b->v[i][j];
        }
    }
}

void yiSaveMatrixChunk(YiRenderWork *a, YiVectorChunk *b) {
    int i;
    int j;
    b->count = a->vectorCount;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            b->v[i][j] = a->vectors[i][j];
        }
    }
}

int yiMapFileRead(YiRenderWork *ctx, u8 *data);
/* Two callers test the result, but there is no return statement: they get the result of yiMapFileRead (0) or the
 * version that is still in $v0. */
int yiArc_readmem(void *ctx, YiArcHeader *header)
{
    switch (header->version) {
    case YI_ARC_V100:
        break;
    case YI_ARC_V110:
        yiMapFileRead(ctx, (u8 *)header);
        break;
    default:
        YI_BREAK();
        break;
    }
    NO_RESULT;
}

/* The tag specifies four writes, but this function prepares only the first
 * two. Leave the trailing quadwords untouched, as in the original transfer. */
typedef struct {
    GifTagWords gif;
    GsAdWords frame1;
    GsAdWords frame2;
} YiFrameGifPrefix;

extern YiFrameGifPrefix g_YiFrameGifPacket;

void yiSendFrameRegsPacket(void) {
    DmaChannel *gif;
    GsAdWords *frame1, *frame2;

    g_YiFrameGifPacket.gif.tagLo = GIF_TAG_EOP | 4;
    g_YiFrameGifPacket.gif.tagHi = SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1) >> 32;
    frame1 = &g_YiFrameGifPacket.frame1;
    g_YiFrameGifPacket.gif.regsLo = GIF_REG_AD;
    g_YiFrameGifPacket.gif.regsHi = 0;
    frame1->dataLo = SCE_GS_SET_FRAME(0, 0, SCE_GS_PSMCT24, 0);
    frame1->dataHi = 1;
    frame1->regLo = GS_REG_FRAME_1;
    frame1->regHi = 0;
    frame2 = &g_YiFrameGifPacket.frame2;
    frame2->dataLo = SCE_GS_SET_FRAME(0, 0, SCE_GS_PSMCT24, 0);
    frame2->dataHi = 1;
    frame2->regLo = GS_REG_FRAME_2;
    frame2->regHi = 0;
    gif = sceDmaGetChan(DMA_CHAN_GIF);
    sceDmaSync(gif, 0, 0x100);
    gif->chcr.bytes[0] |= DMA_CHCR_DIR;
    *(u8 *)gif |= DMA_CHCR_TTE;
    gif->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(gif);
    FlushCache(0);
    sceDmaSendN(gif, &g_YiFrameGifPacket, 5);
    sceGsSyncPath(0, 0);
}

void yiLoadVramImage(YiRenderWork *ctx, void *tex, void *p);
void sceVu0RotMatrixX(void *dst, void *src, float a);
void sceVu0RotMatrixY(void *dst, void *src, float a);
void Sg_MFIFOSync(void);

int yiMapFileRead(YiRenderWork *ctx, u8 *data)
{
    GsLoadImage gs_ctx;
    YiImageTransfer info;
    YiPacketNode *prev;
    YiArcHeader *hdr;
    YiDObj *curEnt;
    u32 curIdx;

    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    hdr = (YiArcHeader *)data;
    data += sizeof(*hdr);
    if (hdr->magic != YI_ARC_MAGIC) {
        YI_BREAK();
        NO_RESULT;
    }
    if (hdr->version != YI_ARC_V110) {
        YI_BREAK();
        NO_RESULT;
    }
    curEnt = 0;
    while (hdr->chunkCount != 0) {
        YiChunkHeader *chunk = (YiChunkHeader *)data;
        data += sizeof(*chunk);
        switch (chunk->type) {
        case YI_CHUNK_OBJECT: {
            u32 idx = ctx->dobjCount;
            if (idx > 0x80) {
                YI_BREAK();
            }
            curIdx = idx;
            ctx->dobjCount = curIdx + 1;
            prev = 0;
            curEnt = &ctx->ent[curIdx];
            yiObjInit(curEnt);
            yiObjLoad(curEnt, (YiDObjChunk *)data);
            data += chunk->size;
            curEnt->nodeCount = 0;
            break;
        }
        case YI_CHUNK_PACKET: {
            u32 idx = ctx->nodeCount;
            YiPacketNode *node;
            u32 qwc;
            if (idx > 0x800) {
                YI_BREAK();
            }
            ctx->nodeCount = idx + 1;
            node = &ctx->nodes[idx];
            yiPacketNodeInit(node);
            curEnt->nodeCount++;
            yiPacketNodeLoad(node, (YiPacketNodeChunk *)data);
            data += sizeof(YiPacketNodeChunk);
            node->packet = data;
            if (prev == 0) {
                curEnt->head = node;
                prev = node;
                node->prev = 0;
                node->link = 0;
            } else {
                prev->next = node;
                node->prev = prev;
                node->link = 0;
                prev = node;
            }
            qwc = (chunk->size - sizeof(YiPacketNodeChunk)) >> 4;
            node->dobj = curIdx;
            data += qwc << 4;
            if (node->qwc != qwc) {
                YI_BREAK();
                NO_RESULT;
            }
            if ((uptr)node->packet & 0xF) {
                YI_BREAK();
            }
            break;
        }
        case YI_CHUNK_TEXTURE: {
            YiTexturePage *tex = &ctx->res[ctx->texturePageCount];
            yiTexHeaderLoad(tex, (YiTexHeaderChunk *)data);
            data += sizeof(YiTexHeaderChunk);
            Sg_MFIFOSync();
            sceGsSyncPath(0, 0);
            if (tex->psm == SCE_GS_PSMT4) {
                sceGsSetDefLoadImage(&gs_ctx, (s16)tex->bp, (s16)(tex->tbw >> 1), SCE_GS_PSMCT32, 0, 0, (s16)(tex->w >> 1), (s16)(tex->h >> 2));
                info.tbw = tex->tbw >> 1;
                info.w = tex->w >> 1;
                info.h = tex->h >> 1;
                info.bp = tex->bp;
                info.psm = SCE_GS_PSMCT32;
            } else {
                u32 bp, tbw, psm, w, h;
                sceGsSetDefLoadImage(&gs_ctx, (s16)tex->bp, (s16)tex->tbw, (s16)tex->psm, 0, 0, (s16)tex->w, (s16)tex->h);
                bp = tex->bp;
                tbw = tex->tbw;
                psm = tex->psm;
                w = tex->w;
                h = tex->h;
                info.tbw = tbw;
                info.psm = psm;
                info.w = w;
                info.h = h;
                info.bp = bp;
            }
            if (tex->bp >= YI_TEXTURE_BUFFER_BASE) {
                yiLoadVramImage(ctx, tex, data);
            } else {
                sceGsSyncPath(0, 0);
                FlushCache(0);
                sceGsExecLoadImage(&gs_ctx, data);
            }
            data += chunk->size - sizeof(YiTexHeaderChunk);
            ctx->texturePageCount++;
            break;
        }
        case YI_CHUNK_PALETTE: {
            u32 m = chunk->info.target.paletteMode;

            switch (m) {
            case 0:
            case 1:
                break;
            case 2:
                ctx->mode = m;
                yiClutAlloc_makepacket(ctx, (const R2Quad *)data, YI_PALETTE_COUNT, m);
                break;
            case 3:
                ctx->mode = m;
                yiClutAlloc_makepacket(ctx, (const R2Quad *)data, YI_PALETTE_COUNT, m);
                break;
            case 4:
                ctx->mode = m;
                yiClutAlloc_makepacket(ctx, (const R2Quad *)data, YI_PALETTE_COUNT, m);
                break;
            case -1: /* DEBT(FAKE): guessed value. The order of the tests needs one more label; 61 and everything above fits.
                      * The same function in FFX.exe, at 0x90F900, could settle it. */
                break;
            }
            data += chunk->size;
            break;
        }
        case YI_CHUNK_FOG: {
            float (*mat)[4];
            yiFogLoad(ctx, (YiFogChunk *)data);
            mat = ctx->angleMatrix;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixX(mat, mat, (float)((double)(ctx->angleX / 180.0f) * 3.141592653589793));
            sceVu0RotMatrixY(mat, mat, (float)((double)(ctx->angleY / 180.0f) * 3.141592653589793));
            data += chunk->size;
            break;
        }
        case YI_CHUNK_ANIM_HEADERS: {
            YiChunkInfo *sub = &chunk->info;
            if (sub->indexed != 0) {
                u32 idx = sub->target.index;
                ctx->anim.keyCounts[idx] = sub->keyCount;
                ctx->anim.headers[idx] = (YiAnimHdr *)data;
                ctx->anim.count++;
            } else {
                u32 idx = ctx->anim.count;
                ctx->anim.keyCounts[idx] = chunk->size >> 7;
                ctx->anim.headers[idx] = (YiAnimHdr *)data;
                ctx->anim.count++;
            }
            data += chunk->size;
            break;
        }
        case YI_CHUNK_ANIM_KEYS: {
            YiChunkInfo *sub = &chunk->info;
            if (sub->indexed != 0) {
                u32 idx = sub->target.index;
                ctx->anim.keyCounts[idx] = sub->keyCount;
                ctx->anim.keys[idx] = (YiAnimKey *)data;
                ctx->anim.count++;
            } else {
                u32 idx = ctx->anim.count;
                ctx->anim.keyCounts[idx] = chunk->size >> 5;
                ctx->anim.keys[idx] = (YiAnimKey *)data;
                ctx->anim.count++;
            }
            data += chunk->size;
            break;
        }
        case YI_CHUNK_TEX_SWAP: {
            YiTexSwapChunk *swap = (YiTexSwapChunk *)data;
            u32 j;
            if (swap->group >= ctx->texSwapCount) {
                ctx->texSwapCount = swap->group + 1;
            }
            j = ctx->grp[swap->group].frameCount;
            ctx->grp[swap->group].frames[j].w00 = 0;
            ctx->grp[swap->group].frames[j].p04 = 0;
            ctx->grp[swap->group].frames[j].qwc = swap->packetQwc;
            ctx->grp[swap->group].frames[j].packet = data + sizeof(*swap);
            {
                u32 clutQwc = swap->clutQwc;
                if (clutQwc != 0) {
                    ctx->grp[swap->group].frames[j].colors = clutQwc << 2;
                    ctx->grp[swap->group].frames[j].clut = data + sizeof(*swap) + (swap->packetQwc << 4);
                    ctx->grp[swap->group].frames[j].h14 = swap->h14;
                    ctx->grp[swap->group].frames[j].csa = swap->csa;
                    ctx->grp[swap->group].frames[j].clutIndex = swap->clutIndex;
                } else {
                    ctx->grp[swap->group].frames[j].clut = 0;
                    ctx->grp[swap->group].frames[j].colors = 0;
                    ctx->grp[swap->group].frames[j].h14 = 0;
                    ctx->grp[swap->group].frames[j].csa = 0;
                    ctx->grp[swap->group].frames[j].clutIndex = 0;
                }
            }
            ctx->grp[swap->group].frameCount++;
            if (swap->animCount != 0) {
                int i;
                ctx->grp[swap->group].animCount = swap->animCount;
                for (i = 0; i < 4; i++) {
                    ctx->grp[swap->group].anims[i] = swap->anims[i];
                }
            }
            data += chunk->size;
            break;
        }
        case YI_CHUNK_VECTORS:
            yiLoadMatrixChunk(ctx, (YiVectorChunk *)data);
            data += chunk->size;
            break;
        default:
            YI_BREAK();
            break;
        }
        hdr->chunkCount--;
    }
    return 0;
}

typedef struct {
    u8 b[16];
} YiBlk16;

typedef struct {
    u8 b[32];
} YiBlk32;

int yiSwizzleImage(int width, int height, u8 *src, u8 *dst);

void yiLoadVramImage(YiRenderWork *ctx, void *texture, void *pixels)
{
    YiTexturePage *tex = texture;
    u32 *src = pixels;
    u32 *dst = (u32 *)(ctx->textureData + ((tex->bp - YI_TEXTURE_BUFFER_BASE) << 8));
    /* DEBT(FAKE): not used, field and divisor are guessed. The code fits an unused signed division here, whose -1 stays in a
     * register for the two below. Fitting: bp, tbw or psm divided by a power of two from 4 up (tried to 8192), and bp % 32.
     * Not fitting: w, h, a division by 2, 3 or 10. */
    int page = (s32)tex->bp / GS_BLOCKS_PER_PAGE;
    int i, j, n;

    switch (tex->psm) {
    case SCE_GS_PSMT4:
        n = tex->w * tex->h;
        n = n / 32;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                dst[j] = src[j];
            }
            dst += 4;
            src += 4;
        }
        break;
    case SCE_GS_PSMT8:
        yiSwizzleImage(tex->w, tex->h, (u8 *)src, (u8 *)dst);
        break;
    case SCE_GS_PSMCT32:
        n = tex->w * tex->h;
        n = n / 8;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                dst[j] = src[j];
            }
            dst += 4;
            src += 4;
        }
        break;
    }
}

extern u8 g_YiSwizzleColumns4Tbl[];

static inline int yi_unpack_nibble(int value, unsigned shift)
{
    return (value & (0xF << shift)) >> shift;
}

int yiSwizzleColumns4(u8 *src0, u8 *dst0)
{
    u8 *dst = dst0;
    u8 *src = src0;
    unsigned bank, row, pair;
    int out = 0;
    int index;
    u32 pixel, shiftLo, shiftHi, byteIndex;
    int byteLo, byteHi;
    u32 packed;
    u8 hi;

    for (bank = 0; bank < 4; bank++) {
        index = (bank & 1) << 7;
        for (row = 0; row < 16; row++) {
            for (pair = 0; pair < 4; pair++) {
                pixel = g_YiSwizzleColumns4Tbl[index];
                shiftLo = (pixel & 1) << 2;
                byteIndex = pixel >> 1;
                byteLo = src[byteIndex];
                packed = yi_unpack_nibble(byteLo, shiftLo);

                pixel = g_YiSwizzleColumns4Tbl[index + 1];
                byteIndex = pixel >> 1;
                byteHi = src[byteIndex];
                shiftHi = (pixel & 1) << 2;
                hi = yi_unpack_nibble(byteHi, shiftHi);
                index += 2;

                packed |= (hi << 4) & ~0xF;
                dst[out] = packed;
                out++;
            }
        }
        src += 0x40;
    }
    return 0;
}

extern u8 g_YiSwizzleColumnsTbl[];
extern u8 g_YiSwizzlePage4BlockTable[];
extern u8 g_YiSwizzlePage4IndexTable[];
extern u8 g_YiSwizzlePageBlockTable[];
extern u8 g_YiSwizzlePageIndexTable[];
void *yiMalloc(int size);

int yiSwizzleColumns(u8 *src, u8 *dst)
{
    unsigned int i, j, k;
    int idx;
    int n = 0;
    u8 *d = dst;
    u8 *s = src;

    for (i = 0; i < 4; i++) {
        idx = (i & 1) << 6;
        for (j = 0; j < 16; j++) {
            for (k = 0; k < 4; k++) {
                d[n] = s[g_YiSwizzleColumnsTbl[idx]];
                idx++;
                n++;
            }
        }
        s += 0x40;
    }
    return 0;
}

int yiSwizzlePage4(int w, int h, u8 *src, u8 *dst)
{
    u8 buf1[0x100];
    u8 buf2[0x100];
    int *tblX;
    int *tblY;
    int i, j, k, n;
    int nx, ny;
    int sw = 0x40;
    int dw = 0x100;

    tblX = (int *)yiMalloc(0x800);
    tblY = (int *)yiMalloc(0x800);
    n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            int idx = g_YiSwizzlePage4IndexTable[n];
            tblX[idx] = j;
            tblY[idx] = i;
            n++;
        }
    }
    nx = w / 32;
    ny = h / 16;
    memset(buf1, 0, 0x100);
    memset(buf2, 0, 0x100);
    for (i = 0; i < ny; i++) {
        for (j = 0; j < nx; j++) {
            int blk = g_YiSwizzlePage4BlockTable[i * nx + j];
            u8 *p1 = src + i * (sw << 4) + j * 16;
            u8 *b1 = buf1;
            u8 *p2;
            u8 *b2;
            for (k = 0; k < 16; k++) {
                *(YiBlk16 *)b1 = *(YiBlk16 *)p1;
                b1 += 16;
                p1 += sw;
            }
            yiSwizzleColumns4(buf1, buf2);
            p2 = dst + tblY[blk] * (dw << 3) + tblX[blk] * 32;
            b2 = buf2;
            for (k = 0; k < 8; k++) {
                *(YiBlk32 *)p2 = *(YiBlk32 *)b2;
                b2 += 32;
                p2 += dw;
            }
        }
    }
    yiFree(tblX);
    yiFree(tblY);
    return 0;
}

int yiSwizzlePage(int w, int h, u8 *src, u8 *dst)
{
    u8 buf1[0x100];
    u8 buf2[0x100];
    int *tblX;
    int *tblY;
    int i, j, k, n;
    int nx, ny;
    int sw = 0x80;
    int dw = 0x100;

    tblX = (int *)yiMalloc(0x800);
    tblY = (int *)yiMalloc(0x800);
    n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            int idx = g_YiSwizzlePageIndexTable[n];
            tblX[idx] = j;
            tblY[idx] = i;
            n++;
        }
    }
    nx = w / 16;
    ny = h / 16;
    memset(buf1, 0, 0x100);
    memset(buf2, 0, 0x100);
    for (i = 0; i < ny; i++) {
        for (j = 0; j < nx; j++) {
            int blk = g_YiSwizzlePageBlockTable[i * nx + j];
            u8 *p1 = src + i * (sw << 4) + j * 16;
            u8 *b1 = buf1;
            u8 *p2;
            u8 *b2;
            for (k = 0; k < 16; k++) {
                *(YiBlk16 *)b1 = *(YiBlk16 *)p1;
                b1 += 16;
                p1 += sw;
            }
            yiSwizzleColumns(buf1, buf2);
            p2 = dst + tblY[blk] * (dw << 3) + tblX[blk] * 32;
            b2 = buf2;
            for (k = 0; k < 8; k++) {
                *(YiBlk32 *)p2 = *(YiBlk32 *)b2;
                b2 += 32;
                p2 += dw;
            }
        }
    }
    yiFree(tblX);
    yiFree(tblY);
    return 0;
}

extern char g_YiSwizzleWidthErrorMsg[];
void *yiMalloc(int size);
int yiSwizzlePage(int w, int h, u8 *src, u8 *dst);
int fprintf(void *f, const char *fmt, ...);

int yiSwizzleImage(int w, int h, u8 *src, u8 *dst)
{
    int i, j, k;
    int nx, ny;
    int bw, bw2;
    int bh, bh2;
    u8 *buf1;
    u8 *buf2;

    for (i = 0; i < 11; i++) {
        if (w == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        fprintf(stderr, "Error : width is not 2^n\n");
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (h == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        fprintf(stderr, "Error : width is not 2^n\n");
        return -1;
    }

    buf1 = (u8 *)yiMalloc(0x20000);
    buf2 = (u8 *)yiMalloc(0x10000);
    memset(buf1, 0, 0x2000);
    memset(buf2, 0, 0x2000);

    nx = (w - 1) / 128 + 1;
    ny = (h - 1) / 64 + 1;
    if (nx == 1) {
        bw = w;
        bw2 = bw * 2;
    } else {
        bw = 128;
        bw2 = 256;
    }
    if (ny == 1) {
        bh = h;
        bh2 = h / 2;
    } else {
        bh = 64;
        bh2 = 32;
    }

    for (i = 0; i < ny; i++) {
        for (j = 0; j < nx; j++) {
            u8 *s = src + (bw * i) * (nx << 6) + (bw * j);
            u8 *d = buf1;
            for (k = 0; k < bh; k++) {
                memcpy(d, s, bw);
                d += 0x80;
                s += bw * nx;
            }
            yiSwizzlePage(0x80, 0x40, buf1, buf2);
            {
                int nxbh2 = nx * bh2;
                s = dst + (bw2 * i) * nxbh2 + (bw2 * j);
            }
            d = buf2;
            for (k = 0; k < bh2; k++) {
                memcpy(s, d, bw2);
                s += bw2 * nx;
                d += 0x100;
            }
        }
    }

    yiFree(buf1);
    yiFree(buf2);
    return 0;
}



/* The first DMA starts at the GS upload. The second includes both VIF
 * commands that bracket it and mask/unmask path 3. */
typedef struct {
    GifPacketTag gif;
    GsAdPacket bitbltbuf, trxpos, trxreg, trxdir;
} YiUploadSetup;

typedef struct {
    u32 flush, nop, maskPath3, direct;
} YiLoadImageBegin;

typedef struct {
    u32 unmaskPath3, nop1, nop2, nop3;
} YiLoadImageEnd;

void yiSendLoadImageGifVif1(void *unused, YiImageTransfer *image, YiUploadSetup *upload, void *pixels)
{
    u32 size = image->w * image->h;
    YiLoadImageBegin *pkt;
    YiUploadSetup *start;
    u32 *p;
    int qwc;
    DmaChannel *ch;

    switch (image->psm) {
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        size >>= 1;
        break;
    case SCE_GS_PSMCT16:
        size <<= 1;
        break;
    case SCE_GS_PSMCT24:
        size *= 3;
        break;
    case SCE_GS_PSMCT32:
        size <<= 2;
        break;
    }
    size >>= 4;
    pkt = Sg_PacketGetPtr();
    p = (u32 *)(pkt + 1);
    start = (YiUploadSetup *)p;
    *(YiUploadSetup *)p = *upload;
    p += sizeof(*upload) / sizeof(*p);
    ((GifTagWords *)p)->tagLo = size | GIF_TAG_EOP;
    ((GifTagWords *)p)->tagHi = SCE_GIF_SET_TAG(0, 0, 0, 0, 2, 0) >> 32;
    ((GifTagWords *)p)->regsLo = 0;
    ((GifTagWords *)p)->regsHi = 0;
    p += 4;
    memcpy(p, pixels, size << 4);
    p += size << 2;
    qwc = ((u8 *)p - (u8 *)start) >> 4;
    pkt->flush = VIF_FLUSH;
    pkt->nop = 0;
    pkt->maskPath3 = VIF_MSKPATH3 | 1;
    pkt->direct = qwc | VIF_DIRECTHL;
    ch = sceDmaGetChan(DMA_CHAN_GIF);
    ch->chcr.bytes[0] |= DMA_CHCR_DIR;
    *(u8 *)ch &= ~DMA_CHCR_TTE;
    ch->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    sceDmaSync(ch, 0, 0x100);
    sceDmaSendN(ch, start, qwc);
    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    ((YiLoadImageEnd *)p)->unmaskPath3 = VIF_MSKPATH3;
    ((YiLoadImageEnd *)p)->nop1 = 0;
    ((YiLoadImageEnd *)p)->nop2 = 0;
    ((YiLoadImageEnd *)p)->nop3 = 0;
    p += 4;
    ch = sceDmaGetChan(DMA_CHAN_VIF1);
    ch->chcr.bytes[0] |= DMA_CHCR_DIR;
    *(u8 *)ch &= ~DMA_CHCR_TTE;
    ch->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    sceDmaSync(ch, 0, 0x100);
    sceDmaSendN(ch, pkt, ((u8 *)p - (u8 *)pkt) >> 4);
    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
}


typedef union {
    GsReadbackGif read;
    struct {
        GifTagWords gif;
        GsAdWords trxdir;
    } reset;
} YiReadbackPacket;

extern YiReadbackPacket g_YiGsReadbackPacket;

/* The bus direction is read and written via separate addresses. An
 * in-place change makes the compiler keep a shared base register. */
typedef struct {
    u8 imr;
    u8 pad01[GS_BUSDIR_ADDR - GS_IMR_ADDR - 1];
    u8 busdir;
} YiGsControl;

void yiExecStoreImage(const GsStoreImage *packet, void *pixels)
{
    DmaChannel *ch;
    YiReadbackPacket *p;
    u32 size;
    s32 psm;

#ifdef FFX_TARGET_JP
    volatile u8 *csr = (volatile u8 *)GS_CSR_ADDR;
#else
    u8 *csr = (u8 *)GS_CSR_ADDR;
#endif

    sceGsSyncPath(0, 0);
    *csr &= ~GS_CSR_FINISH;
    p = &g_YiGsReadbackPacket;
    ch = sceDmaGetChan(DMA_CHAN_GIF);
    p->read = packet->gif;
    ch->chcr.bytes[0] |= DMA_CHCR_DIR;
    *(u8 *)ch &= ~DMA_CHCR_TTE;
    ch->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(ch);
    sceDmaSync(ch, 0, 0x100);
    FlushCache(0);
    sceDmaSendN(ch, p, 6);
wait_finish:
    /* EE GCC reloads CSR at every branch. A volatile load materializes
     * the full address before the byte read instead of using lbu's offset. */
    if (((*(u8 *)GS_CSR_ADDR >> 1) & 1) == 0) {
        goto wait_finish; /* DEBT(GOTO): a loop hoists the CSR address out of the wait. */
    }
    ((YiGsControl *)GS_IMR_ADDR)->busdir = *(u8 *)GS_BUSDIR_ADDR | 1;
    size = (s32)packet->gif.trxreg.size.height * (s32)packet->gif.trxreg.size.width;
    psm = (s32)packet->gif.bitbltbuf.source.format;
    switch (psm) {
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        size >>= 1;
        break;
    case SCE_GS_PSMCT16:
        size <<= 1;
        break;
    case SCE_GS_PSMCT24:
        size *= 3;
        break;
    case SCE_GS_PSMCT32:
        size <<= 2;
        break;
    }
    size >>= 4;
    ch->chcr.bytes[0] &= ~DMA_CHCR_DIR;
    *(u8 *)ch &= ~DMA_CHCR_TTE;
    ch->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    sceDmaRecvN(ch, pixels, size);
    sceDmaSync(ch, 0, 0x100);
    ((YiGsControl *)GS_IMR_ADDR)->busdir = *(u8 *)GS_BUSDIR_ADDR & ~1;
    p = &g_YiGsReadbackPacket;
    p->reset.gif.tagLo = GIF_TAG_EOP | 1;
    p->reset.gif.tagHi = SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1) >> 32;
    p->reset.gif.regsLo = GIF_REG_AD;
    p->reset.gif.regsHi = 0;
    {
        GsAdWords *trxdir = &p->reset.trxdir;
        trxdir->regLo = GS_REG_TRXDIR;
        trxdir->regHi = 0;
        /* DEBT(ORDER): keep both TRXDIR address stores ahead of the payload clear. */
        __asm__("" : "+r"(trxdir));
        trxdir->dataHi = 0;
        trxdir->dataLo = 0;
    }
    ch->chcr.bytes[0] |= DMA_CHCR_DIR;
    *(u8 *)ch &= ~DMA_CHCR_TTE;
    ch->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(ch);
    sceDmaSync(ch, 0, 0x100);
    FlushCache(0);
    sceDmaSendN(ch, p, 2);
    sceDmaSync(ch, 0, 0x100);
    sceGsSyncPath(0, 0);
    FlushCache(0);
}

void yiStoreVramToTextureData(YiRenderWork *ctx) {
    GsStoreImage sp;
    sceGsSetDefStoreImage(&sp, YI_TEXTURE_BUFFER_BASE, 1, SCE_GS_PSMCT32, 0, 0, 0x40, 0x400);
    yiExecStoreImage(&sp, ctx->textureData);
}

int yiArc_ClearFileHeader(YiArcHeader *header) {
    memset(header, 0, sizeof(*header));
    NO_RESULT;
}

int yiArc_ClearChunkHeader(YiChunkHeader *chunk) {
    memset(chunk, 0, sizeof(*chunk));
    NO_RESULT;
}

/* This writer includes the chunk headers in the total size. The object
 * writer below counts only the payloads. The reader uses chunkCount. */
int yiArc_GSmemwriteV110(YiRenderWork *ctx, const char *filename)
{
    YiArcHeader hdr;
    YiChunkHeader chunk;
    YiTexHeaderChunk header;
    GsStoreImage gs_ctx;
    int fd;
    u32 i;
    int size;
    u8 *buf;
    int j;
    int k;

    fd = sceOpen(filename, 0x602);
    yiArc_ClearFileHeader(&hdr);
    hdr.magic = YI_ARC_MAGIC;
    hdr.version = YI_ARC_V110;
    hdr.size = 0;
    hdr.chunkCount = 0;
    sceWrite(fd, &hdr, sizeof(hdr));

    for (i = 0; i < ctx->texturePageCount; i++) {
        size = ctx->res[i].w * ctx->res[i].h;

        switch (ctx->res[i].psm) {
        case SCE_GS_PSMT4:
            size /= 2;
            break;
        case SCE_GS_PSMT4HL:
            size /= 2;
            break;
        case SCE_GS_PSMT4HH:
            size /= 2;
            break;
        case SCE_GS_PSMCT16:
            size <<= 1;
            break;
        case SCE_GS_PSMCT32:
            size <<= 2;
            break;
        case SCE_GS_PSMCT24:
            size <<= 2;
            break;
        }

        switch (ctx->res[i].psm) {
        case SCE_GS_PSMT4:
            buf = (u8 *)yiMalloc(size << 1);
            sceGsSetDefStoreImage(&gs_ctx, (s16)ctx->res[i].bp, (s16)(ctx->res[i].tbw >> 1), SCE_GS_PSMCT32, 0, 0, (s16)(ctx->res[i].w >> 1), (s16)(ctx->res[i].h >> 2));
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            sceGsSyncPath(0, 0);
            FlushCache(0);
            break;
        case SCE_GS_PSMT4HH: {
            buf = (u8 *)yiMalloc(size << 3);
            sceGsSetDefStoreImage(&gs_ctx, (s16)ctx->res[i].bp, (s16)ctx->res[i].tbw, SCE_GS_PSMCT32, 0, 0, (s16)ctx->res[i].w, (s16)ctx->res[i].h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            sceGsSyncPath(0, 0);
            FlushCache(0);
            for (k = 0; k < size; k++) {
                u8 lo = buf[k * 8 + 3] >> 4;
                u8 hi = buf[k * 8 + 7] & 0xF0;
                u8 val = lo | hi;
                buf[k] = val;
            }
            FlushCache(0);
            break;
        }
        case SCE_GS_PSMT4HL: {
            buf = (u8 *)yiMalloc(size << 3);
            sceGsSetDefStoreImage(&gs_ctx, (s16)ctx->res[i].bp, (s16)ctx->res[i].tbw, SCE_GS_PSMCT32, 0, 0, (s16)ctx->res[i].w, (s16)ctx->res[i].h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            sceGsSyncPath(0, 0);
            FlushCache(0);
            for (k = 0; k < size; k++) {
                buf[k] = (buf[k * 8 + 3] & 0xF) | (buf[k * 8 + 7] << 4);
            }
            FlushCache(0);
            break;
        }
        case SCE_GS_PSMT8H:
        default:
            buf = (u8 *)yiMalloc(size);
            sceGsSetDefStoreImage(&gs_ctx, (s16)ctx->res[i].bp, (s16)ctx->res[i].tbw, (s16)ctx->res[i].psm, 0, 0, (s16)ctx->res[i].w, (s16)ctx->res[i].h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            sceGsSyncPath(0, 0);
            FlushCache(0);
            break;
        }

        yiArc_ClearChunkHeader(&chunk);
        chunk.type = YI_CHUNK_TEXTURE;
        chunk.size = size + sizeof(header);
        yiTexHeaderSave(&header, &ctx->res[i]);
        sceWrite(fd, &chunk, sizeof(chunk));
        sceWrite(fd, &header, sizeof(header));
        sceWrite(fd, buf, size);
        if (buf != 0) {
            yiFree(buf);
        }
        hdr.size += size + sizeof(chunk) + sizeof(header);
        hdr.chunkCount++;
    }

    size = YI_PALETTE_COUNT * YI_PALETTE_COLORS * sizeof(u32);
    buf = (u8 *)yiMalloc(size);
    switch (ctx->mode) {
    case 0:
        sceGsSetDefStoreImage(&gs_ctx, 0x2D80, 4, SCE_GS_PSMCT32, 0, 0, 0x100, 0x48);
        FlushCache(0);
        sceGsExecStoreImage(&gs_ctx, buf);
        break;
    case 1:
        sceGsSetDefStoreImage(&gs_ctx, 0x2D80, 1, SCE_GS_PSMCT32, 0, 0, 0x40, 0x120);
        FlushCache(0);
        sceGsExecStoreImage(&gs_ctx, buf);
        break;
    case 2:
    case 3:
    case 4: {
        u32 *dst = (u32 *)buf;
        for (j = 0; j < YI_PALETTE_COUNT; j++) {
            u32 *src = ctx->source[j].colors;
            for (k = 63; k >= 0; k--) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                src += 4;
                dst += 4;
            }
        }
        break;
    }
    }
    FlushCache(0);
    yiArc_ClearChunkHeader(&chunk);
    chunk.type = YI_CHUNK_PALETTE;
    chunk.size = size;
    {
        YiChunkInfo *sub = &chunk.info;
        sub->target.paletteMode = ctx->mode;
    }
    sceWrite(fd, &chunk, sizeof(chunk));
    sceWrite(fd, buf, YI_PALETTE_COUNT * YI_PALETTE_COLORS * sizeof(u32));
    hdr.size += size + sizeof(chunk);
    hdr.chunkCount++;
    yiFree(buf);
    sceLseek(fd, 0, 0);
    sceWrite(fd, &hdr, sizeof(hdr));
    sceClose(fd);
    return 0;
}

void yiArc_packetwriteV110(YiRenderWork *ctx, const char *filename)
{
    YiArcHeader hdr;
    YiChunkHeader chunk;
    YiDObjChunk objChunk;
    YiPacketNodeChunk nodeChunk;
    YiFogChunk fog;
    YiTexSwapChunk swap;
    YiVectorChunk vectors;
    int fd;
    int i;
    u32 j;

    fd = sceOpen(filename, 0x602);
    hdr.magic = YI_ARC_MAGIC;
    hdr.version = YI_ARC_V110;
    hdr.size = 0;
    hdr.chunkCount = 0;
    sceWrite(fd, &hdr, sizeof(hdr));

    for (i = 0; i < ctx->dobjCount; i++) {
        YiPacketNode *p;

        yiArc_ClearChunkHeader(&chunk);
        chunk.type = YI_CHUNK_OBJECT;
        chunk.size = sizeof(objChunk);
        sceWrite(fd, &chunk, sizeof(chunk));
        yiObjSaveChunk(&objChunk, &ctx->ent[i]);
        sceWrite(fd, &objChunk, sizeof(objChunk));
        hdr.size += sizeof(objChunk);
        hdr.chunkCount++;
        p = ctx->ent[i].head;
        while (p != 0) {
            chunk.type = YI_CHUNK_PACKET;
            chunk.size = (p->qwc << 4) + sizeof(nodeChunk);
            sceWrite(fd, &chunk, sizeof(chunk));
            yiPacketNodeSave(&nodeChunk, p);
            sceWrite(fd, &nodeChunk, sizeof(nodeChunk));
            sceWrite(fd, p->packet, p->qwc << 4);
            hdr.size += chunk.size;
            hdr.chunkCount++;
            p = p->next;
        }
    }

    yiFogSave(&fog, ctx);
    yiArc_ClearChunkHeader(&chunk);
    chunk.type = YI_CHUNK_FOG;
    chunk.size = sizeof(fog);
    sceWrite(fd, &chunk, sizeof(chunk));
    sceWrite(fd, &fog, sizeof(fog));
    hdr.size += sizeof(fog);
    hdr.chunkCount++;

    if (ctx->vectorCount > 0) {
        yiSaveMatrixChunk(ctx, &vectors);
        yiArc_ClearChunkHeader(&chunk);
        chunk.type = YI_CHUNK_VECTORS;
        chunk.size = sizeof(vectors);
        sceWrite(fd, &chunk, sizeof(chunk));
        sceWrite(fd, &vectors, chunk.size);
        hdr.size += chunk.size;
        hdr.chunkCount++;
    }

    i = 0;
    if (ctx->anim.count != 0) {
        YiChunkInfo *sub = &chunk.info;
        do {
            if (ctx->anim.headers[i] != 0) {
                yiArc_ClearChunkHeader(&chunk);
                chunk.type = YI_CHUNK_ANIM_HEADERS;
                chunk.size = ctx->anim.keyCounts[i] << 7;
                chunk.info.indexed = 1;
                sub->target.index = i;
                sub->keyCount = ctx->anim.keyCounts[i];
                sceWrite(fd, &chunk, sizeof(chunk));
                sceWrite(fd, ctx->anim.headers[i], chunk.size);
                hdr.size += chunk.size;
                hdr.chunkCount++;
            }
            if (ctx->anim.keys[i] != 0) {
                yiArc_ClearChunkHeader(&chunk);
                chunk.type = YI_CHUNK_ANIM_KEYS;
                if (ctx->anim.keyCounts[i] & 1) {
                    chunk.size = (ctx->anim.keyCounts[i] + 1) << 5;
                } else {
                    chunk.size = ctx->anim.keyCounts[i] << 5;
                }
                chunk.info.indexed = 1;
                sub->target.index = i;
                sub->keyCount = ctx->anim.keyCounts[i];
                sceWrite(fd, &chunk, sizeof(chunk));
                sceWrite(fd, ctx->anim.keys[i], ctx->anim.keyCounts[i] << 5);
                if (ctx->anim.keyCounts[i] & 1) {
                    sceWrite(fd, ctx->anim.keys[i], sizeof(YiAnimKey));
                }
                hdr.size += chunk.size;
                hdr.chunkCount++;
            }
            i++;
        } while (i < ctx->anim.count);
    }

    for (i = 0; i < ctx->texSwapCount; i++) {
        for (j = 0; j < ctx->grp[i].frameCount; j++) {
            int k;

            yiArc_ClearChunkHeader(&chunk);
            swap.group = i;
            chunk.type = YI_CHUNK_TEX_SWAP;
            chunk.size = (ctx->grp[i].frames[j].qwc << 4) + sizeof(swap);
            if (j == 0) {
                swap.animCount = ctx->grp[i].animCount;
                for (k = 0; k < 4; k++) {
                    swap.anims[k] = ctx->grp[i].anims[k];
                }
            } else {
                swap.animCount = 0;
                for (k = 0; k < 4; k++) {
                    swap.anims[k] = 0;
                }
            }
            swap.packetQwc = ctx->grp[i].frames[j].qwc;
            if (ctx->grp[i].frames[j].clut != 0) {
                swap.h14 = ctx->grp[i].frames[j].h14;
                swap.csa = ctx->grp[i].frames[j].csa;
                swap.clutQwc = ctx->grp[i].frames[j].colors >> 2;
                swap.clutIndex = ctx->grp[i].frames[j].clutIndex;
                chunk.size += swap.clutQwc << 4;
            } else {
                swap.clutQwc = 0;
                swap.h14 = 0;
                swap.csa = 0;
                swap.clutIndex = 0;
            }
            sceWrite(fd, &chunk, sizeof(chunk));
            sceWrite(fd, &swap, sizeof(swap));
            sceWrite(fd, ctx->grp[i].frames[j].packet, ctx->grp[i].frames[j].qwc << 4);
            if (ctx->grp[i].frames[j].clut != 0) {
                sceWrite(fd, ctx->grp[i].frames[j].clut, swap.clutQwc << 4);
            }
            hdr.size += chunk.size;
            hdr.chunkCount++;
        }
    }

    {
        YiArcExtra *hs = &hdr.extra;
        hs->w00 = 0;
        hs->w04 = 0;
        hs->w08 = 0;
        for (i = 0; i < 4; i++) {
            hs->h0C[i] = 0;
            hs->h14[i] = 0;
        }
    }
    sceLseek(fd, 0, 0);
    sceWrite(fd, &hdr, sizeof(hdr));
    sceClose(fd);
}

#ifndef FFX_PARTIAL_EE
/* Adjacent output nibbles come from opposite halves of a 128-nibble
 * bank, with bit 2 of the input index flipped for the second nibble.
 * Odd banks start four nibbles later in each group of eight. */
#define YI_NIBBLE_PAIR(i) (i), (64 + ((i) ^ 4))
#define YI_NIBBLE_ROW(i) YI_NIBBLE_PAIR(i), YI_NIBBLE_PAIR((i) + 8), \
                         YI_NIBBLE_PAIR((i) + 16), YI_NIBBLE_PAIR((i) + 24)
u8 g_YiSwizzleColumns4Tbl[256] PAL_DATA("yi_columns4") = {
    YI_NIBBLE_ROW(0), YI_NIBBLE_ROW(1), YI_NIBBLE_ROW(2), YI_NIBBLE_ROW(3),
    YI_NIBBLE_ROW(4), YI_NIBBLE_ROW(5), YI_NIBBLE_ROW(6), YI_NIBBLE_ROW(7),
    YI_NIBBLE_ROW(32), YI_NIBBLE_ROW(33), YI_NIBBLE_ROW(34), YI_NIBBLE_ROW(35),
    YI_NIBBLE_ROW(36), YI_NIBBLE_ROW(37), YI_NIBBLE_ROW(38), YI_NIBBLE_ROW(39),

    YI_NIBBLE_ROW(4), YI_NIBBLE_ROW(5), YI_NIBBLE_ROW(6), YI_NIBBLE_ROW(7),
    YI_NIBBLE_ROW(0), YI_NIBBLE_ROW(1), YI_NIBBLE_ROW(2), YI_NIBBLE_ROW(3),
    YI_NIBBLE_ROW(36), YI_NIBBLE_ROW(37), YI_NIBBLE_ROW(38), YI_NIBBLE_ROW(39),
    YI_NIBBLE_ROW(32), YI_NIBBLE_ROW(33), YI_NIBBLE_ROW(34), YI_NIBBLE_ROW(35)
};
#undef YI_NIBBLE_ROW
#undef YI_NIBBLE_PAIR

/* The 8-bit path uses the same alternation in a 64-byte bank. */
#define YI_BYTE_PAIR(i) (i), (32 + ((i) ^ 4))
#define YI_BYTE_ROW(i) YI_BYTE_PAIR(i), YI_BYTE_PAIR((i) + 8)
u8 g_YiSwizzleColumnsTbl[128] PAL_DATA("yi_columns8") = {
    YI_BYTE_ROW(0), YI_BYTE_ROW(1), YI_BYTE_ROW(2), YI_BYTE_ROW(3),
    YI_BYTE_ROW(4), YI_BYTE_ROW(5), YI_BYTE_ROW(6), YI_BYTE_ROW(7),
    YI_BYTE_ROW(16), YI_BYTE_ROW(17), YI_BYTE_ROW(18), YI_BYTE_ROW(19),
    YI_BYTE_ROW(20), YI_BYTE_ROW(21), YI_BYTE_ROW(22), YI_BYTE_ROW(23),

    YI_BYTE_ROW(4), YI_BYTE_ROW(5), YI_BYTE_ROW(6), YI_BYTE_ROW(7),
    YI_BYTE_ROW(0), YI_BYTE_ROW(1), YI_BYTE_ROW(2), YI_BYTE_ROW(3),
    YI_BYTE_ROW(20), YI_BYTE_ROW(21), YI_BYTE_ROW(22), YI_BYTE_ROW(23),
    YI_BYTE_ROW(16), YI_BYTE_ROW(17), YI_BYTE_ROW(18), YI_BYTE_ROW(19)
};
#undef YI_BYTE_ROW
#undef YI_BYTE_PAIR

/* Source block order for the 4-bit page (four columns, eight rows). */
u8 g_YiSwizzlePage4BlockTable[32] PAL_DATA("yi_page4_blocks") = {
     0,  2,  8, 10,
     1,  3,  9, 11,
     4,  6, 12, 14,
     5,  7, 13, 15,
    16, 18, 24, 26,
    17, 19, 25, 27,
    20, 22, 28, 30,
    21, 23, 29, 31
};

/* Both destinations and the 8-bit source use eight columns, four rows. */
#define YI_PAGE_BLOCKS { \
     0,  1,  4,  5, 16, 17, 20, 21, \
     2,  3,  6,  7, 18, 19, 22, 23, \
     8,  9, 12, 13, 24, 25, 28, 29, \
    10, 11, 14, 15, 26, 27, 30, 31  \
}
u8 g_YiSwizzlePage4IndexTable[32] PAL_DATA("yi_page4_index") = YI_PAGE_BLOCKS;
u8 g_YiSwizzlePageBlockTable[32] PAL_DATA("yi_page8_blocks") = YI_PAGE_BLOCKS;
u8 g_YiSwizzlePageIndexTable[32] PAL_DATA("yi_page8_index") = YI_PAGE_BLOCKS;
#undef YI_PAGE_BLOCKS
#endif
