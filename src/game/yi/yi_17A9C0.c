/* tu_128 0x17a9c0-0x17db20: low; unk_17A9C0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"

typedef struct YiMat17A9C0 {
    u64 d[8];
} YiMat17A9C0;

typedef struct YiObj17A9C0 {
    int w00;
    int w04;
    int w08;
    int w0C;
    YiMat17A9C0 m10;
    float v50[4];
    float v60[4];
    float v70[4];
    u16 h80;
    u16 h82;
    u16 h84;
    u16 h86;
    int w88;
    int w8C;
    u16 h90[4];
    int w98;
    u8 pad9C[0x10];
    int wAC;
} YiObj17A9C0;

void sceVu0UnitMatrix(void *m);

void yiObjInit(YiObj17A9C0 *o)
{
    YiMat17A9C0 m;
    float v[4];
    int i;

    func_002EF0D0(v, 0, 0x10);
    v[3] = 1.0f;
    o->h84 = 0;
    o->h82 = 0;
    o->h80 = 0;
    for (i = 0; i < 4; i++) {
        o->v50[i] = o->v60[i] = o->v70[i] = v[i];
    }
    o->wAC = 0;
    o->w98 = 0;
    o->h86 = 0;
    o->w8C = 0;
    for (i = 0; i < 4; i++) {
        o->h90[i] = 0;
    }
    o->w00 = 0;
    o->w04 = 0;
    o->w08 = 0;
    o->w0C = 0x6C040014;
    sceVu0UnitMatrix(&m);
    o->m10 = m;
}

void yiPacketNodeInit(Obj17A110 *o) {
    o->h30 = 0;
    o->h32 = 0;
    o->h36 = 0;
    o->w48 = 0;
    o->w44 = 0;
    o->w54 = 0;
    o->w58 = 0;
    o->w4C = 0;
    o->w50 = 0;
}

typedef struct {
    u8 pad00[0x50];
    float v50[4];
    float v60[4];
    float v70[4];
    u16 h80;
    u16 h82;
    u16 h84;
} YiSaveAB40;

typedef struct {
    u16 h00;
    u16 h02;
    u16 h04;
    u8 pad06[0x4A];
    float v50[4];
    float v60[4];
    float v70[4];
} YiStateAB40;

typedef struct {
    float v00[4];
    float v10[4];
    float v20[4];
    u16 h30;
    u16 h32;
    u16 pad34;
    u16 h36;
    float f38;
    float f3C;
    u8 pad40[8];
    s32 w48;
} YiSaveAC10;

typedef struct {
    u16 h00;
    u16 h02;
    s32 w04;
    u8 pad08[8];
    float v10[4];
    float v20[4];
    float v30[4];
    float f40;
    float f44;
    u32 pad48;
    s32 w4C;
} YiStateAC10;

typedef struct {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    u8 pad18[8];
    s64 d20;
} YiCopyAD78;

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

void yiObjLoadWideRecord(void *arg0, void *arg1) {
    YiSaveAB40 *dst = arg0;
    YiStateAB40 *src = arg1;

    dst->h80 = src->h00;
    dst->h82 = src->h02;
    dst->h84 = src->h04;
    yiCopyVec4(dst->v50, src->v50);
    yiCopyVec4(dst->v60, src->v60);
    yiCopyVec4(dst->v70, src->v70);
}

void yiObjSaveWideRecord(void *arg0, void *arg1) {
    YiStateAB40 *dst = arg0;
    YiSaveAB40 *src = arg1;

    dst->h00 = src->h80;
    dst->h02 = src->h82;
    dst->h04 = src->h84;
    yiCopyVec4(dst->v50, src->v50);
    yiCopyVec4(dst->v60, src->v60);
    yiCopyVec4(dst->v70, src->v70);
}

void yiPacketNodeLoadWideRecord(void *arg0, void *arg1) {
    YiSaveAC10 *dst = arg0;
    YiStateAC10 *src = arg1;

    dst->h30 = src->h00;
    dst->h32 = src->h02;
    dst->h36 = src->w04;
    dst->f38 = src->f40;
    dst->f3C = src->f44;
    dst->w48 = src->w4C;
    yiCopyVec4(dst->v00, src->v10);
    yiCopyVec4(dst->v10, src->v20);
    yiCopyVec4(dst->v20, src->v30);
}

void yiPacketNodeSaveWideRecord(void *arg0, void *arg1) {
    YiStateAC10 *dst = arg0;
    YiSaveAC10 *src = arg1;

    dst->h00 = src->h30;
    dst->f40 = src->f38;
    dst->h02 = src->h32;
    dst->f44 = src->f3C;
    dst->w04 = src->h36;
    dst->w4C = src->w48;
    yiCopyVec4(dst->v10, src->v00);
    yiCopyVec4(dst->v20, src->v10);
    yiCopyVec4(dst->v30, src->v20);
}

typedef struct { u8 b[4]; } B4;
void yiFogLoadWithoutAngles(u8 *a, u8 *b) {
    u8 *p = a + 0x68000;
    B4 *dst = (B4 *)(a + 0x683A8);
    B4 *src = (B4 *)(b + 0x20);
    s32 i = 2;
    *(B4 *)(p + 0x370) = *(B4 *)b;
    *(float *)(p + 0x374) = *(float *)(b + 4);
    *(float *)(p + 0x378) = *(float *)(b + 8);
    *(float *)(p + 0x37C) = *(float *)(b + 0xC);
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
}

void func_0017AD78(void *arg0, void *arg1) {
    YiCopyAD78 *dst = arg0;
    YiCopyAD78 *src = arg1;

    dst->w00 = src->w00;
    dst->d20 = src->d20;
    dst->w04 = src->w04;
    dst->w08 = src->w08;
    dst->w0C = src->w0C;
    dst->w10 = src->w10;
    dst->w14 = src->w14;
}

void func_0017ADB8(void *arg0, void *arg1) {
    YiCopyAD78 *dst = arg0;
    YiCopyAD78 *src = arg1;

    dst->w00 = src->w00;
    dst->d20 = src->d20;
    dst->w04 = src->w04;
    dst->w08 = src->w08;
    dst->w0C = src->w0C;
    dst->w10 = src->w10;
    dst->w14 = src->w14;
}

void yiObjLoad(V2Save17AE *save, V2State17AE *state) {
    s32 remaining;
    u16 *src;
    u16 *dst;
    u16 value;

    save->h80 = (u16) state->h00;
    save->h82 = (u16) state->h02;
    save->h84 = (u16) state->w04;
    save->h86 = (u16) state->h30;
    save->w88 = (s32) state->w08;
    CALL_yiCopyVec4_INT(save->v50, state->v10);
    CALL_yiCopyVec4_INT(save->v60, state->v20);
    dst = save->h90;
    src = state->h38;
    remaining = 3;
    save->w8C = (s32) state->w34;
    do {
        value = *src;
        remaining -= 1;
        src += 1;
        *dst = value;
        dst += 1;
    } while (remaining >= 0);
}

/* DEBT(CAST): integer-width views follow the existing shared interfaces. */
void yiObjSaveChunk(V2State17AE *state, V2Save17AE *save)
{
    s32 remaining;
    u16 *src;
    u16 *dst;
    u16 value;

    state->h00 = (u16) save->h80;
    state->h02 = (u16) save->h82;
    state->w04 = (s32) save->h84;
    state->h30 = (u16) save->h86;
    state->w08 = (s32) save->w88;
    CALL_yiCopyVec4_INT(state->v10, save->v50);
    CALL_yiCopyVec4_INT(state->v20, save->v60);
    dst = state->h38;
    src = save->h90;
    remaining = 3;
    state->w34 = (s32) save->w8C;
    do
    {
        value = *src;
        remaining -= 1;
        src += 1;
        *dst = value;
        dst += 1;
    } while (remaining >= 0);
}

void yiPacketNodeLoad(Obj17A110 *o, V2Save17A *s)
{
    o->h30 = s->h00;
    o->w48 = s->w0C;
    o->h32 = s->h02;
    o->f38 = s->f08;
    o->h36 = s->h04;
    o->h34 = s->h06;
    yiCopyVec4(o->v00, s->v10);
    yiCopyVec4(o->v10, s->v20);
    yiCopyVec4(o->v20, s->v30);
}

void yiPacketNodeSave(V2Save17A *s, Obj17A110 *o)
{
    s->h00 = o->h30;
    s->w0C = o->w48;
    s->h02 = o->h32;
    s->f08 = o->f38;
    s->h04 = o->h36;
    s->h06 = o->h34;
    yiCopyVec4(s->v10, o->v00);
    yiCopyVec4(s->v20, o->v10);
    yiCopyVec4(s->v30, o->v20);
}

typedef struct {
    u8 pad00[0x34];
    u16 h34;
    u8 pad36[0xE];
    void *p44;
    u32 w48;
    void *next;
    void *prev;
    void *w54;
    u8 pad58[8];
} YiLoadNode60;

typedef struct {
    u8 pad00[0xA8];
    YiLoadNode60 *pA8;
    u32 wAC;
    u8 padB0[0x10];
} YiLoadEntC0;

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 psm;
    u32 w;
    u32 h;
    u32 pad18[4];
} YiLoadTex28;

typedef struct {
    u32 w00;
    void *w04;
    void *p08;
    u32 w0C;
    void *p10;
    u16 h14;
    u16 h16;
    u16 h18;
    u16 h1A;
} YiLoadSub1C;

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C[4];
    u32 count;
    YiLoadSub1C sub[64];
} YiLoadGrp720;

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08[4];
    u32 w18;
    u32 w1C;
    u32 w20;
    u32 w24;
    u32 w28;
    u32 pad2C[5];
} YiLoadSub6;

typedef struct YiLoadCtx {
    u8 pad00[0x276B0];
    u8 textureData[0x40000];
    u8 pad676B0[0x67F38 - 0x676B0];
    u32 mode67F38;
    u8 pad67F3C[0x68090 - 0x67F3C];
    u8 mat68090[0x40];
    u8 pad680D0[0x68250 - 0x680D0];
    float vector[4];
    u8 pad68260[0x68370 - 0x68260];
    B4 block;
    float values[3];
    u8 pad68380[0x28];
    B4 blocks[3];
    u8 pad683B4[0x687B8 - 0x683B4];
    u32 w687B8;
    u32 pad687BC;
    YiLoadEntC0 ent[128];
    u32 w6E7C0;
    u8 pad6E7C4[0x6E7D0 - 0x6E7C4];
    YiLoadNode60 nodes[2048];
    u32 pad9E7D0[2];
    u32 texCnt;
    u32 pad9E7DC;
    YiLoadTex28 tex[128];
    u8 pad9FBE0[0x9FC04 - 0x9FBE0];
    u32 w9FC04;
    void *p9FC08[64];
    void *p9FD08[64];
    u32 w9FE08[64];
    u8 pad9FF08[0x200];
    u32 wA0108;
    YiLoadGrp720 grp[64];
    u8 padBC90C[0xBCB44 - 0xBC90C];
    float angle0;
    float angle1;
} YiLoadCtx;

typedef struct {
    B4 blocks[3];
    B4 block;
    float values[3];
    float angle0;
    float angle1;
    u8 pad24[0xC];
    float vector[4];
} YiChunk4;

void yiFogLoad(YiLoadCtx *ctx, YiChunk4 *record) {
    float *vector = record->vector;
    B4 *dst;
    B4 *src;
    s32 i;
    ctx->block = record->block;
    ctx->values[0] = record->values[0];
    ctx->values[1] = record->values[1];
    ctx->values[2] = record->values[2];
    ctx->angle0 = record->angle0;
    ctx->angle1 = record->angle1;
    dst = ctx->blocks;
    src = record->blocks;
    i = 2;
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
    yiCopyVec4(ctx->vector, vector);
}

void yiFogSave(YiChunk4 *record, YiLoadCtx *ctx) {
    float *vector = record->vector;
    B4 *dst;
    B4 *src;
    s32 i;
    record->block = ctx->block;
    record->values[0] = ctx->values[0];
    record->values[1] = ctx->values[1];
    record->values[2] = ctx->values[2];
    record->angle0 = ctx->angle0;
    record->angle1 = ctx->angle1;
    dst = record->blocks;
    src = ctx->blocks;
    i = 2;
    do {
        *dst = *src;
        i--;
        dst++;
        src++;
    } while (i >= 0);
    yiCopyVec4(vector, ctx->vector);
}

void yiTexHeaderSave(R2Cpy38 *d, R2Cpy20 *s) {
    d->w0 = s->w0;
    d->q38 = s->q20;
    d->w4 = s->w4;
    d->w8 = s->w8;
    d->wC = s->wC;
    d->w10 = s->w10;
    d->w14 = s->w14;
}

void yiTexHeaderLoad(R2Cpy20 *d, R2Cpy38 *s) {
    d->w0 = s->w0;
    d->q20 = s->q38;
    d->w4 = s->w4;
    d->w8 = s->w8;
    d->wC = s->wC;
    d->w10 = s->w10;
    d->w14 = s->w14;
}

void yiCopyRecordFourVec4(R2Cpy10 *d, R2Cpy10 *s) {
    d->h0 = s->h0;
    d->w4 = s->w4;
    d->h2 = s->h2;
    d->w8 = s->w8;
    yiCopyVec4(d->sub[0], s->sub[0]);
    yiCopyVec4(d->sub[1], s->sub[1]);
    yiCopyVec4(d->sub[2], s->sub[2]);
    yiCopyVec4(d->sub[3], s->sub[3]);
}

void yiLoadMatrixChunk(R2Big68 *a, R2Mat40 *b) {
    int i;
    int j;
    a->w68260 = b->w4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            a->m68270[i][j] = b->m40[i][j];
        }
    }
}

void yiSaveMatrixChunk(R2Big68 *a, R2Mat40 *b) {
    int i;
    int j;
    b->w4 = a->w68260;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            b->m40[i][j] = a->m68270[i][j];
        }
    }
}

int yiMapFileRead(YiLoadCtx *ctx, u8 *data);
#if defined(_R5900) || defined(__R5900__)
/* Two callers test the result, but the function is void: $v0 holds the result of
 * yiMapFileRead (a tail call, only made in a void function) or the 0x100 of the first test. */
void _void_yiArc_readmem(void *a, R2Mat40 *b) __asm__("yiArc_readmem");
void _void_yiArc_readmem(void *a, R2Mat40 *b) {
    if (b->w4 != 0x100) {
        /* DEBT(ORDER): separate the two format comparisons. */
        __asm__ volatile("");
        if (b->w4 == 0x110) {
            yiMapFileRead(a, (u8 *)b);
        } else {
            BREAK();
        }
    }
}
#else
int yiArc_readmem(void *a, R2Mat40 *b) {
    if (b->w4 == 0x110) {
        return yiMapFileRead(a, (u8 *)b);
    }
    if (b->w4 != 0x100) {
        BREAK();
    }
    return b->w4;
}
#endif

extern s32 g_YiFrameGifPacket[12]; /* DMA tag + VIF codes sent by yiSendFrameRegsPacket */
void yiSendFrameRegsPacket(void) {
    DmaChannel *temp_2_2;
    s32 *temp_2;
    s32 *temp_3;

    g_YiFrameGifPacket[0] = 0x8004;
    g_YiFrameGifPacket[1] = 0x10000000;
    temp_3 = &g_YiFrameGifPacket[4];
    g_YiFrameGifPacket[2] = 0xE;
    g_YiFrameGifPacket[3] = 0;
    temp_3[0] = 0x01000000;
    temp_3[1] = 1;
    temp_3[2] = 0x4C;
    temp_3[3] = 0;
    temp_2 = &g_YiFrameGifPacket[8];
    temp_2[0] = 0x01000000;
    temp_2[1] = 1;
    temp_2[2] = 0x4D;
    temp_2[3] = 0;
    temp_2_2 = sceDmaGetChan(2);
    sceDmaSync(temp_2_2, 0, 0x100);
    temp_2_2->chcr.bytes[0] |= 1;
    *(u8 *)(temp_2_2) |= 0x40;
    temp_2_2->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(temp_2_2);
    FlushCache(0);
    sceDmaSendN(temp_2_2, g_YiFrameGifPacket, 5);
    func_002DA610(0, 0);
}

void yiLoadVramImage(YiLoadCtx *ctx, void *tex, void *p);
void sceVu0RotMatrixX(void *dst, void *src, float a);
void sceVu0RotMatrixY(void *dst, void *src, float a);
void Sg_MFIFOSync(void);

int yiMapFileRead(YiLoadCtx *ctx, u8 *data)
{
    GsLoadImage gs_ctx;
    u32 info[5];
    YiLoadNode60 *prev;
    u32 *hdr;
    YiLoadEntC0 *curEnt;
    u32 curIdx;

    Sg_MFIFOSync();
    func_002DA610(0, 0);
    hdr = (u32 *)data;
    data += 0x40;
    if (hdr[0] != 0x214365) {
        BREAK();
        NO_RESULT;
    }
    if (hdr[1] != 0x110) {
        BREAK();
        NO_RESULT;
    }
    curEnt = 0;
    while (hdr[3] != 0) {
        u32 *chunk = (u32 *)data;
        data += 0x40;
        switch (chunk[0]) {
        case 0: {
            u32 idx = ctx->w687B8;
            if (idx > 0x80) {
                BREAK();
            }
            curIdx = idx;
            ctx->w687B8 = curIdx + 1;
            prev = 0;
            curEnt = &ctx->ent[curIdx];
            yiObjInit((YiObj17A9C0 *)curEnt);
            yiObjLoad((V2Save17AE *)curEnt, (V2State17AE *)data);
            data += chunk[1];
            curEnt->wAC = 0;
            break;
        }
        case 1: {
            u32 idx = ctx->w6E7C0;
            YiLoadNode60 *node;
            u32 qwc;
            if (idx > 0x800) {
                BREAK();
            }
            ctx->w6E7C0 = idx + 1;
            node = &ctx->nodes[idx];
            EE_PROTO(int (*)(Obj17A110 *), yiPacketNodeInit)((Obj17A110 *)node);
            curEnt->wAC++;
            yiPacketNodeLoad((Obj17A110 *)node, (V2Save17A *)data);
            data += 0x40;
            node->p44 = data;
            if (prev == 0) {
                curEnt->pA8 = node;
                prev = node;
                node->prev = 0;
                node->w54 = 0;
            } else {
                prev->next = node;
                node->prev = prev;
                node->w54 = 0;
                prev = node;
            }
            qwc = (chunk[1] - 0x40) >> 4;
            node->h34 = curIdx;
            data += qwc << 4;
            if (node->w48 != qwc) {
                BREAK();
                NO_RESULT;
            }
            if ((uptr)node->p44 & 0xF) {
                BREAK();
            }
            break;
        }
        case 2: {
            YiLoadTex28 *tex = &ctx->tex[ctx->texCnt];
            yiTexHeaderLoad((R2Cpy20 *)tex, (R2Cpy38 *)data);
            data += 0x40;
            Sg_MFIFOSync();
            func_002DA610(0, 0);
            if (tex->psm == 0x14) {
                sceGsSetDefLoadImage(&gs_ctx, (s16)tex->w04, (s16)(tex->w08 >> 1), 0, 0, 0, (s16)(tex->w >> 1), (s16)(tex->h >> 2));
                info[2] = tex->w08 >> 1;
                info[3] = tex->w >> 1;
                info[4] = tex->h >> 1;
                info[0] = tex->w04;
                info[1] = 0;
            } else {
                u32 w04, w08, psm, w, h;
                sceGsSetDefLoadImage(&gs_ctx, (s16)tex->w04, (s16)tex->w08, (s16)tex->psm, 0, 0, (s16)tex->w, (s16)tex->h);
                w04 = tex->w04;
                w08 = tex->w08;
                psm = tex->psm;
                w = tex->w;
                h = tex->h;
                info[2] = w08;
                info[1] = psm;
                info[3] = w;
                info[4] = h;
                info[0] = w04;
            }
            if (tex->w04 >= 0x3C00) {
                yiLoadVramImage(ctx, tex, data);
            } else {
                func_002DA610(0, 0);
                FlushCache(0);
                sceGsExecLoadImage(&gs_ctx, data);
            }
            data += chunk[1] - 0x40;
            ctx->texCnt++;
            break;
        }
        case 3: {
            u32 m = chunk[9];
            if (m == 2) goto clut_2; /* DEBT(GOTO): preserve ee-gcc CFG */
            if (m < 2) goto clut_end;
            if (m == 4) goto clut_4; /* DEBT(GOTO): preserve ee-gcc CFG */
            if (m < 4) goto clut_3;
            goto clut_end; /* DEBT(GOTO): preserve ee-gcc CFG */
        clut_2:
            ctx->mode67F38 = m;
            yiClutAlloc_makepacket(ctx, (const R2Quad *)data, 0x48, m);
            goto clut_end; /* DEBT(GOTO): preserve ee-gcc CFG */
        clut_3:
            ctx->mode67F38 = m;
            yiClutAlloc_makepacket(ctx, (const R2Quad *)data, 0x48, m);
            goto clut_end; /* DEBT(GOTO): preserve ee-gcc CFG */
        clut_4:
            ctx->mode67F38 = m;
            yiClutAlloc_makepacket(ctx, (const R2Quad *)data, 0x48, m);
        clut_end:
            data += chunk[1];
            break;
        }
        case 4: {
            u8 *mat;
            yiFogLoad(ctx, (YiChunk4 *)data);
            mat = ctx->mat68090;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixX(mat, mat, (float)((double)(ctx->angle0 / 180.0f) * 3.141592653589793));
            sceVu0RotMatrixY(mat, mat, (float)((double)(ctx->angle1 / 180.0f) * 3.141592653589793));
            data += chunk[1];
            break;
        }
        case 5: {
            u32 *sub = &chunk[8];
            if (sub[0] != 0) {
                u32 idx = sub[1];
                ctx->w9FE08[idx] = sub[2];
                ctx->p9FC08[idx] = data;
                ctx->w9FC04++;
            } else {
                u32 idx = ctx->w9FC04;
                ctx->w9FE08[idx] = chunk[1] >> 7;
                ctx->p9FC08[idx] = data;
                ctx->w9FC04++;
            }
            data += chunk[1];
            break;
        }
        case 8: {
            u32 *sub = &chunk[8];
            if (sub[0] != 0) {
                u32 idx = sub[1];
                ctx->w9FE08[idx] = sub[2];
                ctx->p9FD08[idx] = data;
                ctx->w9FC04++;
            } else {
                u32 idx = ctx->w9FC04;
                ctx->w9FE08[idx] = chunk[1] >> 5;
                ctx->p9FD08[idx] = data;
                ctx->w9FC04++;
            }
            data += chunk[1];
            break;
        }
        case 6: {
            YiLoadSub6 *s6 = (YiLoadSub6 *)data;
            u32 j;
            if (s6->w00 >= ctx->wA0108) {
                ctx->wA0108 = s6->w00 + 1;
            }
            j = ctx->grp[s6->w00].count;
            ctx->grp[s6->w00].sub[j].w00 = 0;
            ctx->grp[s6->w00].sub[j].w04 = 0;
            ctx->grp[s6->w00].sub[j].w0C = s6->w18;
            ctx->grp[s6->w00].sub[j].p08 = data + 0x40;
            {
                u32 w24 = s6->w24;
                if (w24 != 0) {
                    ctx->grp[s6->w00].sub[j].h18 = w24 << 2;
                    ctx->grp[s6->w00].sub[j].p10 = data + 0x40 + (s6->w18 << 4);
                    ctx->grp[s6->w00].sub[j].h14 = s6->w1C;
                    ctx->grp[s6->w00].sub[j].h16 = s6->w20;
                    ctx->grp[s6->w00].sub[j].h1A = s6->w28;
                } else {
                    ctx->grp[s6->w00].sub[j].p10 = 0;
                    ctx->grp[s6->w00].sub[j].h18 = 0;
                    ctx->grp[s6->w00].sub[j].h14 = 0;
                    ctx->grp[s6->w00].sub[j].h16 = 0;
                    ctx->grp[s6->w00].sub[j].h1A = 0;
                }
            }
            ctx->grp[s6->w00].count++;
            if (s6->w04 != 0) {
                int i;
                ctx->grp[s6->w00].w08 = s6->w04;
                for (i = 0; i < 4; i++) {
                    ctx->grp[s6->w00].w0C[i] = s6->w08[i];
                }
            }
            data += chunk[1];
            break;
        }
        case 7:
            yiLoadMatrixChunk((R2Big68 *)ctx, (R2Mat40 *)data);
            data += chunk[1];
            break;
        default:
            BREAK();
            break;
        }
        hdr[3]--;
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

void yiLoadVramImage(YiLoadCtx *ctx, void *texture, void *pixels)
{
    register int nextBlock __asm__("$4");
    register int block __asm__("$8");
    YiLoadTex28 *tex = texture;
    u32 (*src)[4] = pixels;
    u32 (*dst)[4] = (void *)(ctx->textureData + ((tex->w04 - 0x3C00) << 8));
    int count;
    const u32 format = tex->psm;
    int minBlock = -1;

    switch (format) {
    case 0x14: { /* PSMT4 */
        count = (s32)(tex->w * tex->h);
        count = count / 32;
        {
            block = 0;
            if (block < count) {
                do {
                    nextBlock = block + 1;
                    {
                        u32 *write = *dst;
                        u32 *read = *src++;

                        dst++;
                        for (block = 3; block >= 0; --block) {
                            *write++ = *read++;
                        }
                    }
                    block = nextBlock;
                } while (block < count);
            }
        }
        break;
    }
    case 0x13: { /* PSMT8 */
        yiSwizzleImage(tex->w, tex->h, (u8 *)src, (u8 *)dst);
        break;
    }
    case 0: { /* PSMCT32 */
        register u8 *out __asm__("$7") = (u8 *)dst;
        int width = (s32)tex->w;
        count = width * tex->h;
        count = count / 8;
        {
            block = 0;
            if (block > minBlock && block < count) {
                do {
                    nextBlock = block + 1;
                    {
                        u32 *write = (u32 *)out;
                        register u32 *read __asm__("$3") = *src++;

                        out += 16;
                        for (block = 3; block >= 0; --block) {
                            *write++ = *read++;
                        }
                    }
                    block = nextBlock;
                } while (block < count);
            }
        }
        break;
    }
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
    func_002EF0D0(buf1, 0, 0x100);
    func_002EF0D0(buf2, 0, 0x100);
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
    func_002EF0D0(buf1, 0, 0x100);
    func_002EF0D0(buf2, 0, 0x100);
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
int func_002ED6A0(void *f, const char *fmt, ...);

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
        func_002ED6A0(*(void **)((u8 *)g_LibcImpurePtr + 0xC), "Error : width is not 2^n\n");
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (h == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        func_002ED6A0(*(void **)((u8 *)g_LibcImpurePtr + 0xC), "Error : width is not 2^n\n");
        return -1;
    }

    buf1 = (u8 *)yiMalloc(0x20000);
    buf2 = (u8 *)yiMalloc(0x10000);
    func_002EF0D0(buf1, 0, 0x2000);
    func_002EF0D0(buf2, 0, 0x2000);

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
                func_002EEF1C(d, s, bw);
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
                func_002EEF1C(s, d, bw2);
                s += bw2 * nx;
                d += 0x100;
            }
        }
    }

    yiFree(buf1);
    yiFree(buf2);
    return 0;
}



typedef struct {
    u64 d[10];
} YiCopy80;

typedef struct {
    u32 w00;
    u32 psm;
    u32 w08;
    u32 w;
    u32 h;
} YiTex17C778;

extern void Sg_MFIFOSync(void);

void yiSendLoadImageGifVif1(void *a0, YiTex17C778 *a1, YiCopy80 *a2, void *a3)
{
    u32 size = a1->w * a1->h;
    u32 *pkt;
    u32 *start;
    u32 *p;
    int qwc;
    DmaChannel *ch;

    switch (a1->psm) {
    case 0x14:
    case 0x24:
    case 0x2C:
        size >>= 1;
        break;
    case 2:
        size <<= 1;
        break;
    case 1:
        size *= 3;
        break;
    case 0:
        size <<= 2;
        break;
    }
    size >>= 4;
    pkt = Sg_PacketGetPtr();
    p = pkt + 4;
    start = p;
    *(YiCopy80 *)p = *a2;
    p += 20;
    p[0] = size | 0x8000;
    p[1] = 0x08000000;
    p[2] = 0;
    p[3] = 0;
    p += 4;
    func_002EEF1C(p, a3, size << 4);
    p += size << 2;
    qwc = ((u8 *)p - (u8 *)start) >> 4;
    pkt[0] = 0x11000000;
    pkt[1] = 0;
    pkt[2] = 0x06000001;
    pkt[3] = qwc | 0x51000000;
    ch = sceDmaGetChan(2);
    ch->chcr.bytes[0] |= 1;
    *(u8 *)ch &= 0xBF;
    ch->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    Sg_MFIFOSync();
    func_002DA610(0, 0);
    sceDmaSync(ch, 0, 0x100);
    sceDmaSendN(ch, start, qwc);
    Sg_MFIFOSync();
    func_002DA610(0, 0);
    p[0] = 0x06000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p += 4;
    ch = sceDmaGetChan(1);
    ch->chcr.bytes[0] |= 1;
    *(u8 *)ch &= 0xBF;
    ch->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    Sg_MFIFOSync();
    func_002DA610(0, 0);
    sceDmaSync(ch, 0, 0x100);
    sceDmaSendN(ch, pkt, ((u8 *)p - (u8 *)pkt) >> 4);
    Sg_MFIFOSync();
    func_002DA610(0, 0);
}


typedef struct {
    u8 pad[1];
    u8 x;
} YiOff1;

extern u32 g_YiGsReadbackPacket[];

void yiExecStoreImage(const GsStoreImage *packet, void *a1)
{
    DmaChannel *ch;
    u32 *p;
    u32 *q;
    u32 size;
    u64 v20, v40;
    s32 psm, w, h;

    u8 *csr = (u8 *)0x12001000;

    func_002DA610(0, 0);
    *csr &= 0xFD;
    p = g_YiGsReadbackPacket;
    ch = sceDmaGetChan(2);
    *(GsReadbackGif *)p = packet->gif;
    ch->chcr.bytes[0] |= 1;
    *(u8 *)ch &= 0xBF;
    ch->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(ch);
    sceDmaSync(ch, 0, 0x100);
    FlushCache(0);
    sceDmaSendN(ch, p, 6);
wait_finish:
    if (((*(u8 *)0x12001000 >> 1) & 1) == 0) {
        goto wait_finish; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    ((YiOff1 *)0x1200103F)->x = *(u8 *)0x12001040 | 1;
    size = (s32)packet->gif.trxreg.size.height * (s32)packet->gif.trxreg.size.width;
    psm = (s32)packet->gif.bitbltbuf.source.format;
    switch (psm) {
    case 0x14:
    case 0x24:
    case 0x2C:
        size >>= 1;
        break;
    case 2:
        size <<= 1;
        break;
    case 1:
        size *= 3;
        break;
    case 0:
        size <<= 2;
        break;
    }
    size >>= 4;
    ch->chcr.bytes[0] &= 0xFE;
    *(u8 *)ch &= 0xBF;
    ch->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(ch);
    FlushCache(0);
    sceDmaRecvN(ch, a1, size);
    sceDmaSync(ch, 0, 0x100);
    ((YiOff1 *)0x1200103F)->x = *(u8 *)0x12001040 & 0xFE;
    p = g_YiGsReadbackPacket;
    p[0] = 0x8001;
    p[1] = 0x10000000;
    p[2] = 0xE;
    p[3] = 0;
    {
        u32 *qv = p + 4;
        qv[2] = 0x53;
        qv[3] = 0;
        /* DEBT(ORDER): keep the GS register writes ahead of the payload clear. */
        __asm__("" : "+r"(qv));
        qv[1] = 0;
        qv[0] = 0;
    }
    ch->chcr.bytes[0] |= 1;
    *(u8 *)ch &= 0xBF;
    ch->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(ch);
    sceDmaSync(ch, 0, 0x100);
    FlushCache(0);
    sceDmaSendN(ch, p, 2);
    sceDmaSync(ch, 0, 0x100);
    func_002DA610(0, 0);
    FlushCache(0);
}

void yiStoreVramToTextureData(YiLoadCtx *ctx) {
    GsStoreImage sp;
    sceGsSetDefStoreImage(&sp, 0x3C00, 1, 0, 0, 0, 0x40, 0x400);
    yiExecStoreImage(&sp, ctx->textureData);
}

void yiArc_ClearFileHeader(void *p) {
    func_002EF0D0(p, 0, 0x40);
}

void yiArc_ClearChunkHeader(void *arg0) {
    func_002EF0D0(arg0, 0, 0x40);
}


typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 psm;
    u32 w;
    u32 h;
    u32 pad18[4];
} YiTexEnt28;

typedef struct {
    u8 pad00[0x10];
    struct {
        u8 pad00[0x60];
        u32 d[64][4];
    } blk[0x48];
    u8 pad13B10[0x67F38 - 0x13B10];
    u32 mode67F38;
    u8 pad67F3C[0x9E7D8 - 0x67F3C];
    u32 texCnt;
    u32 pad9E7DC;
    YiTexEnt28 tex[128];
} YiSaveTexCtx;

typedef struct {
    u32 w00;
    u32 w04;
    u32 pad08[6];
    u32 sub[8];
} YiChunk40;

int yiArc_GSmemwriteV110(YiSaveTexCtx *ctx, const char *filename)
{
    u32 hdr[16];
    u32 chunk[16];
    R2Cpy38 cpy38;
    GsStoreImage gs_ctx;
    int fd;
    u32 i;
    int size;
    u8 *buf;

    fd = sceOpen(filename, 0x602);
    EE_PROTO(int (*)(void *), yiArc_ClearFileHeader)(hdr);
    hdr[0] = 0x214365;
    hdr[1] = 0x110;
    hdr[2] = 0;
    hdr[3] = 0;
    sceWrite(fd, hdr, 0x40);

    for (i = 0; i < ctx->texCnt; i++) {
#define TEX(idx) (((YiSaveTexCtx *)((u8 *)ctx + (idx) * 0x28))->tex[0])
        size = TEX(i).w * TEX(i).h;

        switch (TEX(i).psm) {
        case 0x14:
            size /= 2;
            break;
        case 0x24:
            size /= 2;
            break;
        case 0x2C:
            size /= 2;
            break;
        case 2:
            size <<= 1;
            break;
        case 0:
            size <<= 2;
            break;
        case 1:
            size <<= 2;
            break;
        }

        switch (TEX(i).psm) {
        case 0x14:
            buf = (u8 *)yiMalloc(size << 1);
            sceGsSetDefStoreImage(&gs_ctx, (s16)TEX(i).w04, (s16)(TEX(i).w08 >> 1), 0, 0, 0, (s16)(TEX(i).w >> 1), (s16)(TEX(i).h >> 2));
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            func_002DA610(0, 0);
            FlushCache(0);
            break;
        case 0x2C: {
            int j;
            buf = (u8 *)yiMalloc(size << 3);
            sceGsSetDefStoreImage(&gs_ctx, (s16)TEX(i).w04, (s16)TEX(i).w08, 0, 0, 0, (s16)TEX(i).w, (s16)TEX(i).h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            func_002DA610(0, 0);
            FlushCache(0);
            for (j = 0; j < size; j++) {
                u8 lo = buf[j * 8 + 3] >> 4;
                u8 hi = buf[j * 8 + 7] & 0xF0;
                u8 val = lo | hi;
                buf[j] = val;
            }
            FlushCache(0);
            break;
        }
        case 0x24: {
            int j;
            buf = (u8 *)yiMalloc(size << 3);
            sceGsSetDefStoreImage(&gs_ctx, (s16)TEX(i).w04, (s16)TEX(i).w08, 0, 0, 0, (s16)TEX(i).w, (s16)TEX(i).h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            func_002DA610(0, 0);
            FlushCache(0);
            for (j = 0; j < size; j++) {
                buf[j] = (buf[j * 8 + 3] & 0xF) | (buf[j * 8 + 7] << 4);
            }
            FlushCache(0);
            break;
        }
        case 0x1B:
        default:
            buf = (u8 *)yiMalloc(size);
            sceGsSetDefStoreImage(&gs_ctx, (s16)TEX(i).w04, (s16)TEX(i).w08, (s16)TEX(i).psm, 0, 0, (s16)TEX(i).w, (s16)TEX(i).h);
            FlushCache(0);
            sceGsExecStoreImage(&gs_ctx, buf);
            func_002DA610(0, 0);
            FlushCache(0);
            break;
        }

        EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
        chunk[0] = 2;
        chunk[1] = size + 0x40;
        yiTexHeaderSave(&cpy38, (R2Cpy20 *)&ctx->tex[i]);
        sceWrite(fd, chunk, 0x40);
        sceWrite(fd, &cpy38, 0x40);
        sceWrite(fd, buf, size);
        if (buf != 0) {
            yiFree(buf);
        }
        hdr[2] += size + 0x80;
        hdr[3]++;
#undef TEX
    }

    size = 0x12000;
    buf = (u8 *)yiMalloc(size);
    switch (ctx->mode67F38) {
    case 0:
        sceGsSetDefStoreImage(&gs_ctx, 0x2D80, 4, 0, 0, 0, 0x100, 0x48);
        FlushCache(0);
        sceGsExecStoreImage(&gs_ctx, buf);
        break;
    case 1:
        sceGsSetDefStoreImage(&gs_ctx, 0x2D80, 1, 0, 0, 0, 0x40, 0x120);
        FlushCache(0);
        sceGsExecStoreImage(&gs_ctx, buf);
        break;
    case 2:
    case 3:
    case 4: {
        int j;
        /* DEBT(REG): keep the quadword countdown in a3. */
        register int k __asm__("$7");
        u32 *dst = (u32 *)buf;
        for (j = 0; j < 0x48; j++) {
            u32 *src = (u32 *)(ctx->blk[j].d);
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
    EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
    chunk[0] = 3;
    chunk[1] = size;
    {
        u32 *sub = &chunk[8];
        sub[1] = ctx->mode67F38;
    }
    sceWrite(fd, chunk, 0x40);
    sceWrite(fd, buf, 0x12000);
    hdr[2] += size + 0x40;
    hdr[3]++;
    yiFree(buf);
    sceLseek(fd, 0, 0);
    sceWrite(fd, hdr, 0x40);
    sceClose(fd);
    return 0;
}

typedef struct YiSub1C {
    u32 w00;
    u32 w04;
    void *p08;
    u32 w0C;
    void *p10;
    u16 h14;
    u16 h16;
    u16 h18;
    u16 h1A;
} YiSub1C;

typedef struct YiGrp720 {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C[4];
    u32 count;
    YiSub1C sub[64];
} YiGrp720;

typedef struct YiObjNode {
    u8 pad00[0x44];
    void *p44;
    s32 w48;
    struct YiObjNode *next;
} YiObjNode;

typedef struct YiSave2EntC0 {
    u64 d00;
    u8 pad08[0xA0];
    YiObjNode *pA8;
    u8 padAC[0x14];
} YiSave2EntC0;

typedef struct YiSave2Ctx {
    u8 pad00[0x68260];
    s32 w68260;
    u8 pad68264[0x554];
    u32 w687B8;
    u32 pad687BC;
    YiSave2EntC0 ent[1100];
    u8 pad9C0C0[0x3B44];
    u32 w9FC04;
    void *p9FC08[64];
    void *p9FD08[64];
    u32 w9FE08[64];
    u8 pad9FF08[0x200];
    u32 wA0108;
    YiGrp720 grp[64];
} YiSave2Ctx;

typedef struct YiHdr3C8Sub {
    u32 w00;
    u32 w04;
    u32 w08;
    u16 h0C[4];
    u16 h14[4];
    u32 pad1C;
} YiHdr3C8Sub;

typedef struct YiHdr3C8 {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C;
    u32 w10[4];
    YiHdr3C8Sub sub;
} YiHdr3C8;

typedef struct YiSub6 {
    u32 w00;
    u32 w04;
    u32 w08[4];
    u32 w18;
    u32 w1C;
    u32 w20;
    u32 w24;
    u32 w28;
    u32 pad2C[5];
} YiSub6;

void yiArc_packetwriteV110(void *ctx_p, const char *filename)
{
    YiSave2Ctx *ctx = (YiSave2Ctx *)ctx_p;
    YiHdr3C8 hdr;
    u32 chunk[16];
    V2State17AE state;
    V2Save17A save17A;
    YiChunk4 buf100;
    YiSub6 sub6;
    R2Mat40 mat40;
    int fd;
    int i;
    u32 j;

    fd = sceOpen(filename, 0x602);
    hdr.w00 = 0x214365;
    hdr.w04 = 0x110;
    hdr.w08 = 0;
    hdr.w0C = 0;
    sceWrite(fd, &hdr, 0x40);

    for (i = 0; i < ctx->w687B8; i++) {
        YiObjNode *p;

        EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
        chunk[0] = 0;
        chunk[1] = 0x40;
        sceWrite(fd, chunk, 0x40);
        yiObjSaveChunk(&state, (V2Save17AE *)&ctx->ent[i]);
        sceWrite(fd, &state, 0x40);
        hdr.w08 += 0x40;
        hdr.w0C++;
        p = ctx->ent[i].pA8;
        while (p != 0) {
            chunk[0] = 1;
            chunk[1] = (p->w48 << 4) + 0x40;
            sceWrite(fd, chunk, 0x40);
            yiPacketNodeSave(&save17A, (Obj17A110 *)p);
            sceWrite(fd, &save17A, 0x40);
            sceWrite(fd, p->p44, p->w48 << 4);
            hdr.w08 += chunk[1];
            hdr.w0C++;
            p = p->next;
        }
    }

    yiFogSave(&buf100, (YiLoadCtx *)ctx);
    EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
    chunk[0] = 4;
    chunk[1] = 0x40;
    sceWrite(fd, chunk, 0x40);
    sceWrite(fd, &buf100, sizeof(buf100));
    hdr.w08 += 0x40;
    hdr.w0C++;

    if (ctx->w68260 > 0) {
        yiSaveMatrixChunk((R2Big68 *)ctx, &mat40);
        EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
        chunk[0] = 7;
        chunk[1] = 0x140;
        sceWrite(fd, chunk, 0x40);
        sceWrite(fd, &mat40, chunk[1]);
        hdr.w08 += chunk[1];
        hdr.w0C++;
    }

    i = 0;
    if (ctx->w9FC04 != 0) {
        u32 *sub = &chunk[8];
        do {
            if (ctx->p9FC08[i] != 0) {
                EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
                chunk[0] = 5;
                chunk[1] = ctx->w9FE08[i] << 7;
                chunk[8] = 1;
                sub[1] = i;
                sub[2] = ctx->w9FE08[i];
                sceWrite(fd, chunk, 0x40);
                sceWrite(fd, ctx->p9FC08[i], chunk[1]);
                hdr.w08 += chunk[1];
                hdr.w0C++;
            }
            if (ctx->p9FD08[i] != 0) {
                EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
                chunk[0] = 8;
                if (ctx->w9FE08[i] & 1) {
                    chunk[1] = (ctx->w9FE08[i] + 1) << 5;
                } else {
                    chunk[1] = ctx->w9FE08[i] << 5;
                }
                chunk[8] = 1;
                sub[1] = i;
                sub[2] = ctx->w9FE08[i];
                sceWrite(fd, chunk, 0x40);
                sceWrite(fd, ctx->p9FD08[i], ctx->w9FE08[i] << 5);
                if (ctx->w9FE08[i] & 1) {
                    sceWrite(fd, ctx->p9FD08[i], 0x20);
                }
                hdr.w08 += chunk[1];
                hdr.w0C++;
            }
            i++;
        } while (i < ctx->w9FC04);
    }

    for (i = 0; i < ctx->wA0108; i++) {
        for (j = 0; j < ctx->grp[i].count; j++) {
            int k;

            EE_PROTO(int (*)(void *), yiArc_ClearChunkHeader)(chunk);
            sub6.w00 = i;
            chunk[0] = 6;
            chunk[1] = (ctx->grp[i].sub[j].w0C << 4) + 0x40;
            if (j == 0) {
                sub6.w04 = ctx->grp[i].w08;
                for (k = 0; k < 4; k++) {
                    sub6.w08[k] = ctx->grp[i].w0C[k];
                }
            } else {
                sub6.w04 = 0;
                for (k = 0; k < 4; k++) {
                    sub6.w08[k] = 0;
                }
            }
            sub6.w18 = ctx->grp[i].sub[j].w0C;
            if (ctx->grp[i].sub[j].p10 != 0) {
                sub6.w1C = ctx->grp[i].sub[j].h14;
                sub6.w20 = ctx->grp[i].sub[j].h16;
                sub6.w24 = ctx->grp[i].sub[j].h18 >> 2;
                sub6.w28 = ctx->grp[i].sub[j].h1A;
                chunk[1] += sub6.w24 << 4;
            } else {
                sub6.w24 = 0;
                sub6.w1C = 0;
                sub6.w20 = 0;
                sub6.w28 = 0;
            }
            sceWrite(fd, chunk, 0x40);
            sceWrite(fd, &sub6, 0x40);
            sceWrite(fd, ctx->grp[i].sub[j].p08, ctx->grp[i].sub[j].w0C << 4);
            if (ctx->grp[i].sub[j].p10 != 0) {
                sceWrite(fd, ctx->grp[i].sub[j].p10, sub6.w24 << 4);
            }
            hdr.w08 += chunk[1];
            hdr.w0C++;
        }
    }

    {
        YiHdr3C8Sub *hs = &hdr.sub;
        hs->w00 = 0;
        hs->w04 = 0;
        hs->w08 = 0;
        for (i = 0; i < 4; i++) {
            hs->h0C[i] = 0;
            hs->h14[i] = 0;
        }
    }
    sceLseek(fd, 0, 0);
    sceWrite(fd, &hdr, 0x40);
    sceClose(fd);
}
