/* tu_160 0x19a708-0x19bad8: low; rcbgFP (config/tu_map.tsv) */
#define rcbgFPm173Start _hdr_rcbgFPm173Start
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_fx_ext.h"
#include "vu0.h"
#undef rcbgFPm173Start

void rcbgSetWorldMatrix(void *dst) {
    sceVu0CopyMatrix(g_RcbgWorldMatrix, dst);
}

void rcbgSetClipMatrix(float a, float b, float c, float d, float e) {
    sceVu0UnitMatrix(D_00313910);
    D_00313910[15] = 0;
    D_00313910[11] = 1.0f;
    D_00313910[0] = (c + c) / a;
    D_00313910[5] = (c + c) / b;
    D_00313910[10] = (e + d) / (e - d);
    D_00313910[14] = e * -2.0f * d / (e - d);
}

void rcbgSetClipMatrixFromScreen(void) {
    rcbgSetClipMatrix(512.0f / ms_screen[0].f10, 416.0f / ms_screen[0].f14, ms_screen[0].f1C, ms_screen[0].f08, ms_screen[0].f0C);
}

void rcbgUpdateMatrix(void) {
    sceVu0MulMatrix(g_RcbgViewWorldMatrix, D_003142A0, g_RcbgWorldMatrix);
    sceVu0MulMatrix(g_RcbgClipWorldMatrix, D_00313910, g_RcbgViewWorldMatrix);
    sceVu0MulMatrix(g_RcbgScreenWorldMatrix, g_ScreenMatrix, g_RcbgViewWorldMatrix);
}

int rcbgClipVertex(char *m, char *v, int n) {
    register int f __asm__("$2");
    int c;

    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)"
                     :
                     : "r"(m)
                     : "memory");
    f = 0x3F;
loop:
    __asm__ volatile("lqc2     $vf8, 0(%2)\n"
                     "addi     %0, %0, 0x10\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "vclipw.xyz $vf9, $vf9w\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "cfc2.ni  %1, $vi18"
                     : "+r"(v), "=r"(c)
                     : "r"(v)
                     : "memory");
    f &= c;
    if (f != 0) {
        __asm__ volatile("addi %0, %0, -1" : "+r"(n));
        if (n > 0) {
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return f;
}

void rcbgFPmGetMatrix(FieldParticleEntry *e, void *sub)
{
    float v[4];
    float k = 11.3777781f; /* 0x41360B61 */
    Vec4 *p = &e->rotation;
    int ki;

    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%3)"
                     : "=&r"(ki)
                     : "f"(k), "r"(p), "r"(v)
                     : "memory");
    sceVu0UnitMatrix(sub);
    rcMat4fSetScaleVec3f(sub, &e->scale);
    op_rt_m_yxz(sub, sub, v, &e->position);
}

void rcbgFPmGetElemMatrix(float *v, Chr *chr, int i)
{
    int k;

    Ch_ElemGetMatrix(chr, i, v);
    k = 0x41200000; /* 10.0f */
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(v) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(k));
    __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(v) : "memory");
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(v + 4) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(k));
    __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(v + 4) : "memory");
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(v + 8) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(k));
    __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(v + 8) : "memory");
}

int rcbgFPmStartList(FieldParticleEntry *e, int n) {
    ParticleAttachment *obj;
    int i;
    int ok = 0;

    for (i = 0; i < n; i++, e++) {
        pppFpGetMngPtr(e->id, 0, &obj);
        if (obj == 0) {
            return ok;
        }
        pppFpResetStick(e->id);
        switch (e->type) {
        case 1:
            pppFpSetStickChr(e->id, rcefGetChrHandle(e->arg), e->arg2);
            break;
        case 2:
            pppFpSetStickMap(e->id, e->arg);
            break;
        case 3:
        case 4:
            obj->flags |= FP_ATTACH_LOCAL;
            break;
        case 5:
            obj->flags |= FP_USE_MATRIX;
            break;
        }
        obj->flags |= FP_NORMALIZE_BASIS | FP_EXTRACT_SCALE;
        rcbgFPmGetMatrix(e, obj->mtx);
        if (e->active) {
            pppFpIDon((u16)e->id);
        } else {
            pppFpIDoff(e->id);
        }
        ok = 1;
    }
    return ok;
}

W3Obj *rcbgFpGetWork(int id, int i, int j)
{
    Slot80 *s;
    ScriptWork *m;
    T6_PrDef *h;
    T6_PrEnt *e;
    u8 *r = 0;

    pppFpGetMngPtr(id, &s, 0);
    if (s != 0) {
        m = s->list;
        if (m != 0 && m->cls != 0) {
            h = m->cls->def;
            if (h != 0) {
                e = &h->ent[i];
                if (e != 0) {
                    r = (u8 *)m->data + DISC_PTR(s32, e->slot)[j];
                }
            }
        }
    }
    return (W3Obj *)r;
}

W3Obj *rcbgFpGetWork2(int id, int n, int i, int j)
{
    Slot80 *s;
    ScriptWork *m;
    T6_PrDef *h;
    T6_PrEnt *e;
    int k;
    u8 *r = 0;

    pppFpGetMngPtr(id, &s, 0);
    if (s != 0) {
        m = s->list;
        for (k = 0; k < n; k++) {
            if (m != 0) {
                m = m->next;
            }
        }
        if (m != 0 && m->cls != 0) {
            h = m->cls->def;
            if (h != 0) {
                e = &h->ent[i];
                if (e != 0) {
                    r = (u8 *)m->data + DISC_PTR(s32, e->slot)[j];
                }
            }
        }
    }
    return (W3Obj *)r;
}

void *rcbgFPm097New(void) {
    void *p = _rcAlloc(0x40, g_RcbgFPSrcFileName, 0x14C);

    rcbgFPm097Init(p);
    return p;
}

void rcbgFPm097Delete(void *p) {
    rcbgFPm097Fini(p);
    _rcFree(p);
}

void rcbgFPm097Init(R2Vt2 *o) {
    func_002EF0D0(o, 0, 0x40);
    o->id = 0x20008;
    o->p4 = (u8 *)rcbgFPm097New + 0x40; /* DEBT(CAST) */
    o->p8 = (u8 *)rcbgFPm097Fini + 8; /* DEBT(CAST) */
    o->pC = 0;
}

void rcbgFPm097Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm097List[9];
struct FPm097;
void rcbgFPm097Proc001(struct FPm097 *o);
void rcbgFPm097Proc000(R2Vt2 *arg0) {
    if (rcbgFPmStartList(g_RcbgFPm097List, 9) != 0) {
        arg0->p8 = rcbgFPm097Proc001;
    }
}

typedef struct FPm097 {
    int id;
    void *p4;
    void *p8;
    void *pC;
    int w10;
    float f14;
    R2Obj19B1 a;
    R2Obj19B1 b;
} FPm097;

Chr *rcuiMotionProc(int a0);
void rcbgFpFadeInit(R2Obj19B1 *o, int a, int b, float f);
void rcbgFPm097shibukiProc(R2Obj19B1 *o);

void rcbgFPm097Proc001(FPm097 *o)
{
    float m0[16];
    float m1[16];
    float rot[4];
    float zero3[4];
    float ma[16];
    float me[16];
    float m120[16];
    float m160[16];
    ParticleAttachment *mng;
    FieldParticleEntry *e;
    Chr *chr;
    float *ang;
    float *pos;
    float *ma_row3;
    float *m120_row3;
    float *m160_row3;
    R2Obj19B1 *pb;
    R2Obj19B1 *pa;
    float zero;
    float f; /* the angle scale, then the chr height term: one variable, so the scale constant sits in an FPU register */
    int i;

    if (o->w10 == 0) {
        e = g_RcbgFPm097List;
        for (i = 0; i < 9; i++, e++) {
            if (e->type == 4) {
                chr = rcuiMotionProc(e->arg);
                if (chr != 0) {
                    pppFpIDon((u16)e->id);
                    if (o->w10 == 0) {
                        rcbgFPmGetElemMatrix(ma, chr, e->arg2);
                        o->f14 = 0.0f;
                        o->w10 = 1;
                    }
                }
            }
        }
        if (o->w10 != 0) {
            rcbgFpFadeInit(&o->a, 1, 0x1E, -0.15f);
            rcbgFpFadeInit(&o->b, 4, 0x1E, 0.15f);
        }
    }
    ang = Yn_SeaGetAng();
    pos = Yn_SeaGetPos();
    if (ang != 0 && pos != 0) {
        {
            float *pv = rot;
            f = 651.8986f;
            __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                             "qmtc2.ni %2, $vf30\n"
                             "vmulx.xyz $vf31, $vf31, $vf30x\n"
                             "sqc2     $vf31, 0(%0)"
                             :
                             : "r"(pv), "r"(ang), "r"(f)
                             : "memory");
            zero = 0.0f;
            pa = &o->a;
            pb = &o->b;
            rot[0] = rot[1] = zero;
            sceVu0UnitMatrix(m0);
            op_rt_m_yxz(m0, m0, pv, pos);
        }
        ma_row3 = &ma[12];
        m120_row3 = &m120[12];
        m160_row3 = &m160[12];
        zero3[0] = zero3[1] = zero3[2] = zero;
        e = g_RcbgFPm097List;
        for (i = 0; i < 9; i++) {
            switch (e->type) {
            case 4:
                pppFpGetMngPtr(e->id, 0, &mng);
                if (mng != 0) {
                    chr = rcuiMotionProc(e->arg);
                    if (chr != 0) {
                        sceVu0UnitMatrix(ma);
                        RC_VEC4_COPY(ma_row3, &e->position);
                        ma[15] = 1.0f;
                        {
                            Vec4 *src = &e->rotation;
                            float *dst = rot;
                            __asm__ volatile("lqc2 $vf31, 0(%1)" : : "r"(dst), "r"(src), "r"(11.3777781f) : "memory");
                            __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(11.3777781f));
                            __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
                            __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(dst) : "memory");
                        }
                        f = Ch_GetRot(chr) * 651.8986f + 1024.0f;
                        rot[1] = rot[1] - f;
                        {
                            float z = 0.0f; /* a second zero ($f21), loaded inside the loop */
                            rot[0] = rot[2] = z;
                        }
                        rcMat4fSetScaleVec3f(me, &e->scale);
                        op_rt_m_yxz(me, me, rot, zero3);
                        rcbgFPmGetElemMatrix(m160, chr, e->arg2);
                        m160[13] = o->f14;
                        sceVu0UnitMatrix(m120);
                        VU0_RELOAD_FIRST_A0(m120_row3); /* DEBT(REG) */
                        VU0_COPY_VEC_VF31(m120_row3, m160_row3);
                        sceVu0MulMatrix(m160, me, ma);
                        sceVu0MulMatrix(m160, m120, m160);
                        sceVu0MulMatrix(m160, m0, m160);
                        sceVu0CopyMatrix(mng->mtx, m160);
                    }
                }
                break;
            case 3:
                pppFpGetMngPtr(e->id, 0, &mng);
                if (mng != 0) {
                    rcbgFPmGetMatrix(e, m1);
                    sceVu0MulMatrix(mng->mtx, m0, m1);
                }
                break;
            }
            e++;
        }
        rcbgFPm097shibukiProc(pa);
        rcbgFPm097shibukiProc(pb);
    }
}

void rcbgFpFadeInit(R2Obj19B1 *o, int a, int b, float f) {
    pppFpIDdispOff(a & 0xFFFF);
    o->w4 = a;
    o->f8 = f;
    o->wC = b;
    o->w0 = 0;
    o->w10 = 0;
}

void rcbgFPm097shibukiProc(R2Obj19B1 *o)
{
    float mtx[16];
    ParticleAttachment *mng;
    float *sea = Yn_SeaGetAng();
    float ratio = 0.0f;
    FieldParticleEntry *ent;

    switch (o->w0) {
    case 0:
        if ((o->f8 < 0.0f && sea[2] < o->f8) || (o->f8 > 0.0f && o->f8 < sea[2])) {
            pppFpIDdispOn((u16)o->w4);
            pppFpIDon((u16)o->w4);
            o->w0 = 1;
        }
        break;
    case 1:
        o->w10++;
        ratio = (float)o->w10 / (float)o->wC;
        if (o->w10 >= o->wC) {
            o->w0 = 2;
        }
        break;
    case 2:
        ratio = 1.0f;
        if ((o->f8 < 0.0f && o->f8 < sea[2]) || (o->f8 > 0.0f && sea[2] < o->f8)) {
            o->w0 = 3;
        }
        break;
    case 3:
        o->w10--;
        ratio = (float)o->w10 / (float)o->wC;
        if (o->w10 <= 0) {
            pppFpIDdispOff((u16)o->w4);
            pppFpIDoff((u16)o->w4);
            o->w0 = 0;
        }
        break;
    }
    /* DEBT(CAST): one-based table addressing relocates against the preceding matrix. */
    ent = (FieldParticleEntry *)((u8 *)g_RcbgClipWorldMatrix + o->w4 * sizeof(*ent));
    ent->scale.y = ratio;
    rcbgFPmGetMatrix(ent, mtx);
    pppFpGetMngPtr(ent->id, 0, &mng);
    if (mng != 0) {
        sceVu0CopyMatrix(mng->mtx, mtx);
    }
}

void *rcbgFPm173New(void) {
    void *p = _rcAlloc(0x28, g_RcbgFPSrcFileName, 0x25A);

    rcbgFPm173Init(p);
    return p;
}

void rcbgFPm173Delete(void *p) {
    rcbgFPm173Fini(p);
    _rcFree(p);
}

void rcbgFPmRestart(int id, Chr *chr, int bone)
{
    ParticleAttachment *obj;

    pppFpGetMngPtr(id, 0, &obj);
    if (obj != 0) {
        obj->flags |= FP_USE_MATRIX;
        pppFpIDon((u16)id);
        Ch_ElemGetMatrix(chr, bone, obj->mtx);
    }
}

void rcbgFPm173Init(R2Vt2 *o) {
    func_002EF0D0(o, 0, 0x28);
    o->id = 0x20008;
    o->p4 = (u8 *)rcbgFPm173New + 0x40; /* DEBT(CAST) */
    o->p8 = (u8 *)rcbgFPm173Fini + 8; /* DEBT(CAST) */
    o->pC = 0;
}

void rcbgFPm173Fini(void *p)
{
}

void rcbgFPm173Proc(V2Obj7C *o)
{
    if (o->active != 0) {
        switch (o->state) {
        case 0:
            rcbgFPm173ProcJect(o);
            break;
        case 1:
            rcbgFPm173ProcKonjyo(o);
            break;
        case 2:
            rcbgFPm173ProcState2(o);
            break;
        case 3:
            rcbgFPm173ProcKieru(o);
            break;
        }
        o->time++;
    }
}

void rcbgFPm173ProcJect(V2Obj7C *o)
{
    switch (o->time) {
    case 0x25:
        rcbgFPmRestart(0x53, o->chr, 0x2F);
        break;
    case 0x82:
        pppFpSetStickChr(0x54, o->chr, 2);
        pppFpIDon(0x54);
        break;
    case 0xC8:
        pppFpIDoff(0x54);
        break;
    case 0x100:
        rcbgFPmRestart(0x55, o->chr, 0x5D);
        o->active = 0;
        break;
    }
}

void rcbgFPm173ProcKonjyo(V2Obj7C *o)
{
    switch (o->time) {
    case 0:
        pppFpSetStickChr(0x58, o->chr, 2);
        pppFpIDon(0x58);
        break;
    case 50:
        pppFpSetStickChr(0x59, o->chr, 0x35);
        pppFpIDon(0x59);
        o->active = 0;
        break;
    }
}

void rcbgFPm173ProcState2(V2Obj7C *o) {
    if (o->time == 0x7C) {
        rcbgFPmRestart(0x4E, o->chr, Ch_OptposGetElement(o->chr, 8, 0));
        o->active = 0;
    }
}

void rcbgFPm173ProcKieru(V2Obj7C *o)
{
    float v0[4];
    float v1[4];
    float pos[4];
    int t0 = 0x4B;
    int t1 = 0x96;

    if (o->time >= t0) {
        if (o->time == t0) {
            Ch_ElemGetPos(o->chr, 0, 0, v0);
            Ch_OptposGet((Chr *)o->chr, 6, v1);
            pppFpSetStickChr(0x61, o->chr, 0);
            pppFpIDon(0x61);
        }
        pos[1] = v1[1] - v0[1] * 0.1f;
        pos[0] = pos[2] = pos[3] = 0.0f;
        pppFpSetStickPos(0x61, pos);
        if (o->time == t1) {
            o->active = 0;
        }
    }
}

Chr *AtelGetEventCharHandleFromID(int id);
void rcbgFPm173Start(void *p, s32 arg1, s32 arg2, s32 arg3) {
    V2Obj7C *arg0 = p;
    Chr *temp_2;

    arg0->chr = AtelGetEventCharHandleFromID(arg1);
    temp_2 = AtelGetEventCharHandleFromID(arg2);
    arg0->state = arg3;
    arg0->chr2 = temp_2;
    arg0->time = 0;
    arg0->active = 1;
    arg0->done = 0;
}

void rcbgFPm173End(void *p) {
    V2Obj7C *o = p;

    o->done = 1;
}

void *rcbgFPm565New(void) {
    void *p = _rcAlloc(0x10, g_RcbgFPSrcFileName, 0x3A3);

    rcbgFPm565Init(p);
    return p;
}

void rcbgFPm565Delete(void *p) {
    rcbgFPm565Fini(p);
    _rcFree(p);
}

void rcbgFPm565Init(R2Vt2 *o) {
    func_002EF0D0(o, 0, 0x10);
    o->id = 0x20008;
    o->p4 = (u8 *)rcbgFPm565New + 0x40; /* DEBT(CAST) */
    o->p8 = (u8 *)rcbgFPm565Fini + 8; /* DEBT(CAST) */
    o->pC = 0;
}

void rcbgFPm565Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm565List[3];
void rcbgFPm565Proc001(void);
void rcbgFPm565Proc000(R2Vt2 *arg0) {
    if (rcbgFPmStartList(g_RcbgFPm565List, 3) != 0) {
        arg0->p8 = rcbgFPm565Proc001;
    }
}

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    u8 pad14[0xA4];
    float fB8;
    u8 padBC[0x8];
    float fC4;
    u8 padC8[0x1D];
    u8 bE5;
} FpWork565;


void rcbgFPm565Proc001(void) {
    float sp00[16];
    Slot80 *mng;
    ParticleAttachment *obj;
    void *m;
    FpWork565 *p1;
    FpWork565 *p2;
    FieldParticleEntry *e;
    int i;

    m = (void *)Yn_SeaGetMatrix();
    if (m != 0) {
        p1 = (FpWork565 *)rcbgFpGetWork(0x5A, 6, 2);
        p2 = (FpWork565 *)rcbgFpGetWork2(0x5A, 1, 6, 2);
        if (p1 != 0 && p2 != 0) {
            sceVu0CopyMatrix(p1, m);
            p1->bE5 = 1;
            sceVu0CopyMatrix(sp00, m);
            sp00[12] = sp00[13] = sp00[14] = 0.0f;
            p2->f04 = 32768.0f - p1->fB8;
            p2->f10 = 32768.0f - p1->fC4;
            e = g_RcbgFPm565List;
            for (i = 0; i < 3; i++, e++) {
                if (e->type == 5) {
                    pppFpGetMngPtr(e->id, &mng, &obj);
                    if (mng != 0) {
                        pppSetMatrix(mng);
                        sceVu0MulMatrix(obj->mtx, m, g_pppWorldMatrix);
                    }
                }
            }
            yiSetMatrixDObj(10, sp00);
        }
    }
}
