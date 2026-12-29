/* tu_160 0x19a708-0x19bad8: low; rcbgFP (config/tu_map.tsv) */
/* Runs the field particles of four maps. For maps 97, 565 and 566 it starts a table of particles and keeps them on
 * the moving sea: on 97 also at bones of characters, with two spray effects switched by the roll of the sea. For map
 * 173 it plays four timed particle sequences on an event character, started by a script command. rcbgMain.c adds the
 * object of the map to the scene. Also here: the world, clip and screen matrices for the background models. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/rc_vu0.h"
#include "ffx/particle_sea.h"

void rcbgSetWorldMatrix(void *source) {
    sceVu0CopyMatrix(g_RcbgWorldMatrix, source);
}

void rcbgSetClipMatrix(float width, float height, float distance, float nearZ, float farZ) {
    sceVu0UnitMatrix(g_RcbgClipMatrix);
    g_RcbgClipMatrix[15] = 0;
    g_RcbgClipMatrix[11] = 1.0f;
    g_RcbgClipMatrix[0] = (distance + distance) / width;
    g_RcbgClipMatrix[5] = (distance + distance) / height;
    g_RcbgClipMatrix[10] = (farZ + nearZ) / (farZ - nearZ);
    g_RcbgClipMatrix[14] = farZ * -2.0f * nearZ / (farZ - nearZ);
}

void rcbgSetClipMatrixFromScreen(void) {
    rcbgSetClipMatrix(512.0f / ms_screen[0].f10, 416.0f / ms_screen[0].f14, ms_screen[0].f1C, ms_screen[0].f08, ms_screen[0].f0C);
}

void rcbgUpdateMatrix(void) {
    sceVu0MulMatrix(g_RcbgViewWorldMatrix, ms_camera_matrix, g_RcbgWorldMatrix);
    sceVu0MulMatrix(g_RcbgClipWorldMatrix, g_RcbgClipMatrix, g_RcbgViewWorldMatrix);
    sceVu0MulMatrix(g_RcbgScreenWorldMatrix, g_ScreenMatrix, g_RcbgViewWorldMatrix);
}

/* The clip flags that the next n vertices have in common with `flags`; 0 as soon as there are none left. */
static inline int rcbgClipRest(char *v, int n, int flags) {
    VU0_CLIP_NEXT(v, flags);
    if (flags != 0) {
        MIPS_ADDI(n, -1);
        if (n > 0) {
            return rcbgClipRest(v, n, flags);
        }
    }
    return flags;
}

int rcbgClipVertex(char *matrix, char *vertices, int count) {
    vu0_clip_begin(matrix);
    return rcbgClipRest(vertices, count, 0x3F);
}

void rcbgFPmGetMatrix(FieldParticleEntry *entry, void *matrix)
{
    float angles[4];
    float k = 11.3777781f; /* 0x41360B61 */
    Vec4 *p = &entry->rotation;
    int ki;

    RC_VEC3_SCALE_F(angles, p, k, ki);
    sceVu0UnitMatrix(matrix);
    rcMat4fSetScaleVec3f(matrix, &entry->scale);
    op_rt_m_yxz(matrix, matrix, angles, &entry->position);
}

void rcbgFPmGetElemMatrix(float *matrix, Chr *chr, int element)
{
    int k;

    Ch_ElemGetMatrix(chr, element, matrix);
    k = 0x41200000; /* 10.0f */
    RC_VEC3_SCALE_INPLACE(matrix, k);
    RC_VEC3_SCALE_INPLACE(matrix + 4, k);
    RC_VEC3_SCALE_INPLACE(matrix + 8, k);
}

int rcbgFPmStartList(FieldParticleEntry *e, int count) {
    ParticleAttachment *obj;
    int i;
    int ok = 0;

    for (i = 0; i < count; i++, e++) {
        pppFpGetMngPtr(e->id, 0, &obj);
        if (obj == 0) {
            return ok;
        }
        pppFpResetStick(e->id);
        switch (e->type) {
        case 1:
            pppFpSetStickChr(e->id, rcefGetChrHandle(e->targetId), e->element);
            break;
        case 2:
            pppFpSetStickMap(e->id, e->targetId);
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

void *rcbgFpGetWork(int id, int entry, int block)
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
                e = &h->ent[entry];
                if (e != 0) {
                    r = (u8 *)m->data + DISC_PTR(s32, e->slot)[block];
                }
            }
        }
    }
    return r;
}

void *rcbgFpGetWork2(int id, int instance, int entry, int block)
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
        for (k = 0; k < instance; k++) {
            if (m != 0) {
                m = m->next;
            }
        }
        if (m != 0 && m->cls != 0) {
            h = m->cls->def;
            if (h != 0) {
                e = &h->ent[entry];
                if (e != 0) {
                    r = (u8 *)m->data + DISC_PTR(s32, e->slot)[block];
                }
            }
        }
    }
    return r;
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

void rcbgFPm097Proc000(RcbgObject *object);
void rcbgFPm097Init(RcbgObject *o) {
    memset(o, 0, 0x40);
    o->id = 0x20008;
    o->dtor = (void (*)(RcbgObject *))rcbgFPm097Delete;
    o->update = rcbgFPm097Proc000;
    o->draw = 0;
}

void rcbgFPm097Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm097List[9];
struct FPm097;
void rcbgFPm097Proc001(struct FPm097 *o);
void rcbgFPm097Proc000(RcbgObject *object) {
    if (rcbgFPmStartList(g_RcbgFPm097List, 9) != 0) {
        object->update = (void (*)(RcbgObject *))rcbgFPm097Proc001;
    }
}

typedef struct FPm097 {
    int id;
    void *p4;
    void *p8;
    void *pC;
    int sprayReady;
    float elementY;
    RcbgSprayFade negativeRoll;
    RcbgSprayFade positiveRoll;
} FPm097;

Chr *rcuiMotionProc(int characterId);
void rcbgFpFadeInit(RcbgSprayFade *o, int particleId, int duration, float rollThreshold);
void rcbgFPm097shibukiProc(RcbgSprayFade *o);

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
    RcbgSprayFade *positive;
    RcbgSprayFade *negative;
    float zero;
    float f; /* the angle scale, then the chr height term: one variable, so the scale constant sits in an FPU register */
    int i;

    if (o->sprayReady == 0) {
        e = g_RcbgFPm097List;
        for (i = 0; i < 9; i++, e++) {
            if (e->type == 4) {
                chr = rcuiMotionProc(e->targetId);
                if (chr != 0) {
                    pppFpIDon((u16)e->id);
                    if (o->sprayReady == 0) {
                        rcbgFPmGetElemMatrix(ma, chr, e->element);
                        o->elementY = 0.0f;
                        o->sprayReady = 1;
                    }
                }
            }
        }
        if (o->sprayReady != 0) {
            rcbgFpFadeInit(&o->negativeRoll, 1, 0x1E, -0.15f);
            rcbgFpFadeInit(&o->positiveRoll, 4, 0x1E, 0.15f);
        }
    }
    ang = Yn_SeaGetAng();
    pos = Yn_SeaGetPos();
    if (ang != 0 && pos != 0) {
        {
            float *pv = rot;
            f = 651.8986f;
            RC_VEC3_SCALE(pv, ang, f);
            zero = 0.0f;
            negative = &o->negativeRoll;
            positive = &o->positiveRoll;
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
                    chr = rcuiMotionProc(e->targetId);
                    if (chr != 0) {
                        sceVu0UnitMatrix(ma);
                        RC_VEC4_COPY(ma_row3, &e->position);
                        ma[15] = 1.0f;
                        rc_vec3_scale(rot, &e->rotation, 11.3777781f);
                        f = Ch_GetRot(chr) * 651.8986f + 1024.0f;
                        rot[1] = rot[1] - f;
                        {
                            float z = 0.0f; /* a second zero ($f21), loaded inside the loop */
                            rot[0] = rot[2] = z;
                        }
                        rcMat4fSetScaleVec3f(me, &e->scale);
                        op_rt_m_yxz(me, me, rot, zero3);
                        rcbgFPmGetElemMatrix(m160, chr, e->element);
                        m160[13] = o->elementY;
                        sceVu0UnitMatrix(m120);
                        RC_VEC4_COPY(m120_row3, m160_row3);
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
        rcbgFPm097shibukiProc(negative);
        rcbgFPm097shibukiProc(positive);
    }
}

void rcbgFpFadeInit(RcbgSprayFade *o, int particleId, int duration, float rollThreshold) {
    pppFpIDdispOff(particleId & 0xFFFF);
    o->particleId = particleId;
    o->rollThreshold = rollThreshold;
    o->duration = duration;
    o->state = 0;
    o->elapsed = 0;
}

void rcbgFPm097shibukiProc(RcbgSprayFade *o)
{
    float mtx[16];
    ParticleAttachment *mng;
    float *sea = Yn_SeaGetAng();
    float ratio = 0.0f;
    FieldParticleEntry *ent;

    switch (o->state) {
    case 0:
        if ((o->rollThreshold < 0.0f && sea[2] < o->rollThreshold) || (o->rollThreshold > 0.0f && o->rollThreshold < sea[2])) {
            pppFpIDdispOn((u16)o->particleId);
            pppFpIDon((u16)o->particleId);
            o->state = 1;
        }
        break;
    case 1:
        o->elapsed++;
        ratio = (float)o->elapsed / (float)o->duration;
        if (o->elapsed >= o->duration) {
            o->state = 2;
        }
        break;
    case 2:
        ratio = 1.0f;
        if ((o->rollThreshold < 0.0f && o->rollThreshold < sea[2]) || (o->rollThreshold > 0.0f && sea[2] < o->rollThreshold)) {
            o->state = 3;
        }
        break;
    case 3:
        o->elapsed--;
        ratio = (float)o->elapsed / (float)o->duration;
        if (o->elapsed <= 0) {
            pppFpIDdispOff((u16)o->particleId);
            pppFpIDoff((u16)o->particleId);
            o->state = 0;
        }
        break;
    }
    ent = &g_RcbgFPm097List[o->particleId - 1];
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

void rcbgFPm173Init(RcbgObject *o) {
    memset(o, 0, 0x28);
    o->id = 0x20008;
    o->dtor = (void (*)(RcbgObject *))rcbgFPm173Delete;
    o->update = (void (*)(RcbgObject *))rcbgFPm173Proc;
    o->draw = 0;
}

void rcbgFPm173Fini(void *p)
{
}

void rcbgFPm173Proc(RcbgFPm173 *o)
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

void rcbgFPm173ProcJect(RcbgFPm173 *o)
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

void rcbgFPm173ProcKonjyo(RcbgFPm173 *o)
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

void rcbgFPm173ProcState2(RcbgFPm173 *o) {
    if (o->time == 0x7C) {
        rcbgFPmRestart(0x4E, o->chr, Ch_OptposGetElement(o->chr, 8, 0));
        o->active = 0;
    }
}

void rcbgFPm173ProcKieru(RcbgFPm173 *o)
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
void rcbgFPm173Start(void *p, s32 actorId, s32 secondActorId, s32 sequence) {
    RcbgFPm173 *effect = p;
    Chr *second;

    effect->chr = AtelGetEventCharHandleFromID(actorId);
    second = AtelGetEventCharHandleFromID(secondActorId);
    effect->state = sequence;
    effect->chr2 = second;
    effect->time = 0;
    effect->active = 1;
    effect->done = 0;
}

void rcbgFPm173End(void *p) {
    RcbgFPm173 *o = p;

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

void rcbgFPm565Proc000(RcbgObject *object);
void rcbgFPm565Init(RcbgObject *o) {
    memset(o, 0, 0x10);
    o->id = 0x20008;
    o->dtor = (void (*)(RcbgObject *))rcbgFPm565Delete;
    o->update = rcbgFPm565Proc000;
    o->draw = 0;
}

void rcbgFPm565Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm565List[3];
void rcbgFPm565Proc001(void);
void rcbgFPm565Proc000(RcbgObject *object) {
    if (rcbgFPmStartList(g_RcbgFPm565List, 3) != 0) {
        object->update = (void (*)(RcbgObject *))rcbgFPm565Proc001;
    }
}

/* Mirror the tiled surface's UV scroll on the simulated surface. Both
 * programs wrap their texture offsets at 32768 in pppYanagi. */

void rcbgFPm565Proc001(void) {
    Matrix4 orientation;
    Slot80 *mng;
    ParticleAttachment *obj;
    W3Whole *sea;
    YanagiGridWork *grid;
    YanagiSimulationWork *simulation;
    FieldParticleEntry *e;
    int i;

    sea = Yn_SeaGetMatrix();
    if (sea != 0) {
        grid = rcbgFpGetWork(0x5A, 6, 2);
        simulation = rcbgFpGetWork2(0x5A, 1, 6, 2);
        if (grid != 0 && simulation != 0) {
            sceVu0CopyMatrix(grid->matrix, sea);
            grid->useMatrix = 1;
            sceVu0CopyMatrix(orientation.m, sea);
            orientation.rows[3].x = orientation.rows[3].y = orientation.rows[3].z = 0.0f;
            simulation->u.offset = 32768.0f - grid->u.offset;
            simulation->v.offset = 32768.0f - grid->v.offset;
            e = g_RcbgFPm565List;
            for (i = 0; i < 3; i++, e++) {
                if (e->type == 5) {
                    pppFpGetMngPtr(e->id, &mng, &obj);
                    if (mng != 0) {
                        pppSetMatrix(mng);
                        sceVu0MulMatrix(obj->mtx, sea, g_pppWorldMatrix);
                    }
                }
            }
            yiSetMatrixDObj(10, orientation.flat);
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* The two calls to rcbgFPmStartList supply the entry counts. */
FieldParticleEntry g_RcbgFPm097List[9] PAL_DATA("map097") = {
    { 1, 1, -1, 2, 0, {0}, {80, 0, 280}, {0, 180, 50}, {0.5f, 0.7f, 0.8f} },
    { 2, 0, 0, 3, 1, {0}, {0, -4, 340}, {0, 180, 0}, {1.1f, 1.1f, 1.1f} },
    { 3, 1, -1, 2, 1, {0}, {0, 10, 310}, {0, 180, 0}, {1.2f, 1.2f, 1.2f} },
    { 4, 1, -1, 2, 0, {0}, {-80, 0, 280}, {0, 180, -50}, {0.5f, 0.7f, 0.8f} },
    { 5, 4209, 0, 4, 0, {0}, {-54, 0, -153}, {0, 18, 0}, {0.9f, 0.9f, 0.9f} },
    { 6, 4209, 0, 4, 0, {0}, {-81, 22.5f, -234}, {0, 18, 0}, {0.6f, 0.6f, 0.6f} },
    { 7, 0, 0, 3, 1, {0}, {50, -4, -135}, {0, 180, 0}, {0.2f, 0.2f, 0.2f} },
    { 8, 0, 0, 3, 1, {0}, {-50, -4, -135}, {0, 180, 0}, {0.2f, 0.2f, 0.2f} },
    { 9, 4209, 0, 4, 0, {0}, {-63, 0, 324}, {0, 18, 0}, {0.5f, 0.5f, 0.5f} }
};

FieldParticleEntry g_RcbgFPm565List[3] PAL_DATA("map565") = {
    { .id = 90, .type = 5, .active = 1, .scale = {1, 1, 1} },
    { .id = 91, .type = 5, .active = 1, .scale = {1, 1, 1} },
    { .id = 92, .type = 5, .active = 1, .scale = {1, 1, 1} }
};
#endif

#ifndef FFX_PARTIAL_EE
/* rcbgSetWorldMatrix and rcbgSetClipMatrix supply the two inputs used
 * alongside the camera and screen matrices in rcbgUpdateMatrix. */
float g_RcbgWorldMatrix[16] PAL_DATA("rcbg_world") = { 0 };
float g_RcbgViewWorldMatrix[16] PAL_DATA("rcbg_view_world") = { 0 };
float g_RcbgScreenWorldMatrix[16] PAL_DATA("rcbg_screen_world") = { 0 };
float g_RcbgClipMatrix[16] PAL_DATA("rcbg_clip") = { 0 };
float g_RcbgClipWorldMatrix[16] PAL_DATA("rcbg_clip_world") = { 0 };
#endif
