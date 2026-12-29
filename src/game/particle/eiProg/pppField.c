/* tu_288 0x268680-0x26a9a8: medium; ~ppp (config/tu_map.tsv) */
/* Field particles (Fp): the particle effects of the current map. yiMap.c loads their table with the map and calls
 * the loop that runs and draws them through pppMain.c; effects without an id are skipped when out of view. The
 * rest is the interface by effect id or group for the field scripts: start, stop, hide, attach to a character bone or
 * map object, and save and restore the state around a battle. It also manages their point lights. */
#include "common.h"
#include "ffx/particle_step.h"
#include "ffx/oef2_range.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_prog_ext.h"

int pppViewOutCode(float x, float y)
{
    int r;

    if (x < -0.5f) {
        r = 1;
    } else if (x >= 0.5f) {
        r = 2;
    } else {
        r = 0;
    }
    if (y < -0.5f) {
        r |= 4;
    } else if (y >= 0.5f) {
        r |= 8;
    }
    return r;
}

s32 pppCheckViewCylinder(void *arg0, void *arg1, float arg2, float arg3, float arg4) {
    float sp[4];
    float z;
    float inv;
    float x, y;
    float x0, x1, y0, y1;
    s32 res;

    if (arg2 < 0.0f) {
        return 0;
    }
    sceVu0ApplyMatrix(sp, arg0, arg1);
    if (arg2 < sp[2]) {
        return 0xF;
    }
    z = sp[2] + arg3;
    sp[2] = z;
    if (z <= 0.0f) {
        return 0xF;
    }
    inv = 1.0f / z;
    x = sp[0] * inv;
    y = sp[1] * inv;
    x0 = x - arg3 * inv;
    x1 = x + arg3 * inv;
    y1 = y + arg4 * inv;
    y0 = y - arg4 * inv;
    res = pppViewOutCode(x0, y1);
    res &= pppViewOutCode(x1, y1);
    res &= pppViewOutCode(x0, y0);
    res &= pppViewOutCode(x1, y0);
    return res;
}

void pppSetFpTex(Oef2Hdr *h)
{
    int i;

    op_fp_effect_init();
    op_oef2_set2(h);
    for (i = 0; i < h->cnt[2]; i++) {
        op_oef2_texture_load(op_oef2_a_get(h, 2, i), 1);
    }
    for (i = 0; i < h->cnt[3]; i++) {
        op_oef2_clut_load(op_oef2_a_get(h, 3, i), 1);
    }
}

void pppSetFpTex2(char *src, int n)
{
    if (g_pppFpTexBuf == 0 && n > 0) {
        g_pppFpTexBuf = user_malloc(n, MEM_OWNER_YANA, g_pppFpTexAllocName, 0);
        memcpy(g_pppFpTexBuf, src, n);
        op_oef2_set2(g_pppFpTexBuf);
        op_oef2_tex_clut_cue_multi((Oef2Hdr *)g_pppFpTexBuf, 0, 10000, 0x40000000);
    }
}

extern void *g_pppFpPacketBuf;
extern HBlk *g_pppFpHeapBlock;
extern s32 g_pppFpPdtActiveFlag;
extern u8 g_pppFpHeapBuf[];
extern char g_pppFpHeapAllocName[];
extern char g_pppFpPacketAllocName[];
void pppFpInitHeapDisplay(HeapMgr *heap);
void sceVu0UnitMatrix(void *);

void pppSetFpPdt(FpPdtTbl *pdt)
{
    s32 i;

    g_pppFpDispFlag = 1;
    g_pppFpPdt = pdt;
    _pppInitData(&pdt->header, g_pppPropOps);
    pppInitEnv(&g_pppFpHeapMgr, &g_pppFpPdt->header, g_pppFpHeapBuf, 0x40000);

    if (g_pppFpHeapBlock == 0) {
        if (g_pppFpPdt->header.heapPages != 0) {
            s32 sz = g_pppFpPdt->header.heapPages << 13;
            g_pppFpHeapBlock = user_malloc(sz, MEM_OWNER_HASE, g_pppFpHeapAllocName, 0);
            pppCreateHeap(&g_pppFpHeapMgr.sub, g_pppFpHeapBlock, sz);
        }
    }

    g_pppFpHeapUsed = g_pppFpHeapMaxUse = 0;
    pppFpInitHeapDisplay(&g_pppFpHeapMgr);
    g_pppFpPdtActiveFlag = 0;

    for (i = 0; i < g_pppFpPdt->header.count; i++) {
        Slot80 *dst = &g_pppFpSlotTable[i];
        FpPdtEntry *src = &g_pppFpPdt->ents[i];
        ParticleAttachment *attachment = &g_pppFpAttachments[i];

        dst->list = 0;
        dst->classes = 0;
        /* The EE copies each aligned vector as one quadword. */
        *(u_long128 *)&dst->pose.position = *(u_long128 *)&src->pose.position;
        dst->bounds[0] = src->bounds[0];
        *(u_long128 *)&dst->pose.angles = *(u_long128 *)&src->pose.angles;
        dst->bounds[1] = src->bounds[1];
        *(u_long128 *)&dst->pose.scale = *(u_long128 *)&src->pose.scale;
        dst->status = src->initialStatus;
        dst->bounds[2] = src->bounds[2];
        attachment->flags = 0;
        attachment->target.raw = 0;
        attachment->boneIndex = 0;
        sceVu0UnitMatrix(attachment->mtx);
        if (src->kind == 2) {
            g_pppFpPdtActiveFlag = 1;
        }
    }

    if (g_pppFpPacketBuf == 0) {
        switch (g_pppFpPdt->header.bufTier) {
        case 0:
            g_pppFpPacketSize = 0xC0000;
            break;
        case 1:
            g_pppFpPacketSize = 0x100000;
            break;
        case 2:
            g_pppFpPacketSize = 0x140000;
            break;
        default:
            g_pppFpPacketSize = 0xC0000;
            break;
        }
        g_pppFpPacketBuf = user_malloc(g_pppFpPacketSize, MEM_OWNER_YANA, g_pppFpPacketAllocName, 0);
        g_pppFpPacketUsed = g_pppFpPacketPeak = 0;
    }
}

void pppFpInitHeapDisplay(HeapMgr *heap)
{
    op_heap_display_set(0x601);
    op_heap_display_set_heap((sptr)heap, 0x8603);
    g_pppFpHeapDisplayFlag = 1;
}

int pppFpGetHeapSize(void)
{
    int size = 0;

    if (g_pppFpHeapMgr.main.last != 0 && g_pppFpHeapMgr.main.first != 0) {
        size = (u8 *)g_pppFpHeapMgr.main.last - (u8 *)g_pppFpHeapMgr.main.first + 0x10;
    }
    if (g_pppFpHeapMgr.sub.last != 0 && g_pppFpHeapMgr.sub.first != 0) {
        size += 0x10 + ((u8 *)g_pppFpHeapMgr.sub.last - (u8 *)g_pppFpHeapMgr.sub.first);
    }
    return size;
}

int pppFpGetHeapUsed(void)
{
    return g_pppFpHeapUsed;
}

int pppFpGetHeapMaxUseSize(void)
{
    return g_pppFpHeapMaxUse;
}

int pppFpGetPacketSize(void)
{
    return g_pppFpPacketSize;
}

int pppFpGetPacketUsed(void)
{
    return g_pppFpPacketUsed;
}

int pppFpGetPacketPeak(void)
{
    return g_pppFpPacketPeak;
}

extern char g_pppFpWoodMatrixRow1[];
extern void sceVu0OuterProduct(void *d, void *a, void *b);

void pppFpSetWoodMatrix(void) {
    float b[4];
    float a[4];
    float c[4];
    float *base = (float *)g_pppCameraMatrix;
    u_long128 *o;
    u_long128 *q;

    a[3] = 0;
    a[0] = base[4];
    a[1] = base[5];
    a[2] = base[6];
    sceVu0Normalize(a, a);
    o = (u_long128 *)g_pppFpWoodMatrixRow1;
    *o = *(u_long128 *)a;
    b[0] = a[1];
    b[1] = -a[0];
    b[2] = 0;
    b[3] = 0;
    sceVu0Normalize(b, b);
    q = o - 1;
    q[0] = *(u_long128 *)b;
    sceVu0OuterProduct(c, b, a);
    sceVu0Normalize(c, c);
    q[3] = *(u_long128 *)(g_pppCameraMatrix + 0x30);
    q[2] = *(u_long128 *)c;
}

static inline void scaleBasis(Vec4 *v, float scale)
{
    VU0_SCALE_XYZ_BITS_INPLACE(v, scale);
}

void pppFpSetRotMatrix(Slot80 *slot, int order) {
    ParticleModelMatrix *m;

    switch (order & 0xFF) {
    case 0:
        pppGetRotMatrixXYZ(g_pppWorldMatrix, slot->pose.angles);
        break;
    case 1:
        pppGetRotMatrixXZY(g_pppWorldMatrix, slot->pose.angles);
        break;
    case 2:
        pppGetRotMatrixYXZ(g_pppWorldMatrix, slot->pose.angles);
        break;
    case 3:
        pppGetRotMatrixYZX(g_pppWorldMatrix, slot->pose.angles);
        break;
    case 4:
        pppGetRotMatrixZXY(g_pppWorldMatrix, slot->pose.angles);
        break;
    case 5:
        pppGetRotMatrixZYX(g_pppWorldMatrix, slot->pose.angles);
        break;
    default:
        pppGetRotMatrixXYZ(g_pppWorldMatrix, slot->pose.angles);
        break;
    }
    m = g_pppWorldMatrix;
    scaleBasis(&m->basis[0], slot->pose.scale[0]);
    scaleBasis(&m->basis[1], slot->pose.scale[1]);
    scaleBasis(&m->basis[2], slot->pose.scale[2]);
    m->x = slot->pose.position.x;
    m->y = slot->pose.position.y;
    m->z = slot->pose.position.z;
}

void pppFpSetDrawMatrix(s32 arg0) {
    s32 temp_4;

    temp_4 = arg0 & 0xFF;
    switch (temp_4) {                               /* irregular */
    case 0:
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        return;
    case 1:
        sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppWorldMatrix);
        sceVu0ApplyMatrix(&g_pppWorldViewMatrix[3], g_pppCameraMatrix, &g_pppWorldMatrix[0].x);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        return;
    case 2:
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppFpWoodMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        return;
    default:
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        return;
    }
}
extern char g_pppFpInfCamPosFmt[];
extern char g_pppFpInfPlyPosFmt[];
extern char g_pppFpInfDistFmt[];
void sceVu0CopyVector(void *, void *);
void op_num_xy_set(s32, s32);
void op_num(const char *fmt, ...);
struct Blk64;
int yiGetMatrixGroup(int id, struct Blk64 *out);
int yiGetMatrixDObj(u32 i, Blk64 *out);

void pppFpLoopMatrix(Slot80 *s80, ParticleAttachment *attachment, FpPdtEntry *ent)
{
    float m[4][4];
    float tmp[4];

    pppFpSetRotMatrix(s80, ent->rotationOrder);
    if (attachment->flags & FP_ATTACH_MASK) {
        ParticleModelMatrix *g = g_pppWorldMatrix;
        g->x = g->y = g->z = 0.0f;
        sceVu0UnitMatrix(m);
        if (attachment->target.raw != 0) {
            if (attachment->flags & FP_ATTACH_CHARACTER) {
                s32 k;
                float *p1;
                float *p2;
                Ch_ElemGetMatrix(attachment->target.character, attachment->boneIndex, m);
                k = 0x447A0000;
                VU0_SCALE_XYZ_BITS_INPLACE(m, k);
                p1 = m[1];
                VU0_SCALE_XYZ_BITS_INPLACE(p1, k);
                p2 = m[2];
                VU0_SCALE_XYZ_BITS_INPLACE(p2, k);
            } else if (attachment->flags & FP_ATTACH_MAP) {
                yiGetMatrixGroup(attachment->target.objectId, (struct Blk64 *)m);
            } else if (attachment->flags & FP_ATTACH_DISPLAY) {
                yiGetMatrixDObj(attachment->target.objectId, (Blk64 *)m);
            }
        }
        if (attachment->flags & FP_NORMALIZE_BASIS) {
            sceVu0Normalize(m[0], m[0]);
            sceVu0Normalize(m[1], m[1]);
            sceVu0Normalize(m[2], m[2]);
        }
        if (attachment->flags & FP_EXTRACT_SCALE) {
            Vec4 *gm = g_pppWorldMatrix->basis;
            float v;

            sceVu0CopyMatrix(gm, attachment->mtx);
            EE_PROTO(s32 (*)(void *, void *, void *), sceVu0MulMatrix)(gm, m, gm);
            VU0_LENGTH_XYZ_TO_V0(tmp, &gm[0]);
            v = tmp[0];
            s80->pose.scale[0] = v;
            VU0_LENGTH_XYZ_TO_V0(tmp, &gm[1]);
            s80->pose.scale[1] = v;
            VU0_LENGTH_XYZ_TO_V0(tmp, &gm[2]);
            s80->pose.scale[2] = v;
        } else {
            u8 *gm = (u8 *)g_pppWorldMatrix;
            sceVu0MulMatrix(gm, attachment->mtx, gm);
            sceVu0MulMatrix(gm, m, gm);
        }
    } else if (attachment->flags & FP_USE_MATRIX) {
        sceVu0CopyMatrix(g_pppWorldMatrix, attachment->mtx);
    } else {
        pppFpSetRotMatrix(s80, ent->rotationOrder);
    }
    pppFpSetDrawMatrix(ent->kind);
}

void pppFpInfPrint(void)
{
    Vec4 cam_pos;
    Vec4 ply_pos;
    Vec4 diff;
    float inv_m[4][4];
    char buf[0x100];
    Vec4 len_vec;
    Chr *ply;
    float dist;

    sceVu0InversMatrix(inv_m, g_pppCameraMatrix);
    sceVu0CopyVector(&cam_pos, inv_m[3]);
    cam_pos.w = 0;
    ply = Sg_GetPlayer();
    if (ply != 0) {
        Ch_GetPos(ply, &ply_pos.x, &ply_pos.y, &ply_pos.z);
        ply_pos.w = 0;
    } else {
        ply_pos.x = ply_pos.y = ply_pos.z = ply_pos.w = 0.0f;
    }
    EE_PROTO(s32 (*)(void *, void *, void *), sceVu0SubVector)(&diff, &ply_pos, &cam_pos);
    {
        Vec4 *out = &len_vec;
        vu0_length_xyz_to(out, &diff);
    }
    dist = len_vec.x;
    op_num_xy_set(2, 2);
    sprintf(buf, g_pppFpInfCamPosFmt, (s32)cam_pos.x, (s32)cam_pos.y, (s32)cam_pos.z);
    op_num(buf);
    sprintf(buf, g_pppFpInfPlyPosFmt, (s32)ply_pos.x, (s32)ply_pos.y, (s32)ply_pos.z);
    op_num(buf);
    sprintf(buf, g_pppFpInfDistFmt, (s32)dist);
    op_num(buf);
}

extern char g_pppFpLoopPacketErrFmt[];
void MsCopyScreenMatrix(void *);
void MsCopyCameraMatrix(void *);
void pppFpPointLightInit(void);
void yiGetColorScale(void *);
void sceVu0ScaleVector(void *, void *, float);
s32 _pppRunPartFp(void *, s32);
void pppFpPointLightProc(void);

void pppFpLoop(void)
{
    float col[4];
    s32 i;
    s32 dbg;
    s32 used;
    s32 tot;
    s32 sz;

    if (g_pppFpDispFlag == 0) {
        return;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    EE_PROTO(s32 (*)(void *), MsCopyCameraMatrix)(g_pppCameraMatrix); /* an int result is reserved here; overlays declare it void */
    if (g_pppFpPdtActiveFlag != 0) {
        pppFpSetWoodMatrix();
    }
    g_pppPacketPtr = g_pppFpPacketBuf;
    g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
    pppFpPointLightInit();
    for (i = 0; i < g_pppFpPdt->header.count; i++) {
        ParticleAttachment *attachment = &g_pppFpAttachments[i];
        Slot80 *s80 = &g_pppFpSlotTable[i];
        FpPdtEntry *ent;

        if (attachment->flags & FP_HIDDEN) {
            continue;
        }
        if (s80->status == PPP_SLOT_IDLE) {
            continue;
        }
        ent = &g_pppFpPdt->ents[i];
        if (ent->effectId == 0) {
            if (pppCheckViewCylinder(g_pppCameraMatrix, &s80->pose.position, s80->bounds[0], s80->bounds[1], s80->bounds[2]) != 0) {
                continue;
            }
        }
        if (s80->status < 0) {
        run_part:
            pppFpLoopMatrix(s80, attachment, ent);
            yiGetColorScale(col);
            if (col[0] > 1.0f) {
                col[0] = 1.0f;
            }
            if (col[1] > 1.0f) {
                col[1] = 1.0f;
            }
            if (col[2] > 1.0f) {
                col[2] = 1.0f;
            }
            if (col[3] > 1.0f) {
                col[3] = 1.0f;
            }
            sceVu0ScaleVector(col, col, 4096.0f);
            s80->scale[0] = (s16)col[0];
            s80->scale[1] = (s16)col[1];
            s80->scale[2] = (s16)col[2];
            s80->scale[3] = (s16)col[3];
            g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
            if (_pppRunPartFp(s80, PARTICLE_STEP_CALLBACKS) != 0) {
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                _pppAllFreePObject(s80);
                s80->status = PPP_SLOT_IDLE;
            }
        } else {
            s32 t = s80->status - 1;
            s80->status = t;
            if (t < 0) {
                s32 stopAfterStart = (s80->stopMode == PPP_STOP_AFTER_START);
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                _pppAllFreePObject(s80);
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                ent = &g_pppFpPdt->ents[i];
                _pppStartPart(s80, 0x1000, DISC_PTR(PppPdt, DISC_PTR(DISC_WORD(PppPdt), g_pppFpPdt->header.parts)[ent->partIndex]), 1);
                if (stopAfterStart) {
                    s80->stopMode = PPP_STOP_REQUESTED;
                }
                goto run_part; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
    }
    pppFpPointLightProc();
    dbg = FFXIsDebug();
    used = (sptr)g_pppPacketPtr - (sptr)g_pppFpPacketBuf;
    if (dbg != 0 && used > g_pppFpPacketSize) {
        printf(g_pppFpLoopPacketErrFmt, used / 1024);
        BREAK();
    }
    g_pppFpPacketUsed = used;
    if (used > g_pppFpPacketPeak) {
        g_pppFpPacketPeak = used;
    }
    g_pppPacketPtr = 0;
    tot = g_pppFpHeapMgr.main.used + g_pppFpHeapMgr.sub.used;
    sz = pppFpGetHeapSize();
    g_pppFpHeapUsed = tot;
    if (tot > g_pppFpHeapMaxUse) {
        g_pppFpHeapMaxUse = tot;
    }
    if (dbg != 0) {
        op_heap_display_set_par(used, g_pppFpPacketSize, 0x601);
        op_heap_display_set_par(tot, sz, 0x603);
    }
}


void pppFpFree(void) {
    s32 i;

    op_fp_effect_free();
    if (g_pppFpPdt != 0) {
        g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
        for (i = 0; i < g_pppFpPdt->header.count; i++) {
            g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
            _pppAllFreePObject(&g_pppFpSlotTable[i]);
        }
        g_pppFpPdt = 0;
    }
    if (g_pppFpHeapBlock != 0) {
        user_free(g_pppFpHeapBlock, MEM_OWNER_HASE);
        g_pppFpHeapBlock = 0;
    }
    if (g_pppFpPacketBuf != 0) {
        user_free(g_pppFpPacketBuf, MEM_OWNER_YANA);
        g_pppFpPacketBuf = 0;
    }
    pppFpPointLightDispose();
}

void pppFpIDon(int arg)
{
    u16 id = arg;
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->effectId == id) {
                s->status = 0;
                s->stopMode = PPP_STOP_NONE;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDoff(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->effectId == id) {
                s->stopMode = PPP_STOP_REQUESTED;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDfree(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
        while (--n != -1) {
            if (e->effectId == id) {
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                _pppAllFreePObject(s);
                s->status = PPP_SLOT_IDLE;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDdispOn(int arg)
{
    u16 id = arg;
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpAttachments;
        while (--n != -1) {
            if (e->effectId == id) {
                s->flags &= ~FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDdispOff(int arg)
{
    u16 id = arg;
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpAttachments;
        while (--n != -1) {
            if (e->effectId == id) {
                s->flags |= FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDonThenStop(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->effectId == id) {
                s->status = 0;
                s->stopMode = PPP_STOP_AFTER_START;
            }
            e++;
            s++;
        }
    }
}

void pppFpSetDisp(int a0)
{
    g_pppFpDispFlag = a0;
}

int pppGetMngStatus(Slot80 *s)
{
    int r;

    if (s->status == PPP_SLOT_IDLE) {
        r = FP_STATE_INACTIVE;
    } else {
        if (s->stopMode != PPP_STOP_NONE) {
            r = FP_STATE_STOPPING;
        } else {
            r = FP_STATE_ACTIVE;
        }
    }
    return r;
}

int Fp_IdState(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->effectId == id) {
                return pppGetMngStatus(s);
            }
            e++;
            s++;
        }
    }
    return FP_STATE_MISSING;
}

void pppFpGetMngPtr(int id, Slot80 **ps, ParticleAttachment **pe)
{
    FpPdtTbl *info;
    FpPdtEntry *e;
    Slot80 *s;
    ParticleAttachment *t;
    int n;

    if (ps != 0) {
        *ps = 0;
    }
    if (pe != 0) {
        *pe = 0;
    }
    info = g_pppFpPdt;
    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        t = g_pppFpAttachments;
        while (--n != -1) {
            if (e->effectId == id) {
                if (ps != 0) {
                    *ps = s;
                }
                if (pe != 0) {
                    *pe = t;
                }
                return;
            }
            e++;
            s++;
            t++;
        }
    }
}

static inline ParticleAttachment *getParticleAttachment(int id)
{
    ParticleAttachment *attachment;

    pppFpGetMngPtr(id, 0, &attachment);
    return attachment;
}

void pppFpSetStickChr(int id, Chr *character, int boneIndex)
{
    ParticleAttachment *attachment;

    if (Ch_CheckHandle(character) == -1) {
        return;
    }
    attachment = getParticleAttachment(id);
    if (attachment != 0) {
        attachment->boneIndex = boneIndex;
        attachment->target.character = character;
        attachment->flags |= FP_ATTACH_CHARACTER;
    }
}

void pppFpSetStickMap(int id, int objectId)
{
    ParticleAttachment *attachment = getParticleAttachment(id);

    if (attachment != 0) {
        attachment->flags |= FP_ATTACH_MAP;
        attachment->target.objectId = objectId;
        attachment->boneIndex = 0;
    }
}

void pppFpSetStickMapDObj(int id, int objectId)
{
    ParticleAttachment *attachment = getParticleAttachment(id);

    if (attachment != 0) {
        attachment->flags |= FP_ATTACH_DISPLAY;
        attachment->target.objectId = objectId;
        attachment->boneIndex = 0;
    }
}

void pppFpResetStick(int id)
{
    ParticleAttachment *attachment = getParticleAttachment(id);

    if (attachment != 0) {
        attachment->target.raw = 0;
        attachment->boneIndex = 0;
        attachment->flags &= ~FP_ATTACH_MASK;
    }
}

void pppFpSetStickPos(int id, float *position) {
    ParticleAttachment *attachment;

    pppFpGetMngPtr(id, 0, &attachment);
    if (attachment != 0) {
        sceVu0UnitMatrix(attachment->mtx);
        attachment->mtx[3][0] = position[0];
        attachment->mtx[3][1] = position[1];
        attachment->mtx[3][2] = position[2];
    }
}

void pppFpIDonAll(void)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        while (--n != -1) {
            if (e->effectId != 0) {
                pppFpIDon(e->effectId);
            }
            e++;
        }
    }
}

void pppFpFreeAll(void)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
        while (--n != -1) {
            if (e->effectId != 0) {
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                _pppAllFreePObject(s);
                s->status = PPP_SLOT_IDLE;
            }
            e++;
            s++;
        }
    }
}

void pppFpSaveStat(FieldParticleSnapshot *snapshot)
{
    u8 *out;
    FpPdtEntry *entry;
    ParticleAttachment *attachment;
    int n;
    int bit;

    if (snapshot != 0 && g_pppFpPdt != 0) {
        out = snapshot->packed;
        attachment = g_pppFpAttachments;
        entry = g_pppFpPdt->ents;
        bit = 0;
        n = g_pppFpPdt->header.count;
        *out = 0;
        while (--n != -1) {
            if (entry->effectId != 0) {
                if (Fp_IdState(entry->effectId) == FP_STATE_ACTIVE) {
                    *out |= 1 << (bit + FP_SAVE_ACTIVE_BIT);
                }
                if (attachment->flags & FP_HIDDEN) {
                    *out |= 1 << (bit + FP_SAVE_HIDDEN_BIT);
                }
                bit += FP_SAVE_BITS_PER_EFFECT;
                if (bit >= 8) {
                    out++;
                    bit = 0;
                    *out = 0;
                }
            }
            entry++;
            attachment++;
        }
    }
}

void pppFpLoadStat(const FieldParticleSnapshot *snapshot)
{
    const u8 *in;
    FpPdtEntry *entry;
    ParticleAttachment *attachment;
    int n;
    int bit;

    if (snapshot != 0 && g_pppFpPdt != 0) {
        attachment = g_pppFpAttachments;
        n = g_pppFpPdt->header.count;
        entry = g_pppFpPdt->ents;
        in = snapshot->packed;
        bit = 0;
        while (--n != -1) {
            if (entry->effectId != 0) {
                if ((*in >> (bit + FP_SAVE_ACTIVE_BIT)) & 1) {
                    pppFpIDon(entry->effectId);
                }
                if ((*in >> (bit + FP_SAVE_HIDDEN_BIT)) & 1) {
                    attachment->flags |= FP_HIDDEN;
                } else {
                    attachment->flags &= ~FP_HIDDEN;
                }
                bit += FP_SAVE_BITS_PER_EFFECT;
                if (bit >= 8) {
                    bit = 0;
                    in++;
                }
            }
            entry++;
            attachment++;
        }
    }
}

void pppFpDispDebug(void)
{
    FpPdtEntry *e;
    ParticleAttachment *w;
    Slot80 *s;
    int n;
    int i;
    int st;
    int kind;
    u32 flags;

    printf(g_pppFpDispDebugStartMsg);
    printf(g_pppFpDispDebugFlagFmt, g_pppFpDispFlag ? g_pppFpDispDebugOnStr : g_pppFpDispDebugOffStr);
    printf(g_pppFpDispDebugHeaderMsg);
    printf(g_pppFpDispDebugRuleMsg);
    if (g_pppFpPdt != 0) {
        n = g_pppFpPdt->header.count;
        s = g_pppFpSlotTable;
        e = g_pppFpPdt->ents;
        w = g_pppFpAttachments;
        i = 0;
        while (--n != -1) {
            st = pppGetMngStatus(s);
            flags = w->flags;
            kind = 0;
            switch (flags & FP_ATTACH_MASK) {
            case FP_ATTACH_CHARACTER:
                kind = 1;
                break;
            case FP_ATTACH_MAP:
                kind = 2;
                break;
            case FP_ATTACH_LOCAL:
                kind = 3;
                break;
            case FP_ATTACH_DISPLAY:
                kind = 4;
                break;
            }
            printf(g_pppFpDispDebugRowFmt, i, e->effectId, e->secondaryId, g_pppFpDebugStateNameTable[st], (flags & FP_HIDDEN) ? g_pppFpDispDebugOffStr : g_pppFpDispDebugOnPaddedStr,
                          g_pppFpDebugKindNameTable[kind], w->target.raw, w->boneIndex, flags);
            e++;
            s++;
            w++;
            i++;
        }
    }
    printf(g_pppFpDispDebugEndMsg);
}

u16 pppFpGetMngCnt(void) {
    return g_pppFpPdt->header.count;
}

void pppFpGetMngPtrFromNo(int idx, Slot80 **ps, ParticleAttachment **pe)
{
    FpPdtTbl *info;
    Slot80 *s;
    ParticleAttachment *t;
    int n;
    int i;

    if (ps != 0) {
        *ps = 0;
    }
    if (pe != 0) {
        *pe = 0;
    }
    info = g_pppFpPdt;
    if (info != 0) {
        n = info->header.count;
        s = g_pppFpSlotTable;
        t = g_pppFpAttachments;
        for (i = 0; i < n; i++) {
            if (i == idx) {
                if (ps != 0) {
                    *ps = s;
                }
                if (pe != 0) {
                    *pe = t;
                }
                return;
            }
            s++;
            t++;
        }
    }
}

void pppFpPointLightEnableAllChr(void)
{
    Chr *c;

    if (g_pppFpPointLightMax > 0) {
        Ch_HandleRewind();
        while ((c = Ch_HandleGetNext()) != 0) {
            Ch_PLightSetEnable(c, g_pppFpPointLightMask);
        }
    }
}

void pppFpPointLightInit(void) {
    g_pppFpPointLightNext = 0;
    g_pppFpPointLightMask = 0;
}

extern char g_pppFpPointLightAllocName[];
void Sg_PLightGetPos(int idx, float *x, float *y, float *z);
float Sg_PLightGetRadius(int idx);
void Sg_PLightGetColor(int idx, int *r, int *g, int *b);
int Sg_PLightGetLight(int idx);
void Sg_PLightAllocate(int n);
void Sg_PLightSetEnable(int idx, int en);

typedef struct {
    float x;
    float y;
    float z;
    float rad;
    s32 r;
    s32 g;
    s32 b;
    s32 light;
    float atten;
} PLightSave;

void pppFpPointLightProc(void)
{
    s32 cur = g_pppFpPointLightMax;
    s32 i;
    PLightSave *buf;

    if (cur < g_pppFpPointLightNext) {
        buf = 0;
        if (cur > 0) {
            buf = (PLightSave *)user_malloc(cur * sizeof(PLightSave), MEM_OWNER_YANA, g_pppFpPointLightAllocName, 0);
            for (i = 0; i < cur; i++) {
                Sg_PLightGetPos(i, &buf[i].x, &buf[i].y, &buf[i].z);
                buf[i].rad = Sg_PLightGetRadius(i);
                Sg_PLightGetColor(i, &buf[i].r, &buf[i].g, &buf[i].b);
                buf[i].light = Sg_PLightGetLight(i);
                buf[i].atten = (float)EE_PROTO(s32 (*)(s32), Sg_PLightGetAttenuation)(i); /* called without a prototype: the float result is read as an int */
            }
            Sg_PLightDispose();
        }
        Sg_PLightAllocate(g_pppFpPointLightNext);
        g_pppFpPointLightMax = g_pppFpPointLightNext;
        for (i = 0; i < cur; i++) {
            Sg_PLightDefine(
                i, buf[i].x, buf[i].y, buf[i].z, buf[i].rad, buf[i].r, buf[i].g, buf[i].b, buf[i].light);
            EE_PROTO(void (*)(s32, double), Sg_PLightSetAttenuation)(i, (double)buf[i].atten); /* called without a prototype: the float goes as a double */
        }
        for (; i < g_pppFpPointLightNext; i++) {
            Sg_PLightSetEnable(i, 0);
        }
        if (buf != 0) {
            user_free(buf, MEM_OWNER_YANA);
        }
    } else {
        for (i = g_pppFpPointLightNext; i < g_pppFpPointLightMax; i++) {
            Sg_PLightSetEnable(i, 0);
        }
    }
    pppFpPointLightEnableAllChr();
}

void pppFpPointLightDispose(void)
{
    if (g_pppFpPointLightMax > 0) {
        Sg_PLightDispose();
        g_pppFpPointLightMax = 0;
    }
}

void Fp_RestartGroup(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->secondaryId == id) {
                s->status = 0;
                s->stopMode = PPP_STOP_NONE;
            }
            e++;
            s++;
        }
    }
}

void Fp_EndGroup(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->secondaryId == id) {
                s->stopMode = PPP_STOP_REQUESTED;
            }
            e++;
            s++;
        }
    }
}

void pppFpGrpForceOff(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
        while (--n != -1) {
            if (e->secondaryId == id) {
                g_PppCurrentHeapMgr = &g_pppFpHeapMgr;
                _pppAllFreePObject(s);
                s->status = PPP_SLOT_IDLE;
            }
            e++;
            s++;
        }
    }
}

void pppFpGroupDispOn(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpAttachments;
        while (--n != -1) {
            if (e->secondaryId == id) {
                s->flags &= ~FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void pppFpGroupDispOff(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpAttachments;
        while (--n != -1) {
            if (e->secondaryId == id) {
                s->flags |= FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void pppFpIDresetTime(u16 id)
{
    FpPdtTbl *info = g_pppFpPdt;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            if (e->effectId == id) {
                s->currentTime = 0;
            }
            e++;
            s++;
        }
    }
}

void pppFpRestartAll(void)
{
    Slot80 *s;
    int n;

    if (g_pppFpPdt != 0) {
        n = g_pppFpPdt->header.count;
        s = g_pppFpSlotTable;
        while (--n != -1) {
            s->status = 0;
            s++;
        }
    }
}

#ifndef FFX_PARTIAL_EE
extern char D_00574138[], D_00574130[], D_00574128[];
extern char D_00574160[], D_00574158[], D_00574150[], D_00574148[], D_00574140[];
char *g_pppFpDebugStateNameTable[3] PAL_DATA("fp_states") = {
    D_00574138, D_00574130, D_00574128
};
char *g_pppFpDebugKindNameTable[5] PAL_DATA("fp_kinds") = {
    D_00574160, D_00574158, D_00574150, D_00574148, D_00574140
};
#endif

#ifndef FFX_PARTIAL_EE
#include "ppp_property_ops.h"

/* Field effect property IDs are indices into this table, including the
 * unused slots at 15 and 125. */
T6_PrOps g_pppPropOps[145] PAL_DATA("ppp_fp") = {
    /* 0 */
    { PPP_FRAME(pppFloat4KeyIntegrateB), PPP_CREATE(pppFloat4KeyClearRateB), PPP_LOOP(pppFloat4KeyClearRateB) },
    { PPP_FRAME(pppInt4KeyIntegrateB), PPP_CREATE(pppInt4KeyClearRateB), PPP_LOOP(pppInt4KeyClearRateB) },
    { PPP_FRAME(pppFloat4Key2IntegrateB), PPP_CREATE(pppFloat4Key2ClearRateB), PPP_LOOP(pppFloat4Key2ClearRateB) },
    { PPP_FRAME(pppShort4KeyIntegrateB), PPP_CREATE(pppShort4KeyClearRateB), PPP_LOOP(pppShort4KeyClearRateB) },
    { PPP_FRAME(pppFloat4KeyIntegrate), PPP_CREATE(pppFloat4KeyClearRate), PPP_LOOP(pppFloat4KeyClearRate) },
    { PPP_FRAME(pppInt4KeyIntegrate), PPP_CREATE(pppInt4KeyClearRate), PPP_LOOP(pppInt4KeyClearRate) },
    { PPP_FRAME(pppFloat4Key2Integrate), PPP_CREATE(pppFloat4Key2ClearRate), PPP_LOOP(pppFloat4Key2ClearRate) },
    { PPP_FRAME(pppShort4KeyIntegrate), PPP_CREATE(pppShort4KeyClearRate), PPP_LOOP(pppShort4KeyClearRate) },
    { PPP_FRAME(pppFloat4KeyAdd), PPP_CREATE(pppFloat4KeyClear), PPP_LOOP(pppFloat4KeyClear) },
    { PPP_FRAME(pppInt4KeyAdd), PPP_CREATE(pppInt4KeyClear), PPP_LOOP(pppInt4KeyClear) },
    { PPP_FRAME(pppFloat4Key2Add), PPP_CREATE(pppFloat4Key2Clear), PPP_LOOP(pppFloat4Key2Clear) },
    { PPP_FRAME(pppShort4KeyAdd), PPP_CREATE(pppShort4KeyClear), PPP_LOOP(pppShort4KeyClear) },
    { PPP_FRAME(pppRandFV) },
    { PPP_FRAME(pppRandIV) },
    { PPP_FRAME(pppSRandFV) },
    { { 0 } },

    /* 16 */
    { PPP_FRAME(pppMatrixXYZ) },
    { PPP_FRAME(pppMatrixScl) },
    { PPP_FRAME(pppMatrixParentLoc) },
    { PPP_AFTER_FRAME(pppDrawMatrix) },
    { PPP_AFTER_FRAME(pppDrawMatrixFront) },
    { PPP_AFTER_FRAME(pppDrawMdlDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlSemiDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlTsDraw), PPP_CREATE(pppDrawMdlTsCon), PPP_LOOP(pppDrawMdlTsCon) },
    { PPP_CLASS(pppDrawShape), PPP_CREATE(pppDrawShapeCon), PPP_LOOP(pppDrawShapeCon) },
    { PPP_FRAME(KeShpTrail_Record), PPP_AFTER_FRAME(KeShpTrail_Draw), PPP_CREATE(KeShpTrail_Con) },
    { PPP_FRAME(KeShpTrailGrad_Record), PPP_AFTER_FRAME(KeShpTrailGrad_Draw), PPP_CREATE(KeShpTrailGrad_Con) },
    { PPP_FRAME(pppPointSpawnWorldStep), PPP_CREATE(pppPointSpawnWorldInit) },
    { PPP_FRAME(pppPointSpawnLocalStep), PPP_CREATE(pppPointSpawnLocalInit), PPP_LOOP(pppPointSpawnLocalInit) },
    { PPP_FRAME(pppRandUpFV) },
    { PPP_FRAME(pppRandDownFV) },
    { PPP_FRAME(KeBornPtDirTimed_Step), PPP_CREATE(KeBornPtDirTimed_Con) },

    /* 32 */
    { PPP_AFTER_FRAME(pppKeLnsLpDraw), PPP_CREATE(pppKeLnsLpCon), PPP_LOOP(pppKeLnsLpCon2) },
    { PPP_AFTER_FRAME(KeLnsAttach_Step), PPP_CREATE(KeLnsAttach_Con) },
    { PPP_AFTER_FRAME(KeLnsLine_Step), PPP_CREATE(KeLnsLine_Con) },
    { PPP_AFTER_FRAME(KeLnsStretch_Step), PPP_CREATE(KeLnsStretch_Con) },
    { PPP_AFTER_FRAME(KeLnsScale_Step), PPP_CREATE(KeLnsScale_Con) },
    { PPP_FRAME(pppSRandDownFV) },
    { PPP_FRAME(pppRandDownHCV) },
    { PPP_FRAME(pppSRandUpFV) },
    { PPP_FRAME(pppRandDownIV) },
    { PPP_FRAME(pppSpawnChildAtOrigin), PPP_CREATE(pppSpawnChildAtOriginCon) },
    { PPP_AFTER_FRAME(pppTexFade_Step), PPP_CREATE(pppTexFade_Con), PPP_LOOP(pppTexFade_Con) },
    { PPP_FRAME(KeDirAngle_Step) },
    { PPP_AFTER_FRAME(pppKeDMatDraw) },
    { PPP_FRAME(KeHaze_Step), PPP_AFTER_FRAME(KeHaze_Draw), PPP_CREATE(KeHaze_Con), PPP_LOOP(KeHaze_Con) },
    { PPP_FRAME(KeShpRibbon_Step), PPP_AFTER_FRAME(KeShpRibbon_Draw),
      PPP_CREATE(KeShpRibbon_Con), PPP_LOOP(KeShpRibbon_Con2) },
    { PPP_FRAME(KeLnsLens_DeltaStep), PPP_CREATE(KeLnsLens_DeltaCon), PPP_LOOP(KeLnsLens_DeltaCon) },

    /* 48 */
    { PPP_AFTER_FRAME(pppDrawMatrixWood), PPP_BEFORE_STEP(pppDrawMatrixWoodSta) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldDraw), PPP_CREATE(pppDrawShapeFieldCon), PPP_DELETE(pppDrawShapeFieldDes) },
    { PPP_AFTER_FRAME(pppRefract_Step), PPP_CREATE(pppRefract_Con), PPP_LOOP(pppRefract_Con2) },
    { PPP_AFTER_FRAME(pppDrawMdlSeaDraw), PPP_CREATE(pppDrawMdlSeaCon),
      PPP_LOOP(pppDrawMdlSeaCon2), PPP_DELETE(pppDrawMdlSeaDes) },
    { PPP_AFTER_FRAME(pppKeDMatFrDraw) },
    { PPP_FRAME(pppKeHitBall), PPP_CREATE(pppKeHitBallCon) },
    { PPP_FRAME(pppKeHitChkPxB), PPP_CREATE(pppKeHitChkPxBCon) },
    { PPP_AFTER_FRAME(pppDrawMdl2Draw) },
    { PPP_CREATE(pppKeThRes16Con) },
    { PPP_FRAME(pppKeDrct), PPP_CREATE(pppKeDrctCon) },
    { PPP_FRAME(pppMatrixLoc) },
    { PPP_FRAME(pppKeThPath), PPP_CREATE(pppKeThPathCon) },
    { PPP_FRAME(KeThAttr_Step), PPP_CREATE(KeThAttr_Con), PPP_LOOP(KeThAttr_Con) },
    { PPP_FRAME(pppKeTh), PPP_AFTER_FRAME(pppKeThDraw), PPP_CREATE(pppKeThCon),
      PPP_LOOP(pppKeThCon2), PPP_DELETE(pppKeThDes) },
    { PPP_FRAME(KeBornPtOri_Step), PPP_CREATE(KeBornPtOri_Con) },
    { PPP_FRAME(KeBornPtDir_Step), PPP_CREATE(KeBornPtDir_Con) },

    /* 64 */
    { PPP_FRAME(pppSRandHCV) },
    { PPP_CREATE(pppKeThRes32Con) },
    { PPP_FRAME(pppSRandCV) },
    { PPP_FRAME(KeBornPtOriTimed_Step), PPP_CREATE(KeBornPtOriTimed_Con) },
    { PPP_CREATE(pppKeThRes40Con) },
    { PPP_CREATE(pppKeThRes64x4Con) },
    { PPP_FRAME(KeBornPtPaired_Step), PPP_CREATE(KeBornPtPaired_Con) },
    { PPP_AFTER_FRAME(pppDrawMdlTs2Draw), PPP_CREATE(pppDrawMdlTs2Con), PPP_LOOP(pppDrawMdlTs2Con) },
    { PPP_FRAME(pppEiWindFun), PPP_CREATE(pppEiWindFunCon) },
    { PPP_CREATE(pppKeThRes24x4Con) },
    { PPP_CREATE(pppKeThRes16x4Con) },
    { PPP_CREATE(pppKeThRes64x16Con) },
    { PPP_CREATE(pppKeThRes48x4Con) },
    { PPP_AFTER_FRAME(pppKeZCrctDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlTs3Draw), PPP_CREATE(pppDrawMdlTs3Con), PPP_LOOP(pppDrawMdlTs3Con) },
    { PPP_AFTER_FRAME(pppKeZCrctShpDraw) },

    /* 80 */
    { PPP_AFTER_FRAME(pppDrawMdl3Draw) },
    { PPP_CLASS(pppDrawShapeX), PPP_CREATE(pppDrawShapeXCon), PPP_LOOP(pppDrawShapeXCon) },
    { PPP_FRAME(pppEiWfacc) },
    { PPP_FRAME(pppMatrixXZY) },
    { PPP_FRAME(pppKeShpTailX), PPP_AFTER_FRAME(pppKeShpTailXDraw), PPP_CREATE(pppKeShpTailXCon) },
    { PPP_FRAME(pppRandHCV) },
    { PPP_AFTER_FRAME(pppPointMorphStep), PPP_CREATE(pppPointMorphInit),
      PPP_LOOP(pppPointMorphReset), PPP_DELETE(pppPointMorphFree) },
    { PPP_FRAME(pppRandFloat) },
    { PPP_AFTER_FRAME(pppDrawMdlInfDraw), PPP_CREATE(pppDrawMdlInfCon),
      PPP_LOOP(pppDrawMdlInfCon2), PPP_DELETE(pppDrawMdlInfDes) },
    { PPP_AFTER_FRAME(pppDrawMdlSemi2Draw) },
    { PPP_CREATE(pppKeThRes24Con) },
    { PPP_CREATE(pppKeThRes8Con) },
    { PPP_FRAME(pppKeGrvTgt), PPP_CREATE(pppKeGrvTgtCon) },
    { PPP_FRAME(pppKeGrvEff), PPP_CREATE(pppKeGrvEffCon) },
    { PPP_AFTER_FRAME(pppDrawMdlSemi3Draw) },
    { PPP_FRAME(pppRandDownFloat) },

    /* 96 */
    { PPP_FRAME(pppSRandDownHCV) },
    { PPP_AFTER_FRAME(pppDrawRainDraw), PPP_CREATE(pppDrawRainCon), PPP_DELETE(pppDrawRainDes) },
    { PPP_FRAME(pppEmptyStep2) },
    { PPP_FRAME(pppKeShpTail2X), PPP_AFTER_FRAME(pppKeShpTail2XDraw), PPP_CREATE(pppKeShpTail2XCon) },
    { PPP_FRAME(pppFpPointLight), PPP_CREATE(pppFpPointLightCon), PPP_LOOP(pppFpPointLightCon2) },
    { PPP_AFTER_FRAME(pppDrawMdlPSimDraw), PPP_CREATE(pppDrawMdlPSimCon),
      PPP_LOOP(pppDrawMdlPSimCon2), PPP_DELETE(pppDrawMdlPSimDes) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldCameraDraw), PPP_CREATE(pppDrawShapeFieldCameraCon),
      PPP_DELETE(pppDrawShapeFieldCameraDes) },
    { PPP_FRAME(pppRandUpHCV) },
    { PPP_FRAME(pppAngMoveLoop), PPP_CREATE(pppAngMoveLoopCon), PPP_LOOP(pppAngMoveLoopCon2) },
    { PPP_FRAME(pppPointLoop), PPP_CREATE(pppPointLoopCon), PPP_LOOP(pppPointLoopCon2) },
    { PPP_FRAME(pppAngleLoop), PPP_CREATE(pppAngleLoopCon), PPP_LOOP(pppAngleLoopCon2) },
    { PPP_FRAME(pppScaleLoop), PPP_CREATE(pppScaleLoopCon), PPP_LOOP(pppScaleLoopCon2) },
    { PPP_FRAME(pppMatrixLoop) },
    { PPP_AFTER_FRAME(pppDrawMatrixLoop) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopDraw), PPP_CREATE(pppDrawMdlLoopCon),
      PPP_LOOP(pppDrawMdlLoopCon2), PPP_DELETE(pppDrawMdlLoopDes) },
    { PPP_FRAME(pppNeiLightEikyo), PPP_CREATE(pppNeiLightEikyoCon), PPP_LOOP(pppNeiLightEikyoCon) },

    /* 112 */
    { PPP_AFTER_FRAME(pppDrawMdlCameraDraw), PPP_CREATE(pppDrawMdlCameraCon),
      PPP_LOOP(pppDrawMdlCameraCon2), PPP_DELETE(pppDrawMdlCameraDes) },
    { PPP_AFTER_FRAME(pppDrawMdlCameraLoopDraw), PPP_CREATE(pppDrawMdlCameraLoopCon),
      PPP_LOOP(pppDrawMdlCameraLoopCon2), PPP_DELETE(pppDrawMdlCameraLoopDes) },
    { PPP_FRAME(pppPointGroupPickWorld) },
    { PPP_FRAME(pppMatrixYXZ) },
    { PPP_FRAME(pppPointSpawnIndexStep), PPP_CREATE(pppPointSpawnIndexInit), PPP_LOOP(pppPointSpawnIndexInit) },
    { PPP_FRAME(pppSclMoveLoop), PPP_CREATE(pppSclMoveLoopCon), PPP_LOOP(pppSclMoveLoopCon2) },
    { PPP_FRAME(pppVertexApDisPos), PPP_CREATE(pppVertexApDisPosCon) },
    { PPP_AFTER_FRAME(pppDrawShapeRevDraw), PPP_CREATE(pppDrawShapeRevCon), PPP_LOOP(pppDrawShapeRevCon) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopZDraw), PPP_CREATE(pppDrawMdlLoopZCon),
      PPP_LOOP(pppDrawMdlLoopZCon2), PPP_DELETE(pppDrawMdlLoopZDes) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopDisPosDraw), PPP_CREATE(pppDrawMdlLoopDisPosCon),
      PPP_LOOP(pppDrawMdlLoopDisPosCon2), PPP_DELETE(pppDrawMdlLoopDisPosDes) },
    { PPP_AFTER_FRAME(pppDrawMatrixSclLoc) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldRevDraw), PPP_CREATE(pppDrawShapeFieldRevCon),
      PPP_DELETE(pppDrawShapeFieldRevDes) },
    { PPP_FRAME(pppKeShpTail3X), PPP_AFTER_FRAME(pppKeShpTail3XDraw),
      PPP_CREATE(pppKeShpTail3XCon), PPP_LOOP(pppKeShpTail3XCon2) },
    { { 0 } },
    { PPP_FRAME(pppNeiPointLight), PPP_CREATE(pppNeiPointLightCon), PPP_LOOP(pppNeiPointLightCon) },
    { PPP_AFTER_FRAME(pppDrawShapeCameraDisPosDraw), PPP_CREATE(pppDrawShapeCameraDisPosCon),
      PPP_DELETE(pppDrawShapeCameraDisPosDes) },

    /* 128 */
    { PPP_CREATE(pppKeThRes48Con) },
    { PPP_FRAME(pppFpPointLightModel), PPP_CREATE(pppFpPointLightModelCon), PPP_LOOP(pppFpPointLightModelCon2) },
    { PPP_FRAME(pppFpPointLightVsf), PPP_CREATE(pppFpPointLightVsfCon), PPP_LOOP(pppFpPointLightVsfCon2) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldSpdDraw), PPP_CREATE(pppDrawShapeFieldSpdCon),
      PPP_DELETE(pppDrawShapeFieldSpdDes) },
    { PPP_FRAME(pppKeMatSN), PPP_CREATE(pppKeMatSNCon) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldGlobalDraw), PPP_CREATE(pppDrawShapeFieldGlobalCon),
      PPP_DELETE(pppDrawShapeFieldGlobalDes) },
    { PPP_FRAME(pppFpPointLightModelScl), PPP_CREATE(pppFpPointLightModelSclCon), PPP_LOOP(pppFpPointLightModelSclCon2) },
    { PPP_FRAME(pppFpPointLightVsfScl), PPP_CREATE(pppFpPointLightVsfSclCon), PPP_LOOP(pppFpPointLightVsfSclCon2) },
    { PPP_CREATE(pppKeThRes32x4Con) },
    { PPP_FRAME(pppMatrixZXY) },
    { PPP_AFTER_FRAME(pppDrawFilterDraw), PPP_CREATE(pppDrawFilterCon),
      PPP_LOOP(pppDrawFilterCon2), PPP_DELETE(pppDrawFilterDes) },
    { PPP_AFTER_FRAME(pppDrawMatrixNoRot) },
    { PPP_AFTER_FRAME(pppKeLnsLpTDraw), PPP_CREATE(pppKeLnsLpTCon),
      PPP_LOOP(pppKeLnsLpTCon2), PPP_DELETE(pppKeLnsLpTDes) },
    { PPP_AFTER_FRAME(KeLnsAttachOt_Update), PPP_CREATE(KeLnsAttachOt_Con), PPP_DELETE(KeLnsAttachOt_Des) },
    { PPP_AFTER_FRAME(KeLnsScaleOt_Update), PPP_CREATE(KeLnsScaleOt_Con), PPP_DELETE(KeLnsScaleOt_Des) },
    { PPP_AFTER_FRAME(KeLnsLineOt_Update), PPP_CREATE(KeLnsLineOt_Con), PPP_DELETE(KeLnsLineOt_Des) },
    { PPP_AFTER_FRAME(KeLnsStretchOt_Update), PPP_CREATE(KeLnsStretchOt_Con), PPP_DELETE(KeLnsStretchOt_Des) }
};
#endif
