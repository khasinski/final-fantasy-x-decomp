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

enum FieldParticleAttachment {
    FP_TARGET_CHARACTER = 1,
    FP_TARGET_MAP,
    FP_TARGET_SEA,
    FP_TARGET_SEA_ELEMENT,
    FP_TARGET_MATRIX
};

enum { SPRAY_WAIT, SPRAY_GROW, SPRAY_HOLD, SPRAY_SHRINK };
enum { FP097_COUNT = 9, FP097_SPRAY_NEGATIVE = 1, FP097_SPRAY_POSITIVE = 4 };
enum { FP565_COUNT = 3, FP565_SEA = 90, FP565_PROPERTY = 6, FP565_BLOCK = 2 };

/* Map 173's script selects a sequence. The particle numbers below are
 * local to this map and the frame numbers run from the start of the cue. */
enum { FP173_JECT, FP173_KONJYO, FP173_OPT_POS, FP173_KIERU };
enum {
    FP173_OPT_POS_BURST = 78,
    FP173_JECT_FIRST = 83, FP173_JECT_LOOP, FP173_JECT_LAST,
    FP173_KONJYO_FIRST = 88, FP173_KONJYO_LAST,
    FP173_KIERU_FOLLOW = 97
};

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
    rcbgSetClipMatrix(512.0f / ms_screen[0].scaleX, 416.0f / ms_screen[0].scaleY, ms_screen[0].screenDepth, ms_screen[0].nearPlane, ms_screen[0].farPlane);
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
    Vec4 angles;
    float k = RC_ANGLE_PER_DEGREE;
    Vec4 *p = &entry->rotation;
    int ki;

    RC_VEC3_SCALE_F(&angles, p, k, ki);
    sceVu0UnitMatrix(matrix);
    rcMat4fSetScaleVec3f(matrix, &entry->scale.x);
    op_rt_m_yxz(matrix, matrix, &angles, &entry->position);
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

/* Stop at the first missing attachment. A partially started list still returns success. */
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
        case FP_TARGET_CHARACTER:
            pppFpSetStickChr(e->id, rcefGetChrHandle(e->targetId), e->element);
            break;
        case FP_TARGET_MAP:
            pppFpSetStickMap(e->id, e->targetId);
            break;
        case FP_TARGET_SEA:
        case FP_TARGET_SEA_ELEMENT:
            obj->flags |= FP_ATTACH_LOCAL;
            break;
        case FP_TARGET_MATRIX:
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

/* Each instance in the same slot can use a different property layout. */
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

typedef struct FPm097 {
    RcbgObject item;
    int sprayReady;
    float elementY;
    RcbgSprayFade negativeRoll;
    RcbgSprayFade positiveRoll;
} FPm097;

void *rcbgFPm097New(void) {
    void *p = _rcAlloc(sizeof(FPm097), g_RcbgFPSrcFileName, 332);

    rcbgFPm097Init(p);
    return p;
}

void rcbgFPm097Delete(void *p) {
    rcbgFPm097Fini(p);
    _rcFree(p);
}

void rcbgFPm097Proc000(RcbgObject *object);
void rcbgFPm097Init(RcbgObject *o) {
    memset(o, 0, sizeof(FPm097));
    o->id = RCBG_OBJ_FP_CONTROLLER;
    o->dtor = (void (*)(RcbgObject *))rcbgFPm097Delete;
    o->update = rcbgFPm097Proc000;
    o->draw = 0;
}

void rcbgFPm097Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm097List[FP097_COUNT];
void rcbgFPm097Proc001(FPm097 *o);
void rcbgFPm097Proc000(RcbgObject *object) {
    if (rcbgFPmStartList(g_RcbgFPm097List, FP097_COUNT) != 0) {
        object->update = (void (*)(RcbgObject *))rcbgFPm097Proc001;
    }
}

Chr *rcuiMotionProc(int characterId);
void rcbgFpFadeInit(RcbgSprayFade *o, int particleId, int duration, float rollThreshold);
void rcbgFPm097shibukiProc(RcbgSprayFade *o);

/* Follow sea roll and translation. Character-bound spray also follows
 * the element's horizontal position and compensates for character yaw. */
void rcbgFPm097Proc001(FPm097 *o)
{
    Matrix4 sea, local;
    Vec4 rot, origin;
    Matrix4 offset, scaledRotation, translation, world;
    ParticleAttachment *mng;
    FieldParticleEntry *e;
    Chr *chr;
    float *ang;
    float *pos;
    float *offsetRow;
    float *translationRow;
    float *worldRow;
    RcbgSprayFade *positive;
    RcbgSprayFade *negative;
    float zero;
    float angle; /* Reuse the conversion factor's register for the character yaw. */
    int i;

    if (o->sprayReady == 0) {
        e = g_RcbgFPm097List;
        for (i = 0; i < FP097_COUNT; i++, e++) {
            if (e->type == FP_TARGET_SEA_ELEMENT) {
                chr = rcuiMotionProc(e->targetId);
                if (chr != 0) {
                    pppFpIDon((u16)e->id);
                    if (o->sprayReady == 0) {
                        rcbgFPmGetElemMatrix(offset.flat, chr, e->element);
                        o->elementY = 0.0f;
                        o->sprayReady = 1;
                    }
                }
            }
        }
        if (o->sprayReady != 0) {
            rcbgFpFadeInit(&o->negativeRoll, FP097_SPRAY_NEGATIVE, 30, -0.15f);
            rcbgFpFadeInit(&o->positiveRoll, FP097_SPRAY_POSITIVE, 30, 0.15f);
        }
    }
    ang = Yn_SeaGetAng();
    pos = Yn_SeaGetPos();
    if (ang != 0 && pos != 0) {
        {
            Vec4 *pv = &rot;
            angle = RC_ANGLE_PER_RADIAN;
            RC_VEC3_SCALE(pv, ang, angle);
            zero = 0.0f;
            negative = &o->negativeRoll;
            positive = &o->positiveRoll;
            rot.x = rot.y = zero;
            sceVu0UnitMatrix(sea.m);
            op_rt_m_yxz(sea.m, sea.m, pv, pos);
        }
        offsetRow = offset.m[3];
        translationRow = translation.m[3];
        worldRow = world.m[3];
        origin.x = origin.y = origin.z = zero;
        e = g_RcbgFPm097List;
        for (i = 0; i < FP097_COUNT; i++) {
            switch (e->type) {
            case FP_TARGET_SEA_ELEMENT:
                pppFpGetMngPtr(e->id, 0, &mng);
                if (mng != 0) {
                    chr = rcuiMotionProc(e->targetId);
                    if (chr != 0) {
                        sceVu0UnitMatrix(offset.m);
                        RC_VEC4_COPY(offsetRow, &e->position);
                        offset.rows[3].w = 1.0f;
                        rc_vec3_scale(&rot, &e->rotation, RC_ANGLE_PER_DEGREE);
                        angle = Ch_GetRot(chr) * RC_ANGLE_PER_RADIAN + RC_QUARTER_TURN;
                        rot.y = rot.y - angle;
                        {
                            float z = 0.0f; /* a second zero ($f21), loaded inside the loop */
                            rot.x = rot.z = z;
                        }
                        rcMat4fSetScaleVec3f(scaledRotation.m, &e->scale.x);
                        op_rt_m_yxz(scaledRotation.m, scaledRotation.m, &rot, &origin);
                        rcbgFPmGetElemMatrix(world.flat, chr, e->element);
                        world.rows[3].y = o->elementY;
                        sceVu0UnitMatrix(translation.m);
                        RC_VEC4_COPY(translationRow, worldRow);
                        sceVu0MulMatrix(world.m, scaledRotation.m, offset.m);
                        sceVu0MulMatrix(world.m, translation.m, world.m);
                        sceVu0MulMatrix(world.m, sea.m, world.m);
                        sceVu0CopyMatrix(mng->mtx, world.m);
                    }
                }
                break;
            case FP_TARGET_SEA:
                pppFpGetMngPtr(e->id, 0, &mng);
                if (mng != 0) {
                    rcbgFPmGetMatrix(e, local.m);
                    sceVu0MulMatrix(mng->mtx, sea.m, local.m);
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
    o->state = SPRAY_WAIT;
    o->elapsed = 0;
}

/* The sign of the threshold selects which direction of roll triggers the spray. */
void rcbgFPm097shibukiProc(RcbgSprayFade *o)
{
    Matrix4 mtx;
    ParticleAttachment *mng;
    float *sea = Yn_SeaGetAng();
    float ratio = 0.0f;
    FieldParticleEntry *ent;

    switch (o->state) {
    case SPRAY_WAIT:
        if ((o->rollThreshold < 0.0f && sea[2] < o->rollThreshold) || (o->rollThreshold > 0.0f && o->rollThreshold < sea[2])) {
            pppFpIDdispOn((u16)o->particleId);
            pppFpIDon((u16)o->particleId);
            o->state = SPRAY_GROW;
        }
        break;
    case SPRAY_GROW:
        o->elapsed++;
        ratio = (float)o->elapsed / (float)o->duration;
        if (o->elapsed >= o->duration) {
            o->state = SPRAY_HOLD;
        }
        break;
    case SPRAY_HOLD:
        ratio = 1.0f;
        if ((o->rollThreshold < 0.0f && o->rollThreshold < sea[2]) || (o->rollThreshold > 0.0f && sea[2] < o->rollThreshold)) {
            o->state = SPRAY_SHRINK;
        }
        break;
    case SPRAY_SHRINK:
        o->elapsed--;
        ratio = (float)o->elapsed / (float)o->duration;
        if (o->elapsed <= 0) {
            pppFpIDdispOff((u16)o->particleId);
            pppFpIDoff((u16)o->particleId);
            o->state = SPRAY_WAIT;
        }
        break;
    }
    ent = &g_RcbgFPm097List[o->particleId - 1];
    ent->scale.y = ratio;
    rcbgFPmGetMatrix(ent, mtx.m);
    pppFpGetMngPtr(ent->id, 0, &mng);
    if (mng != 0) {
        sceVu0CopyMatrix(mng->mtx, mtx.m);
    }
}

void *rcbgFPm173New(void) {
    void *p = _rcAlloc(sizeof(RcbgFPm173), g_RcbgFPSrcFileName, 602);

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
    memset(o, 0, sizeof(RcbgFPm173));
    o->id = RCBG_OBJ_FP_CONTROLLER;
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
        case FP173_JECT:
            rcbgFPm173ProcJect(o);
            break;
        case FP173_KONJYO:
            rcbgFPm173ProcKonjyo(o);
            break;
        case FP173_OPT_POS:
            rcbgFPm173ProcState2(o);
            break;
        case FP173_KIERU:
            rcbgFPm173ProcKieru(o);
            break;
        }
        o->time++;
    }
}

void rcbgFPm173ProcJect(RcbgFPm173 *o)
{
    switch (o->time) {
    case 37:
        rcbgFPmRestart(FP173_JECT_FIRST, o->chr, 47);
        break;
    case 130:
        pppFpSetStickChr(FP173_JECT_LOOP, o->chr, 2);
        pppFpIDon(FP173_JECT_LOOP);
        break;
    case 200:
        pppFpIDoff(FP173_JECT_LOOP);
        break;
    case 256:
        rcbgFPmRestart(FP173_JECT_LAST, o->chr, 93);
        o->active = 0;
        break;
    }
}

void rcbgFPm173ProcKonjyo(RcbgFPm173 *o)
{
    switch (o->time) {
    case 0:
        pppFpSetStickChr(FP173_KONJYO_FIRST, o->chr, 2);
        pppFpIDon(FP173_KONJYO_FIRST);
        break;
    case 50:
        pppFpSetStickChr(FP173_KONJYO_LAST, o->chr, 53);
        pppFpIDon(FP173_KONJYO_LAST);
        o->active = 0;
        break;
    }
}

void rcbgFPm173ProcState2(RcbgFPm173 *o) {
    if (o->time == 124) {
        rcbgFPmRestart(FP173_OPT_POS_BURST, o->chr, Ch_OptposGetElement(o->chr, 8, 0));
        o->active = 0;
    }
}

void rcbgFPm173ProcKieru(RcbgFPm173 *o)
{
    Vec4 root, anchor, offset;
    int startFrame = 75;
    int endFrame = 150;

    if (o->time >= startFrame) {
        /* The original samples both vectors only at frame 75. Subsequent
         * calls read the same stack slots without initializing them. */
        if (o->time == startFrame) {
            Ch_ElemGetPos(o->chr, 0, 0, &root);
            Ch_OptposGet(o->chr, 6, &anchor);
            pppFpSetStickChr(FP173_KIERU_FOLLOW, o->chr, 0);
            pppFpIDon(FP173_KIERU_FOLLOW);
        }
        offset.y = anchor.y - root.y * 0.1f;
        offset.x = offset.z = offset.w = 0.0f;
        pppFpSetStickPos(FP173_KIERU_FOLLOW, &offset.x);
        if (o->time == endFrame) {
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
    void *p = _rcAlloc(sizeof(RcbgObject), g_RcbgFPSrcFileName, 931);

    rcbgFPm565Init(p);
    return p;
}

void rcbgFPm565Delete(void *p) {
    rcbgFPm565Fini(p);
    _rcFree(p);
}

void rcbgFPm565Proc000(RcbgObject *object);
void rcbgFPm565Init(RcbgObject *o) {
    memset(o, 0, sizeof(*o));
    o->id = RCBG_OBJ_FP_CONTROLLER;
    o->dtor = (void (*)(RcbgObject *))rcbgFPm565Delete;
    o->update = rcbgFPm565Proc000;
    o->draw = 0;
}

void rcbgFPm565Fini(void *p)
{
}

extern FieldParticleEntry g_RcbgFPm565List[FP565_COUNT];
void rcbgFPm565Proc001(void);
void rcbgFPm565Proc000(RcbgObject *object) {
    if (rcbgFPmStartList(g_RcbgFPm565List, FP565_COUNT) != 0) {
        object->update = (void (*)(RcbgObject *))rcbgFPm565Proc001;
    }
}

/* Mirror the tiled surface's UV scroll on the simulated surface. Both
 * programs wrap their texture offsets at 32768 in pppYanagi. */
void rcbgFPm565Proc001(void) {
    Matrix4 orientation;
    Slot80 *mng;
    ParticleAttachment *obj;
    Matrix4 *sea;
    YanagiGridWork *grid;
    YanagiSimulationWork *simulation;
    FieldParticleEntry *e;
    int i;

    sea = Yn_SeaGetMatrix();
    if (sea != 0) {
        grid = rcbgFpGetWork(FP565_SEA, FP565_PROPERTY, FP565_BLOCK);
        simulation = rcbgFpGetWork2(FP565_SEA, 1, FP565_PROPERTY, FP565_BLOCK);
        if (grid != 0 && simulation != 0) {
            sceVu0CopyMatrix(grid->matrix, sea);
            grid->useMatrix = 1;
            sceVu0CopyMatrix(orientation.m, sea);
            orientation.rows[3].x = orientation.rows[3].y = orientation.rows[3].z = 0.0f;
            simulation->u.offset = 32768.0f - grid->u.offset;
            simulation->v.offset = 32768.0f - grid->v.offset;
            e = g_RcbgFPm565List;
            for (i = 0; i < FP565_COUNT; i++, e++) {
                if (e->type == FP_TARGET_MATRIX) {
                    pppFpGetMngPtr(e->id, &mng, &obj);
                    if (mng != 0) {
                        pppSetMatrix(mng);
                        sceVu0MulMatrix(obj->mtx, sea, g_pppWorldMatrix);
                    }
                }
            }
            yiSetMatrixDObj(10, (Blk64 *)&orientation); /* copies eight doublewords */
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* The two calls to rcbgFPmStartList supply the entry counts. */
FieldParticleEntry g_RcbgFPm097List[FP097_COUNT] PAL_DATA("map097") = {
    { FP097_SPRAY_NEGATIVE, 1, -1, FP_TARGET_MAP, 0, {0}, {80, 0, 280}, {0, 180, 50}, {0.5f, 0.7f, 0.8f} },
    { 2, 0, 0, FP_TARGET_SEA, 1, {0}, {0, -4, 340}, {0, 180, 0}, {1.1f, 1.1f, 1.1f} },
    { 3, 1, -1, FP_TARGET_MAP, 1, {0}, {0, 10, 310}, {0, 180, 0}, {1.2f, 1.2f, 1.2f} },
    { FP097_SPRAY_POSITIVE, 1, -1, FP_TARGET_MAP, 0, {0}, {-80, 0, 280}, {0, 180, -50}, {0.5f, 0.7f, 0.8f} },
    { 5, 4209, 0, FP_TARGET_SEA_ELEMENT, 0, {0}, {-54, 0, -153}, {0, 18, 0}, {0.9f, 0.9f, 0.9f} },
    { 6, 4209, 0, FP_TARGET_SEA_ELEMENT, 0, {0}, {-81, 22.5f, -234}, {0, 18, 0}, {0.6f, 0.6f, 0.6f} },
    { 7, 0, 0, FP_TARGET_SEA, 1, {0}, {50, -4, -135}, {0, 180, 0}, {0.2f, 0.2f, 0.2f} },
    { 8, 0, 0, FP_TARGET_SEA, 1, {0}, {-50, -4, -135}, {0, 180, 0}, {0.2f, 0.2f, 0.2f} },
    { 9, 4209, 0, FP_TARGET_SEA_ELEMENT, 0, {0}, {-63, 0, 324}, {0, 18, 0}, {0.5f, 0.5f, 0.5f} }
};

FieldParticleEntry g_RcbgFPm565List[FP565_COUNT] PAL_DATA("map565") = {
    { .id = FP565_SEA, .type = FP_TARGET_MATRIX, .active = 1, .scale = {1, 1, 1} },
    { .id = 91, .type = FP_TARGET_MATRIX, .active = 1, .scale = {1, 1, 1} },
    { .id = 92, .type = FP_TARGET_MATRIX, .active = 1, .scale = {1, 1, 1} }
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
