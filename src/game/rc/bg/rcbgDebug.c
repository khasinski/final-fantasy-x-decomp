/* tu_148 0x190f20-0x193c80: medium; rcbgDebug (config/tu_map.tsv) */
/* Despite its name, mostly the 2D layers of the map background. It steps the frame animation and the scaling of a
 * layer and draws it as a textured quad or grid, for rcbgScene.c. It also holds shared helpers: view and projection
 * matrices, depth values and packets that set or restore GS registers. The debug part, run by rcbgProc in debug mode,
 * shows character circles, skeletons and points, a layer's texture and GS memory. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/gs_image.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/rc_vu0.h"

enum {
    RCBG_ANIM_PAUSED = 1,
    RCBG_ANIM_BACKWARDS = 2,
    RCBG_ANIM_END_MASK = 0xF00,
    RCBG_ANIM_LOOP = 0,
    RCBG_ANIM_HOLD = 0x100,
    RCBG_ANIM_TICK = 256
};

/* The returned frame is the one visible at entry, even on a tick
 * that advances the current index. Frame time includes tick zero. */
R2AnimFrame *rcbgLayerAnimStep(R2Anim *a) {
    u32 flags = a->flags;
    R2AnimFrame *frame;

    if (a->n == 0) {
        return 0;
    }
    frame = &a->frames[a->cur];
    if (!(flags & RCBG_ANIM_PAUSED)) {
        a->frac += a->speed;
        if (a->frac >= RCBG_ANIM_TICK) {
            a->time += a->frac / RCBG_ANIM_TICK;
            a->frac = a->frac % RCBG_ANIM_TICK;
            while (frame->time < a->time) {
                a->time -= frame->time + 1;
                if (!(flags & RCBG_ANIM_BACKWARDS)) {
                    a->cur = a->cur + 1;
                    if (a->cur >= a->n) {
                        switch (flags & RCBG_ANIM_END_MASK) {
                        case RCBG_ANIM_LOOP:
                            a->cur = 0;
                            break;
                        case RCBG_ANIM_HOLD:
                            a->cur = a->n - 1;
                            break;
                        }
                    }
                } else {
                    a->cur = a->cur - 1;
                    if (a->cur < 0) {
                        switch (flags & RCBG_ANIM_END_MASK) {
                        case RCBG_ANIM_LOOP:
                            a->cur = a->n - 1;
                            break;
                        case RCBG_ANIM_HOLD:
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

R2AnimFrame *rcbgAnimeGetCurrent(R2Anim *a) {
    return &a->frames[a->cur];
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
    char path[0x100];
    RcdtChunk *chunk;
    RcdtChunk *previous;

    rcPrint(g_RcbgFpLoadStartMsg);
    sprintf(path, g_RcbgFpDataPathFmt, AtelGetNowEventJumpMapNo());
    previous = g_pMainWork->chunkFp;
    if (previous != 0) {
        rcdtChunkDelete(previous);
        g_pMainWork->chunkFp = 0;
    }
    chunk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(chunk, path) != 0) {
        rcPrint(g_RcbgDebugLoadPathFmt, path);
        rcbgDelObjects(RCBG_OBJ_FP_TEXTURE);
        rcbgDelObjects(0x20005);
        rcbgLoadBin((YnChunk *)chunk->ptr);
        g_pMainWork->chunkFp = chunk;
    } else if (chunk != 0) {
        rcdtChunkDelete(chunk);
    }
    rcPrint(g_RcbgFpLoadEndMsg);
}

typedef struct R2DbgWorkFull {
    u8 pad0[0x34];
    int drawCallback;
    int w38;
    int drawGuides;
    u8 pad40[8];
    int showLayerTexture;
    int showVram;
    u8 pad50[8];
    int markerPhase;
    u8 pad5C[0x174 - 0x5C];
    char dir[0x828 - 0x174];
    int characterCount;
    u8 pad82C[0x874 - 0x82C];
    Chr *characters[16];
    int selectedCharacter;
    int showOptPositions;
    int elementCount;          /* 0x8BC */
    int singleElement;
    int firstElement;
    int selectedElement;
    Vec4 *screenPoints;        /* one projected point per skeleton element */
    int optPosCount;
    int selectedOptPos;
    u8 pad8D8[0xAEC - 0x8D8];
    int layerIndex;
    int textureBase;
    int textureBufferWidth;
    int psmIndex;
    int log2Width;
    int log2Height;
    int clutBase;
    int width;
    int height;
    int zoom;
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
int func_2025BF0(int mapNo, char *mapName);
void func_20233D0(void);
void rcbgDrawGuidePackets(void *unused0, void *unused1);
void rcbgGuideMarker(R2Pkt *pkt, Chr *chr);
void rcbgGuideSkeleton(R2Pkt *pkt, Chr *chr);
void rcbgDrawGuidePoints(R2Pkt *pkt, Chr *chr);
void rcbgDebugDrawCallbackStub(void *unused0, void *unused1);
void rcbgDebugDrawLayerTex(int idx);
void RcuiDrawScreenRect(void *unused0, void *unused1);
void rcbgDebugDrawBeginStub(void);
void rcbgSetReg(u64 *regs);
void rcbgRestoreReg(void);

void rcReloadMapObjects(void)
{
    char path[0x100];
    char mapName[0x10];
    RcdtChunk *chunk;

    if (func_2025BF0(AtelGetNowEventJumpMapNo(), mapName) != 0) {
        sprintf(path, g_RcbgMapObjDataPathFmt, mapName[0], mapName[1], mapName[2], mapName[3], mapName);
        if (g_pMainWork->chunkGuide != 0) {
            rcPrint(g_RcbgDebugAssertFmt, g_RcbgAssertChunkGuideNull, g_RcbgDebugSrcFileName, 0x93);
        }
        rcPrint(g_RcbgGuideMapLoadStartMsg);
        chunk = rcdtChunkNew();
        if (rcdtChunkLoadFromFile(chunk, path) != 0) {
            rcPrint(g_RcbgDebugLoadPathFmt, path);
            rcbgLoadBin((YnChunk *)chunk->ptr);
            g_pMainWork->chunkGuide = chunk;
            rcbgGuideSetModelFromIdMap(g_pMainWork->guide, RCBG_PRE()->pool->items[0]);
        } else if (chunk != 0) {
            rcdtChunkDelete(chunk);
        }
        rcPrint(g_RcbgGuideMapLoadEndMsg);
    }
}

extern R2DbgWorkFull *g_RcbgDebugWork __asm__("0x02000088");

void rcbgDebugDraw(void)
{
    if (g_RcbgDebugWork == 0) {
        return;
    }
    rcbgDebugDrawBeginStub();
    if (g_RcbgDebugWork->drawGuides != 0) {
        op_func_before_ot_set(rcbgDrawGuidePackets, 0, 0, 1);
    }
    if (g_RcbgDebugWork->drawCallback != 0) {
        op_func_before_ot_set(rcbgDebugDrawCallbackStub, 0, 0, 1);
    }
    if (g_RcbgDebugWork->showLayerTexture != 0) {
        rcbgDebugDrawLayerTex(g_RcbgDebugWork->layerIndex);
    }
    if (g_RcbgDebugWork->showVram != 0) {
        op_func_before_ot_set(RcuiDrawScreenRect, 0, 0, 1);
    }
    if (g_RcbgDebugWork->wB14 != 0) {
        func_20233D0();
    }
}

void rcbgDrawGuidePackets(void *unused0, void *unused1)
{
    DbgRegs6 regs;
    R2Pkt pkt;
    R2DbgWorkFull *dbg;
    int i;
    Chr *item;

    dbg = g_RcbgDebugWork;
    regs = g_RcbgDrawGuideGsRegsInit;
    regs.r[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1);
    regs.r[2] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    rcbgSetReg(regs.r);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    for (i = 0; i < dbg->characterCount; i++) {
        item = dbg->characters[i];
        rcbgGuideMarker(&pkt, item);
        if (i == dbg->selectedCharacter) {
            if (dbg->showOptPositions == 0) {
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

extern float g_RcbgDebugColors[][4];
void rcbgScaleMatrix100(float *matrix);
void rcCalcPersMatrix(void *, void *);
void sceVu0DivVectorXYZ(void *, void *, float);
void rcPacketRect(void *, void *, float, float, float, float);
void rcPacketLine(void *, void *, float, float, float, float);
void rcbgGuidePackPoints(void *, void *, int, void *, void *);
void rcbgGuideAxisMarkerUnit(R2Pkt *pkt, void *matrix);

typedef struct DbgAng4 {
    u32 a[4];
} DbgAng4;
extern DbgAng4 g_RcbgGuideMarkerAngles;

enum {
    GUIDE_SELECTED = 1,
    GUIDE_LINK = 5,
    GUIDE_NORMAL = 6,
    GUIDE_PAGE_SIZE = 10,
    GUIDE_CIRCLE_SEGMENTS = 32,
    GUIDE_PHASE_PER_STEP = 0x10000 / GUIDE_CIRCLE_SEGMENTS
};

void rcbgGuideMarker(R2Pkt *pkt, Chr *item)
{
    DbgAng4 angs = g_RcbgGuideMarkerAngles;
    Matrix4 mtx;
    Vec4 verts[GUIDE_CIRCLE_SEGMENTS + 1];
    R2DbgWorkFull *dbg = g_RcbgDebugWork;
    float r;
    int i;
    int col;

    Ch_GetRootGlobalMatrix(item, mtx.flat);
    rcbgScaleMatrix100(mtx.flat);
    r = Ch_GetThicknessBtl(item) * 10.0f;
    memset(verts, 0, sizeof(verts));
    {
        u32 *ap = angs.a;
        Vec4 *v = verts;
        for (i = 0; i < 4; i++, ap++, v++) {
            u32 a = *ap;
            v->x = eff_sin_t[(a >> 4) & 0xFFF] * r;
            v->z = -eff_sin_t[((a + 0x4000) >> 4) & 0xFFF] * r;
        }
    }
    VU0_COPY_VEC_VF31(&verts[4], &verts[0]);
    verts[2].x = verts[2].y = verts[2].z = verts[2].w = 0.0f;
    col = (dbg->characters[dbg->selectedCharacter] == item) ? GUIDE_SELECTED : GUIDE_NORMAL;
    rcbgGuidePackPoints(pkt, verts, 5, g_RcbgDebugColors[col], &mtx);
    {
        Vec4 *v;
        u32 ang2;
        for (i = 0, ang2 = 0x4000, v = verts; i <= GUIDE_CIRCLE_SEGMENTS; i++, ang2 += GUIDE_PHASE_PER_STEP, v++) {
            u32 a = i * GUIDE_PHASE_PER_STEP;
            v->x = eff_sin_t[(a >> 4) & 0xFFF] * r;
            v->z = -eff_sin_t[(ang2 >> 4) & 0xFFF] * r;
        }
    }
    rcbgGuidePackPoints(pkt, verts, GUIDE_CIRCLE_SEGMENTS + 1, g_RcbgDebugColors[col], &mtx);
}

void rcbgGuideSkeleton(R2Pkt *pkt, Chr *chr)
{
    Matrix4 projected;
    Matrix4 world;
    R2DbgWorkFull *dbg = g_RcbgDebugWork;
    int first, last;
    Vec4 *points;
    int i;
    int col;

    if (dbg->singleElement != 0) {
        last = dbg->selectedElement;
        first = last;
    } else {
        int n = dbg->elementCount;
        int end = n - 1;
        first = dbg->firstElement;
        last = first + GUIDE_PAGE_SIZE - 1;
        if (last >= n) {
            last = end;
        }
    }
    points = dbg->screenPoints;
    for (i = 0; i < dbg->elementCount; i++) {
        Vec4 *v;
        Ch_ElemGetMatrix(chr, i, world.flat);
        rcbgScaleMatrix100(world.flat);
        rcCalcPersMatrix(&projected, &world);
        /* Integer addition keeps the scaled index first in the EE addu. */
        v = (Vec4 *)(i * sizeof(*points) + (uptr)points);
        VU0_STORE_UNIT_W(v);
        sceVu0ApplyMatrix(v, &projected, v);
        sceVu0DivVectorXYZ(v, v, v->w);
    }
    for (i = 0; i < dbg->elementCount; i++) {
        int par = Ch_ElemGetParent(chr, i);
        if (par != -1) {
            if ((i >= first && i <= last) || (par >= first && par <= last)) {
                col = GUIDE_LINK;
            } else {
                col = GUIDE_NORMAL;
            }
            rcPacketLine(pkt, g_RcbgDebugColors[col], points[i].x, points[i].y, points[par].x, points[par].y);
        }
    }
    for (i = 0; i < dbg->elementCount; i++) {
        if (i >= first && i <= last) {
            col = GUIDE_SELECTED;
        } else {
            col = GUIDE_NORMAL;
        }
        rcPacketRect(pkt, g_RcbgDebugColors[col], points[i].x, points[i].y, 4.0f, 14.0f / 3.0f);
    }
    if (dbg->singleElement != 0) {
        Ch_ElemGetMatrix(chr, dbg->selectedElement, world.flat);
        rcbgScaleMatrix100(world.flat);
        rcbgGuideAxisMarkerUnit(pkt, &world);
    }
}

void rcbgDrawGuidePoints(R2Pkt *pkt, Chr *chr)
{
    Matrix4 projected;
    Matrix4 world;
    Vec4 point;
    R2DbgWorkFull *dbg = g_RcbgDebugWork;
    int i;

    for (i = 0; i < dbg->optPosCount; i++) {
        int col;
        Ch_OptposGetMatrix(chr, i, 0, world.flat);
        rcbgScaleMatrix100(world.flat);
        rcCalcPersMatrix(&projected, &world);
        VU0_STORE_UNIT_W(&point);
        sceVu0ApplyMatrix(&point, &projected, &point);
        sceVu0DivVectorXYZ(&point, &point, point.w);
        col = (i == dbg->selectedOptPos) ? GUIDE_SELECTED : GUIDE_NORMAL;
        rcPacketRect(pkt, g_RcbgDebugColors[col], point.x, point.y, 4.0f, 14.0f / 3.0f);
    }
    Ch_OptposGetMatrix(chr, dbg->selectedOptPos, 0, world.flat);
    rcbgScaleMatrix100(world.flat);
    rcbgGuideAxisMarkerUnit(pkt, &world);
}

void rcbgGuideAxisMarker(R2Pkt *pkt, void *matrix, int brightness);
void rcbgGuideAxisMarkerUnit(R2Pkt *pkt, void *matrix)
{
    rcbgGuideAxisMarker(pkt, matrix, 1);
}

extern float g_RcbgGuideAxisColors[][4];
extern float g_RcbgGuideAxisPointsX[][4];
extern float g_RcbgGuideAxisPointsY[][4];
extern float g_RcbgGuideAxisPointsZ[][4];
void rcPacketCircle(R2Pkt *pkt, float *color, float x, float y, float radius);

void rcbgGuideAxisMarker(R2Pkt *pkt, void *matrix, int brightness)
{
    float origin[4];
    float color[4];
    float scale = (float)brightness;
    R2DbgWorkFull *dbg = g_RcbgDebugWork;
    float radius;

    RC_VEC4_SCALE(color, g_RcbgGuideAxisColors[0], scale);
    rcbgGuidePackPoints(pkt, g_RcbgGuideAxisPointsX, 3, color, matrix);

    RC_VEC4_SCALE(color, g_RcbgGuideAxisColors[1], scale);
    rcbgGuidePackPoints(pkt, g_RcbgGuideAxisPointsY, 3, color, matrix);

    RC_VEC4_SCALE(color, g_RcbgGuideAxisColors[3], scale);
    rcbgGuidePackPoints(pkt, g_RcbgGuideAxisPointsZ, 3, color, matrix);

    rcCalcPersMatrix(matrix, matrix);
    VU0_STORE_UNIT_W(origin);
    sceVu0ApplyMatrix(origin, matrix, origin);
    sceVu0DivVectorXYZ(origin, origin, origin[3]);

    radius = (float)(dbg->markerPhase % 8);
    RC_VEC4_SCALE(color, g_RcbgGuideAxisColors[6], scale);
    rcPacketCircle(pkt, color, origin[0], origin[1], radius);
}

void rcbgDebugDrawCallbackStub(void *unused0, void *unused1)
{
}

u32 Yn_DepthToScreen(float z);
void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);
R2Qw *rcbgTrxPacketMake(RcbgTrx *img, R2Qw *p);
void op_packet_add_ot_model(void *p, int qwc, int a, int b);
typedef struct RcbgLayerRect {
    float x, y, width, height;   /* screen pixels */
    float u, v, texWidth, texHeight;
} RcbgLayerRect;

enum {
    RCBG_IMAGE_BASE = 0x3C00,
    RCBG_CLUT_BASE = 0x2E00,
    RCBG_ZBUF_BASE = 0x108,
    RCBG_PREVIEW_PRIM = GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_UV,
    RCBG_LAYER_PRIM = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV,
    /* GS pixel centres, shifted by half a pixel in 12.4 coordinates. */
    RCBG_CENTER = (2048 << 4) - 8,
    RCBG_PREVIEW_LEFT = RCBG_CENTER - (256 << 4),
    RCBG_PREVIEW_TOP = RCBG_CENTER - (200 << 4)
};

#define RCBG_UV_XYZ_PAIR GIF_REGS4(GIF_REG_UV, GIF_REG_XYZ2, GIF_REG_UV, GIF_REG_XYZ2)

R2Qw *rcbgLayerPackQuad(R2Qw *q, RcbgLayerRect *rect, float *zp, float ang, float sx, float sy);
R2Qw *rcbgLayerPackGrid(R2Qw *q, RcbgLayerRect *rect, float *zp, float ang, float sx, float sy);

typedef struct DbgPsm13 {
    u32 v[13];
} DbgPsm13;

extern DbgPsm13 g_RcbgDebugPsmTable;

void rcbgDebugDrawLayerTex(int idx)
{
    RcbgPre *core;
    RcbgScene *pool;
    u32 z;
    RcbgLayer *v;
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
        pool = RCBG_SCENE();
    }
    v = &pool->layers[idx];
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    rcbgTrxSetNo(v->sub90.img, 0);
    rcbgPalSetNo(&v->palette, 0);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = SCE_GIF_SET_TAG(7, 0, 0, 0, 0, 1);
    q->d.hi = GIF_REG_AD;
    q++;
    q->d.hi = GS_REG_TEXFLUSH;
    q++;
    q->d.lo = SCE_GS_SET_TEX0(RCBG_IMAGE_BASE, tbw, SCE_GS_PSMT8, tw, th, 1, 0, RCBG_CLUT_BASE, SCE_GS_PSMCT32, 0, 0, 1);
    q->d.hi = GS_REG_TEX0_1;
    q++;
    q->d.lo = v->d38;
    q->d.hi = GS_REG_ALPHA_1;
    q++;
    q->d.lo = v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = GS_REG_RGBAQ;
    q++;
    q->d.lo = SCE_GS_SET_CLAMP(2, 2, v->i24, v->i24 + v->i04 - 1, v->i28, v->i28 + v->i08 - 1);
    q->d.hi = GS_REG_CLAMP_1;
    q++;
    q->d.lo = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    q->d.hi = GS_REG_TEX1_1;
    q++;
    q->d.lo = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    q->d.hi = GS_REG_TEST_1;
    q++;
    {
        int w = v->i04;
        int h = v->i08;

        q->d.lo = SCE_GIF_SET_TAG(1, 0, 1, RCBG_PREVIEW_PRIM, 0, 4);
        q->d.hi = RCBG_UV_XYZ_PAIR;
        q++;
        q->uv.u = 0;
        q->uv.v = 0;
        q++;
        q->xyz2.x = RCBG_PREVIEW_LEFT;
        q->xyz2.y = RCBG_PREVIEW_TOP;
        q->xyz2.z = z;
        q->xyz2.flags = 0;
        q++;
        q->uv.u = w << 4;
        q->uv.v = h << 4;
        q++;
        q->xyz2.x = (w << 3) + RCBG_PREVIEW_LEFT;
        q->xyz2.y = (h << 3) + RCBG_PREVIEW_TOP;
        q->xyz2.z = z;
        q->xyz2.flags = 0;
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
    u8 pad[0x10]; /* Without this unused quadword EE GCC makes a 144-byte frame instead of 160. */
    R2Qw *q;
    int sw;
    int sh;
    int w;
    int h;
    int x0;
    int y0;

    dbg = g_RcbgDebugWork;
    psm = g_RcbgDebugPsmTable;
    z = Yn_DepthToScreen(0.1f);
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = SCE_GIF_SET_TAG(5, 0, 0, 0, 0, 1);
    q->d.hi = GIF_REG_AD;
    q++;
    q->d.hi = GS_REG_TEXFLUSH;
    q++;
    q->d.lo = SCE_GS_SET_TEX0(
        dbg->textureBase,
        dbg->textureBufferWidth,
        psm.v[dbg->psmIndex],
        dbg->log2Width,
        dbg->log2Height,
        1, 0,
        dbg->clutBase,
        0, 0, 0, 1);
    q->d.hi = GS_REG_TEX0_1;
    q++;
    q->d.lo = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    q->d.hi = GS_REG_ALPHA_1;
    q++;
    q->d.lo = 0x80808080;
    q->d.hi = GS_REG_RGBAQ;
    q++;
    q->d.lo = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1);
    q->d.hi = GS_REG_TEST_1;
    q++;
    sh = 0;
    sw = 0;
    switch (dbg->zoom) {
    case 0:
        sw = dbg->width << 4;
        sh = dbg->height << 4;
        break;
    case 1:
        sw = (dbg->width << 4) + (dbg->width << 3);
        sh = (dbg->height << 4) + (dbg->height << 3);
        break;
    case 2:
        sw = dbg->width << 5;
        sh = dbg->height << 5;
        break;
    }
    w = dbg->width;
    h = dbg->height;
    {
        q->d.lo = SCE_GIF_SET_TAG(1, 0, 1, RCBG_PREVIEW_PRIM, 0, 4);
        q->d.hi = RCBG_UV_XYZ_PAIR;
        q++;
        q->uv.u = 0;
        q->uv.v = 0;
        q++;
        x0 = RCBG_CENTER - (sw >> 1);
        y0 = RCBG_CENTER - (sh >> 1);
        q->xyz2.x = x0;
        q->xyz2.y = y0;
        q->xyz2.z = z;
        q->xyz2.flags = 0;
        q++;
        {
            int uw = w << 4;
            register int uh __asm__("$5") = h << 4; /* EE pairs width in a0 and height in a1. */
            int x1 = x0 + sw;
            int y1 = y0 + sh;
            register R2Pkt *packet __asm__("$4");

            q->uv.u = uw;
            q->uv.v = uh;
            /* The call argument reuses the register holding U, after the
             * texture size stores and before stepping to the last vertex. */
            __asm__("");
            packet = &pkt;
            __asm__("" : : "r"(packet));
            q++;
            q->xyz2.x = x1;
            q->xyz2.y = y1;
            q->xyz2.z = z;
            q->xyz2.flags = 0;
            q++;
            pkt.cur = q;
            rcPacketDataCloseAdr(packet);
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
    RcbgScene *pool;

    pool = RCBG_SCENE();
    rcMat4fSetScale(m, pool->fFC, pool->fFC, pool->fFC);
}


void rcbgSetViewMatrix(void *out, float *eye, float *tgt, void *up, float ang)
{
    RcbgScene *pool;
    float e[4];
    float t[4];
    float *tp;
    int s;

    pool = RCBG_SCENE();
    __builtin_memcpy(&s, &pool->fFC, sizeof(s));
    VU0_SCALE_XYZ_VF31(e, eye, s);
    tp = t;
    VU0_SCALE_XYZ_VF31(tp, tgt, s);
    MsCameraMatrix(out, e, tp, up, ang);
}

float rcbgSetProjectionMatrixSub(void *out, int unused, float fov, float *focalLength, float ox, float oy);
float rcbgSetProjectionMatrix(void *out, float fov) {
    return rcbgSetProjectionMatrixSub(out, 1, fov, 0, 0.0f, 0.0f);
}

void sceVu0ViewScreenMatrix(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);

float rcbgSetProjectionMatrixSub(void *out, int unused, float fov, float *focalLength, float ox, float oy)
{
    MsScreen *scr = &ms_screen[0];
    int flag = 0;
    RcbgPre *core;
    RcbgScene *pool;
    float t;
    float d;
    float dy;

    core = (g_pMainWork != 0) ? g_pMainWork->core : 0;
    if (core != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            flag = pool->i104;
        }
    }
    t = tanf(fov * 0.5f * (3.14159265f / 180.0f));
    d = 512.0f / ((scr->f1C + scr->f1C) * t);
    dy = d * (7.0f / 6.0f);
    if (flag != 0) {
        sceVu0ViewScreenMatrix(out, scr->f1C, d, dy, scr->f20 + ox, scr->f24 + oy, scr->f00, scr->f04, scr->f08 * 10.0f, scr->f0C * 65536.0f * 2.0f);
    } else {
        sceVu0ViewScreenMatrix(out, scr->f1C, d, dy, scr->f20 + ox, scr->f24 + oy, scr->f00, scr->f04, scr->f08, scr->f0C);
    }
    {
        float res = 256.0f / t;
        if (focalLength != 0) {
            *focalLength = res;
        }
    }
    return d;
}

u32 Yn_DepthToScreen(float z)
{
    RcbgScene *pool;
    float v[4];

    pool = RCBG_SCENE();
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
    RcbgScene *pool;
    float v[4];
    int out[4];

    pool = RCBG_SCENE();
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

void rcCalcPersMatrix(void *out, void *world) {
    sceVu0MulMatrix(out, ms_camera_matrix, world);
    sceVu0MulMatrix(out, g_ScreenMatrix, out);
}

void rcbgScaleMatrix100(float *matrix)
{
    float scale = 100.0f;

    RC_VEC3_SCALE_INPLACE(matrix, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 4, scale);
    RC_VEC3_SCALE_INPLACE(matrix + 8, scale);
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
    q->d.lo = SCE_GIF_SET_TAG(n, 0, 0, 0, 0, 1);
    q->d.hi = GIF_REG_AD;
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
    p->d.lo = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1);
    p->d.hi = GIF_REG_AD;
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
    sprintf(path, g_RcbgMapIdPathFmt, g_RcbgDebugWork->dir);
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

void rcbgLayerInit(RcbgLayer *v)
{
    memset(v, 0, sizeof(*v));
    rcbgAnimeInit(&v->sub90);
    rcbgPalInit(&v->palette);
    v->i2C = v->i30 = 0x100;
    v->d38 = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    v->rgba[0] = v->rgba[1] = v->rgba[2] = v->b43 = 0x80;
    v->f44 = v->f48 = 1.0f;
}

void rcbgLayerFini(RcbgLayer *v) {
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

void rcbgLayerProc(RcbgLayer *v)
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

void rcbgLayerMoveProc(RcbgLayer *v)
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

u64 __fixunssfdi(float x);

void rcbgLayerDrawUpload(RcbgLayer *v, RcbgScene *pool, RcbgLayerRect *rect);
void rcbgLayerDrawResident(RcbgLayer *v, RcbgScene *pool, RcbgLayerRect *rect);

void rcbgLayerDraw(RcbgLayer *v, int mode)
{
    RcbgLayerRect rect;
    RcbgScene *pool;
    R2AnimFrame *off;

    pool = RCBG_PRE() != 0 ? RCBG_PRE()->pool : 0;
    off = rcbgAnimeGetCurrent(&v->sub90);
    rect.x = (float)v->i0C - (float)pool->i5C * (float)v->i2C * (1.0f / 256.0f);
    rect.y = (float)v->i10 - (float)pool->i60 * (float)v->i30 * (1.0f / 256.0f);
    rect.width = (float)v->i04;
    rect.height = (float)v->i08;
    rect.u = (float)v->i24;
    rect.v = (float)v->i28;
    rect.texWidth = (float)v->i04;
    rect.texHeight = (float)v->i08;
    if (off != 0) {
        rect.x += (float)off->x;
        rect.y += (float)off->y;
    }
    if (pool->i100 == 0) {
        rect.y *= 2.0f;
        rect.height *= 2.0f;
    }
    rect.x += pool->fC0;
    rect.y += pool->fC4 + (float)pool->i64 - 16.0f;
    if (v->f44 != 1.0f) {
        rect.texWidth /= v->f44;
        rect.u = v->f4C - rect.texWidth * 0.5f;
    }
    if (v->f48 != 1.0f) {
        rect.texHeight /= v->f48;
        rect.v = v->f50 - rect.texHeight * 0.5f;
    }
    if (mode == 0) {
        rcbgLayerDrawUpload(v, pool, &rect);
    } else {
        if (v->sub90.n >= 2) {
            rcbgTrxDraw(&v->sub90.img->item);
        }
        rcbgTrxDraw(&v->palette.img->item);
        rcbgLayerDrawResident(v, pool, &rect);
    }
}

void FlushCache(int a);

enum {
    RCBG_LAYER_SKIP_MASK = 3, /* bit 0 set by Yn_PreBgLayerDispOff */
    RCBG_LAYER_GRID_SHIFT = 2,
    RCBG_LAYER_ZMASK_SHIFT = 5
};

void rcbgLayerDrawUpload(RcbgLayer *v, RcbgScene *pool, RcbgLayerRect *rect)
{
    int tw;
    int th;
    int tbw;
    u32 flags = v->flags;
    int maskZ;
    int grid;
    RcbgTrx *image;
    RcbgTrx *palette;
    R2Qw *base;
    R2Qw *q;
    u64 tex0;
    u64 clamp;
    int minu;
    int minv;
    DmaChannel *ch;

    if ((flags & RCBG_LAYER_SKIP_MASK) != 0) {
        return;
    }
    grid = (s32)flags >> RCBG_LAYER_GRID_SHIFT;
    maskZ = (s32)flags >> RCBG_LAYER_ZMASK_SHIFT;
    image = v->sub90.img;
    palette = v->palette.img;
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    maskZ &= 1;
    image->bitbltbuf = GS_SET_BITBLTBUF(0, 0, 0, RCBG_IMAGE_BASE, tbw, SCE_GS_PSMT8);
    palette->bitbltbuf = GS_SET_BITBLTBUF(0, 0, 0, RCBG_CLUT_BASE, 1, SCE_GS_PSMCT32);
    tex0 = SCE_GS_SET_TEX0(RCBG_IMAGE_BASE, tbw, SCE_GS_PSMT8, tw, th, 1, 0, RCBG_CLUT_BASE, SCE_GS_PSMCT32, 0, 0, 1);
    grid &= 1;
    base = rcbgTrxPacketMake(image, pool->pktCur);
    base = rcbgTrxPacketMake(palette, base);
    q = base + 1;
    minu = (int)rect->u;
    minv = (int)rect->v;
    q->d.lo = SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1);
    q->d.hi = GIF_REG_AD;
    q++;
    q->d.hi = GS_REG_TEXFLUSH;
    q++;
    q->d.lo = tex0;
    q->d.hi = GS_REG_TEX0_1;
    q++;
    if (minu < 0) {
        minu = 0;
    }
    if (minv < 0) {
        minv = 0;
    }
    q->d.lo = v->d38;
    q->d.hi = GS_REG_ALPHA_1;
    q++;
    q->d.lo = (u64)v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = GS_REG_RGBAQ;
    q++;
    clamp = (u64)minu << 4;
    {
        float h = rect->texHeight;
        clamp |= __fixunssfdi(rect->v + h - 1.0f) << 34;
    }
    {
        float w = rect->texWidth;
        u64 t = __fixunssfdi(rect->u + w - 1.0f);
        u64 regionClamp = SCE_GS_SET_CLAMP(2, 2, 0, 0, 0, 0);
        t = (t << 14) | regionClamp;
        clamp |= t;
        clamp |= (u64)minv << 24;
    }
    {
        u64 clampReg = GS_REG_CLAMP_1;
        u64 writeMask;
        q->d.lo = clamp;
        writeMask = (u64)maskZ << 32;
        q->d.hi = clampReg;
        q++;
        q->d.lo = SCE_GS_SET_ZBUF(RCBG_ZBUF_BASE, SCE_GS_PSMZ24, 0) | writeMask;
        q->d.hi = GS_REG_ZBUF_1;
        q++;
    }
    if (!grid) {
        q = rcbgLayerPackQuad(q, rect, v->depth, pool->fB4, pool->fB8, pool->fBC);
    } else {
        q = rcbgLayerPackGrid(q, rect, v->depth, pool->fB4, pool->fB8, pool->fBC);
    }
    q->d.lo = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    q->d.hi = 0;
    q++;
    base->q = 0;
    base->w[0] = DMA_TAG_END(((u32)((u8 *)q - (u8 *)base) >> 4) - 1);
    ch = sceDmaGetChan(DMA_CHAN_GIF);
    FlushCache(0);
    sceDmaSend(ch, pool->pktCur);
    sceDmaSync(ch, 0, 0);
    pool->pktCur = q;
}

void rcbgLayerDrawResident(RcbgLayer *v, RcbgScene *pool, RcbgLayerRect *rect)
{
    int tw;
    int th;
    int tbw;
    u32 flags = v->flags;
    int maskZ;
    int grid;
    R2Qw *base;
    R2Qw *q;
    u64 tex0;
    u32 qwc;

    if ((flags & RCBG_LAYER_SKIP_MASK) != 0) {
        return;
    }
    grid = (s32)flags >> RCBG_LAYER_GRID_SHIFT;
    maskZ = (s32)flags >> RCBG_LAYER_ZMASK_SHIFT;
    rcCalcTex0Prm(v->i04, v->i08, &tw, &th, &tbw);
    maskZ &= 1;
    tex0 = SCE_GS_SET_TEX0(v->tbp0, tbw, SCE_GS_PSMT8H, tw, th, 1, 0, v->cbp, SCE_GS_PSMCT32, 0, 0, 1);
    base = pool->pktCur;
    q = base + 1;
    q->d.lo = SCE_GIF_SET_TAG(7, 0, 0, 0, 0, 1);
    q->d.hi = GIF_REG_AD;
    q++;
    q->d.lo = tex0;
    q->d.hi = GS_REG_TEX0_1;
    q++;
    grid &= 1;
    q->d.lo = v->d38;
    q->d.hi = GS_REG_ALPHA_1;
    q++;
    q->d.lo = (u64)v->rgba[0] | ((u64)v->rgba[1] << 8) | ((u64)v->rgba[2] << 16) | ((u64)v->b43 << 24);
    q->d.hi = GS_REG_RGBAQ;
    q++;
    q->d.lo = SCE_GS_SET_CLAMP(2, 2, rect->u, rect->u + rect->width - 1.0f, rect->v, rect->v + rect->height - 1.0f);
    q->d.hi = GS_REG_CLAMP_1;
    q++;
    q->d.lo = SCE_GS_SET_ZBUF(RCBG_ZBUF_BASE, SCE_GS_PSMZ24, maskZ);
    q->d.hi = GS_REG_ZBUF_1;
    q++;
    q->d.lo = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    q->d.hi = GS_REG_TEX1_1;
    q++;
    q->d.lo = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 2);
    q->d.hi = GS_REG_TEST_1;
    q++;
    if (!grid) {
        q = rcbgLayerPackQuad(q, rect, v->depth, pool->fB4, pool->fB8, pool->fBC);
    } else {
        q = rcbgLayerPackGrid(q, rect, v->depth, pool->fB4, pool->fB8, pool->fBC);
    }
    q = rcbgRestoreRegPacket(q);
    q->d.lo = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    q->d.hi = 0;
    q++;
    base->q = 0;
    qwc = (u32)((u8 *)q - (u8 *)base) >> 4;
    base->w[0] = DMA_TAG_END(qwc);
    op_packet_add_ot_model(base, qwc, rcbgGetZ(v->depth[0]), 0);
    pool->pktCur = q;
}

R2Qw *rcbgLayerPackQuad(R2Qw *q, RcbgLayerRect *rect, float *zp, float ang, float sx, float sy)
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
    c = cosf(ang);
    s = sinf(ang);
    {
        float r2 = sx / sy;
        float r1 = sy / sx;
        s_xy = s * r2;
        s_yx = s * r1;
    }
    x0 = rect->x - 256.0f;
    y0 = rect->y - 208.0f;
    x1 = x0 + rect->width;
    y1 = y0 + rect->height;
    u0 = rect->u;
    v0 = rect->v;
    u1 = u0 + rect->texWidth;
    v1 = v0 + rect->texHeight;
    z = Yn_DepthToScreen(*zp);
    q->d.lo = SCE_GIF_SET_TAG(1, 0, 1, RCBG_LAYER_PRIM, 0, 8);
    q->d.hi = RCBG_UV_XYZ_PAIR | (RCBG_UV_XYZ_PAIR << 16);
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

/* Each row is a triangle strip. Interpolate both edge depths vertically,
 * then step across the two scan lines while emitting alternating UV/XYZ2. */
R2Qw *rcbgLayerPackGrid(R2Qw *q, RcbgLayerRect *rect, float *zp, float ang, float sx, float sy)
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
    c = cosf(ang);
    s = sinf(ang);
    {
        float r2 = sx / sy;
        float r1 = sy / sx;
        s_xy = s * r2;
        s_yx = s * r1;
    }
    ny = rect->height * (1.0f / 16.0f);
    nx = rect->width * (1.0f / 16.0f);
    if (ny == 0) {
        ny = 1;
    }
    if (nx == 0) {
        nx = 1;
    }
    fny = ny;
    fnx = nx;
    x0 = rect->x - 256.0f;
    y = rect->y - 208.0f;
    u0 = rect->u;
    v0 = rect->v;
    dx = rect->width / fnx;
    dy = rect->height / fny;
    du = rect->texWidth / fnx;
    dv = rect->texHeight / fny;
    dza = (zp[2] - zp[0]) / fny;
    dzb = (zp[3] - zp[1]) / fny;
    {
        int n = ny * 2;
        q->d.lo = SCE_GIF_SET_TAG((nx + 1) * n, 0, 1, RCBG_LAYER_PRIM, 0, 2);
        q->d.hi = GIF_REGS2(GIF_REG_UV, GIF_REG_XYZ2);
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


#ifndef FFX_PARTIAL_EE
/* Guide marker and skeleton RGBA colors. g_RcbgGuideAxisColors starts
 * at the red row, used by rcbgGuideAxisMarker for X, Y, Z and the origin. */
float g_RcbgDebugColors[8][4] PAL_DATA("rcbg_debug_colors") = {
    {   0,   0,   0, 128 },
    { 192,   0,   0, 128 },
    {   0, 192,   0, 128 },
    { 192, 192,   0, 128 },
    {   0,   0, 192, 128 },
    { 192,   0, 192, 128 },
    {   0, 192, 192, 128 },
    { 192, 192, 192, 128 },
};

/* rcbgGuidePackPoints draws each axis through the origin. */
float g_RcbgGuideAxisPointsX[3][4] PAL_DATA("rcbg_axis_x") = {
    { -10, 0, 0, 1 }, { 0, 0, 0, 1 }, { 10, 0, 0, 1 },
};
float g_RcbgGuideAxisPointsY[3][4] PAL_DATA("rcbg_axis_y") = {
    { 0, -10, 0, 1 }, { 0, 0, 0, 1 }, { 0, 10, 0, 1 },
};
float g_RcbgGuideAxisPointsZ[3][4] PAL_DATA("rcbg_axis_z") = {
    { 0, 0, -10, 1 }, { 0, 0, 0, 1 }, { 0, 0, 10, 1 },
};
#endif
