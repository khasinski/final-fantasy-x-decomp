/* tu_288 0x268680-0x26a9a8: medium; ~ppp (config/tu_map.tsv) */
#include "common.h"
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

extern char *_fp_tex_buf __asm__("g_pppFpTexBuf");


void pppSetFpTex2(char *src, int n)
{
    if (_fp_tex_buf == 0 && n > 0) {
        _fp_tex_buf = user_malloc(n, 0xB, g_pppFpTexAllocName, 0);
        func_002EEF1C(_fp_tex_buf, src, n);
        op_oef2_set2(_fp_tex_buf);
        op_oef2_tex_clut_cue_multi((Oef2Hdr *)_fp_tex_buf, 0, 10000, 0x40000000);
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
    _pppInitData(&pdt->header, D_0036F210);
    pppInitEnv(&g_pppFpHeapMgr, &g_pppFpPdt->header, g_pppFpHeapBuf, 0x40000);

    if (g_pppFpHeapBlock == 0) {
        if (g_pppFpPdt->header.heapPages != 0) {
            s32 sz = g_pppFpPdt->header.heapPages << 13;
            g_pppFpHeapBlock = user_malloc(sz, 8, g_pppFpHeapAllocName, 0);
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
        g_pppFpPacketBuf = user_malloc(g_pppFpPacketSize, 0xB, g_pppFpPacketAllocName, 0);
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

void pppFpSetRotMatrix(Slot80 *slot, int order) {
    s32 v4;
    float f0;
    ParticleModelMatrix *m;
    s32 v3;
    Vec4 *p1;
    register Vec4 *p2 __asm__("$4"); /* DEBT(REG): reuse a0 for the z basis address */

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
    f0 = slot->pose.scale[0];
    __asm__(""); /* DEBT(ORDER): load scale before computing the row address */
    m = g_pppWorldMatrix;
    __asm__ volatile("mfc1     %0, %1\n"
                     "qmtc2.ni %0, $vf9\n"
                     "lqc2     $vf10, 0(%2)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "sqc2     $vf10, 0(%2)"
                     : "=&r"(v3)
                     : "f"(f0), "r"(m)
                     : "memory");

    p1 = &m->basis[1];
    f0 = slot->pose.scale[1];
    __asm__ volatile("qmtc2.ni %0, $vf9" : : "r"(f0));
    __asm__ volatile("lqc2 $vf10, 0(%0)" : : "r"(p1) : "memory");
    __asm__ volatile("vmulx.xyz $vf10, $vf10, $vf9x");
    __asm__ volatile("sqc2 $vf10, 0(%0)" : : "r"(p1) : "memory");

    f0 = slot->pose.scale[2];
    p2 = &m->basis[2];
    __asm__ volatile("mfc1     %0, %1\n"
                     "qmtc2.ni %0, $vf9\n"
                     "lqc2     $vf10, 0(%2)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "sqc2     $vf10, 0(%2)"
                     : "=&r"(v3)
                     : "f"(f0), "r"(p2)
                     : "memory");

    {
        register float f1 __asm__("$f1") = slot->pose.position.x; /* DEBT(REG): copy x and z through f1 */
        m->x = f1;
        f0 = slot->pose.position.y;
        m->y = f0;
        f1 = slot->pose.position.z;
        m->z = f1;
    }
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
void sceVu0InversMatrix(void *, void *);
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
            u8 *gm = (u8 *)g_pppWorldMatrix;
            float *out;
            register u8 *r1 __asm__("$4"); /* DEBT(REG): address the second basis vector through a0 */
            float v;

            sceVu0CopyMatrix(gm, attachment->mtx);
            ((s32 (*)(void *, void *, void *))sceVu0MulMatrix)(gm, m, gm);
            out = tmp;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "vmul.xyz $vf10, $vf10, $vf10\n"
                             "vmove.xyz $vf9, $vf10\n"
                             "vaddx.y  $vf9, $vf9, $vf9x\n"
                             "vaddy.z  $vf9, $vf9, $vf9y\n"
                             "vsqrt    Q, $vf9z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf10, $vf0, Q\n"
                             "sqc2     $vf10, 0(%1)"
                             :
                             : "r"(gm), "r"(out)
                             : "memory");
            v = tmp[0];
            s80->pose.scale[0] = v;

            r1 = gm + 0x10;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "vmul.xyz $vf10, $vf10, $vf10\n"
                             "vmove.xyz $vf9, $vf10\n"
                             "vaddx.y  $vf9, $vf9, $vf9x\n"
                             "vaddy.z  $vf9, $vf9, $vf9y\n"
                             "vsqrt    Q, $vf9z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf10, $vf0, Q\n"
                             "sqc2     $vf10, 0(%1)"
                             :
                             : "r"(r1), "r"(out)
                             : "memory");
            gm += 0x20;
            s80->pose.scale[1] = v;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "vmul.xyz $vf10, $vf10, $vf10\n"
                             "vmove.xyz $vf9, $vf10\n"
                             "vaddx.y  $vf9, $vf9, $vf9x\n"
                             "vaddy.z  $vf9, $vf9, $vf9y\n"
                             "vsqrt    Q, $vf9z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf10, $vf0, Q\n"
                             "sqc2     $vf10, 0(%1)"
                             :
                             : "r"(gm), "r"(out)
                             : "memory");
            s80->pose.scale[2] = v;
        } else {
            u8 *gm = (u8 *)g_pppWorldMatrix;
            sceVu0MulMatrix(gm, attachment->mtx, gm);
            ((s32 (*)(void *, void *, void *))sceVu0MulMatrix)(gm, m, gm);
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
    ((s32 (*)(void *, void *, void *))sceVu0SubVector)(&diff, &ply_pos, &cam_pos);
    {
        Vec4 *out = &len_vec;
        __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                         "vmul.xyz $vf10, $vf10, $vf10\n"
                         "vmove.xyz $vf9, $vf10\n"
                         "vaddx.y  $vf9, $vf9, $vf9x\n"
                         "vaddy.z  $vf9, $vf9, $vf9y\n"
                         "vsqrt    Q, $vf9z\n"
                         "vwaitq\n"
                         "vaddq.x  $vf10, $vf0, Q\n"
                         "sqc2     $vf10, 0(%1)"
                         :
                         : "r"(&diff), "r"(out)
                         : "memory");
    }
    dist = len_vec.x;
    op_num_xy_set(2, 2);
    func_002F0008(buf, g_pppFpInfCamPosFmt, (s32)cam_pos.x, (s32)cam_pos.y, (s32)cam_pos.z);
    op_num(buf);
    func_002F0008(buf, g_pppFpInfPlyPosFmt, (s32)ply_pos.x, (s32)ply_pos.y, (s32)ply_pos.z);
    op_num(buf);
    func_002F0008(buf, g_pppFpInfDistFmt, (s32)dist);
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
    ((s32 (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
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
            if (_pppRunPartFp(s80, 0x30) != 0) {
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
        func_002EF240(g_pppFpLoopPacketErrFmt, used / 1024);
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
        user_free(g_pppFpHeapBlock, 8);
        g_pppFpHeapBlock = 0;
    }
    if (g_pppFpPacketBuf != 0) {
        user_free(g_pppFpPacketBuf, 0xB);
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

    func_002EF240(g_pppFpDispDebugStartMsg);
    func_002EF240(g_pppFpDispDebugFlagFmt, g_pppFpDispFlag ? g_pppFpDispDebugOnStr : g_pppFpDispDebugOffStr);
    func_002EF240(g_pppFpDispDebugHeaderMsg);
    func_002EF240(g_pppFpDispDebugRuleMsg);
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
            func_002EF240(g_pppFpDispDebugRowFmt, i, e->effectId, e->secondaryId, g_pppFpDebugStateNameTable[st], (flags & FP_HIDDEN) ? g_pppFpDispDebugOffStr : g_pppFpDispDebugOnPaddedStr,
                          g_pppFpDebugKindNameTable[kind], w->target.raw, w->boneIndex, flags);
            e++;
            s++;
            w++;
            i++;
        }
    }
    func_002EF240(g_pppFpDispDebugEndMsg);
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
            buf = (PLightSave *)user_malloc(cur * sizeof(PLightSave), 0xB, g_pppFpPointLightAllocName, 0);
            for (i = 0; i < cur; i++) {
                Sg_PLightGetPos(i, &buf[i].x, &buf[i].y, &buf[i].z);
                buf[i].rad = Sg_PLightGetRadius(i);
                Sg_PLightGetColor(i, &buf[i].r, &buf[i].g, &buf[i].b);
                buf[i].light = Sg_PLightGetLight(i);
                buf[i].atten = (float)((s32 (*)(s32))Sg_PLightGetAttenuation)(i);
            }
            Sg_PLightDispose();
        }
        Sg_PLightAllocate(g_pppFpPointLightNext);
        g_pppFpPointLightMax = g_pppFpPointLightNext;
        for (i = 0; i < cur; i++) {
            ((void (*)(int, float, float, float, float, int, int, int, int))Sg_PLightDefine)(
                i, buf[i].x, buf[i].y, buf[i].z, buf[i].rad, buf[i].r, buf[i].g, buf[i].b, buf[i].light);
            ((void (*)(s32, double))Sg_PLightSetAttenuation)(i, (double)buf[i].atten);
        }
        for (; i < g_pppFpPointLightNext; i++) {
            Sg_PLightSetEnable(i, 0);
        }
        if (buf != 0) {
            user_free(buf, 0xB);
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
