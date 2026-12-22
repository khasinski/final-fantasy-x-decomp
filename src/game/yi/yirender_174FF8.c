/* tu_124 0x174ff8-0x178648: low; ~yiRender (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "vu0.h"

int yiGetMatrixChunkVec(float *out, int i)
{
    int k;

    if (i < g_YiRenderWork.w68260) {
        for (k = 0; k < 4; k++) {
            out[k] = g_YiRenderWork.v68270[i][k];
        }
        return 1;
    }
    return 0;
}

void yiSetPaletteHsvInt(int a, int b, int c, int d)
{
    g_YiRenderWork.palette.hsv[0] = a;
    g_YiRenderWork.palette.hsv[1] = b;
    g_YiRenderWork.palette.hsv[2] = c;
    g_YiRenderWork.palette.hsv[3] = d;
}

void yiSetRenderParam(int v)
{
    yiRenderEnable(0x100);
    g_YiRenderWork.paletteMode = v;
}

void yiSetPaletteHsv(float a, float b, float c, float d) {
    g_YiRenderWork.palette.hsv[0] = a;
    g_YiRenderWork.palette.hsv[1] = b;
    g_YiRenderWork.palette.hsv[2] = c;
    g_YiRenderWork.palette.hsv[3] = d;
}

void yiSetPaletteMulAdd(float a, float b, float c, float d, float e, float f) {
    g_YiRenderWork.palette.mul[0] = a;
    g_YiRenderWork.palette.mul[1] = b;
    g_YiRenderWork.palette.mul[2] = c;
    g_YiRenderWork.palette.add[0] = d;
    g_YiRenderWork.palette.add[1] = e;
    g_YiRenderWork.palette.add[2] = f;
}

void YiRenderStatus_clearBit8(void) {
    yiRenderDisable(256);
}

void yiApplyPaletteMulAdd(const float *mul, const float *add) {
    yiPalette_ApplyMulAddAll(&g_YiRenderWork, mul, add);
}

int yiSetColorDObj(u32 i, int *a, int *b)
{
    if (i >= g_YiRenderWork.w687B8) {
        return -1;
    }
    g_YiRenderWork.ent[i].rgbaA0[0] = a[0];
    g_YiRenderWork.ent[i].rgbaA0[1] = a[1];
    g_YiRenderWork.ent[i].rgbaA0[2] = a[2];
    g_YiRenderWork.ent[i].rgbaA0[3] = a[3];
    g_YiRenderWork.ent[i].rgbaA4[0] = b[0];
    g_YiRenderWork.ent[i].rgbaA4[1] = b[1];
    g_YiRenderWork.ent[i].rgbaA4[2] = b[2];
    g_YiRenderWork.ent[i].rgbaA4[3] = b[3];
    return 0;
}

int yiGetColorDObj(u32 i, int *a, int *b)
{
    if (i >= g_YiRenderWork.w687B8) {
        return -1;
    }
    a[0] = g_YiRenderWork.ent[i].rgbaA0[0];
    a[1] = g_YiRenderWork.ent[i].rgbaA0[1];
    a[2] = g_YiRenderWork.ent[i].rgbaA0[2];
    a[3] = g_YiRenderWork.ent[i].rgbaA0[3];
    b[0] = g_YiRenderWork.ent[i].rgbaA4[0];
    b[1] = g_YiRenderWork.ent[i].rgbaA4[1];
    b[2] = g_YiRenderWork.ent[i].rgbaA4[2];
    b[3] = g_YiRenderWork.ent[i].rgbaA4[3];
    return 0;
}

typedef struct YiRenderBCB {
    u8 pad_00000[0xBCB20];
    u8 *pBCB20;
    u8 *pBCB24;
    u8 *pBCB28;
    u32 wBCB2C;
    u_long128 *pBCB30;
    u_long128 *pBCB34;
    u_long128 *pBCB38;
    u32 wBCB3C;
    u32 wBCB40;
} YiRenderBCB;

/* declared int (no value is returned): yiRender_draw allocates as after an int call, see there */
int yiRender_sendTagsToMFIFO(YiRenderBCB *s)
{
    u_long128 *src;
    u_long128 *dst;
    u32 i;
    int n;
    int j;

    FlushCache(0);
    SYNC();
    SYNC_P();
    i = 0;
    dst = Sg_MFIFOGetSpadPtr();
    src = s->pBCB30;
    while (i < s->wBCB3C) {
        n = s->wBCB3C - i;
        if (n > 0x200) {
            n = 0x200;
        }
        i += n;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        dst = Sg_MFIFOSendOrGetSpadPtr(dst);
    }
}

int yiGetVCount(void) {
    return g_SgVCount;
}

int yiGetFCount(void) {
    return D_00307F2C << 1;
}

void func_00175358(V1Record1753 *record)
{
    s32 remaining;
    s16 *value;

    record->w00 = 0;
    remaining = 3;
    record->w2C = 0;
    value = &record->values[3];
    record->w34 = 0;
    record->w24 = 0;
    record->w04 = 0;
    record->h1C = 0;
    record->w3C = 0;
    record->w40 = 0;
    record->w08 = 0;
    do
    {
        *value = 0;
        remaining -= 1;
        value -= 1;
    } while (remaining >= 0);
    record->scale = 1.0f;
    record->color[4] = record->color[5] = record->color[6] = record->color[7] =
        record->color[0] = record->color[1] = record->color[2] = record->color[3] = 0x80;
}

void yiRender_setfogparam(Sys597F00 *s)
{
    float f = s->f68210[0] * 0.03125f * 32.0f;
    float far_f = f * s->f6837C;
    float near_f = f * s->f68378;

    s->f68380 = -(255.0f / (far_f - near_f));
    s->f68384 = 255.0f - s->f68374;
    s->f68388 = -near_f;
    *(void **)&s->w6838C = 0;
    if (s->w67F20 & 8) {
        s->f68384 = 255.0f;
    }
}

typedef struct YiBlk10 {
    unsigned long d[2];
} YiBlk10;

typedef struct YiSys5468 {
    u8 pad_00000[0x13B10];
    u32 w13B10;
    u8 pad_13B14[0x540AC];
    u8 pkt67BC0[0x60];
    u8 pkt67C20[0x60];
    u8 pkt67C80[0x60];
    u8 pkt67CE0[0x60];
    u8 pad_67D40[0xC0];
    u8 pkt67E00[0x60];
    u8 pkt67E60[0x60];
    u8 pkt67EC0[0x60];
    u32 w67F20;
    u32 w67F24;
    u8 pad_67F28[0xC];
    u32 w67F34;
    u32 w67F38;
    u32 w67F3C;
    u32 w67F40;
    u32 paletteMode;
    s32 w67F48;
    s32 w67F4C;
    V2Blk40 m67F50;
    V2Blk40 m67F90;
    V2Blk40 m67FD0;
    V2Blk40 m68010;
    V2Blk40 m68050;
    V2Blk40 m68090;
    V2Blk40 m680D0;
    V2Blk40 m68110;
    u64 v68150[2];
    u64 v68160[2];
    u64 v68170[2];
    u8 pad_68180[0x34];
    u32 w681B4;
    u32 w681B8;
    u32 w681BC;
    float f681C0[4];
    float f681D0[4];
    float f681E0[4];
    float f681F0[4];
    float f68200[4];
    float f68210[4];
    u8 b68220[4];
    u8 pad_68224[0xC];
    float f68230[4];
    float f68240[4];
    float f68250[4];
    u32 w68260;
    u8 pad_68264[0x10C];
    u8 b68370[4];
    float f68374;
    float f68378;
    float f6837C;
    u8 pad_68380[0x10];
    float f68390;
    u32 pad_68394;
    float f68398;
    float f6839C;
    float f683A0;
    u8 b683A4[4];
    u8 b683A8[3][4];
    u32 w683B4;
    u8 pad_683B8[0x400];
    u32 w687B8;
    u8 pad_687BC[0x6004];
    u32 w6E7C0;
    u8 pad_6E7C4[0x3000C];
    u32 w9E7D0;
    u32 pad_9E7D4;
    u32 w9E7D8;
    u8 pad_9E7DC[0xA04];
    void *preBgData;
    struct FpPdtTbl *particleData;
    u32 w9F1E8;
    u32 w9F1EC;
    u32 w9F1F0;
    u32 w9F1F4;
    u32 w9F1F8;
    YiAnimInfo anim9F1FC;
    u32 wA0108;
    u8 pad_A010C[0x1CA04];
    u8 *pBCB10;
    u8 *pBCB14;
    u8 *pBCB18;
    u32 wBCB1C;
    u8 *pBCB20;
    u8 *pBCB24;
    u8 *pBCB28;
    u32 wBCB2C;
    u8 *pBCB30;
    u8 *pBCB34;
    u8 *pBCB38;
    u32 wBCB3C;
    u32 wBCB40;
    float fBCB44;
    float fBCB48;
    YiPaletteTransform palette;
    u8 pad_BCB74[0x42A0];
    u32 wC0E14;
    u32 wC0E18;
} YiSys5468;

extern u64 D_0056C300[2];
extern const float g_YiRenderBoundsMinInit;
extern const float g_YiRenderBoundsMaxInit;
void sceVu0ViewScreenMatrix(void *, float, float, float, float, float, float, float, float, float);
void yiPkUnpackMatrixDma(V2Blk40 *, R2Qw *, int);
void yiRender_setupparamVU1(Sys597F00 *);
void yiRender_setupparamGS(Sys597F00 *);
void yiImage_GSSInit(int, int);
void yiRender_initpacket(Sys597F00 *);
void yiClutAlloc_init(u32);

void yiRender_init(Sys597F00 *s0, int a1, int a2, int a3)
{
    YiSys5468 *s = (YiSys5468 *)s0;
    float v10[4];
    u64 v20[2];
    float m30[4][4];
    float m70[4][4];
    float mB0[4][4];
    s32 i;
    u8 *p;

    func_002EF0D0(v10, 0, sizeof(v10));
    v10[3] = 1.0f;
    v20[0] = D_0056C300[0];
    v20[1] = D_0056C300[1];
    func_002EF0D0(m30, 0, sizeof(m30));
    m30[0][0] = 1.0f;
    m30[1][1] = 1.0f;
    m30[2][2] = 1.0f;
    m30[3][3] = 1.0f;
    func_002EF0D0(m70, 0, sizeof(m70));
    m70[0][3] = 1.0f;
    m70[1][3] = 1.0f;
    m70[2][3] = 1.0f;
    m70[3][3] = 1.0f;
    func_002EF0D0(mB0, 0, sizeof(mB0));
    mB0[0][3] = 1.0f;
    mB0[1][3] = 1.0f;
    mB0[2][3] = 1.0f;
    mB0[3][3] = 1.0f;

    s->w67F24 = 0xFFFFFFFF;
    s->w67F20 = 0;
    s->w683B4 = 0;
    s->w687B8 = 0;
    s->w6E7C0 = 0;
    s->w9E7D0 = 0;
    s->w9E7D8 = 0;

    *(YiBlk10 *)s->v68150 = *(YiBlk10 *)v10;
    ((u32 *)s->v68150)[2] = 0;
    ((u32 *)s->v68150)[3] = 0;
    *(YiBlk10 *)s->v68160 = *(YiBlk10 *)v10;
    *(YiBlk10 *)s->v68170 = *(YiBlk10 *)v10;
    ((float *)s->v68170)[3] = -1.0f;

    sceVu0ViewScreenMatrix(&s->m67F50, 512.0f, 1.0f, 0.47f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 2.0f, 65536.0f);

    s->m67F90 = *(V2Blk40 *)m30;
    s->m67FD0 = *(V2Blk40 *)m30;
    s->m68010 = *(V2Blk40 *)m30;
    s->m68050 = *(V2Blk40 *)m30;
    s->m680D0 = *(V2Blk40 *)m70;
    s->m68110 = *(V2Blk40 *)mB0;
    s->m68090 = *(V2Blk40 *)m30;

    yiPkUnpackMatrixDma(&s->m67F50, (R2Qw *)s->pkt67BC0, 8);
    yiPkUnpackMatrixDma(&s->m67F90, (R2Qw *)s->pkt67C20, 0xC);
    yiPkUnpackMatrixDma(&s->m67FD0, (R2Qw *)s->pkt67C80, 0xC);
    yiPkUnpackMatrixDma(&s->m68010, (R2Qw *)s->pkt67CE0, 0xC);
    yiPkUnpackMatrixDma(&s->m680D0, (R2Qw *)s->pkt67E00, 0x18);
    yiPkUnpackMatrixDma(&s->m68110, (R2Qw *)s->pkt67E60, 0x1C);
    yiPkUnpackMatrixDma(&s->m68090, (R2Qw *)s->pkt67EC0, 0x20);

    s->f681C0[0] = 2048.0f;
    s->f681C0[1] = 2048.0f;
    s->f681C0[2] = 8388608.0f;
    s->f681C0[3] = 1.0f;
    s->f681D0[0] = 1.0f / 1983.0f;
    s->f681D0[1] = 1.0f / 1983.0f;
    s->f681D0[2] = 1.0f / 8388607.0f;
    s->f681D0[3] = 1.0f;
    s->f68210[0] = s->f68210[1] = s->f68210[2] = s->f68210[3] = 10.0f;
    s->f68230[0] = s->f68230[1] = s->f68230[2] = s->f68230[3] = 1.0f;
    s->f68240[0] = s->f68240[1] = s->f68240[2] = s->f68240[3] = 0.0f;
    s->f681E0[0] = g_YiRenderBoundsMinInit;
    s->f681E0[1] = g_YiRenderBoundsMinInit;
    s->f681E0[2] = g_YiRenderBoundsMinInit;
    s->f681E0[3] = 1.0f;
    s->f681F0[0] = g_YiRenderBoundsMaxInit;
    s->f681F0[1] = g_YiRenderBoundsMaxInit;
    s->f681F0[2] = g_YiRenderBoundsMaxInit;
    s->f681F0[3] = 1.0f;
    s->f68200[0] = 0.0f;
    s->f68200[1] = 0.0f;
    s->f68200[2] = 0.0f;
    s->f68200[3] = 1.0f;
    s->w681B4 = 1;
    s->w681B8 = 1;
    s->w681BC = 1;
    s->b68220[0] = 0x80;
    s->b68220[1] = 0x80;
    s->b68220[2] = 0x80;
    s->b68220[3] = 0x80;
    s->b68370[0] = 0;
    s->b68370[1] = 0;
    s->b68370[2] = 0;
    s->b68370[3] = 0x80;
    s->f68378 = 0.0f;
    s->f6837C = 0.0f;
    s->f68374 = 0.0f;
    for (i = 0; i < 3; i++) {
        s->b683A8[i][0] = s->b683A8[i][1] = s->b683A8[i][2] = s->b683A8[i][3] = 0;
    }
    s->b683A4[0] = 0x80;
    s->b683A4[1] = 0x80;
    s->b683A4[2] = 0x80;
    s->b683A4[3] = 0x20;
    s->w9E7D8 = 0;
    s->w9F1EC = 0;
    s->preBgData = 0;
    s->particleData = 0;
    s->w9F1E8 = 0;
    s->w9F1F0 = 0;
    s->w9F1F4 = 0;
    s->f68250[0] = s->f68250[1] = s->f68250[2] = 0.0f;
    s->f68250[3] = 1.0f;
    ((int (*)(YiAnimInfo *))yiAnimInfo_init)(&s->anim9F1FC);
    s->wA0108 = 0;
    s->w67F34 = 0;
    yiImage_GSSInit(0, 0);
    if (a1 != 0) {
        s->pBCB10 = (u8 *)yiMalloc(a1 << 4);
        s->pBCB14 = s->pBCB10;
        s->wBCB1C = a1;
        s->pBCB18 = s->pBCB10 + (a1 << 4);
    } else {
        s->pBCB10 = 0;
        s->pBCB14 = 0;
        s->pBCB18 = 0;
        s->wBCB1C = 0;
    }
    s->palette.hsv[0] = s->palette.hsv[1] = s->palette.hsv[2] = 0.0f;
    s->palette.hsv[3] = 1.0f;
    s->palette.mul[2] = 1.0f;
    s->palette.mul[1] = 1.0f;
    s->palette.mul[0] = 1.0f;
    s->palette.add[0] = s->palette.add[1] = s->palette.add[2] = 0.0f;
    s->paletteMode = 0;

    s->pBCB20 = (u8 *)yiMalloc(a2 << 4);
    s->pBCB24 = s->pBCB20;
    s->pBCB28 = s->pBCB20 + (a2 << 4);
    s->wBCB2C = a2;

    s->pBCB30 = (u8 *)yiMalloc(a3 << 4);
    s->pBCB34 = s->pBCB30;
    s->wBCB3C = 0;
    s->wBCB40 = a3;

    s->wC0E14 = 0;
    s->wC0E18 = 0;
    s->w9F1F8 = Sg_VramGetAddrZ();
    s->f68390 = 1024.0f;
    s->w68260 = 0;
    s->fBCB48 = s->fBCB44 = 0.0f;
    s->w67F40 = 0;
    s->w67F48 = -1;
    s->w67F4C = -1;
    s->w13B10 = 0;
    s->f6839C = s->f68398 = 2048.0f;
    s->f683A0 = 0.0f;
    yiRender_initpacket(s0);
    yiScreff_init(s0);
    yiRender_initfog(s0);
    yiClutAlloc_init(s->w67F38);
    yiClutAlloc_makepacket(s, 0, 0x48, s->w67F38);
}

typedef struct YiRender5C08 {
    u8 pad_00000[0x67BC0];
    R2Qw pkt67BC0[6];
    R2Qw pkt67C20[6];
    R2Qw pkt67C80[6];
    R2Qw pkt67CE0[6];
    u8 pad_67D40[0x60];
    R2Qw pkt67DA0[6];
    R2Qw pkt67E00[6];
    R2Qw pkt67E60[6];
    R2Qw pkt67EC0[6];
    u8 pad_67F20[0x30];
    V2Blk40 m67F50;
    V2Blk40 m67F90;
    V2Blk40 m67FD0;
    V2Blk40 m68010;
    u8 pad_68050[0x40];
    V2Blk40 m68090;
    V2Blk40 m680D0;
    V2Blk40 m68110;
    u8 pad_68150[0xC0];
    float f68210;
    float f68214;
    float f68218;
} YiRender5C08;

void yiPkUnpackMatrix(V2Blk40 *src, R2Qw *p, int addr);

void yiRender_updatematrixp(YiRender5C08 *s)
{
    float m[16];

    yiPkUnpackMatrix(&s->m67F50, s->pkt67BC0, 8);
    yiPkUnpackMatrix(&s->m67F90, s->pkt67C20, 0xC);
    yiPkUnpackMatrix(&s->m67FD0, s->pkt67C80, 0xC);
    yiPkUnpackMatrix(&s->m68010, s->pkt67CE0, 0xC);
    yiPkUnpackMatrix(&s->m680D0, s->pkt67E00, 0x18);
    yiPkUnpackMatrix(&s->m68110, s->pkt67E60, 0x1C);
    yiPkUnpackMatrix(&s->m68090, s->pkt67EC0, 0x20);
    sceVu0UnitMatrix(m);
    m[0] = s->f68210;
    m[5] = s->f68214;
    m[10] = s->f68218;
    yiPkUnpackMatrix((V2Blk40 *)m, s->pkt67DA0, 0x10); /* DEBT(CAST) */
}

void yiRender_destroy(Sys597F00 *s) {
    yiFree(s->wBCB10);
    yiFree(s->wBCB20);
}

void yiRender_resettex(Sys597F00 *s) {
    s->w9E7D8 = 0;
    s->wC0E14 = 0;
    s->wC0E18 = 0;
    s->w67F4C = -1;
}

void yiRender_resetobj(Sys597F00 *sys)
{
    YiSys5468 *s = (YiSys5468 *)sys;
    int i;

    if (sys->mapFile != 0) {
        yiFree(sys->mapFile);
        sys->mapFile = 0;
    }
    s->w687B8 = 0;
    s->w6E7C0 = 0;
    s->w67F24 = 0;
    s->w67F20 = 0x10000;
    s->pBCB14 = s->pBCB10;
    s->pBCB24 = s->pBCB20;
    s->f68230[0] = s->f68230[1] = s->f68230[2] = s->f68230[3] = 1.0f;
    s->f68210[0] = s->f68210[1] = s->f68210[2] = s->f68210[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        s->b683A8[i][0] = s->b683A8[i][1] = s->b683A8[i][2] = s->b683A8[i][3] = 0;
    }
    s->f68240[0] = s->f68240[1] = s->f68240[2] = s->f68240[3] = 0.0f;
    s->f68230[0] = s->f68230[1] = s->f68230[2] = s->f68230[3] = 1.0f;
    sceVu0UnitMatrix(&s->m68050);
    yiRender_setupparamVU1(sys);
    yiRender_setupparamGS(sys);
    yiAnimInfo_init(&s->anim9F1FC);
    yiTexSwap_init(sys);
    s->w67F48 = -1;
}

void yiRender_reset(Sys597F00 *p) {
    yiRender_resetobj(p);
    yiRender_resettex(p);
}

void yiRender_term(void *p)
{
    Sys597F00 *s = p;

    yiRender_reset(s);
    yiFree(s->wBCB10);
    yiFree(s->wBCB20);
    s->wBCB10 = 0;
    s->wBCB14 = 0;
    s->wBCB20 = 0;
    s->wBCB24 = 0;
}

typedef struct YiSub5FA8 {
    u8 pad_00[0xE];
    u16 h0E;
    u8 pad_10[0x10];
    float v20[16][4];
} YiSub5FA8;

typedef struct YiObj5FA8 {
    u8 pad_00[0x14];
    s32 w14;
    u8 pad_18[8];
    YiSub5FA8 *subs;
    u32 count;
} YiObj5FA8;

typedef struct YiSys5FA8 {
    u8 pad_00000[0x681E0];
    float min681E0[4];
    float max681F0[4];
    float size68200[4];
    u8 pad_68210[0x1A4];
    u32 n683B4;
    YiObj5FA8 *objs683B8[1];
} YiSys5FA8;

void yiRender_calcBounds(Sys597F00 *s0)
{
    YiSys5FA8 *s = (YiSys5FA8 *)s0;
    u32 i;
    u32 j;
    int k;
    int m;

    for (i = 0; i < s->n683B4; i++) {
        if (s->objs683B8[i]->w14 != 1) {
            for (j = 0; j < s->objs683B8[i]->count; j++) {
                YiSub5FA8 *sub = &s->objs683B8[i]->subs[j];
                for (k = 0; k < sub->h0E; k++) {
                    for (m = 0; m < 3; m++) {
                        if (s->min681E0[m] > sub->v20[k][m]) {
                            s->min681E0[m] = sub->v20[k][m];
                        }
                        if (s->max681F0[m] < sub->v20[k][m]) {
                            s->max681F0[m] = sub->v20[k][m];
                        }
                    }
                }
            }
        }
    }
    s->size68200[0] = s->max681F0[0] - s->min681E0[0];
    s->size68200[1] = s->max681F0[1] - s->min681E0[1];
    s->size68200[2] = s->max681F0[2] - s->min681E0[2];
    s->size68200[3] = s->max681F0[3] = s->min681E0[3] = 1.0f;
}

extern float g_YiFrustumRatioX;
extern float g_YiFrustumRatioY;
extern float g_YiFrustumCosX;
extern float g_YiFrustumCosY;
extern float g_YiFrustumNegCosX;
extern float g_YiFrustumNegCosY;
double func_002E9290(double);

void yiRender_setfrustum(float a, float b)
{
    g_YiFrustumRatioX = ((b * 3.0f + 512.0f) / 1.6f) / a;
    g_YiFrustumRatioY = ((b * 3.0f + 416.0f) / 1.6f) / a;
    func_002ED038(1.0f / (g_YiFrustumRatioX * g_YiFrustumRatioX + 1.0f));
    g_YiFrustumCosX = func_002E9290(1.0f / (g_YiFrustumRatioX * g_YiFrustumRatioX + 1.0f));
    func_002ED038(1.0f / (g_YiFrustumRatioY * g_YiFrustumRatioY + 1.0f));
    g_YiFrustumCosY = func_002E9290(1.0f / (g_YiFrustumRatioY * g_YiFrustumRatioY + 1.0f));
    func_002ED038(g_YiFrustumRatioX * g_YiFrustumRatioX + 1.0f);
    g_YiFrustumNegCosX = -func_002EBF18(1.0, func_002E9290(g_YiFrustumRatioX * g_YiFrustumRatioX + 1.0f));
    func_002ED038(g_YiFrustumRatioY * g_YiFrustumRatioY + 1.0f);
    g_YiFrustumNegCosY = -func_002EBF18(1.0, func_002E9290(g_YiFrustumRatioY * g_YiFrustumRatioY + 1.0f));
}

void func_00176360(void) {
}

typedef struct YiQw {
    u32 w[4];
} YiQw;

void yiRender_addUnpackBlock(Sys597F00 *s0, u32 addr, void *src0, u32 count)
{
    YiRenderBCB *s = (YiRenderBCB *)s0;
    YiQw *src;
    YiQw *tag = (YiQw *)s->pBCB34;
    YiQw *p;
    u32 i;

    if ((uptr)s->pBCB24 & 0x3F) {
        s->pBCB24 = (u8 *)((YiQw *)s->pBCB24 + ((0x40 - ((uptr)s->pBCB24 & 0x3F)) >> 4));
    }
    p = (YiQw *)s->pBCB24;
    s->pBCB24 = (u8 *)p + ((count << 4) + 0x10);
    if ((u8 *)s->pBCB28 < s->pBCB24) {
        BREAK();
    }
    if (s->wBCB3C >= s->wBCB40) {
        BREAK();
    }
    tag->w[1] = (u32)(uptr)p;
    tag->w[2] = 0;
    tag->w[0] = ((count + 1) & 0xFFFF) | 0x30000000;
    tag->w[3] = 0;
    s->pBCB34 = (u_long128 *)(tag + 1);
    s->wBCB3C++;
    p->w[0] = 0x11000000;
    p->w[1] = 0x05000000;
    p->w[2] = 0x01000404;
    p->w[3] = addr | (count << 16) | 0x6C000000;
    p++;
    src = (YiQw *)src0;
    for (i = 0; i < count; i++, p++, src++) {
        u32 *sub = (u32 *)src0 + (i * 4 + 1);
        p->w[0] = src->w[0];
        p->w[1] = sub[0];
        p->w[2] = sub[1];
        p->w[3] = src->w[3];
    }
}

void yiRender_addDirectBlock(Sys597F00 *s0, void *src0, u32 count)
{
    YiRenderBCB *s = (YiRenderBCB *)s0;
    YiQw *src;
    YiQw *tag = (YiQw *)s->pBCB34;
    YiQw *p;
    u32 i;

    if ((uptr)s->pBCB24 & 0x3F) {
        s->pBCB24 = (u8 *)((YiQw *)s->pBCB24 + ((0x40 - ((uptr)s->pBCB24 & 0x3F)) >> 4));
    }
    p = (YiQw *)s->pBCB24;
    s->pBCB24 = (u8 *)p + ((count << 4) + 0x10);
    if ((u8 *)s->pBCB28 < s->pBCB24) {
        BREAK();
    }
    if (s->wBCB3C >= s->wBCB40) {
        BREAK();
    }
    tag->w[1] = (u32)(uptr)p;
    tag->w[2] = 0;
    tag->w[0] = ((count + 1) & 0xFFFF) | 0x30000000;
    tag->w[3] = 0;
    s->pBCB34 = (u_long128 *)(tag + 1);
    s->wBCB3C++;
    p->w[0] = 0x11000000;
    p->w[1] = 0x05000000;
    p->w[2] = 0x01000404;
    p->w[3] = count | 0x51000000;
    p++;
    src = (YiQw *)src0;
    for (i = 0; i < count; i++, p++, src++) {
        u32 *sub = (u32 *)src0 + (i * 4 + 1);
        p->w[0] = src->w[0];
        p->w[1] = sub[0];
        p->w[2] = sub[1];
        p->w[3] = src->w[3];
    }
}

void yiRender_initpacket(Sys597F00 *s)
{
    R2Qw *p = (R2Qw *)((u8 *)s + 0x27630);

    p->w[3] = 0x51000005;
    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p++;
    p->w[0] = 4;
    p->w[1] = 0x10030000;
    p->w[2] = 0xE;
    p->w[3] = 0;
    p++;
    {
        R2Qw *q = p++;
        q->w[0] = 0;
        q->w[1] = 0x23C00;
        q->w[2] = 0x50;
        q->w[3] = 0;
    }
    {
        R2Qw *q = p++;
        q->w[0] = 0;
        q->w[1] = 0;
        q->w[2] = 0x51;
        q->w[3] = 0;
    }
    {
        R2Qw *q = p++;
        int addr = 0x52;
        q->w[0] = 0x80;
        q->w[1] = 0x200;
        q->w[2] = addr;
        q->w[3] = 0;
    }
    {
        R2Qw *q = p++;
        q->w[0] = 0;
        q->w[1] = 0;
        q->w[2] = 0x53;
        q->w[3] = 0;
    }
    p->w[3] = 0x51004001;
    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p++;
    p->w[0] = 0xC000;
    p->w[1] = 0x8000000;
    p->w[2] = 0;
    p->w[3] = 0;
}

void yiRender_addZbufTest2(Sys597F00 *s) {
    R2Qw pkt[16];

    {
        u32 *p = (u32 *)&pkt[0];
        p[1] = 0x10000000;
        p[2] = 0xE;
        p[3] = 0;
    }
    {
        u32 *p = (u32 *)&pkt[1];
        u64 v = (s->w9F1F8 >> 11) | 0x1000000;
        p[0] = v;
        p[1] = v >> 32;
        p[2] = 0x4F;
        p[3] = 0;
    }
    {
        u32 *p = (u32 *)&pkt[2];
        p[0] = 0x70000;
        p[1] = 0;
        p[2] = 0x48;
        p[3] = 0;
    }
    pkt[0].w[0] = 0x8002;
    yiRender_addDirectBlock(s, pkt, 3);
}

extern u16 _r778_g_YiVifBaseOffsetPacket[] __asm__("g_YiVifBaseOffsetPacket");
extern u16 _r778_g_YiVifFlushPacket[] __asm__("g_YiVifFlushPacket");
extern u16 _r778_g_YiVifFlushEndPacket[] __asm__("g_YiVifFlushEndPacket");
extern float _r778_D_0030E9D0[] __asm__("D_0030E9D0");
extern u16 _r778_g_YiRenderVu1ProgramPacket[] __asm__("g_YiRenderVu1ProgramPacket");
struct R778Node;
extern struct R778Node *_r778_g_YiRenderSortBuckets[0x200] __asm__("g_YiRenderSortBuckets");
extern float _r778_g_YiFrustumRatioX __asm__("g_YiFrustumRatioX");
extern float _r778_g_YiFrustumRatioY __asm__("g_YiFrustumRatioY");
extern float _r778_g_YiFrustumNegCosX __asm__("g_YiFrustumNegCosX");
extern float _r778_g_YiFrustumNegCosY __asm__("g_YiFrustumNegCosY");
void _r778_yiRender_updatematrixp(void *) __asm__("yiRender_updatematrixp");
void _r778_yiRender_setfrustum(float, float) __asm__("yiRender_setfrustum");
/* seen as returning int here, like yiRender_sendTagsToMFIFO: after a call whose int result is unused the allocator
 * starts the next temporaries in $v1, as the original does */
s32 yiPalette_Update(void *);
void _r778_yiTexSwap_copyClut(void *, void *) __asm__("yiTexSwap_copyClut");
void _r778_yiRender_addZbufTest2(void *) __asm__("yiRender_addZbufTest2");
void _r778_yiRender_addUnpackBlock(void *, u32, void *, u32) __asm__("yiRender_addUnpackBlock");
void _r778_setupGS(void *) __asm__("yiRender_setupparamGS");
void _r778_setupVU1(void *) __asm__("yiRender_setupparamVU1");

typedef struct R778Node R778Node;
struct R778Node {
    float pos[4];
    float v10[4];
    float rad[4];
    u16 h30;
    u16 h32;
    u16 h34;
    u16 h36;
    u32 w38;
    float z;
    u32 w40;
    uptr addr;
    u32 qwc;
    R778Node *next;
    u32 w50;
    R778Node *link;
    R778Node *prev;
};
typedef struct R778Cmd {
    u32 w0;
    u32 w4;
    uptr addr;
    u32 qwc;
    u8 pad[0xC];
} R778Cmd;
typedef struct R778Blk {
    u32 flags;
    u32 idx;
    u8 pad[0x18];
    R778Cmd cmd[64];
} R778Blk;
typedef struct R778Ent {
    u64 d00;
    u8 pad08[8];
    float m10[16];
    u8 pad50[0x30];
    u16 h80;
    u16 h82;
    u16 h84;
    u8 pad86[0x12];
    u32 w98;
    u32 w9C;
    u8 bA0[4];
    u8 bA4[4];
    R778Node *head;
    u8 padAC[0x14];
} R778Ent;
typedef struct R778Sys {
    u8 pad_00000[0x13B10];
    u32 w13B10;
    u8 pad_13B14[0xC];
    u8 pkt13B20[0x13B10];
    u8 pkt27630[0x40090];
    YiQw pkt676C0[16];
    YiQw pkt677C0[4][16];
    u8 pkt67BC0[0x60];
    u8 pkt67C20[0x60];
    u8 pkt67C80[0x60];
    u8 pkt67CE0[0x60];
    u8 pad_67D40[0x60];
    u8 hdr67DA0[0x10];
    float m67DB0[16];
    u8 pad_67DF0[0x10];
    u8 pkt67E00[0x60];
    u8 pkt67E60[0x60];
    u8 pkt67EC0[0x60];
    u32 w67F20;
    s32 w67F24;
    u32 w67F28;
    u32 w67F2C;
    u32 w67F30;
    u8 pad_67F34[0x14];
    u32 w67F48;
    u32 w67F4C;
    float m67F50[16];
    float m67F90[16];
    u8 pad_67FD0[0x240];
    float f68210[4];
    u8 pad_68220[0x170];
    float f68390;
    u8 pad_68394[0xC];
    float f683A0;
    u8 pad_683A4[0x414];
    u32 w687B8;
    u32 pad_687BC;
    R778Ent ent[1100];
    u8 pad_9C0C0[0x4048];
    u32 wA0108;
    R778Blk blk[64];
    u8 pad_BC90C[0x224];
    u_long128 *pBCB30;
    u_long128 *pBCB34;
    u_long128 *pBCB38;
    u32 wBCB3C;
    u32 wBCB40;
    u8 pad_BCB44[0x42D4];
    u32 wC0E18;
} R778Sys;
/* append one DMA ref tag (qwc quadwords at addr) to the chain */
static inline void r778_ref(R778Sys *s, void *addr, u32 qwc)
{
    YiQw *tag;

    if (s->wBCB3C >= s->wBCB40) {
        BREAK();
    }
    tag = (YiQw *)s->pBCB34;
    tag->w[0] = (qwc & 0xFFFF) | 0x30000000;
    tag->w[1] = (u32)(uptr)addr;
    tag->w[2] = 0;
    tag->w[3] = 0;
    s->pBCB34 = (u_long128 *)(tag + 1);
    s->wBCB3C++;
}
/* append a prebuilt packet: the low 16 bits of its first word are the quadword count, the data follows the first
 * quadword (the count is read as part of the u32 word, like the tag words that are written) */
static inline void r778_pkt(R778Sys *s, void *pk)
{
    YiQw *tag;

    if (s->wBCB3C >= s->wBCB40) {
        BREAK();
    }
    tag = (YiQw *)s->pBCB34;
    tag->w[0] = (*(u32 *)pk & 0xFFFF) | 0x30000000;
    tag->w[1] = (u32)(uptr)((YiQw *)pk + 1);
    tag->w[2] = 0;
    tag->w[3] = 0;
    s->pBCB34 = (u_long128 *)(tag + 1);
    s->wBCB3C++;
}

typedef float R778Vec[4] __attribute__((aligned(16)));
typedef float R778Mat[16] __attribute__((aligned(16)));

/* frustum test of one node; returns the distance, or -1 when it is outside */
static inline float r778_cull(float *pos, float *dv, float *sc, float *c, float *r, float *rad)
{
    register float nx __asm__("$f1");
    YIR_CULL_XFORM(pos, rad, sc, c, r);
    if (c[2] + r[3] < 0.0f) {
        return -1.0f;
    }
    {
        nx = -c[0];

        if (r[3] < _r778_g_YiFrustumNegCosX * (_r778_g_YiFrustumRatioX * c[2] + nx)) {
            return -1.0f;
        }
    }
    {
        nx = -c[1];

        if (r[3] < _r778_g_YiFrustumNegCosY * (_r778_g_YiFrustumRatioY * c[2] + nx)) {
            return -1.0f;
        }
    }
    YIR_VF5_LENGTH(dv);
    return dv[0];
}

/* DEBT(FAKE): ent[idx].w9C / .w98 read through plain pointer arithmetic; the member access adds the
 * constant in two parts ((s + idx * 0xC0 + 0x68000) + 0x85C), the target adds 0x6885C as one constant.
 * The reads are so that the two loads keep their order in the scheduler (the fields are plain u32). */
#define R778_W9C(s, idx) (*(volatile u32 *)((u8 *)(s) + (idx) * 0xC0 + 0x6885C)) /* DEBT(FAKE): plain work-area word; keeps the access in place */
#define R778_W98(s, idx) (*(volatile u32 *)((u8 *)(s) + (idx) * 0xC0 + 0x68858)) /* DEBT(FAKE): plain work-area word; keeps the access in place */

void yiRender_draw(void *p, int v)
{
    u32 prm[4];
    R778Vec fv;
    R778Vec sc = { 1.0f, 1.0f, 1.0f, 1.0f };
    R778Vec r;
    R778Vec c;
    R778Mat m50;
    R778Mat m90;
    R778Mat mD0; /* DEBT(FAKE): mD0 and v150 are never used; they only reserve the frame slots the original has */
    R778Mat m110;
    R778Vec v150;
    R778Vec dv;
    R778Sys *s = (R778Sys *)p;
    R778Node *head;
    R778Node *node;
    R778Node *tail;
    R778Node *spec;
    int i;
    int last;
    float zmin;
    float zmax;
    float d;
    float range;

    if (s->w687B8 == 0) {
        return;
    }
    if (!(s->w67F20 & 1)) {
        return;
    }
    s->wBCB3C = 0;
    s->pBCB34 = s->pBCB30;
    if (v == 0) {
        _r778_yiRender_updatematrixp(s);
        _r778_setupGS(s);
        _r778_setupVU1(s);
        if (s->w67F48 == s->w67F4C) {
            for (i = 0; i < s->wA0108; i++) {
                if (s->blk[i].flags & 1) {
                    r778_ref(s, (void *)s->blk[i].cmd[s->blk[i].idx].addr, s->blk[i].cmd[s->blk[i].idx].qwc);
                    s->blk[i].flags ^= 1;
                    _r778_yiTexSwap_copyClut(s, &s->blk[i].cmd[s->blk[i].idx]);
                }
            }
        }
    }
    r778_pkt(s, _r778_g_YiVifFlushPacket);
    s->wC0E18 = 0x400;
    r778_ref(s, s->pkt27630, 0x4008);
    if (s->w67F20 & 0x100) {
        yiPalette_Update(s);
        r778_ref(s, s->pkt13B20, s->w13B10);
    } else {
        r778_ref(s, s, s->w13B10);
    }
    yiRender_sendTagsToMFIFO((YiRenderBCB *)s);
    s->wBCB3C = 0;
    s->pBCB34 = s->pBCB30;
    sceVu0MulMatrix(m50, s->m67F50, s->m67F90);
    _r778_yiRender_setfrustum(s->f68390, s->f683A0);
    sceVu0UnitMatrix(m90);
    m90[0] = s->f68210[0];
    m90[5] = s->f68210[1];
    m90[10] = s->f68210[2];
    sceVu0MulMatrix(m90, s->m67F90, m90);
    __asm__ volatile("lqc2     $vf1, 0x0(%0)\n"
                     "lqc2     $vf2, 0x10(%0)\n"
                     "lqc2     $vf3, 0x20(%0)\n"
                     "lqc2     $vf4, 0x30(%0)"
                     :
                     : "r"(m90));
    sceVu0UnitMatrix(m90);
    m90[0] = s->f68210[0];
    m90[5] = s->f68210[1];
    m90[10] = s->f68210[2];
    sceVu0MulMatrix(m110, s->m67F90, m90);
    r778_pkt(s, _r778_g_YiVifFlushPacket);
    r778_pkt(s, _r778_g_YiRenderVu1ProgramPacket);
    r778_pkt(s, s->pkt677C0[v]);
    r778_pkt(s, s->pkt676C0);
    r778_ref(s, s->pkt67BC0, 5);
    r778_ref(s, s->hdr67DA0, 5);
    r778_ref(s, s->pkt67E00, 5);
    r778_ref(s, s->pkt67E60, 5);
    r778_ref(s, s->pkt67EC0, 5);
    r778_pkt(s, _r778_g_YiVifBaseOffsetPacket);
    prm[0] = 0xFFFF;
    if (s->w67F20 & 4) {
        prm[1] = 1;
    } else {
        prm[1] = 0;
    }
    prm[2] = 0;
    prm[3] = 0;
    _r778_yiRender_addUnpackBlock(s, 5, prm, 1);
    last = -1;
    _r778_yiRender_addUnpackBlock(s, 0x2C, _r778_D_0030E9D0, 1);
    if (s->w67F20 & 0x10) {
        for (i = 0; i < s->w687B8; i++) {
            if (s->ent[i].h82 != 1) {
                continue;
            }
            if (!((s->w67F24 >> s->ent[i].h84) & 1)) {
                continue;
            }
            node = s->ent[i].head;
            while (node != 0) {
                if (node->h36 != v) {
                    node = node->next;
                    continue;
                }
                if (last != node->h34) {
                    if (s->ent[i].h80 & 0x40) {
                        r778_ref(s, s->pkt67CE0, 5);
                    } else if (s->ent[i].h80 & 0x80) {
                        r778_ref(s, s->pkt67C20, 5);
                    } else {
                        r778_ref(s, s->pkt67C80, 5);
                    }
                    prm[2] = R778_W9C(s, node->h34);
                    prm[3] = R778_W98(s, node->h34);
                    _r778_yiRender_addUnpackBlock(s, 5, prm, 1);
                    last = node->h34;
                    r778_ref(s, &s->ent[last], 5);
                    if (s->w67F20 & 0x40000) {
                        fv[0] = (float)s->ent[last].bA0[0] - 128.0f;
                        fv[1] = (float)s->ent[last].bA0[1] - 128.0f;
                        fv[2] = (float)s->ent[last].bA0[2] - 128.0f;
                        fv[3] = (float)s->ent[last].bA0[3] - 128.0f;
                        _r778_yiRender_addUnpackBlock(s, 7, fv, 1);
                        fv[0] = (float)s->ent[last].bA4[0] * 0.0078125f;
                        fv[1] = (float)s->ent[last].bA4[1] * 0.0078125f;
                        fv[2] = (float)s->ent[last].bA4[2] * 0.0078125f;
                        fv[3] = (float)s->ent[last].bA4[3] * 0.0078125f;
                        _r778_yiRender_addUnpackBlock(s, 6, fv, 1);
                    }
                }
                r778_ref(s, (void *)node->addr, node->qwc);
                s->w67F2C += node->w40;
                node = node->next;
                s->w67F30++;
            }
        }
    }
    r778_ref(s, s->pkt67C20, 5);
    tail = 0;
    head = 0;
    zmin = 3.402823466e+38f;
    zmax = -3.402823466e+38f;
    for (i = 0; i < 4; i++) {
        sc[i] = s->f68210[0];
    }
    for (i = 0; i < s->w687B8; i++) {
        if (s->ent[i].h82 == 1) {
            continue;
        }
        if (!((s->w67F24 >> s->ent[i].h84) & 1)) {
            continue;
        }
        sceVu0MulMatrix(m90, s->ent[i].m10, s->m67DB0);
        sceVu0MulMatrix(m90, s->m67F90, m90);
        __asm__ volatile("lqc2     $vf1, 0x0(%0)\n"
                         "lqc2     $vf2, 0x10(%0)\n"
                         "lqc2     $vf3, 0x20(%0)\n"
                         "lqc2     $vf4, 0x30(%0)"
                         :
                         : "r"(m90));
        node = s->ent[i].head;
        while (node != 0) {
            if (node->qwc > 0xFFFF) {
                BREAK();
            }
            if (node->h36 != v) {
                node = node->next;
                continue;
            }
            d = r778_cull(node->pos, dv, sc, c, r, node->rad);
            if (d < 0.0f) {
                node = node->next;
                continue;
            }
            node->z = c[2];
            if (c[2] < zmin) {
                zmin = c[2];
            }
            if (zmax < c[2]) {
                zmax = c[2];
            }
            node->h30 &= 0xFF;
            if (d - 128.0f - s->f683A0 < r[3]) {
                node->h30 |= 0x100;
            }
            if (tail == 0) {
                head = node;
            } else {
                tail->link = node;
            }
            tail = node;
            node->link = 0;
            node = node->next;
        }
    }
    node = head;
    range = zmax - zmin;
    for (i = 0x1FF; i >= 0; i--) {
        _r778_g_YiRenderSortBuckets[i] = 0;
    }
    spec = 0;
    while (node != 0) {
        if (node->h30 & 0x10) {
            if (spec != 0) {
                spec->link = node;
                node->prev = spec;
                spec = node;
            } else {
                spec = node;
                node->prev = 0;
            }
        } else {
            int k = (int)((node->z - zmin) / range * 512.0f);
            R778Node **slot;
            R778Node *b;

            if (k >= 0x200) {
                k = 0x1FF;
            }
            if (k < 0) {
                k = 0;
            }
            slot = &_r778_g_YiRenderSortBuckets[k];
            b = *slot;
            if (b != 0) {
                b->link = node;
                node->prev = b;
                *slot = node;
            } else {
                *slot = node;
                node->prev = 0;
            }
        }
        tail = node;
        node = node->link;
        tail->link = 0;
    }
    last = -1;
    for (i = 0x1FF; i >= 0; i--) {
        if (_r778_g_YiRenderSortBuckets[i] == 0) {
            continue;
        }
        for (node = _r778_g_YiRenderSortBuckets[i]; node != 0; node = node->prev) {
            if ((*(u64 *)&node->h30 & 0x108) == 0x108) {
                prm[0] = 0xFFFF;
            } else {
                prm[0] = 0;
            }
            prm[2] = R778_W9C(s, node->h34);
            prm[3] = R778_W98(s, node->h34);
            _r778_yiRender_addUnpackBlock(s, 5, prm, 1);
            if (last != node->h34) {
                last = node->h34;
                r778_ref(s, &s->ent[last], 5);
                if (s->w67F20 & 0x40000) {
                    fv[0] = (float)s->ent[last].bA0[0] - 128.0f;
                    fv[1] = (float)s->ent[last].bA0[1] - 128.0f;
                    fv[2] = (float)s->ent[last].bA0[2] - 128.0f;
                    fv[3] = (float)s->ent[last].bA0[3] - 128.0f;
                    _r778_yiRender_addUnpackBlock(s, 7, fv, 1);
                    fv[0] = (float)s->ent[last].bA4[0] * 0.0078125f;
                    fv[1] = (float)s->ent[last].bA4[1] * 0.0078125f;
                    fv[2] = (float)s->ent[last].bA4[2] * 0.0078125f;
                    fv[3] = (float)s->ent[last].bA4[3] * 0.0078125f;
                    _r778_yiRender_addUnpackBlock(s, 6, fv, 1);
                }
            }
            r778_ref(s, (void *)node->addr, node->qwc);
            s->w67F2C += node->w40;
            s->w67F30++;
        }
    }
    last = -1;
    if (!(s->w67F20 & 0x400)) {
        if (spec != 0) {
        node = spec;
        do {
            if ((*(u64 *)&node->h30 & 0x108) == 0x108) {
                prm[0] = 0xFFFF;
            } else {
                prm[0] = 0;
            }
            prm[3] = R778_W98(s, node->h34);
            _r778_yiRender_addUnpackBlock(s, 5, prm, 1);
            if (last != node->h34) {
                last = node->h34;
                r778_ref(s, &s->ent[last], 5);
            }
            r778_ref(s, (void *)node->addr, node->qwc);
            s->w67F2C += node->w40;
            s->w67F30++;
        } while ((node = node->prev) != 0);
        }
    }
    _r778_yiRender_addZbufTest2(s);
    r778_pkt(s, _r778_g_YiVifFlushEndPacket);
    yiRender_sendTagsToMFIFO((YiRenderBCB *)s);
}

typedef struct YiSysVU1 {
    u8 pad_00000[0x676C0];
    YiQw pkt676C0[10];
    u8 pad_67760[0x7F0];
    float f67F50;
    u8 pad_67F54[0x10];
    float f67F64;
    u8 pad_67F68[0x258];
    YiBlk10 v681C0;
    YiBlk10 v681D0;
    u8 pad_681E0[0x50];
    YiBlk10 v68230;
    YiBlk10 v68240;
    u8 pad_68250[0x130];
    YiBlk10 v68380;
    u8 pad_68390[8];
    float f68398;
    float f6839C;
    float f683A0;
} YiSysVU1;

void yiRender_setupparamVU1(Sys597F00 *s0)
{
    YiSysVU1 *s = (YiSysVU1 *)s0;
    YiQw *p;
    int dx;
    int dy;
    int max_v;
    int min_v;

    yiRender_setfogparam(s0);
    dx = (int)(s->f68398 - 2048.0f);
    dy = (int)(s->f6839C - 2048.0f);
    p = s->pkt676C0;
    p->w[0] = 0x20000009;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x11000000;
    p->w[2] = 0x01000101;
    p->w[3] = 0x6C080000;
    p->w[1] = 0;
    p++;
    max_v = 0;
    min_v = 0;
    if (dx > max_v) {
        max_v = dx;
    }
    if (dx < min_v) {
        min_v = dx;
    }
    if (dy > max_v) {
        max_v = dy;
    }
    if (dy < min_v) {
        min_v = dy;
    }
    ((float *)p)[0] = (float)(0x800 - max_v) - 128.0f;
    ((float *)p)[1] = (float)(-0x800 - min_v) + 128.0f;
    ((float *)p)[2] = 1.0f;
    s->f683A0 = 0.0f;
    if (s->f683A0 < (float)(dx < 0 ? -dx : dx)) {
        s->f683A0 = (float)(dx < 0 ? -dx : dx);
    }
    if (s->f683A0 < (float)(dy < 0 ? -dy : dy)) {
        s->f683A0 = (float)(dy < 0 ? -dy : dy);
    }
    if (s->f67F50 < s->f67F64) {
        ((float *)p)[3] = s->f67F64;
    } else {
        ((float *)p)[3] = s->f67F50;
    }
    p++;
    *(YiBlk10 *)p = s->v681C0;
    p++;
    *(YiBlk10 *)p = s->v681D0;
    p++;
    *(YiBlk10 *)p = s->v68380;
    p++;
    p->w[0] = 0xA000;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0xFFFF;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    *(YiBlk10 *)p = s->v68230;
    p++;
    *(YiBlk10 *)p = s->v68240;
}

static inline void yi_set_gs_reg(R2Qw *p, s64 val, int reg)
{
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

void yiRender_setupparamGS(Sys597F00 *s0)
{
    YiSys5468 *s = (YiSys5468 *)s0;
    R2Qw *p;
    float col[4];
    int i;

    p = (R2Qw *)((u8 *)s + 0x677C0);
    p->w[0] = 0x2000000C;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x11000000;
    p->w[3] = 0x5100000B;
    p->w[1] = 0;
    p->w[2] = 0;
    p++;
    p->w[0] = 0x800A;
    p->w[1] = 0x10000000;
    p->w[2] = 0xE;
    p->w[3] = 0;
    p++;
    yi_set_gs_reg(p++, 0, 0x3F);
    yi_set_gs_reg(p++, 0x7000D, 0x48);
    yi_set_gs_reg(p++, 0x60, 0x15);
    yi_set_gs_reg(p++, 0x44, 0x43);
    yi_set_gs_reg(p++, 0, 0x4B);
    yi_set_gs_reg(p++, 0x2000000000000000ULL, 0xA);
    if (s->w67F20 & 4) {
        col[0] = (float)s->b68370[0];
        col[1] = (float)s->b68370[1];
        col[2] = (float)s->b68370[2];
        col[3] = (float)s->b68370[3];
        for (i = 0; i < 4; i++) {
            col[i] = col[i] * s->f68230[i] + s->f68240[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
            }
            if (col[i] > 255.0f) {
                col[i] = 255.0f;
            }
        }
        yi_set_gs_reg(p++, (u64)col[0] | ((u64)col[1] << 8) | ((u64)col[2] << 16), 0x3D);
    } else {
        yi_set_gs_reg(p++, (u64)s->b68370[0] | ((u64)s->b68370[1] << 8) | ((u64)s->b68370[2] << 16), 0x3D);
    }
    yi_set_gs_reg(p++, 0x0000008000000080ULL, 0x3B);
    yi_set_gs_reg(p++, 0, 0x49);
    if (s->w67F20 & 0x2000000) {
        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = 0;
    } else {
        yi_set_gs_reg(p++, ((u32)s->w9F1F8 >> 11) | 0x1000000, 0x4F);
    }

    p = (R2Qw *)((u8 *)s + 0x678C0);
    p->w[0] = 0x2000000C;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x11000000;
    p->w[3] = 0x5100000B;
    p->w[1] = 0;
    p->w[2] = 0;
    p++;
    p->w[0] = 0x800A;
    p->w[1] = 0x10000000;
    p->w[2] = 0xE;
    p->w[3] = 0;
    p++;
    yi_set_gs_reg(p++, 0, 0x3F);
    yi_set_gs_reg(p++, 0x5000D, 0x48);
    yi_set_gs_reg(p++, 0x60, 0x15);
    yi_set_gs_reg(p++, 0x44, 0x43);
    yi_set_gs_reg(p++, 0, 0x4B);
    yi_set_gs_reg(p++, 0x2000000000000000ULL, 0xA);
    if (s->w67F20 & 4) {
        col[0] = (float)s->b68370[0];
        col[1] = (float)s->b68370[1];
        col[2] = (float)s->b68370[2];
        col[3] = (float)s->b68370[3];
        for (i = 0; i < 4; i++) {
            col[i] = col[i] * s->f68230[i] + s->f68240[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
            }
            if (col[i] > 255.0f) {
                col[i] = 255.0f;
            }
        }
        yi_set_gs_reg(p++, (u64)col[0] | ((u64)col[1] << 8) | ((u64)col[2] << 16), 0x3D);
    } else {
        yi_set_gs_reg(p++, (u64)s->b68370[0] | ((u64)s->b68370[1] << 8) | ((u64)s->b68370[2] << 16), 0x3D);
    }
    yi_set_gs_reg(p++, 0x0000008000000080ULL, 0x3B);
    yi_set_gs_reg(p++, 0, 0x49);
    if (s->w67F20 & 0x2000000) {
        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = 0;
    } else {
        yi_set_gs_reg(p++, ((u32)s->w9F1F8 >> 11) | 0x1000000, 0x4F);
    }
}

void yiPkUnpackMatrixDma(V2Blk40 *src, R2Qw *p, int addr) {
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[0] = 0x20000005;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x11000000;
    p->w[2] = 0x1000101;
    p->w[3] = addr | 0x6C040000;
    p->w[1] = 0;
    p++;
    *(V2Blk40 *)p = *src; /* DEBT(CAST) */
}

void yiPkUnpackMatrix(V2Blk40 *src, R2Qw *p, int addr) {
    p->w[0] = 0;
    p->w[1] = 0;
    p->w[3] = addr | 0x6C040000;
    p->w[2] = 0;
    p++;
    *(V2Blk40 *)p = *src; /* DEBT(CAST) */
}

void yiTexSwap_copyClut(S2Ctx *ctx, V2Cmd *c) {
    switch (c->kind) {
    case 0x10:
        yiClutAlloc_copy16((struct R2Sys460 *)ctx, (struct R2Quad *)c->addr, c->h1A, c->h16);
        break;
    case 0x100:
        yiClutAlloc_copy256((struct R2Sys460 *)ctx, (struct R2Quad *)c->addr, c->h1A);
        break;
    }
}
