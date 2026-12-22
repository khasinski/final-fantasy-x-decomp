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

extern char *_fp_tex_buf __asm__("D_003708C8");


void pppSetFpTex2(char *src, int n)
{
    if (_fp_tex_buf == 0 && n > 0) {
        _fp_tex_buf = user_malloc(n, 0xB, D_00573FF0, 0);
        func_002EEF1C(_fp_tex_buf, src, n);
        op_oef2_set2(_fp_tex_buf);
        op_oef2_tex_clut_cue_multi((Oef2Hdr *)_fp_tex_buf, 0, 10000, 0x40000000);
    }
}

extern void *D_003708E8;
extern HBlk *D_003708EC;
extern s32 D_006EA400;
extern u8 D_006A3BD0[];
extern char D_00574000[];
extern char D_00574008[];
void pppFpInitHeapDisplay(int);
void sceVu0UnitMatrix(void *);

void pppSetFpPdt(FpPdtTbl *pdt)
{
    s32 i;

    D_003708B8 = 1;
    D_006E7BFC = pdt;
    _pppInitData(&pdt->header, D_0036F210);
    pppInitEnv(&D_006E7BD0, &D_006E7BFC->header, D_006A3BD0, 0x40000);

    if (D_003708EC == 0) {
        if (D_006E7BFC->header.heapPages != 0) {
            s32 sz = D_006E7BFC->header.heapPages << 13;
            D_003708EC = user_malloc(sz, 8, D_00574000, 0);
            pppCreateHeap(&D_006E7BD0.sub, D_003708EC, sz);
        }
    }

    D_003708E0 = D_003708E4 = 0;
    pppFpInitHeapDisplay((int)&D_006E7BD0);
    D_006EA400 = 0;

    for (i = 0; i < D_006E7BFC->header.count; i++) {
        Slot80 *dst = &D_006E3BD0[i];
        FpPdtEntry *src = &D_006E7BFC->ents[i];
        ParticleAttachment *attachment = &D_006E7C00[i];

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
            D_006EA400 = 1;
        }
    }

    if (D_003708E8 == 0) {
        switch (D_006E7BFC->header.bufTier) {
        case 0:
            D_003708D4 = 0xC0000;
            break;
        case 1:
            D_003708D4 = 0x100000;
            break;
        case 2:
            D_003708D4 = 0x140000;
            break;
        default:
            D_003708D4 = 0xC0000;
            break;
        }
        D_003708E8 = user_malloc(D_003708D4, 0xB, D_00574008, 0);
        D_003708D8 = D_003708DC = 0;
    }
}

void pppFpInitHeapDisplay(int a)
{
    op_heap_display_set(0x601);
    func_00293D48(a, 0x8603);
    D_003708D0 = 1;
}

int pppFpGetHeapSize(void)
{
    int size = 0;

    if (D_006E7BD0.main.last != 0 && D_006E7BD0.main.first != 0) {
        size = (u8 *)D_006E7BD0.main.last - (u8 *)D_006E7BD0.main.first + 0x10;
    }
    if (D_006E7BD0.sub.last != 0 && D_006E7BD0.sub.first != 0) {
        size += 0x10 + ((u8 *)D_006E7BD0.sub.last - (u8 *)D_006E7BD0.sub.first);
    }
    return size;
}

int pppFpGetHeapUsed(void)
{
    return D_003708E0;
}

int pppFpGetHeapMaxUseSize(void)
{
    return D_003708E4;
}

int pppFpGetPacketSize(void)
{
    return D_003708D4;
}

int pppFpGetPacketUsed(void)
{
    return D_003708D8;
}

int pppFpGetPacketPeak(void)
{
    return D_003708DC;
}

extern char D_006A3A40[];
extern void sceVu0OuterProduct(void *d, void *a, void *b);

void pppFpSetWoodMatrix(void) {
    float b[4];
    float a[4];
    float c[4];
    float *base = (float *)D_006A3970;
    u_long128 *o;
    u_long128 *q;

    a[3] = 0;
    a[0] = base[4];
    a[1] = base[5];
    a[2] = base[6];
    sceVu0Normalize(a, a);
    o = (u_long128 *)D_006A3A40;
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
    q[3] = *(u_long128 *)(D_006A3970 + 0x30);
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
        pppGetRotMatrixXYZ(D_006A3930, slot->pose.angles);
        break;
    case 1:
        pppGetRotMatrixXZY(D_006A3930, slot->pose.angles);
        break;
    case 2:
        pppGetRotMatrixYXZ(D_006A3930, slot->pose.angles);
        break;
    case 3:
        pppGetRotMatrixYZX(D_006A3930, slot->pose.angles);
        break;
    case 4:
        pppGetRotMatrixZXY(D_006A3930, slot->pose.angles);
        break;
    case 5:
        pppGetRotMatrixZYX(D_006A3930, slot->pose.angles);
        break;
    default:
        pppGetRotMatrixXYZ(D_006A3930, slot->pose.angles);
        break;
    }
    f0 = slot->pose.scale[0];
    __asm__(""); /* DEBT(ORDER): load scale before computing the row address */
    m = D_006A3930;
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
        sceVu0MulMatrix(D_006A39B0, D_006A3970, D_006A3930);
        sceVu0MulMatrix(D_006A3AB0, D_006A3A70, D_006A39B0);
        return;
    case 1:
        sceVu0CopyMatrix(D_006A39B0, D_006A3930);
        sceVu0ApplyMatrix(&D_006A39B0[3], D_006A3970, &D_006A3930[0].x);
        sceVu0MulMatrix(D_006A3AB0, D_006A3A70, D_006A39B0);
        return;
    case 2:
        sceVu0MulMatrix(D_006A39B0, D_006A3A30, D_006A3930);
        sceVu0MulMatrix(D_006A3AB0, D_006A3A70, D_006A39B0);
        return;
    default:
        sceVu0MulMatrix(D_006A39B0, D_006A3970, D_006A3930);
        sceVu0MulMatrix(D_006A3AB0, D_006A3A70, D_006A39B0);
        return;
    }
}
extern char D_00574038[];
extern char D_00574048[];
extern char D_00574058[];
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
        ParticleModelMatrix *g = D_006A3930;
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
            u8 *gm = (u8 *)D_006A3930;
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
            u8 *gm = (u8 *)D_006A3930;
            sceVu0MulMatrix(gm, attachment->mtx, gm);
            ((s32 (*)(void *, void *, void *))sceVu0MulMatrix)(gm, m, gm);
        }
    } else if (attachment->flags & FP_USE_MATRIX) {
        sceVu0CopyMatrix(D_006A3930, attachment->mtx);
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

    sceVu0InversMatrix(inv_m, D_006A3970);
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
    func_002F0008(buf, D_00574038, (s32)cam_pos.x, (s32)cam_pos.y, (s32)cam_pos.z);
    op_num(buf);
    func_002F0008(buf, D_00574048, (s32)ply_pos.x, (s32)ply_pos.y, (s32)ply_pos.z);
    op_num(buf);
    func_002F0008(buf, D_00574058, (s32)dist);
    op_num(buf);
}

extern char D_00574060[];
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

    if (D_003708B8 == 0) {
        return;
    }
    MsCopyScreenMatrix(D_006A3A70);
    ((s32 (*)(void *))MsCopyCameraMatrix)(D_006A3970);
    if (D_006EA400 != 0) {
        pppFpSetWoodMatrix();
    }
    D_006A3BCC = D_003708E8;
    D_006A3924 = &D_006E7BD0;
    pppFpPointLightInit();
    for (i = 0; i < D_006E7BFC->header.count; i++) {
        ParticleAttachment *attachment = &D_006E7C00[i];
        Slot80 *s80 = &D_006E3BD0[i];
        FpPdtEntry *ent;

        if (attachment->flags & FP_HIDDEN) {
            continue;
        }
        if (s80->status == PPP_SLOT_IDLE) {
            continue;
        }
        ent = &D_006E7BFC->ents[i];
        if (ent->effectId == 0) {
            if (pppCheckViewCylinder(D_006A3970, &s80->pose.position, s80->bounds[0], s80->bounds[1], s80->bounds[2]) != 0) {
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
            D_006A3924 = &D_006E7BD0;
            if (_pppRunPartFp(s80, 0x30) != 0) {
                D_006A3924 = &D_006E7BD0;
                _pppAllFreePObject(s80);
                s80->status = PPP_SLOT_IDLE;
            }
        } else {
            s32 t = s80->status - 1;
            s80->status = t;
            if (t < 0) {
                s32 stopAfterStart = (s80->stopMode == PPP_STOP_AFTER_START);
                D_006A3924 = &D_006E7BD0;
                _pppAllFreePObject(s80);
                D_006A3924 = &D_006E7BD0;
                ent = &D_006E7BFC->ents[i];
                _pppStartPart(s80, 0x1000, D_006E7BFC->header.parts[ent->partIndex], 1);
                if (stopAfterStart) {
                    s80->stopMode = PPP_STOP_REQUESTED;
                }
                goto run_part; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
    }
    pppFpPointLightProc();
    dbg = FFXIsDebug();
    used = (s32)D_006A3BCC - (s32)D_003708E8;
    if (dbg != 0 && used > D_003708D4) {
        func_002EF240(D_00574060, used / 1024);
        BREAK();
    }
    D_003708D8 = used;
    if (used > D_003708DC) {
        D_003708DC = used;
    }
    D_006A3BCC = 0;
    tot = D_006E7BD0.main.used + D_006E7BD0.sub.used;
    sz = pppFpGetHeapSize();
    D_003708E0 = tot;
    if (tot > D_003708E4) {
        D_003708E4 = tot;
    }
    if (dbg != 0) {
        op_heap_display_set_par(used, D_003708D4, 0x601);
        op_heap_display_set_par(tot, sz, 0x603);
    }
}


void pppFpFree(void) {
    s32 i;

    op_fp_effect_free();
    if (D_006E7BFC != 0) {
        D_006A3924 = &D_006E7BD0;
        for (i = 0; i < D_006E7BFC->header.count; i++) {
            D_006A3924 = &D_006E7BD0;
            _pppAllFreePObject(&D_006E3BD0[i]);
        }
        D_006E7BFC = 0;
    }
    if (D_003708EC != 0) {
        user_free(D_003708EC, 8);
        D_003708EC = 0;
    }
    if (D_003708E8 != 0) {
        user_free(D_003708E8, 0xB);
        D_003708E8 = 0;
    }
    pppFpPointLightDispose();
}

void pppFpIDon(int arg)
{
    u16 id = arg;
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
        D_006A3924 = &D_006E7BD0;
        while (--n != -1) {
            if (e->effectId == id) {
                D_006A3924 = &D_006E7BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E7C00;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E7C00;
        while (--n != -1) {
            if (e->effectId == id) {
                s->flags |= FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void func_00269B08(u16 id)
{
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    D_003708B8 = a0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    info = D_006E7BFC;
    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
        t = D_006E7C00;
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
    FpPdtTbl *info = D_006E7BFC;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
        D_006A3924 = &D_006E7BD0;
        while (--n != -1) {
            if (e->effectId != 0) {
                D_006A3924 = &D_006E7BD0;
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

    if (snapshot != 0 && D_006E7BFC != 0) {
        out = snapshot->packed;
        attachment = D_006E7C00;
        entry = D_006E7BFC->ents;
        bit = 0;
        n = D_006E7BFC->header.count;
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

    if (snapshot != 0 && D_006E7BFC != 0) {
        attachment = D_006E7C00;
        n = D_006E7BFC->header.count;
        entry = D_006E7BFC->ents;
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

    func_002EF240(D_00574088);
    func_002EF240(D_005740A8, D_003708B8 ? D_005740B8 : D_005740C0);
    func_002EF240(D_005740C8);
    func_002EF240(D_005740F8);
    if (D_006E7BFC != 0) {
        n = D_006E7BFC->header.count;
        s = D_006E3BD0;
        e = D_006E7BFC->ents;
        w = D_006E7C00;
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
            func_002EF240(D_00574168, i, e->effectId, e->secondaryId, D_003708F0[st], (flags & FP_HIDDEN) ? D_005740C0 : D_00574190,
                          D_00370900[kind], w->target.raw, w->boneIndex, flags);
            e++;
            s++;
            w++;
            i++;
        }
    }
    func_002EF240(D_00574198);
}

u16 pppFpGetMngCnt(void) {
    return D_006E7BFC->header.count;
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
    info = D_006E7BFC;
    if (info != 0) {
        n = info->header.count;
        s = D_006E3BD0;
        t = D_006E7C00;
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

    if (D_003708C0 > 0) {
        Ch_HandleRewind();
        while ((c = Ch_HandleGetNext()) != 0) {
            Ch_PLightSetEnable(c, D_003708C4);
        }
    }
}

void pppFpPointLightInit(void) {
    D_003708BC = 0;
    D_003708C4 = 0;
}

extern char D_005741B8[];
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
    s32 cur = D_003708C0;
    s32 i;
    PLightSave *buf;

    if (cur < D_003708BC) {
        buf = 0;
        if (cur > 0) {
            buf = (PLightSave *)user_malloc(cur * sizeof(PLightSave), 0xB, D_005741B8, 0);
            for (i = 0; i < cur; i++) {
                Sg_PLightGetPos(i, &buf[i].x, &buf[i].y, &buf[i].z);
                buf[i].rad = Sg_PLightGetRadius(i);
                Sg_PLightGetColor(i, &buf[i].r, &buf[i].g, &buf[i].b);
                buf[i].light = Sg_PLightGetLight(i);
                buf[i].atten = (float)((s32 (*)(s32))Sg_PLightGetAttenuation)(i);
            }
            func_0010D720();
        }
        Sg_PLightAllocate(D_003708BC);
        D_003708C0 = D_003708BC;
        for (i = 0; i < cur; i++) {
            ((void (*)(int, float, float, float, float, int, int, int, int))Sg_PLightDefine)(
                i, buf[i].x, buf[i].y, buf[i].z, buf[i].rad, buf[i].r, buf[i].g, buf[i].b, buf[i].light);
            ((void (*)(s32, double))Sg_PLightSetAttenuation)(i, (double)buf[i].atten);
        }
        for (; i < D_003708BC; i++) {
            Sg_PLightSetEnable(i, 0);
        }
        if (buf != 0) {
            user_free(buf, 0xB);
        }
    } else {
        for (i = D_003708BC; i < D_003708C0; i++) {
            Sg_PLightSetEnable(i, 0);
        }
    }
    pppFpPointLightEnableAllChr();
}

void pppFpPointLightDispose(void)
{
    if (D_003708C0 > 0) {
        func_0010D720();
        D_003708C0 = 0;
    }
}

void Fp_RestartGroup(u16 id)
{
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
        D_006A3924 = &D_006E7BD0;
        while (--n != -1) {
            if (e->secondaryId == id) {
                D_006A3924 = &D_006E7BD0;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E7C00;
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
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    ParticleAttachment *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E7C00;
        while (--n != -1) {
            if (e->secondaryId == id) {
                s->flags |= FP_HIDDEN;
            }
            e++;
            s++;
        }
    }
}

void func_0026A900(u16 id)
{
    FpPdtTbl *info = D_006E7BFC;
    FpPdtEntry *e;
    Slot80 *s;
    int n;

    if (info != 0) {
        n = info->header.count;
        e = info->ents;
        s = D_006E3BD0;
        while (--n != -1) {
            if (e->effectId == id) {
                s->currentTime = 0;
            }
            e++;
            s++;
        }
    }
}

void func_0026A958(void)
{
    Slot80 *s;
    int n;

    if (D_006E7BFC != 0) {
        n = D_006E7BFC->header.count;
        s = D_006E3BD0;
        while (--n != -1) {
            s->status = 0;
            s++;
        }
    }
}
