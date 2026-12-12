/* Scene update shared by overlays 09196 and 09577: the ribbon battle scene state machine. Each update
 * advances both clocks and the frame once. Sibling of overlays/group11/09086 func_01B06C38. */
#include "common.h"

typedef struct {
    float f[4];
} VecF;

typedef struct {
    s32 w[4];
} VecI;

/* Scene node: an effect node whose float vector sits at 0x20. */
typedef struct {
    u8 pad00[0x20];
    VecF v20;
} NodeF;

typedef union {
    float f[4];
    s32 w[4];
    u_long128 q;
} VecU;

/* Global scene object: an effect node whose vector at 0x20 is read as floats, integers or a quadword. */
typedef struct {
    u8 pad00[0x20];
    VecU v20;
} Obj;

/* Rotation/spin node: the vector at 0x20 holds integer angles. */
typedef struct {
    u8 pad00[0x20];
    VecI v20;
} NodeI;

typedef struct {
    u8 pad00[0x20];
    u8 matrix[0x12C - 0x20];
    void *source; /* 0x12C */
    u8 pad130[0x14C - 0x130];
    u8 enabled; /* 0x14C */
    u8 pad14D[3];
} Mesh;

typedef struct {
    u8 pad00[0xE8];
    u32 flags; /* 0xE8 */
    u8 padEC[0x100 - 0xEC];
} Emitter;

typedef struct {
    u8 pad00[0x27];
    u8 b27;
} Draw;

typedef struct {
    u8 pad00[0x20];
    s16 priority;
    u8 pad22[2];
} RibbonPass;

typedef struct {
    NodeF n00;                  /* 0x000 */
    NodeF n30;                  /* 0x030 */
    NodeI n60;                  /* 0x060 */
    NodeF a090[4];              /* 0x090 opening position */
    NodeF a150[4];              /* 0x150 opening scale */
    NodeF a210[4];              /* 0x210 opening growth */
    NodeI a2D0[4];              /* 0x2D0 opening rotation */
    NodeI a390[4];              /* 0x390 opening spin */
    u8 a450[4][0x150];          /* 0x450 */
    Draw a990[4];               /* 0x990 */
    NodeF actorPosition[2];     /* 0xA30 */
    NodeF actorDrift[2];        /* 0xA90 */
    NodeI actorRot[2];          /* 0xAF0 */
    Emitter emitter;            /* 0xB50 */
    u8 transform[0x150];        /* 0xC50 */
    NodeF translationNode;      /* 0xDA0 */
    NodeF scaleNode;            /* 0xDD0 */
    u8 pairEmitters[2][0x100];  /* 0xE00 */
    u8 pairTransforms[2][0x150]; /* 0x1000 */
    NodeF pairPosition;         /* 0x12A0 */
    NodeF pairScale;            /* 0x12D0 */
    u8 burstEmitters[8][0x100]; /* 0x1300 */
    Mesh burstTransforms[8];    /* 0x1B00 */
    NodeF burstPosition[8];     /* 0x2580 */
    NodeF burstScale[8];        /* 0x2700 */
    NodeI burstRotation[8];     /* 0x2880 */
    u8 pad2A00[0x2A18 - 0x2A00];
    u32 state;                  /* 0x2A18 */
    float elapsed;              /* 0x2A1C */
    float phaseTime;            /* 0x2A20 */
    s32 count;                  /* 0x2A24 */
    s32 frame;                  /* 0x2A28 */
} Scene;

typedef struct {
    void *owner;
    Scene *work;
} Args;

typedef struct {
    u8 pad00[0x2C];
    u32 flags;
    u8 pad30[0x38 - 0x30];
} Effect;

typedef struct {
    u8 pad00[0x34];
    void *link;
} LinkRoot;

typedef union {
    void *p;
    s32 i;
} Msg1;

typedef struct {
    void *a;
    void *b;
    void *c;
    s16 d;
    s16 e;
    void *f;
} RibbonMsg;

extern s32 phase __asm__(SYM_phase);
extern s32 model __asm__("D_01B02410");
extern void *indexValue __asm__("D_01B00734");
extern s32 character __asm__(SYM_character);
extern u8 resource[] __asm__(SYM_resource);
extern u8 p8[] __asm__("D_01B008F0");
extern Obj pc __asm__("D_01B00860");
extern u8 child[] __asm__("D_01B02840");
extern float position[4] __asm__("D_01B00BC0");
extern Effect effects[10] __asm__("D_01B02A20");
extern u8 openingPosition[] __asm__("D_01B026F0");
extern Obj openingOffset __asm__("D_01B02690");
extern s32 actors[2] __asm__(SYM_actors);
extern s32 leadActor __asm__(SYM_leadActor);
extern s32 soundOwner __asm__("D_01B00730");
extern Obj sourceNode __asm__("D_01B02420");
extern Obj offsetRoot __asm__("D_01B01F90");
extern NodeI spinRoot __asm__("D_01B01FF0");
extern LinkRoot linkARoot __asm__("D_01B01F50");
extern Mesh linkBRoot __asm__("D_01B02020");
extern Obj cameraRotation __asm__("D_01B02480");
extern u8 orgMatrix[] __asm__("D_01B024D0");
extern u8 camera[] __asm__("D_01B01230");
extern u8 cameraBase[] __asm__("D_01B02600");
extern u8 cameraScale[] __asm__("D_01B00890");
extern u8 secondCamera[] __asm__("D_01B00E40");
extern u8 pairBase[] __asm__("D_01B00E10");
extern u8 baseRotation[] __asm__("D_01B008C0");
extern float unitScale[4] __asm__("D_01B008B0");
extern float initialPosition[4] __asm__("D_01B00E00");
extern float leadPosition[4] __asm__("D_01B020F0");
extern u8 burstModel[] __asm__("D_01B010E0");
extern u8 burstModelAlt[] __asm__("D_01B00F90");
extern u8 emitterManager[] __asm__(SYM_emitterManager);
extern u8 emitterTable[] __asm__(SYM_emitterTable);
extern void *emitterResource __asm__(SYM_emitterResource);
extern Obj roots[2] __asm__("D_01B01D00");
extern u8 linksA[2][64] __asm__("D_01B01C50");
extern u8 linksB[2][64] __asm__("D_01B01EB0");
extern u8 ribbons[2][60] __asm__("D_01B01BD0");
extern u8 ribbonData[2][1024] __asm__("D_01B013D0");
extern RibbonPass passes[2] __asm__("D_01B01380");
extern u8 otherCharacter __asm__("D_01B00748");
extern Mesh actorMeshes[2] __asm__("D_01B02170");
extern Mesh pairMeshes[2] __asm__("D_01B00F90");

extern void bindEffect(s32) __asm__("op_et_bindeff");
extern void motion(s32, s32, s32) __asm__("Ch_SetSysMotion");
extern void blend(s32, s32) __asm__("Ch_MotionSetHokan");
extern void reset(s32) __asm__("Ch_ResetMotion");
extern s32 poll(s32) __asm__("op_oef2_sound_cue_check");
extern void sample(s32, float *) __asm__("MsGetChrBtlPos");
extern s32 battleMode(void) __asm__("func_001CE960");
extern s32 waitMotion(s32) __asm__("Ch_GetWaitMotion");
extern void *getResource(void *, s32, s32) __asm__("op_oef2_a_get");
extern void setResource(s32, s32, void *) __asm__("func_0014D3F0");
extern float randFloat(void) __asm__("func_001ACED8");
extern u32 randInt(void) __asm__("func_001ACEA0");
extern s32 visible(s32, s32) __asm__("MsSetChrVisible");
extern void setMatrix(s32, void *) __asm__("Ch_SetOrgMatrix");
extern void dispose(s32) __asm__("Ch_Dispose");
extern s32 sound(s32, s32, s32, s32) __asm__("func_002D02E8");
extern void copyVec(void *, void *) __asm__("func_002DD0B0");
extern s32 cue(void *, s32, s32) __asm__("op_oef2_stream_cue");
extern void loadActor(s32, s32) __asm__("ChN_ReadSystemMGRP");
extern void actorOption(s32, s32) __asm__("func_001108B8");
extern void actorOption2(s32, s32) __asm__("Ch_EnClip");
extern void actorOption3(s32, s32) __asm__("func_00110718");
extern s32 spawnActor(s32) __asm__("func_00102B98");
extern u8 *listCharacters(s32, s32 *) __asm__("MsGetBattleList");

extern void initEffect(void *) __asm__(SYM_initEffect);
extern void modeEffect(void *) __asm__(SYM_modeEffect);
extern void closeFirst(void *) __asm__(SYM_closeFirst);
extern void closeSecond(void *) __asm__(SYM_closeSecond);
extern void closeOwner(void *) __asm__(SYM_closeOwner);
extern void initNode(void *) __asm__(SYM_initNode);
extern void initRotation(void *) __asm__(SYM_initRotation);
extern void unlinkTransform(void *) __asm__(SYM_unlinkTransform);
extern void setupTransform(void *) __asm__(SYM_setupTransform);
extern void stopEmitter(void *) __asm__(SYM_stopEmitter);
extern void makeEmitter(void *) __asm__(SYM_makeEmitter);
extern void startChild(void *) __asm__(SYM_startChild);
extern void spinLink(void *) __asm__(SYM_spinLink);
extern void driftLink(void *) __asm__(SYM_driftLink);
extern void linkA(void *) __asm__(SYM_linkA);
extern void linkB(void *) __asm__(SYM_linkB);
extern void initRibbon(void *) __asm__(SYM_initRibbon);
extern void initPass(void *) __asm__(SYM_initPass);
extern void openDraw(void *) __asm__(SYM_openDraw);
extern void closeDraw(void *) __asm__(SYM_closeDraw);
extern void closeNode(void *) __asm__(SYM_closeNode);
extern void closeA(void *) __asm__(SYM_closeA);
extern void closeB(void *) __asm__(SYM_closeB);
extern void closeRibbon(void *) __asm__(SYM_closeRibbon);
extern void closePass(void *) __asm__(SYM_closePass);
extern void unlinkDrift(void *) __asm__(SYM_unlinkDrift);
extern void unlinkSpin(void *) __asm__(SYM_unlinkSpin);

#define DEF_CALL1(name) static __inline__ void call1_##name(void *a) { Msg1 m[1]; m[0].p = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(closeA)
DEF_CALL1(closeB)
DEF_CALL1(closeDraw)
DEF_CALL1(closeFirst)
DEF_CALL1(closeNode)
DEF_CALL1(closeOwner)
DEF_CALL1(closePass)
DEF_CALL1(closeRibbon)
DEF_CALL1(closeSecond)
DEF_CALL1(stopEmitter)
DEF_CALL1(unlinkDrift)
DEF_CALL1(unlinkSpin)
DEF_CALL1(unlinkTransform)
DEF_CALL2(modeEffect)
DEF_CALL2(startChild)
DEF_CALL2(initNode)
DEF_CALL2(initRotation)
DEF_CALL2(spinLink)
DEF_CALL2(driftLink)
DEF_CALL4(linkA)
DEF_CALL4(linkB)
DEF_CALL4(openDraw)

static __inline__ void call_initEffect(void *a, void *b, void *c, void *d, void *e, s32 f)
{
    Msg1 m[6];

    m[0].p = a;
    m[1].p = b;
    m[2].p = c;
    m[3].p = d;
    m[4].p = e;
    m[5].i = f;
    initEffect(m);
}

DEF_CALL6(setupTransform)
DEF_CALL6(makeEmitter)

static __inline__ void call_initRibbon(void *a, void *b, void *c, s16 d, s16 e, void *f)
{
    RibbonMsg m;
    m.a = a;
    m.f = f;
    m.c = c;
    m.b = b;
    m.d = d;
    m.e = e;
    initRibbon(&m);
}

static __inline__ void call_initPass(void *a, void *b, void *c)
{
    void *m[3];
    m[0] = a;
    m[2] = c;
    m[1] = b;
    initPass(m);
}

/* Start effect E on TARGET, enable it and put it in mode 0. */
static __inline__ void startEffect(Effect *e, void *target, s32 type)
{
    call_initEffect(e, resource, target, &pc, indexValue, type);
    e->flags |= 6;
    call_modeEffect(e, 0);
}

#define START_EFFECT(e, target, type) startEffect(&(e), (target), (type))

static __inline__ void call_stopEmitter(void *a)
{
    Msg1 m[1];

    m[0].p = a;
    stopEmitter(m);
}
#define MAKE_EMITTER(out, xform, n) \
    call_makeEmitter((out), emitterManager, (xform), emitterResource, emitterTable, (void *)(n))

/* Tier 1.5: dst.xyz = src.xyz through vf1/vf2, dst.w kept. */
#define VU0_RIBBON_COPY_XYZ(dst, src) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvmove.xyz $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(src) : "memory")

void UPDATE_SCENE(Args *arg)
{
    Scene *w = arg->work;
    s32 i;
    float t;
    float u;
    s32 n;
    u8 *ch = child;

    t = w->elapsed + (1.0f / 30.0f);
    u = w->phaseTime + (1.0f / 30.0f);
    n = w->frame + 1;
    w->elapsed = t;
    w->phaseTime = u;
    w->frame = n;

again:
    switch (w->state) {
    case 0:
        if (battleMode()) {
            setResource(7, 1, getResource(indexValue, 5, 0));
        } else {
            setResource(7, 0, getResource(indexValue, 5, 0));
        }
        w->state = 100;
        goto again;

    case 100:
        {
            Effect *e = &effects[0];

            call_initEffect(e, resource, openingPosition, &pc, indexValue, 1);
            e->flags |= 6;
            call_modeEffect(e, 0);
        }
        w->frame = 0;
        w->state++;
        break;

    case 101:
        if (w->frame < 60) {
            break;
        }
        w->elapsed = 0.0f;
        w->state = 90;
        goto again;

    case 90:
        call_startChild(ch, (void *)1);
        openingOffset.v20.f[0] = 100.0f;
        openingOffset.v20.f[1] = 0.0f;
        openingOffset.v20.f[2] = -50.0f;
        call_initNode(&w->translationNode, resource);
        copyVec(&w->translationNode.v20, initialPosition);
        call_initNode(&w->scaleNode, resource);
        w->scaleNode.v20.f[0] = 1.0f;
        w->scaleNode.v20.f[3] = 0.9f;
        w->scaleNode.v20.f[1] = 1.0f;
        w->scaleNode.v20.f[2] = 1.0f;
        call_setupTransform(w->transform, resource, p8, &w->translationNode, baseRotation, &w->scaleNode);
        MAKE_EMITTER(&w->emitter, w->transform, 4);
        while (poll(2)) {
        }
#ifdef SCENE_09196
        {
            Effect *e = &effects[6];

            call_initEffect(e, resource, p8, &pc, indexValue, 6);
            e->flags |= 6;
            call_modeEffect(e, 0);
        }
#else
        START_EFFECT(effects[6], w->transform, 6);
#endif
        phase = 90;
        w->state++;

    case 91:
        if (w->elapsed < 2.2f) {
            break;
        }
        loadActor(0x300F, 1);
        leadActor = spawnActor(0x300F);
        actorOption(leadActor, 0);
        reset(leadActor);
        actorOption2(leadActor, 0);
        actorOption3(leadActor, 1);
        setMatrix(leadActor, linkBRoot.pad00 + 0xA0);
        actorOption3(leadActor, 0);
        motion(leadActor, 1, 178);
        blend(leadActor, 0);
        call_spinLink(&w->n60, &spinRoot);
        w->n60.v20.w[0] = 0;
        w->n60.v20.w[1] = 1024;
        w->n60.v20.w[2] = 0;
        call_driftLink(w, &offsetRoot);
        ((s32 *)w->n00.v20.f)[0] = 0;
        ((s32 *)w->n00.v20.f)[2] = 0;
        ((s32 *)w->n00.v20.f)[3] = 0;
        w->n00.v20.f[1] = 3.0f;
        call_driftLink(&w->n30, w);
        w->n30.v20.f[1] = 0.45000002f;
        ((s32 *)w->n30.v20.f)[0] = 0;
        ((s32 *)w->n30.v20.f)[2] = 0;
        ((s32 *)w->n30.v20.f)[3] = 0;
        for (i = 0; i < 2; i++) {
            call_initNode(&roots[i], resource);
            roots[i].v20.f[1] = 81250.0f;
            roots[i].v20.f[3] = 1.0f;
            call_linkA(linksA[i], resource, &roots[i], &linkARoot);
            call_linkB(linksB[i], resource, &roots[i], &linkBRoot);
            call_initRibbon(ribbons[i], resource, ribbonData[i], 64, 16, linksB[i]);
            call_initPass(&passes[i], emitterManager, ribbons[i]);
            passes[i].priority = i * 3 + 4;
        }
        roots[0].v20.f[0] = -6000.0f;
        roots[0].v20.f[2] = 3000.0f;
        roots[1].v20.f[0] = 4000.0f;
        ((s32 *)roots[1].v20.f)[2] = 0;
        w->state = 20;
        w->count = 0;
        w->frame = 0;
        w->phaseTime = 0.0f;

    case 20:
        if (w->count < 4 && w->phaseTime >= 0.17f) {
            u32 r = randInt();

            call_initNode(&w->a090[w->count], resource);
            copyVec(&w->a090[w->count].v20, leadPosition);
            ((float *)&w->a090[w->count])[9] += 320.0f;
            call_initNode(&w->a150[w->count], resource);
            copyVec(&w->a150[w->count].v20, unitScale);
            ((float *)&w->a150[w->count])[9] = 2.0f;
            ((float *)&w->a150[w->count])[11] = 0.0f;
            call_initRotation(&w->a2D0[w->count], resource);
            ((s32 *)&w->a2D0[w->count])[8] = 0x8000;
            ((s32 *)&w->a2D0[w->count])[9] = r & 0xFFFF;
            ((s32 *)&w->a2D0[w->count])[10] = 0;
            call_spinLink(&w->a390[w->count], &w->a2D0[w->count]);
            ((s32 *)&w->a390[w->count])[8] = 0;
            ((s32 *)&w->a390[w->count])[9] = (r & 0x400) + 512;
            ((s32 *)&w->a390[w->count])[10] = 0;
            call_driftLink(&w->a210[w->count], &w->a150[w->count]);
            copyVec(&w->a210[w->count].v20, &pc.v20);
            ((float *)&w->a210[w->count])[11] = (randFloat() - 0.99f) * 0.0004f + 0.0001f;
            call_setupTransform(w->a450[w->count], resource, p8, &w->a090[w->count], &w->a2D0[w->count], &w->a150[w->count]);
            call_openDraw(&w->a990[w->count], emitterManager, w->a450[w->count], getResource(indexValue, 4, 0));
            w->a990[w->count].b27 = 64;
            w->phaseTime = 0.0f;
            w->count++;
        }
#ifdef SCENE_09196
        if (w->frame == 44) {
            phase = 10;
        }
#endif
        if (w->frame < 45) {
            break;
        }
        {
#ifndef SCENE_09196
            phase = 10;
#endif
            {
                float *dst = offsetRoot.v20.f;
                float *src = pc.v20.f;

                VU0_RIBBON_COPY_XYZ(dst, src);
            }
            /* DEBT(TYPE): a plain float node view keeps this store out of the int alias set so the lead actor load is free to move. */
            ((NodeF *)&offsetRoot)->v20.f[1] -= 200.0f;
            linkARoot.link = &pc;
            linkBRoot.source = secondCamera;
            motion(leadActor, 1, 179);
            blend(leadActor, 0);
            for (i = 0; i < 4; i++) {
                /* DEBT(FAKE): An extra use of i keeps gcc from reversing this loop into a count-down. */
                __asm__("" : : "r"(i));
                call1_closeDraw(&w->a990[i]);
            }
            for (i = 0; i < 2; i++) {
                /* DEBT(FAKE): Extra uses of i keep the loop counting up. */
                __asm__("" : : "r"(i));
                __asm__("" : : "r"(i));
                call1_closeNode(&roots[i]);
                call1_closeA(linksA[i]);
                call1_closeB(linksB[i]);
                call1_closeRibbon(ribbons[i]);
                call1_closePass(&passes[i]);
            }
            w->phaseTime = 0.0f;
            w->frame = 0;
            w->state = 30;
        }
        break;

    case 30:
        w->state = 31;
        break;

    case 31:
        if (w->frame < 7) {
            break;
        }
        {
            ((s32 *)offsetRoot.v20.f)[1] = 0;
            ((s32 *)w->n30.v20.f)[1] = 0;
            ((s32 *)w->n00.v20.f)[1] = 0;
            copyVec(&w->translationNode.v20, position);
            w->translationNode.v20.f[1] -= 7.5f;
            w->scaleNode.v20.f[3] = 0.2f;
            call1_stopEmitter(&w->emitter);
            MAKE_EMITTER(&w->emitter, w->transform, 1);
            while (poll(2)) {
            }
            START_EFFECT(effects[7], w->transform, 7);
            cue(getResource(indexValue, 6, 8), 0, 2);
            START_EFFECT(effects[1], w->transform, 2);
            phase = 100;
            w->state++;
        }
        break;

    case 32:
        if (w->n60.v20.w[1] >= 0) {
            w->n60.v20.w[1] -= 64;
            break;
        }
        if (w->frame == 119) {
            s32 count;
            s32 j;
            u8 *list;

            phase = 20;
            call1_unlinkSpin(&w->n60);
            offsetRoot.v20.f[1] -= sourceNode.v20.f[1] * 150.0f;
            ((s32 *)w->n00.v20.f)[1] = 0;
            w->n30.v20.f[1] = -0.012f;
            motion(leadActor, 1, 176);
            blend(leadActor, 0);
#ifdef SCENE_09196
            list = listCharacters(11, &count);
            for (j = 0; j < count; j++) {
                visible(*list, 0);
                list++;
            }
#else
            list = listCharacters(16, &count);
            for (j = 0; j < count; j++) {
                if (*list != character && *list != otherCharacter) {
                    visible(*list, 0);
                }
                list++;
            }
#endif
        }
        if (w->frame < 120) {
            break;
        }
        {
            if (!(w->emitter.flags & 4)) {
                call1_stopEmitter(&w->emitter);
            }
            START_EFFECT(effects[2], w->transform, 3);
            w->phaseTime = 0.0f;
            w->state = 40;
        }

    case 40:
        if (w->phaseTime < 1.3f) {
            break;
        }
        {
            Obj *cr;

            call1_unlinkDrift(&w->n30);
            w->n00.v20.f[1] = -0.7f;
            copyVec(&w->scaleNode.v20, unitScale);
            w->translationNode.v20.f[1] += 6.0f;
            w->scaleNode.v20.f[3] = 0.15f;
            MAKE_EMITTER(&w->emitter, w->transform, 6);
            sourceNode.v20.f[3] *= 4.0f;
            loadActor(0x3010, 1);
            call_initNode(&w->pairPosition, resource);
            ((s32 *)w->pairPosition.v20.f)[0] = 0;
            w->pairPosition.v20.f[1] = -0.1f;
            w->pairPosition.v20.f[2] = 205.0f;
            w->pairPosition.v20.f[3] = 1.0f;
            call_initNode(&w->pairScale, resource);
            w->pairScale.v20.f[0] = 1.0f;
            w->pairScale.v20.f[3] = 0.1f;
            w->pairScale.v20.f[1] = 1.0f;
            w->pairScale.v20.f[2] = 1.0f;
            cr = &cameraRotation;
            for (i = 0; i < 2; i++) {
                actors[i] = spawnActor(0x3010);
                actorOption(actors[i], 0);
                reset(actors[i]);
                actorOption2(actors[i], 0);
                call_initNode(&w->actorPosition[i], resource);
                copyVec(&w->actorPosition[i].v20, position);
                call_driftLink(&w->actorDrift[i], &w->actorPosition[i]);
                ((s32 *)&w->actorDrift[i])[8] = 0;
                ((float *)&w->actorDrift[i])[9] = -0.2f;
                ((s32 *)&w->actorDrift[i])[10] = 0;
                call_initRotation(&w->actorRot[i], resource);
                ((s32 *)&w->actorRot[i])[8] = 0;
                ((s32 *)&w->actorRot[i])[9] = cr->v20.w[1] + 40960 - i * 16384;
                ((s32 *)&w->actorRot[i])[10] = 0;
                call_setupTransform(&actorMeshes[i], resource, p8, &w->actorPosition[i], &w->actorRot[i], &sourceNode);
                actorMeshes[i].enabled = 1;
                setMatrix(actors[i], actorMeshes[i].pad00 + 0x20);
                motion(actors[i], 1, 176);
                blend(actors[i], 0);
                call_setupTransform(&pairMeshes[i], resource, p8, pairBase, &w->actorRot[i], cameraScale);
                call_setupTransform(w->pairTransforms[i], resource, &pairMeshes[i], &w->pairPosition, baseRotation, &w->pairScale);
                MAKE_EMITTER(w->pairEmitters[i], w->pairTransforms[i], 3);
            }
            phase = 30;
            w->state = 50;
        }

    case 50:
        if (waitMotion(actors[0])) {
            break;
        }
        if (battleMode()) {
            w->state = 54;
            break;
        }
        w->frame = 0;
        w->state++;
        break;

    case 51:
        if (w->frame == 1) {
#ifndef SCENE_09196
            phase = 40;
#endif
            copyVec(&w->actorPosition[1].v20, position);
            motion(actors[1], 1, 177);
            blend(actors[1], 0);
#ifdef SCENE_09196
            phase = 40;
#endif
        }
        if (w->frame < 2) {
            break;
        }
        {
            offsetRoot.v20.f[1] = sourceNode.v20.f[1] * -150.0f;
            call1_stopEmitter(&w->emitter);
            MAKE_EMITTER(&w->emitter, w->transform, 3);
            w->count = 8;
            w->phaseTime = 0.0f;
            {
                Effect *e = &effects[3];

                call_initEffect(e, resource, w->transform, &pc, indexValue, 5);
                e->flags |= 6;
                call_modeEffect(e, 0);
            }
            while (poll(2)) {
            }
            START_EFFECT(effects[8], w->transform, 8);
            cue(getResource(indexValue, 6, 9), 1, 2);
            w->frame = 0;
            w->state++;
        }

    case 52:
        if (w->count > 0 && w->phaseTime >= 0.1f) {
            s32 k = w->count - 1;
            u8 *b;

            w->count = k;
            w->phaseTime = 0.0f;
            call_initNode(&w->burstPosition[k], resource);
            b = (u8 *)w + k * 48;
            ((NodeF *)(b + 0x2580))->v20.f[0] = 0.0f;
            ((NodeF *)(b + 0x2580))->v20.f[1] = 0.0f;
            ((NodeF *)(b + 0x2580))->v20.f[2] = k * 18.0f + 70.0f;
            ((NodeF *)(b + 0x2580))->v20.f[3] = 1.0f;
            call_initNode(&w->burstScale[k], resource);
            copyVec(&w->burstScale[k].v20, unitScale);
            ((NodeF *)(b + 0x2700))->v20.f[3] = (randFloat() - 0.99f) * 0.05f + 0.05f;
            call_initRotation(&w->burstRotation[k], resource);
            ((NodeI *)(b + 0x2880))->v20.w[0] = 0;
            ((NodeI *)(b + 0x2880))->v20.w[1] = randInt() & 0xFFFF;
            ((NodeI *)(b + 0x2880))->v20.w[2] = 0;
            call_setupTransform(&w->burstTransforms[k], resource, burstModel, &w->burstPosition[k], &w->burstRotation[k], &w->burstScale[k]);
            w->burstTransforms[k].enabled = 1;
            MAKE_EMITTER(w->burstEmitters[k], &w->burstTransforms[k], 0);
        }
        if (w->frame < 30) {
            break;
        }
        phase = 50;
        offsetRoot.v20.f[1] = sourceNode.v20.f[1] * -150.0f;
        copyVec(&w->actorPosition[0].v20, position);
        reset(actors[0]);
        motion(actors[0], 1, 177);
        blend(actors[0], 0);
        w->count = 8;
        w->phaseTime = 0.0f;
        w->state++;
        w->frame = 0;

    case 53:
        if (w->count > 0 && w->phaseTime >= 0.1f) {
            s32 k = w->count - 1;

            w->phaseTime = 0.0f;
            w->count = k;
            {
                u8 *b = (u8 *)w + k * 48;

                ((NodeF *)(b + 0x2580))->v20.f[0] = 0.0f;
                ((NodeF *)(b + 0x2580))->v20.f[1] = 0.0f;
                ((NodeF *)(b + 0x2580))->v20.f[2] = k * 18.0f + 70.0f;
                ((NodeF *)(b + 0x2580))->v20.f[3] = 1.0f;
                copyVec(&w->burstScale[k].v20, unitScale);
                ((NodeF *)(b + 0x2700))->v20.f[3] = (randFloat() - 0.99f) * 0.05f + 0.05f;
                ((NodeI *)(b + 0x2880))->v20.w[0] = 0;
                ((NodeI *)(b + 0x2880))->v20.w[1] = randInt() & 0xFFFF;
                ((NodeI *)(b + 0x2880))->v20.w[2] = 0;
            }
            {
                u8 *t = (u8 *)w + k * 336;

                ((Mesh *)(t + 0x1B00))->source = burstModelAlt;
                call_stopEmitter(w->burstEmitters[k]);
                MAKE_EMITTER(w->burstEmitters[k], (Mesh *)(t + 0x1B00), 0);
            }
        }
        if (w->frame < 30) {
            break;
        }
#ifdef SCENE_09196
        phase = 60;
#endif
        w->state++;

    case 54:
        phase = 60;
        visible(character, 1);
        motion(model, 1, 201);
        blend(model, 0);
        setMatrix(model, orgMatrix);
        for (i = 0; i < 2; i++) {
            dispose(actors[i]);
        }
        w->phaseTime = 0.0f;
        w->frame = 0;
        w->state++;
        break;

    case 55:
        {
            for (i = 0; i < 2; i++) {
                /* DEBT(FAKE): An extra use of i keeps gcc from reversing this loop into a count-down. */
                __asm__("" : : "r"(i));
                call1_unlinkTransform(w->pairTransforms[i]);
                call1_stopEmitter(w->pairEmitters[i]);
            }
            if (!battleMode()) {
                for (i = 0; i < 8; i++) {
                    /* DEBT(FAKE): An extra use of i keeps gcc from reversing this loop into a count-down. */
                    __asm__("" : : "r"(i));
                    call1_unlinkTransform(&w->burstTransforms[i]);
                    call1_stopEmitter(w->burstEmitters[i]);
                }
            }
            w->translationNode.v20.f[1] -= 2.0f;
            w->scaleNode.v20.f[3] = 0.35f;
            call1_stopEmitter(&w->emitter);
            MAKE_EMITTER(&w->emitter, w->transform, 2);
            w->state++;
        }

    case 56:
        call_setupTransform(camera, resource, p8, cameraBase, &cameraRotation, cameraScale);
        ((s32 *)w->n00.v20.f)[1] = 0;
        {
            float *d = (float *)&offsetRoot;
            /* DEBT(TYPE): The integer address and float zero keep the three
             * independent root stores in the original scheduling order. */
            typedef struct {
                u8 pad00[0x34];
                s32 link;
            } IntRoot;

            linkBRoot.source = camera;
            ((NodeF *)&spinRoot)->v20.f[1] = 0.0f;
            ((IntRoot *)&linkARoot)->link = (s32)&pc;
            d[8] = sourceNode.v20.f[0] + sourceNode.v20.f[0];
            d[10] = sourceNode.v20.f[2] * 15.0f;
            d[9] = sourceNode.v20.f[1] * -317.0f;
        }
        motion(leadActor, 1, 177);
        blend(leadActor, 0);
        w->frame = 0;
        START_EFFECT(effects[4], w->transform, 4);
        while (poll(2)) {
        }
        START_EFFECT(effects[9], w->transform, 9);
        cue(getResource(indexValue, 6, 0), 0, 2);
        sound(soundOwner, 12, 12, 2);
        w->phaseTime = 0.0f;
        w->state++;

    case 57:
        if (w->phaseTime < 1.2f) {
            break;
        }
        phase = 70;
        w->state++;

    case 58:
        if (w->phaseTime < 4.45f) {
            break;
        }
        w->n00.v20.f[2] = -0.4f;
        w->n00.v20.f[1] = -1.0f;
        w->state = 70;
        break;

    case 70:
        bindEffect(model);
        phase = 80;
        w->phaseTime = 0.0f;
        w->state++;
        break;

    case 71:
        if (w->frame < 178) {
            break;
        }
        phase = 110;
        motion(model, 1, 200);
        blend(model, 0);
        while (poll(2)) {
        }
        {
            Effect *e = &effects[5];

            call_initEffect(e, resource, p8, &pc, indexValue, 0);
            e->flags |= 6;
            call_modeEffect(e, 0);
        }
        w->frame = 0;
        w->state = 80;
        break;

    case 80:
        if (w->frame < 126) {
            break;
        }
        w->state = 10000;

    case 10000:
        phase = 10000;
        w->state++;

    case 10001:
        {
            reset(model);
            call1_closeFirst(ch);
            call1_closeSecond(ch);
            call1_closeOwner(arg->owner);
        }
        break;
    }
#ifdef SCENE_09196
    sample(character, position);
    position[3] = 1.0f;
#endif
}
