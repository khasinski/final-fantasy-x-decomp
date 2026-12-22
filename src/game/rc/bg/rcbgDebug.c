/* tu_148 0x190f20-0x193c80: medium; rcbgDebug (config/tu_map.tsv) */
#define rcbgFpSaveSub _hdr_rcbgFpSaveSub
#define rcbgGuideAxisMarkerUnit _hdr_rcbgGuideAxisMarkerUnit
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/menu_to_ext.h"
#include "vu0.h"
#undef rcbgGuideAxisMarkerUnit
#undef rcbgFpSaveSub

R2AnimFrame *rcbgLayerAnimStep(R2Anim *a) {
    u32 flags = a->flags;
    R2AnimFrame *frame;

    if (a->n == 0) {
        return 0;
    }
    frame = &a->frames[a->cur];
    if (!(flags & 1)) {
        a->frac += a->speed;
        if (a->frac >= 0x100) {
            a->time += a->frac / 256;
            a->frac = a->frac % 256;
            while (frame->time < a->time) {
                a->time -= frame->time + 1;
                if (!(flags & 2)) {
                    a->cur = a->cur + 1;
                    if (a->cur >= a->n) {
                        switch (flags & 0xF00) {
                        case 0:
                            a->cur = 0;
                            break;
                        case 0x100:
                            a->cur = a->n - 1;
                            break;
                        }
                    }
                } else {
                    a->cur = a->cur - 1;
                    if (a->cur < 0) {
                        switch (flags & 0xF00) {
                        case 0:
                            a->cur = a->n - 1;
                            break;
                        case 0x100:
                            a->cur = 0;
                            break;
                        }
                    }
                }
            }
        }
    }
    return frame;
}

R2AnimFrame *rcbgAnimeGetFrame(R2Anim *a, int i) {
    if (i < a->n) {
        return &a->frames[i];
    }
    return 0;
}

int *rcbgAnimeGetCurrent(Q3Tab *t) {
    return &t->tab[t->idx];
}

void rcbgDebugInitStub(void) {
    rcbgDebugInitStub_Inner();
}

void rcbgDebugFiniStub(void) {
    rcbgDebugFiniStub_Inner();
}

void rcbgFpSaveSub(void)
{
}

void rcbgDelObjects(int id);
extern char g_RcbgFpLoadStartMsg[];
extern char g_RcbgFpDataPathFmt[];
extern char g_RcbgDebugLoadPathFmt[];
extern char g_RcbgFpLoadEndMsg[];
void rcbgFpLoadSub(void) {
    char sp[0x100];
    W3Pair *temp_2;
    W3Pair *temp_4;

    rcPrint(g_RcbgFpLoadStartMsg);
    func_002F0008(sp, g_RcbgFpDataPathFmt, AtelGetNowEventJumpMapNo());
    temp_4 = g_pMainWork->buf10;
    if (temp_4 != 0) {
        rcdtChunkDelete(temp_4);
        g_pMainWork->buf10 = 0;
    }
    temp_2 = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(temp_2, sp) != 0) {
        rcPrint(g_RcbgDebugLoadPathFmt, sp);
        rcbgDelObjects(0x20006);
        rcbgDelObjects(0x20005);
        rcbgLoadBin(temp_2->ptr);
        g_pMainWork->buf10 = temp_2;
    } else if (temp_2 != 0) {
        rcdtChunkDelete(temp_2);
    }
    rcPrint(g_RcbgFpLoadEndMsg);
}

typedef struct R2DbgWorkFull {
    u8 pad0[0x34];
    int w34;
    int w38;
    int w3C;
    u8 pad40[8];
    int w48;
    int w4C;
    u8 pad50[0x174 - 0x50];
    char dir[0x828 - 0x174];
    int w828;
    u8 pad82C[0x874 - 0x82C];
    void *arr874[16];
    int w8B4;
    int w8B8;
    u8 pad8BC[0xAEC - 0x8BC];
    int wAEC;
    u8 padAF0[0];
    int wAF0;
    int wAF4;
    int wAF8;
    int wAFC;
    int wB00;
    int wB04;
    int wB08;
    int wB0C;
    int wB10;
    int wB14;
} R2DbgWorkFull;

typedef struct DbgRegs6 {
    u64 r[6];
} DbgRegs6;

extern DbgRegs6 g_RcbgDrawGuideGsRegsInit;
extern char g_RcbgMapObjDataPathFmt[];
extern char g_RcbgDebugAssertFmt[];
extern char g_RcbgAssertChunkGuideNull[];
extern char g_RcbgDebugSrcFileName[];
extern char g_RcbgGuideMapLoadStartMsg[];
extern char g_RcbgGuideMapLoadEndMsg[];
int func_2025BF0(int a, char *b);
void func_20233D0(void);
void rcbgDrawGuidePackets(void *unused0, void *unused1);
void rcbgGuideMarker(R2Pkt *pkt, void *item);
void rcbgGuideSkeleton(R2Pkt *pkt, void *item);
void rcbgDrawGuidePoints(R2Pkt *pkt, void *item);
void func_00191BF0(void *unused0, void *unused1);
void rcbgDebugDrawLayerTex(int a);
void RcuiDrawScreenRect(void *unused0, void *unused1);
void rcbgDebugDrawBeginStub(void);
void rcbgSetReg(u64 *regs);
void rcbgRestoreReg(void);

void rcReloadMapObjects(void)
{
    char sp[0x100];
    char buf[0x10];
    W3Pair *chunk;

    if (func_2025BF0(AtelGetNowEventJumpMapNo(), buf) != 0) {
        func_002F0008(sp, g_RcbgMapObjDataPathFmt, buf[0], buf[1], buf[2], buf[3], buf);
        if (g_pMainWork->buf14 != 0) {
            rcPrint(g_RcbgDebugAssertFmt, g_RcbgAssertChunkGuideNull, g_RcbgDebugSrcFileName, 0x93);
        }
        rcPrint(g_RcbgGuideMapLoadStartMsg);
        chunk = rcdtChunkNew();
        if (rcdtChunkLoadFromFile(chunk, sp) != 0) {
            rcPrint(g_RcbgDebugLoadPathFmt, sp);
            rcbgLoadBin(chunk->ptr);
            g_pMainWork->buf14 = chunk;
            rcbgGuideSetModelFromIdMap(g_pMainWork->sub, W3_CORE()->pool->items[0]);
        } else if (chunk != 0) {
            rcdtChunkDelete(chunk);
        }
        rcPrint(g_RcbgGuideMapLoadEndMsg);
    }
}

extern R2DbgWorkFull *D_02000088 __asm__("0x02000088");
#define R2_DBGWORK_FULL D_02000088

void rcbgDebugDraw(void)
{
    if (R2_DBGWORK_FULL == 0) {
        return;
    }
    rcbgDebugDrawBeginStub();
    if (R2_DBGWORK_FULL->w3C != 0) {
        op_func_before_ot_set(rcbgDrawGuidePackets, 0, 0, 1);
    }
    if (R2_DBGWORK_FULL->w34 != 0) {
        op_func_before_ot_set(func_00191BF0, 0, 0, 1);
    }
    if (R2_DBGWORK_FULL->w48 != 0) {
        rcbgDebugDrawLayerTex(R2_DBGWORK_FULL->wAEC);
    }
    if (R2_DBGWORK_FULL->w4C != 0) {
        op_func_before_ot_set(RcuiDrawScreenRect, 0, 0, 1);
    }
    if (R2_DBGWORK_FULL->wB14 != 0) {
        func_20233D0();
    }
}

void rcbgDrawGuidePackets(void *unused0, void *unused1)
{
    DbgRegs6 regs;
    R2Pkt pkt;
    R2DbgWorkFull *dbg;
    int i;
    void *item;

    dbg = R2_DBGWORK_FULL;
    regs = g_RcbgDrawGuideGsRegsInit;
    regs.r[0] = 0x3000F;
    regs.r[2] = 0x44;
    rcbgSetReg(regs.r);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    for (i = 0; i < dbg->w828; i++) {
        item = dbg->arr874[i];
        rcbgGuideMarker(&pkt, item);
        if (i == dbg->w8B4) {
            if (dbg->w8B8 == 0) {
                rcbgGuideSkeleton(&pkt, item);
            } else {
                rcbgDrawGuidePoints(&pkt, item);
            }
        }
    }
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
    rcbgRestoreReg();
}

extern u8 g_RcbgDebugColors[][0x10];
void rcbgScaleMatrix100(float *matrix);
void rcCalcPersMatrix(void *, void *);
void sceVu0ApplyMatrix(void *, void *, void *);
void sceVu0DivVectorXYZ(void *, void *, float);
void rcPacketRect(void *, void *, float, float, float, float);
void rcPacketLine(void *, void *, float, float, float, float);
void rcbgGuidePackPoints(void *, void *, int, void *, void *);
void rcbgGuideAxisMarkerUnit(R2Pkt *a0, void *a1);

typedef struct DbgAng4 {
    u32 a[4];
} DbgAng4;
typedef struct DbgVec4 {
    float x;
    float y;
    float z;
    float w;
} DbgVec4;
extern DbgAng4 g_RcbgGuideMarkerAngles;

void rcbgGuideMarker(R2Pkt *pkt, void *item)
{
    DbgAng4 angs = g_RcbgGuideMarkerAngles;
    float mtx[16];
    DbgVec4 verts[33];
    R2DbgWorkFull *dbg = R2_DBGWORK_FULL;
    float r;
    int i;
    int col;

    Ch_GetRootGlobalMatrix(item, mtx);
    rcbgScaleMatrix100((float *)mtx);
    r = Ch_GetThicknessBtl(item) * 10.0f;
    func_002EF0D0(verts, 0, sizeof(verts));
    {
        u32 *ap = angs.a;
        DbgVec4 *v = verts;
        for (i = 0; i < 4; i++, ap++, v++) {
            u32 a = *ap;
            v->x = eff_sin_t[(a >> 4) & 0xFFF] * r;
            v->z = -eff_sin_t[((a + 0x4000) >> 4) & 0xFFF] * r;
        }
    }
    VU0_COPY_VEC_VF31(&verts[4], &verts[0]);
    verts[2].x = verts[2].y = verts[2].z = verts[2].w = 0.0f;
    col = (dbg->arr874[dbg->w8B4] == item) ? 1 : 6;
    rcbgGuidePackPoints(pkt, verts, 5, g_RcbgDebugColors[col], mtx);
    {
        DbgVec4 *v;
        u32 ang2;
        for (i = 0, ang2 = 0x4000, v = verts; i < 33; i++, ang2 += 0x800, v++) {
            u32 a = i * 0x800;
            v->x = eff_sin_t[(a >> 4) & 0xFFF] * r;
            v->z = -eff_sin_t[(ang2 >> 4) & 0xFFF] * r;
        }
    }
    rcbgGuidePackPoints(pkt, verts, 33, g_RcbgDebugColors[col], mtx);
}

void rcbgGuideSkeleton(R2Pkt *pkt, void *item)
{
    float sp00[16];
    float sp40[16];
    u8 *s3 = (u8 *)R2_DBGWORK_FULL;
    int s5, s4;
    u8 *s6;
    int i;
    int col;

    if (*(s32 *)(s3 + 0x8C0) != 0) {
        s4 = *(s32 *)(s3 + 0x8C8);
        s5 = s4;
    } else {
        int n = *(s32 *)(s3 + 0x8BC);
        int last = n - 1;
        s5 = *(s32 *)(s3 + 0x8C4);
        s4 = s5 + 9;
        if (s4 >= n) {
            s4 = last;
        }
    }
    s6 = *(u8 **)(s3 + 0x8CC);
    for (i = 0; i < *(s32 *)(s3 + 0x8BC); i++) {
        float *v;
        Ch_ElemGetMatrix(item, i, sp40);
        rcbgScaleMatrix100((float *)sp40);
        rcCalcPersMatrix(sp00, sp40);
        v = (float *)((uptr)(i << 4) + (uptr)s6);
        VU0_STORE_UNIT_W(v);
        sceVu0ApplyMatrix(v, sp00, v);
        sceVu0DivVectorXYZ(v, v, v[3]);
    }
    for (i = 0; i < *(s32 *)(s3 + 0x8BC); i++) {
        int par = Ch_ElemGetParent(item, i);
        if (par != -1) {
            if ((i >= s5 && i <= s4) || (par >= s5 && par <= s4)) {
                col = 5;
            } else {
                col = 6;
            }
            rcPacketLine(pkt, g_RcbgDebugColors[col], ((float (*)[4])s6)[i][0], ((float (*)[4])s6)[i][1], ((float (*)[4])s6)[par][0], ((float (*)[4])s6)[par][1]);
        }
    }
    for (i = 0; i < *(s32 *)(s3 + 0x8BC); i++) {
        if (i >= s5 && i <= s4) {
            col = 1;
        } else {
            col = 6;
        }
        rcPacketRect(pkt, g_RcbgDebugColors[col], ((float (*)[4])s6)[i][0], ((float (*)[4])s6)[i][1], 4.0f, 14.0f / 3.0f);
    }
    if (*(s32 *)(s3 + 0x8C0) != 0) {
        Ch_ElemGetMatrix(item, *(s32 *)(s3 + 0x8C8), sp40);
        rcbgScaleMatrix100((float *)sp40);
        rcbgGuideAxisMarkerUnit(pkt, sp40);
    }
}

void rcbgDrawGuidePoints(R2Pkt *a0, void *a1)
{
    float sp00[16];
    float sp40[16];
    float sp80[4];
    u8 *s3 = (u8 *)R2_DBGWORK_FULL;
    int i;

    for (i = 0; i < *(s32 *)(s3 + 0x8D0); i++) {
        int col;
        Ch_OptposGetMatrix(a1, i, 0, sp40);
        rcbgScaleMatrix100((float *)sp40);
        rcCalcPersMatrix(sp00, sp40);
        VU0_STORE_UNIT_W(sp80);
        sceVu0ApplyMatrix(sp80, sp00, sp80);
        sceVu0DivVectorXYZ(sp80, sp80, sp80[3]);
        col = (i == *(s32 *)(s3 + 0x8D4)) ? 1 : 6;
        rcPacketRect(a0, g_RcbgDebugColors[col], sp80[0], sp80[1], 4.0f, 14.0f / 3.0f);
    }
    Ch_OptposGetMatrix(a1, *(s32 *)(s3 + 0x8D4), 0, sp40);
    rcbgScaleMatrix100((float *)sp40);
    rcbgGuideAxisMarkerUnit(a0, sp40);
}

void rcbgGuideAxisMarker(R2Pkt *a0, void *a1, int a2);
void rcbgGuideAxisMarkerUnit(R2Pkt *a0, void *a1)
{
    rcbgGuideAxisMarker(a0, a1, 1);
}

extern u8 g_RcbgGuideAxisColors[];
extern u8 g_RcbgGuideAxisPointsX[];
extern u8 g_RcbgGuideAxisPointsY[];
extern u8 g_RcbgGuideAxisPointsZ[];
void rcPacketCircle(R2Pkt *a0, float *a1, float x, float y, float z);

void rcbgGuideAxisMarker(R2Pkt *a0, void *a1, int a2)
{
    float v0[4];
    float v1[4];
    float s = (float)a2;
    u8 *w = (u8 *)R2_DBGWORK_FULL;
    float fmod;

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "qmtc2.ni %2, $vf30\n"
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(g_RcbgGuideAxisColors), "r"(v1), "r"(s)
                     : "memory");
    rcbgGuidePackPoints(a0, g_RcbgGuideAxisPointsX, 3, v1, a1);

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "qmtc2.ni %1, $vf30\n"
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     :
                     : "r"(g_RcbgGuideAxisColors + 0x10), "r"(s), "r"(v1)
                     : "memory");
    rcbgGuidePackPoints(a0, g_RcbgGuideAxisPointsY, 3, v1, a1);

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "qmtc2.ni %1, $vf30\n"
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     :
                     : "r"(g_RcbgGuideAxisColors + 0x30), "r"(s), "r"(v1)
                     : "memory");
    rcbgGuidePackPoints(a0, g_RcbgGuideAxisPointsZ, 3, v1, a1);

    rcCalcPersMatrix(a1, a1);
    VU0_STORE_UNIT_W(v0);
    sceVu0ApplyMatrix(v0, a1, v0);
    sceVu0DivVectorXYZ(v0, v0, v0[3]);

    fmod = (float)(*(s32 *)(w + 0x58) % 8);
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "qmtc2.ni %1, $vf30\n"
                     "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     :
                     : "r"(g_RcbgGuideAxisColors + 0x60), "r"(s), "r"(v1)
                     : "memory");
    rcPacketCircle(a0, v1, v0[0], v0[1], fmod);
}

void func_00191BF0(void *unused0, void *unused1)
{
}

u32 Yn_DepthToScreen(float z);
void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);
R2Qw *rcbgTrxPacketMake(W3Img *img, R2Qw *p);
void op_packet_add_ot_model(void *p, int qwc, int a, int b);
R2Qw *rcbgLayerPackQuad(R2Qw *q, float *rect, float *zp, float ang, float sx, float sy);
R2Qw *rcbgLayerPackGrid(R2Qw *q, float *rect, float *zp, float ang, float sx, float sy);

typedef struct DbgPsm13 {
    u32 v[13];
} DbgPsm13;

extern DbgPsm13 g_RcbgDebugPsmTable;

void rcbgDebugDrawLayerTex(int idx)
{
    W3Core *core;
    W3Pool *pool;
    u32 z;
    W3Voice *v;
    int tw;
    int th;
    int tbw;
    R2Pkt pkt;
    R2Qw *q;

    core = (g_pMainWork != 0) ? g_pMainWork->core : 0;
    z = Yn_DepthToScreen(0.1f);
    if (core == 0) {
        return;
    }
    pool = 0;
    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    }
    v = &pool->voices[idx];
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    rcbgTrxSetNo(v->sub90.img, 0);
    rcbgPalSetNo(&v->palette, 0);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = 7 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.hi = 0x3F;
    q++;
    q->d.lo = SCE_GS_SET_TEX0(0x3C00, tbw, 0x13, tw, th, 1, 0, 0x2E00, 0, 0, 0, 1);
    q->d.hi = 0x6;
    q++;
    q->d.lo = v->d38;
    q->d.hi = 0x42;
    q++;
    q->d.lo = v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = 0x1;
    q++;
    q->d.lo = SCE_GS_SET_CLAMP(2, 2, v->i24, v->i24 + v->i04 - 1, v->i28, v->i28 + v->i08 - 1);
    q->d.hi = 0x8;
    q++;
    q->d.lo = 0x60;
    q->d.hi = 0x14;
    q++;
    q->d.lo = 0x30000;
    q->d.hi = 0x47;
    q++;
    {
        int w = v->i04;
        int h = v->i08;

        q->d.lo = 0x408B400000000001ULL;
        q->d.hi = 0x5353;
        q++;
        q->w[0] = 0;
        q->w[1] = 0;
        q++;
        q->w[0] = 0x6FF8;
        q->w[1] = 0x7378;
        q->w[2] = z;
        q->w[3] = 0;
        q++;
        q->w[0] = w << 4;
        q->w[1] = h << 4;
        q++;
        q->w[0] = (w << 3) + 0x6FF8;
        q->w[1] = (h << 3) + 0x7378;
        q->w[2] = z;
        q->w[3] = 0;
        q++;
    }
    pkt.cur = q;
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
}

void RcuiDrawScreenRect(void *unused0, void *unused1)
{
    R2DbgWorkFull *dbg;
    DbgPsm13 psm;
    u32 z;
    R2Pkt pkt;
    u8 pad[0x10];
    R2Qw *q;
    int sw;
    int sh;
    int w;
    int h;
    int x0;
    int y0;

    dbg = R2_DBGWORK_FULL;
    psm = g_RcbgDebugPsmTable;
    z = Yn_DepthToScreen(0.1f);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = 5 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.hi = 0x3F;
    q++;
    q->d.lo = SCE_GS_SET_TEX0(
        dbg->wAF0,
        dbg->wAF4,
        psm.v[dbg->wAF8],
        dbg->wAFC,
        dbg->wB00,
        1, 0,
        dbg->wB04,
        0, 0, 0, 1);
    q->d.hi = 0x6;
    q++;
    q->d.lo = 0x44;
    q->d.hi = 0x42;
    q++;
    q->d.lo = 0x80808080;
    q->d.hi = 0x1;
    q++;
    q->d.lo = 0x30003;
    q->d.hi = 0x47;
    q++;
    sh = 0;
    sw = 0;
    switch (dbg->wB10) {
    case 0:
        sw = dbg->wB08 << 4;
        sh = dbg->wB0C << 4;
        break;
    case 1:
        sw = (dbg->wB08 << 4) + (dbg->wB08 << 3);
        sh = (dbg->wB0C << 4) + (dbg->wB0C << 3);
        break;
    case 2:
        sw = dbg->wB08 << 5;
        sh = dbg->wB0C << 5;
        break;
    }
    w = dbg->wB08;
    h = dbg->wB0C;
    {
        int uw;
        int uh;

        q->d.lo = 0x408B400000000001ULL;
        q->d.hi = 0x5353;
        q++;
        q->w[0] = 0;
        q->w[1] = 0;
        q++;
        x0 = 0x7FF8 - (sw >> 1);
        y0 = 0x7FF8 - (sh >> 1);
        q->w[0] = x0;
        q->w[1] = y0;
        q->w[2] = z;
        q->w[3] = 0;
        q++;
        {
            int uw = w << 4;
            register int uh __asm__("$5") = h << 4;
            int x1 = x0 + sw;
            int y1 = y0 + sh;

            q->w[0] = uw;
            q->w[1] = uh;
            __asm__("");
            {
                register R2Pkt *pktp __asm__("$4") = &pkt;
                __asm__("" :  : "r"(pktp));
                q++;
                q->w[0] = x1;
                q->w[1] = y1;
                q->w[2] = z;
                q->w[3] = 0;
                q++;
                pkt.cur = q;
                rcPacketDataCloseAdr(pktp);
            }
        }
    }
    rcPacketDataDraw(&pkt);
}

void rcbgDebugInitStub_Inner(void)
{
}

void rcbgDebugFiniStub_Inner(void)
{
}

void rcbgDebugDrawBeginStub(void) {
}

void func_001921C0(void) {
}

void func_001921C8(void) {
}

void func_001921D0(void) {
}

void func_001921D8(void) {
}

void rcbgSetUnitMatrix(float *m) {
    W3Core *core;
    W3Pool *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    rcMat4fSetScale(m, pool->fFC, pool->fFC, pool->fFC);
}

void MsCameraMatrix(float *dst, float *eye, float *at, float *up, float roll);

void rcbgSetViewMatrix(void *out, float *eye, float *tgt, void *up, float ang)
{
    W3Core *core;
    W3Pool *pool;
    float e[4];
    float t[4];
    float *tp;
    int s;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    s = *(int *)&pool->fFC; /* DEBT(CAST): the scale is moved as raw bits */
    VU0_SCALE_XYZ_VF31(e, eye, s);
    tp = t;
    VU0_SCALE_XYZ_VF31(tp, tgt, s);
    MsCameraMatrix(out, e, tp, up, ang);
}

float rcbgSetProjectionMatrixSub(void *out, int a1, float fov, float *out_f, float ox, float oy);
float rcbgSetProjectionMatrix(void *out, float fov) {
    return rcbgSetProjectionMatrixSub(out, 1, fov, 0, 0.0f, 0.0f);
}

void sceVu0ViewScreenMatrix(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);

float rcbgSetProjectionMatrixSub(void *out, int a1, float fov, float *out_f, float ox, float oy)
{
    MsScreen *scr = &ms_screen[0];
    int flag = 0;
    W3Core *core;
    W3Pool *pool;
    float t;
    float d;
    float dy;

    core = (g_pMainWork != 0) ? g_pMainWork->core : 0;
    if (core != 0) {
        if (g_pMainWork != 0) {
            V2_POOL(core, pool);
        } else {
            pool = 0;
        }
        if (pool != 0) {
            flag = pool->i104;
        }
    }
    t = func_002E8AB0(fov * 0.5f * (3.14159265f / 180.0f));
    d = 512.0f / ((scr->f1C + scr->f1C) * t);
    dy = d * (7.0f / 6.0f);
    if (flag != 0) {
        sceVu0ViewScreenMatrix(out, scr->f1C, d, dy, scr->f20 + ox, scr->f24 + oy, scr->f00, scr->f04, scr->f08 * 10.0f, scr->f0C * 65536.0f * 2.0f);
    } else {
        sceVu0ViewScreenMatrix(out, scr->f1C, d, dy, scr->f20 + ox, scr->f24 + oy, scr->f00, scr->f04, scr->f08, scr->f0C);
    }
    {
        float res = 256.0f / t;
        if (out_f != 0) {
            *out_f = res;
        }
    }
    return d;
}

u32 Yn_DepthToScreen(float z)
{
    W3Core *core;
    W3Pool *pool;
    float v[4];

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    if (pool != 0) {
        v[0] = 0;
        v[1] = 0;
        v[2] = z * pool->fFC;
        v[3] = 1.0f;
    } else {
        v[0] = 0;
        v[1] = 0;
        v[2] = z * 10.0f;
        v[3] = 1.0f;
    }
    sceVu0ApplyMatrix(v, g_ScreenMatrix, v);
    return (u32)(v[2] / v[3]);
}

int rcbgGetZ(float z)
{
    W3Core *core;
    W3Pool *pool;
    float v[4];
    int out[4];

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    if (pool != 0) {
        v[0] = 0;
        v[1] = 0;
        v[2] = z * pool->fFC;
        v[3] = 1.0f;
    } else {
        v[0] = 0;
        v[1] = 0;
        v[2] = z * 10.0f;
        v[3] = 1.0f;
    }
    sceVu0ApplyMatrix(v, g_ScreenMatrix, v);
    v[2] = v[2] / v[3];
    sceVu0FTOI4Vector(out, v);
    return out[2] / 0x3000;
}

void rcCalcPersMatrix(void *a, void *b) {
    sceVu0MulMatrix(a, D_003142A0, b);
    sceVu0MulMatrix(a, g_ScreenMatrix, a);
}

/* scale the xyz of one 16-byte matrix row by the x of $vf30 */
#define RCBG_SCALE_ROW(row, s) \
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"          \
                     "qmtc2.ni %1, $vf30\n"             \
                     "vmulx.xyz $vf31, $vf31, $vf30x\n" \
                     "sqc2     $vf31, 0(%0)"            \
                     :                                  \
                     : "r"(row), "r"(s)                 \
                     : "memory")

void rcbgScaleMatrix100(float *matrix)
{
    u32 scale = 0x42C80000; /* 100.0f */

    RCBG_SCALE_ROW(matrix, scale);
    RCBG_SCALE_ROW(matrix + 4, scale);
    RCBG_SCALE_ROW(matrix + 8, scale);
    __asm__ volatile("nop"); /* DEBT(ORDER): delay slot of jr $ra */
}

void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw) {
    if (tw != 0) {
        *tw = rcLog2(w);
    }
    if (th != 0) {
        *th = rcLog2(h);
    }
    if (tbw != 0) {
        *tbw = (w + 63) / 64;
        if (*tbw & 1) {
            *tbw = *tbw + 1;
        }
    }
}

void rcbgSetReg(u64 *regs) {
    int n;
    int i;
    R2Qw *q;
    R2Pkt pkt;

    /* regs: (data, address) pairs for A+D, ended by address -1 */
    n = 0;
    for (i = 1; regs[i] != -1; i += 2) {
        n++;
    }
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = n | (u64)1 << 60;
    q->d.hi = 0xE;
    q++;
    for (i = 0; i < n; i++) {
        q->d.lo = regs[i * 2];
        q->d.hi = regs[i * 2 + 1];
        q++;
    }
    pkt.cur = q;
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
}

void rcbgRestoreReg(void) {
    R2Pkt pkt;
    R2Qw *q;

    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q = rcbgRestoreRegPacket(q);
    pkt.cur = q;
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
}

R2Qw *rcbgRestoreRegPacket(R2Qw *p) {
    p->d.lo = 4 | (u64)1 << 60;
    p->d.hi = 0xE;
    p++;
    p->d.lo = g_GsEnvInitPacket.zbuf.ad.data;
    p->d.hi = g_GsEnvInitPacket.zbuf.ad.reg;
    p++;
    p->d.lo = g_GsEnvInitPacket.test.ad.data;
    p->d.hi = g_GsEnvInitPacket.test.ad.reg;
    p++;
    p->d.lo = g_GsEnvInitPacket.tex1.ad.data;
    p->d.hi = g_GsEnvInitPacket.tex1.ad.reg;
    p++;
    p->d.lo = g_GsEnvInitPacket.texa.ad.data;
    p->d.hi = g_GsEnvInitPacket.texa.ad.reg;
    return p + 1;
}

int func_001928C0(void) {
    return 0;
}

struct GuideSrc *rcbgIDLoad(void)
{
    char path[0x100];
    int fd;
    int size;
    struct GuideSrc *ptr;

    ptr = 0;
    func_002F0008(path, g_RcbgMapIdPathFmt, R2_DBGWORK_FULL->dir);
    fd = sceOpen(path, 1);
    if (fd >= 0) {
        size = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        ptr = Sg_MemGetTmp(size);
        sceRead(fd, ptr, size);
        sceClose(fd);
        Sg_MapSetPtr(ptr);
        Ch_EnMapID(Sg_GetPlayer(), 1);
    }
    return ptr;
}

void rcbgLayerInit(W3Voice *v)
{
    func_002EF0D0(v, 0, 0xC0);
    rcbgAnimeInit(&v->sub90);
    rcbgPalInit(&v->palette);
    v->i2C = v->i30 = 0x100;
    v->d38 = 0x44;
    v->rgba[0] = v->rgba[1] = v->rgba[2] = v->b43 = 0x80;
    v->f44 = v->f48 = 1.0f;
}

void rcbgLayerFini(W3Voice *v) {
    if (v->sub90.img != 0) {
        rcbgTrxDelete(&v->sub90.img->item);
        v->sub90.img = 0;
    }
    if (v->palette.img != 0) {
        rcbgTrxDelete(&v->palette.img->item);
        v->palette.img = 0;
    }
    rcbgLayerAnimeFini(&v->sub90);
    rcbgPalFini(&v->palette);
}

void rcbgLayerProc(W3Voice *v)
{
    R2Anim *anim = &v->sub90;
    R2AnimFrame *fr;

    fr = rcbgLayerAnimStep(anim);
    if (fr != 0) {
        rcbgTrxSetNo(anim->img, fr->cell);
        rcbgPalSetNo(&v->palette, fr->cell);
    }
    rcbgPalProc(&v->palette);
    rcbgLayerMoveProc(v);
}

void rcbgLayerMoveProc(W3Voice *v)
{
    float t;

    if (v->i74 != 0) {
        v->i78++;
        t = (float)v->i78 / v->i74;
        v->f44 = v->f54 + (v->f58 - v->f54) * t;
        v->f48 = v->f5C + (v->f60 - v->f5C) * t;
        if (v->i78 >= v->i74) {
            v->i74 = 0;
        }
    }
    if (v->i7C != 0) {
        v->i80++;
        t = (float)v->i80 / v->i7C;
        v->f4C = v->f64 + (v->f68 - v->f64) * t;
        v->f50 = v->f6C + (v->f70 - v->f6C) * t;
        if (v->i80 >= v->i7C) {
            v->i7C = 0;
        }
    }
}

u64 func_002EA358(float x);

void rcbgLayerDrawUpload(W3Voice *v, W3Pool *pool, float *rect);
void rcbgLayerDrawResident(W3Voice *v, W3Pool *pool, float *rect);

void rcbgLayerDraw(W3Voice *v, int mode)
{
    float rect[8];
    W3Pool *pool;
    s8 *off;

    if (g_pMainWork != 0 && g_pMainWork->core != 0) {
        register W3Core *p __asm__("$5") = g_pMainWork->core;
        pool = p->pool;
    } else {
        pool = 0;
    }
    off = (s8 *)rcbgAnimeGetCurrent((Q3Tab *)&v->sub90);
    rect[0] = (float)v->i0C - (float)pool->i5C * (float)v->i2C * (1.0f / 256.0f);
    rect[1] = (float)v->i10 - (float)pool->i60 * (float)v->i30 * (1.0f / 256.0f);
    rect[2] = (float)v->i04;
    rect[3] = (float)v->i08;
    rect[4] = (float)v->i24;
    rect[5] = (float)v->i28;
    rect[6] = (float)v->i04;
    rect[7] = (float)v->i08;
    if (off != 0) {
        rect[0] += (float)off[2];
        rect[1] += (float)off[3];
    }
    if (pool->i100 == 0) {
        rect[1] *= 2.0f;
        rect[3] *= 2.0f;
    }
    rect[0] += pool->fC0;
    rect[1] += pool->fC4 + (float)pool->i64 - 16.0f;
    if (v->f44 != 1.0f) {
        rect[6] /= v->f44;
        rect[4] = v->f4C - rect[6] * 0.5f;
    }
    if (v->f48 != 1.0f) {
        rect[7] /= v->f48;
        rect[5] = v->f50 - rect[7] * 0.5f;
    }
    if (mode == 0) {
        rcbgLayerDrawUpload(v, pool, rect);
    } else {
        if (v->sub90.n >= 2) {
            rcbgTrxDraw(&v->sub90.img->item);
        }
        rcbgTrxDraw(&v->palette.img->item);
        rcbgLayerDrawResident(v, pool, rect);
    }
}

void FlushCache(int a);

void rcbgLayerDrawUpload(W3Voice *v, W3Pool *pool, float *rect)
{
    int tw;
    int th;
    int tbw;
    u32 flags = *(u32 *)v;
    int b5;
    int b2;
    W3Img *img1;
    W3Img *img2;
    R2Qw *base;
    R2Qw *q;
    u64 tex0;
    u64 clamp;
    int minu;
    int minv;
    DmaChannel *ch;

    if ((flags & 3) != 0) {
        return;
    }
    b2 = (s32)flags >> 2;
    b5 = (s32)flags >> 5;
    img1 = v->sub90.img;
    img2 = v->palette.img;
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    b5 &= 1;
    img1->bitbltbuf = 0x13003C0000000000ULL | ((u64)tbw << 48);
    img2->bitbltbuf = 0x00012E0000000000ULL;
    tex0 = SCE_GS_SET_TEX0(0x3C00, tbw, 0x13, tw, th, 1, 0, 0x2E00, 0, 0, 0, 1);
    b2 &= 1;
    base = rcbgTrxPacketMake(img1, pool->pktCur);
    base = rcbgTrxPacketMake(img2, base);
    q = base + 1;
    minu = (int)rect[4];
    minv = (int)rect[5];
    q->d.lo = 6 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.hi = 0x3F;
    q++;
    q->d.lo = tex0;
    q->d.hi = 6;
    q++;
    if (minu < 0) {
        minu = 0;
    }
    if (minv < 0) {
        minv = 0;
    }
    q->d.lo = v->d38;
    q->d.hi = 0x42;
    q++;
    q->d.lo = (u64)v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = 1;
    q++;
    clamp = (u64)minu << 4;
    {
        float h = rect[7];
        clamp |= func_002EA358(rect[5] + h - 1.0f) << 34;
    }
    {
        float w = rect[6];
        u64 t = func_002EA358(rect[4] + w - 1.0f);
        u64 ten = 0xA;
        t = (t << 14) | ten;
        clamp |= t;
        clamp |= (u64)minv << 24;
    }
    {
        u64 r8 = 8;
        u64 b5s;
        q->d.lo = clamp;
        b5s = (u64)b5 << 32;
        q->d.hi = r8;
        q++;
        q->d.lo = 0x31000108ULL | b5s;
        q->d.hi = 0x4E;
        q++;
    }
    if (b2 == 0) {
        q = rcbgLayerPackQuad(q, rect, &v->f14, pool->fB4, pool->fB8, pool->fBC);
    } else {
        q = rcbgLayerPackGrid(q, rect, &v->f14, pool->fB4, pool->fB8, pool->fBC);
    }
    q->d.lo = 0x8000 | ((u64)1 << 60);
    q->d.hi = 0;
    q++;
    *(u_long128 *)base = 0;
    base->w[0] = (((u32)((u8 *)q - (u8 *)base) >> 4) - 1) | 0x70000000;
    ch = sceDmaGetChan(2);
    FlushCache(0);
    sceDmaSend(ch, pool->pktCur);
    sceDmaSync(ch, 0, 0);
    pool->pktCur = q;
}

void rcbgLayerDrawResident(W3Voice *v, W3Pool *pool, float *rect)
{
    int tw;
    int th;
    int tbw;
    u32 flags = *(u32 *)v;
    int b5;
    int b2;
    R2Qw *base;
    R2Qw *q;
    u64 tex0;
    u64 clamp;
    u32 qwc;

    if ((flags & 3) != 0) {
        return;
    }
    b2 = (s32)flags >> 2;
    b5 = (s32)flags >> 5;
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    b5 &= 1;
    tex0 = (u64)v->tbp0
        | ((u64)tbw << 14)
        | (0x1BULL << 20)
        | ((u64)tw << 26)
        | ((u64)th << 30)
        | (1ULL << 34)
        | ((u64)v->cbp << 37)
        | (1ULL << 61);
    base = pool->pktCur;
    q = base + 1;
    q->d.lo = 7 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.lo = tex0;
    q->d.hi = 6;
    q++;
    b2 &= 1;
    q->d.lo = v->d38;
    q->d.hi = 0x42;
    q++;
    q->d.lo = (u64)v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = 1;
    q++;
    clamp = func_002EA358(rect[4]) << 4;
    {
        float h = rect[3];
        clamp |= func_002EA358(rect[5] + h - 1.0f) << 34;
    }
    {
        float w = rect[2];
        u64 t = func_002EA358(rect[4] + w - 1.0f) << 14;
        u64 ten = 0xA;
        float v5;
        v5 = rect[5];
        __asm__("" :  : "f"(v5));
        t |= ten;
        clamp |= t;
        clamp |= func_002EA358(v5) << 24;
    }
    q->d.lo = clamp;
    q->d.hi = 8;
    q++;
    q->d.lo = 0x31000108ULL | ((u64)b5 << 32);
    q->d.hi = 0x4E;
    q++;
    q->d.lo = 0x60;
    q->d.hi = 0x14;
    q++;
    q->d.lo = 0x5000F;
    q->d.hi = 0x47;
    q++;
    if (b2 == 0) {
        q = rcbgLayerPackQuad(q, rect, &v->f14, pool->fB4, pool->fB8, pool->fBC);
    } else {
        q = rcbgLayerPackGrid(q, rect, &v->f14, pool->fB4, pool->fB8, pool->fBC);
    }
    q = rcbgRestoreRegPacket(q);
    q->d.lo = 0x8000 | ((u64)1 << 60);
    q->d.hi = 0;
    q++;
    *(u_long128 *)base = 0;
    qwc = (u32)((u8 *)q - (u8 *)base) >> 4;
    base->w[0] = qwc | 0x70000000;
    op_packet_add_ot_model(base, qwc, rcbgGetZ(v->f14), 0);
    pool->pktCur = q;
}

R2Qw *rcbgLayerPackQuad(R2Qw *q, float *rect, float *zp, float ang, float sx, float sy)
{
    float fv[4];
    int iv[4];
    float c;
    float s;
    float s_yx;
    float s_xy;
    float x0;
    float y0;
    float x1;
    float y1;
    float u0;
    float v0;
    float u1;
    float v1;
    u32 z;

    fv[2] = fv[3] = 0.0f;
    iv[3] = 0;
    iv[2] = 0;
    c = func_002E8648(ang);
    s = func_002E89C0(ang);
    {
        float r2 = sx / sy;
        float r1 = sy / sx;
        s_xy = s * r2;
        s_yx = s * r1;
    }
    x0 = rect[0] - 256.0f;
    y0 = rect[1] - 208.0f;
    x1 = x0 + rect[2];
    y1 = y0 + rect[3];
    u0 = rect[4];
    v0 = rect[5];
    u1 = u0 + rect[6];
    v1 = v0 + rect[7];
    z = Yn_DepthToScreen(*zp);
    q->d.lo = 0x80AA400000000001ULL;
    q->d.hi = 0x53535353ULL;
    q++;

    fv[0] = u0;
    fv[1] = v0;
    sceVu0FTOI4Vector(iv, fv);
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q++;
    fv[0] = x0 * c - y0 * s_xy;
    fv[1] = y0 * c + x0 * s_yx;
    sceVu0FTOI4Vector(iv, fv);
    iv[0] += 0x7FF8;
    iv[1] += 0x7FF8;
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q->w[2] = z;
    q->w[3] = 0;
    q++;

    fv[0] = u0;
    fv[1] = v1;
    sceVu0FTOI4Vector(iv, fv);
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q++;
    fv[0] = x0 * c - y1 * s_xy;
    fv[1] = y1 * c + x0 * s_yx;
    sceVu0FTOI4Vector(iv, fv);
    iv[0] += 0x7FF8;
    iv[1] += 0x7FF8;
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q->w[2] = z;
    q->w[3] = 0;
    q++;

    fv[0] = u1;
    fv[1] = v0;
    sceVu0FTOI4Vector(iv, fv);
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q++;
    fv[0] = x1 * c - y0 * s_xy;
    fv[1] = y0 * c + x1 * s_yx;
    sceVu0FTOI4Vector(iv, fv);
    iv[0] += 0x7FF8;
    iv[1] += 0x7FF8;
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q->w[2] = z;
    q->w[3] = 0;
    q++;

    fv[0] = u1;
    fv[1] = v1;
    sceVu0FTOI4Vector(iv, fv);
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q++;
    fv[0] = x1 * c - y1 * s_xy;
    fv[1] = y1 * c + x1 * s_yx;
    sceVu0FTOI4Vector(iv, fv);
    iv[0] += 0x7FF8;
    iv[1] += 0x7FF8;
    q->w[0] = iv[0];
    q->w[1] = iv[1];
    q->w[2] = z;
    q->w[3] = 0;
    q++;

    return q;
}

R2Qw *rcbgLayerPackGrid(R2Qw *q, float *rect, float *zp, float ang, float sx, float sy)
{
    float fv[4];
    int iv[4];
    float x0;
    float u0;
    float s_xy;
    float s_yx;
    float dx;
    float dy;
    float vt;
    float du;
    float dv;
    float dza;
    float dzb;
    float dzt;
    float dzu;
    float fnx;
    float zb1;
    float y0s;
    float y0c;
    float c;
    float s;
    float fny;
    float x;
    float y;
    float yt;
    float u;
    float v;
    float v0;
    float za;
    float zb;
    float za1;
    float zt;
    float zu;
    float xc;
    float xs;
    float xc0;
    float xs0;
    float y1c;
    float y1s;
    int nx;
    int ny;
    int i;
    int j;
    u32 z;

    fv[2] = fv[3] = 0.0f;
    iv[3] = 0;
    iv[2] = 0;
    c = func_002E8648(ang);
    s = func_002E89C0(ang);
    {
        float r2 = sx / sy;
        float r1 = sy / sx;
        s_xy = s * r2;
        s_yx = s * r1;
    }
    ny = rect[3] * 0.0625f;
    nx = rect[2] * 0.0625f;
    if (ny == 0) {
        ny = 1;
    }
    if (nx == 0) {
        nx = 1;
    }
    fny = ny;
    fnx = nx;
    x0 = rect[0] - 256.0f;
    y = rect[1] - 208.0f;
    u0 = rect[4];
    v0 = rect[5];
    dx = rect[2] / fnx;
    dy = rect[3] / fny;
    du = rect[6] / fnx;
    dv = rect[7] / fny;
    dza = (zp[2] - zp[0]) / fny;
    dzb = (zp[3] - zp[1]) / fny;
    {
        int n = ny * 2;
        q->d.lo = (u64)((nx + 1) * n) | ((u64)0x82A9 << 46);
        q->d.hi = 0x53;
    }
    q++;
    v = v0;
    za = zp[0];
    zb = zp[1];
    for (i = 0; i < ny; i++) {
        vt = v;
        v += dv;
        zt = za;
        za1 = za + dza;
        zb1 = zb + dzb;
        zu = za1;
        dzt = (zb - za) / fnx;
        dzu = (zb1 - za1) / fnx;
        x = x0;
        u = u0;
        yt = y;
        y += dy;
        y0s = yt * s_xy;
        y0c = yt * c;
        xc0 = x * c;
        xs0 = x * s_yx;

        z = Yn_DepthToScreen(zt);
        fv[0] = u;
        fv[1] = vt;
        sceVu0FTOI4Vector(iv, fv);
        q->w[0] = iv[0];
        q->w[1] = iv[1];
        q++;
        fv[0] = xc0 - y0s;
        fv[1] = y0c + xs0;
        y1s = y * s_xy;
        y1c = y * c;
        sceVu0FTOI4Vector(iv, fv);
        iv[0] += 0x7FF8;
        iv[1] += 0x7FF8;
        q->w[0] = iv[0];
        q->w[1] = iv[1];
        q->w[2] = z;
        q->w[3] = 0;
        q++;

        z = Yn_DepthToScreen(zu);
        fv[0] = u;
        fv[1] = v;
        sceVu0FTOI4Vector(iv, fv);
        q->w[0] = iv[0];
        q->w[1] = iv[1];
        q++;
        fv[0] = xc0 - y1s;
        fv[1] = y1c + xs0;
        sceVu0FTOI4Vector(iv, fv);
        iv[0] += 0x7FF8;
        iv[1] += 0x7FF8;
        q->w[0] = iv[0];
        q->w[1] = iv[1];
        q->w[2] = z;
        q->w[3] = 0;
        q++;

        for (j = 0; j < nx; j++) {
            zt += dzt;
            x += dx;
            u += du;
            zu += dzu;

            z = Yn_DepthToScreen(zt);
            xc = x * c;
            xs = x * s_yx;
            fv[0] = u;
            fv[1] = vt;
            sceVu0FTOI4Vector(iv, fv);
            q->w[0] = iv[0];
            q->w[1] = iv[1];
            q++;
            fv[0] = xc - yt * s_xy;
            fv[1] = yt * c + xs;
            sceVu0FTOI4Vector(iv, fv);
            iv[0] += 0x7FF8;
            iv[1] += 0x7FF8;
            q->w[0] = iv[0];
            q->w[1] = iv[1];
            q->w[2] = z;
            q->w[3] = 0;
            q++;

            z = Yn_DepthToScreen(zu);
            fv[0] = u;
            fv[1] = v;
            sceVu0FTOI4Vector(iv, fv);
            q->w[0] = iv[0];
            q->w[1] = iv[1];
            q++;
            fv[0] = xc - y1s;
            fv[1] = y1c + xs;
            sceVu0FTOI4Vector(iv, fv);
            iv[0] += 0x7FF8;
            iv[1] += 0x7FF8;
            q->w[0] = iv[0];
            q->w[1] = iv[1];
            q->w[2] = z;
            q->w[3] = 0;
            q++;
        }
        za = za1;
        zb = zb1;
    }
    return q;
}

