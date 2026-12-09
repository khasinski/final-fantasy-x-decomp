/* Scene update shared by overlays 09196 and 09577. Each update advances both clocks and the frame
 * once. */
typedef unsigned int u32;
typedef struct {
    char header[0x20];
    union {
        float f[4];
        int i[4];
    } v;
} Node;
typedef struct {
    char header[0x12c];
    void *source;
    char rest[0x1c];
    unsigned char enabled;
    char pad14d[3];
} Transform;
typedef struct {
    char pad[0xe8];
    unsigned int flags;
    char tail[0x14];
} Emitter;
typedef struct {
    char pad[0x20];
    short priority;
    char tail[2];
} RibbonPass;
typedef struct {
    Node controls[3];
    Node openingPos[4], openingScale[4], openingGrowth[4], openingRot[4], openingSpin[4];
    Transform openingTransforms[4];
    unsigned char openingDraws[4][0x28];
    Node actorPosition[2], actorDrift[2], actorRot[2];
    Emitter emitter;
    char transform[0x150];
    Node translationNode, scaleNode;
    char pairEmitters[2][0x100], pairTransforms[2][0x150];
    Node pairPosition, pairScale;
    char burstEmitters[8][0x100];
    Transform burstTransforms[8];
    Node burstPosition[8], burstScale[8], burstRotation[8];
    char pad2a00[0x18];
    u32 state;
    float elapsed, phaseTime;
    int count;
    u32 frame;
} Scene;
typedef struct {
    void *owner;
    Scene *work;
} Args;
typedef struct {
    char pad[0x2c];
    u32 flags;
} Effect;
typedef struct {
    Effect *effect;
    void *resource, *target, *orientation;
    int index, mode;
} EffectInit;
typedef struct {
    Effect *effect;
    int mode;
} EffectMode;
extern int phase __asm__(SYM_phase);
extern int model __asm__("D_01B02410");
extern int indexValue __asm__("D_01B00734");
extern int character __asm__(SYM_character);
extern char resource __asm__(SYM_resource);
extern char p8 __asm__("D_01B008F0");
extern char pc __asm__("D_01B00860");
extern char child __asm__("D_01B02840");
extern Effect effect __asm__("D_01B02B38");
extern float position[4] __asm__("D_01B00BC0");
extern void bindEffect(int) __asm__("op_et_bindeff");
extern void motion(int, int, int) __asm__("Ch_SetSysMotion");
extern void blend(int, int) __asm__("Ch_MotionSetHokan");
extern void reset(int) __asm__("Ch_ResetMotion");
extern int poll(int) __asm__("op_oef2_sound_cue_check");
extern void initEffect(EffectInit *) __asm__(SYM_initEffect);
extern void modeEffect(EffectMode *) __asm__(SYM_modeEffect);
extern void closeFirst(void **) __asm__(SYM_closeFirst);
extern void closeSecond(void **) __asm__(SYM_closeSecond);
extern void closeOwner(void **) __asm__(SYM_closeOwner);
extern void sample(int, float *) __asm__("MsGetChrBtlPos");

extern int battleMode(void) __asm__("func_001CE960");
extern int waitMotion(int) __asm__("Ch_GetWaitMotion");
extern void *getResource(int, int, int) __asm__("op_oef2_a_get");
extern void setResource(int, int, void *) __asm__("func_0014D3F0");
extern Effect opening __asm__("D_01B02A20");
extern char openingPosition __asm__("D_01B026F0");
extern int actors[2] __asm__(SYM_actors);
extern int leadActor __asm__(SYM_leadActor);
extern int soundOwner __asm__("D_01B00730");
extern float sourcePosition[4] __asm__("D_01B02440");
extern float cameraOffset[4] __asm__("D_01B01FB0");
extern float rotationY __asm__("D_01B02014");
extern void *cameraLink __asm__("D_01B01F84");
extern void *cameraTransform __asm__("D_01B0214C");
extern char cameraRotation __asm__("D_01B02480");
extern char orgMatrix __asm__("D_01B024D0");
extern char camera __asm__("D_01B01230");
extern char cameraBase __asm__("D_01B02600");
extern char cameraScale __asm__("D_01B00890");
extern Effect effect4 __asm__("D_01B02B00");
extern Effect effect5 __asm__("D_01B02AC8");
extern Effect effect8 __asm__("D_01B02BE0");
extern Effect effect9 __asm__("D_01B02C18");
extern char burstModel __asm__("D_01B010E0");
extern char burstModelAlt __asm__("D_01B00F90");
extern float unitScale[4] __asm__("D_01B008B0");
extern float randFloat(void) __asm__("func_001ACED8");
extern int randInt(void) __asm__("func_001ACEA0");
extern void initNode(void *) __asm__(SYM_initNode);
extern void initRotation(void *) __asm__(SYM_initRotation);
extern void visible(int, int) __asm__("MsSetChrVisible");
extern void setMatrix(int, void *) __asm__("Ch_SetOrgMatrix");
extern void dispose(int) __asm__("Ch_Dispose");
extern void unlinkTransform(void **) __asm__(SYM_unlinkTransform);
extern void setupTransform(void *) __asm__(SYM_setupTransform);
extern void sound(int, int, int, int) __asm__("func_002D02E8");
extern float offsetY __asm__("D_01B01FB4");
extern Effect effect7 __asm__("D_01B02BA8");
extern Effect effect2 __asm__("D_01B02A58");
extern char emitterManager __asm__(SYM_emitterManager);
extern char emitterTable __asm__(SYM_emitterTable);
extern void *emitterResource __asm__(SYM_emitterResource);
extern void copyVec(float *, float *) __asm__("func_002DD0B0");
extern void stopEmitter(void **) __asm__(SYM_stopEmitter);
extern void makeEmitter(void *) __asm__(SYM_makeEmitter);
extern void cue(void *, int, int) __asm__("op_oef2_stream_cue");
typedef struct {
    void *output, *manager, *transform, *resource, *table;
    int count;
} EmitterInit;

static __inline__ void startEffect(Effect *target, void *position, int type) {
    EffectInit msg;
    EffectMode mode;
    msg.effect = target;
    msg.resource = &resource;
    msg.target = position;
    msg.orientation = &pc;
    msg.index = indexValue;
    msg.mode = type;
    initEffect(&msg);
    target->flags |= 6;
    mode.effect = target;
    mode.mode = 0;
    modeEffect(&mode);
}

static __inline__ void createEmitter(void *out, void *transform, int mode) {
    EmitterInit msg;
    msg.output = out;
    msg.manager = &emitterManager;
    msg.transform = transform;
    msg.resource = emitterResource;
    msg.table = &emitterTable;
    msg.count = mode;
    makeEmitter(&msg);
}

static __inline__ void initChild(void (*init)(void *), void *child, void *parent) {
    void *record[2] = {child, parent};
    init(record);
}

static __inline__ void burst(Scene *w, int create) {
    int i;
    Node *pos, *scale, *rotation;
    void *node;
    void *record[6];
    if (w->count <= 0 || !(w->phaseTime >= 0.1f))
        return;
    i = --w->count;
    w->phaseTime = 0;
    pos = &w->burstPosition[i];
    scale = &w->burstScale[i];
    rotation = &w->burstRotation[i];
    if (create)
        initChild(initNode, pos, &resource);
    pos->v.f[0] = 0;
    pos->v.f[1] = 0;
    pos->v.f[2] = i * 18.0f + 70.0f;
    pos->v.f[3] = 1;
    if (create)
        initChild(initNode, scale, &resource);
    copyVec(scale->v.f, unitScale);
    scale->v.f[3] = (randFloat() - 0.99f) * 0.05f + 0.05f;
    if (create)
        initChild(initRotation, rotation, &resource);
    rotation->v.i[0] = 0;
    rotation->v.i[1] = randInt() & 0xffff;
    rotation->v.i[2] = 0;
    if (create) {
        record[0] = &w->burstTransforms[i];
        record[1] = &resource;
        record[2] = &burstModel;
        record[3] = pos;
        record[4] = rotation;
        record[5] = scale;
        setupTransform(record);
        w->burstTransforms[i].enabled = 1;
    } else {
        w->burstTransforms[i].source = &burstModelAlt;
        node = w->burstEmitters[i];
        stopEmitter(&node);
    }
    createEmitter(w->burstEmitters[i], &w->burstTransforms[i], 0);
}

extern void startChild(void *) __asm__(SYM_startChild);
extern void loadActor(int, int) __asm__("ChN_ReadSystemMGRP");
extern void actorOption(int, int) __asm__("func_001108B8");
extern void actorOption2(int, int) __asm__("Ch_EnClip");
extern void actorOption3(int, int) __asm__("func_00110718");
extern int spawnActor(int) __asm__("func_00102B98");
extern void spinLink(void *) __asm__(SYM_spinLink);
extern void driftLink(void *) __asm__(SYM_driftLink);
extern void linkA(void *) __asm__(SYM_linkA);
extern void linkB(void *) __asm__(SYM_linkB);
extern void initRibbon(void *) __asm__(SYM_initRibbon);
extern void initPass(void *) __asm__(SYM_initPass);
extern char leadMatrix __asm__("D_01B020C0");
extern char spinRoot __asm__("D_01B01FF0");
extern char offsetRoot __asm__("D_01B01F90");
extern char linkARoot __asm__("D_01B01F50");
extern char linkBRoot __asm__("D_01B02020");
extern char baseRotation __asm__("D_01B008C0");
extern Node roots[2] __asm__("D_01B01D00");
extern char linksA[2][64] __asm__("D_01B01C50");
extern char linksB[2][64] __asm__("D_01B01EB0");
extern char ribbons[2][60] __asm__("D_01B01BD0");
extern char ribbonData[2][1024] __asm__("D_01B013D0");
extern RibbonPass passes[2] __asm__("D_01B01380");
extern float initialPosition[4] __asm__("D_01B00E00");
extern float openingOffset[4] __asm__("D_01B026B0");
extern Effect effect6 __asm__("D_01B02B70");
static __inline__ void setVector(float *v, float x, float y, float z, float a) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = a;
}
extern void openDraw(void *) __asm__(SYM_openDraw);
extern void closeDraw(void **) __asm__(SYM_closeDraw);
extern void closeNode(void **) __asm__(SYM_closeNode);
extern void closeA(void **) __asm__(SYM_closeA);
extern void closeB(void **) __asm__(SYM_closeB);
extern void closeRibbon(void **) __asm__(SYM_closeRibbon);
extern void closePass(void **) __asm__(SYM_closePass);
extern void unlinkDrift(void **) __asm__(SYM_unlinkDrift);
extern void unlinkSpin(void **) __asm__(SYM_unlinkSpin);
extern unsigned char *listCharacters(int, int *) __asm__("MsGetBattleList");
extern unsigned char otherCharacter __asm__("D_01B00748");
extern unsigned int baseAngle __asm__("D_01B024A4");
extern float zeroVector[4] __asm__("D_01B00880");
extern float leadPosition[4] __asm__("D_01B020F0");
extern char secondCamera __asm__("D_01B00E40");
extern char pairBase __asm__("D_01B00E10");
extern char scaleRoot __asm__("D_01B02420");
extern Effect effect3 __asm__("D_01B02A90");
extern Transform actorMeshes[2] __asm__("D_01B02170");
extern Transform pairMeshes[2] __asm__("D_01B00F90");
static __inline__ void closeItem(void (*fn)(void **), void *item) { fn(&item); }
static __inline__ void transform(void *out, void *mesh, void *pos, void *rot, void *scale) {
    void *record[6];
    record[0] = out;
    record[1] = &resource;
    record[2] = mesh;
    record[3] = pos;
    record[4] = rot;
    record[5] = scale;
    setupTransform(record);
}

void UPDATE_SCENE(Args *args) {
    Scene *w = args->work;
    w->elapsed += 1.0f / 30.0f;
    w->phaseTime += 1.0f / 30.0f;
    ++w->frame;
    switch (w->state) {
    case 0: {
        int alternate = battleMode() != 0;
        setResource(7, alternate, getResource(indexValue, 5, 0));
        w->state = 100;
    }
    /* fall through */
    case 100:
        startEffect(&opening, &openingPosition, 1);
        w->frame = 0;
        ++w->state;
        break;
    case 101:
        if ((int)w->frame < 60)
            break;
        w->elapsed = 0;
        w->state = 90;
        /* fall through */
    case 90: {
        void *record[6];
        EffectMode enable;
        enable.effect = (Effect *)&child;
        enable.mode = 1;
        startChild(&enable);
        openingOffset[0] = 100;
        openingOffset[1] = 0;
        openingOffset[2] = -50;
        initChild(initNode, &w->translationNode, &resource);
        copyVec(w->translationNode.v.f, initialPosition);
        initChild(initNode, &w->scaleNode, &resource);
        w->scaleNode.v.f[0] = 1;
        w->scaleNode.v.f[1] = 1;
        w->scaleNode.v.f[2] = 1;
        w->scaleNode.v.f[3] = 0.9f;
        record[0] = w->transform;
        record[1] = &resource;
        record[2] = &p8;
        record[3] = &w->translationNode;
        record[4] = &baseRotation;
        record[5] = &w->scaleNode;
        setupTransform(record);
        createEmitter(&w->emitter, w->transform, 4);
        while (poll(2)) {
        }
#ifdef SCENE_09196
        /* 09196 attaches effect 6 to the global node. */
        startEffect(&effect6, &p8, 6);
#else
        startEffect(&effect6, w->transform, 6);
#endif
        phase = 90;
        ++w->state;
    }
    /* fall through */
    case 91:
        if (w->elapsed < 2.2f)
            break;
        {
            int i;
            loadActor(0x300f, 1);
            leadActor = spawnActor(0x300f);
            actorOption(leadActor, 0);
            reset(leadActor);
            actorOption2(leadActor, 0);
            actorOption3(leadActor, 1);
            setMatrix(leadActor, &leadMatrix);
            actorOption3(leadActor, 0);
            motion(leadActor, 1, 178);
            blend(leadActor, 0);
            initChild(spinLink, &w->controls[2], &spinRoot);
            w->controls[2].v.i[0] = 0;
            w->controls[2].v.i[1] = 1024;
            w->controls[2].v.i[2] = 0;
            initChild(driftLink, &w->controls[0], &offsetRoot);
            setVector(w->controls[0].v.f, 0, 3, 0, 0);
            initChild(driftLink, &w->controls[1], &w->controls[0]);
            setVector(w->controls[1].v.f, 0, 0.45000002f, 0, 0);
            for (i = 0; i < 2; ++i) {
                union {
                    void *nodes[4];
                    struct {
                        void *object, *parent, *buffer;
                        unsigned short length, stride;
                        void *link;
                    } ribbon;
                } message;
                initChild(initNode, &roots[i], &resource);
                roots[i].v.f[1] = 81250;
                roots[i].v.f[3] = 1;
                message.nodes[0] = linksA[i];
                message.nodes[1] = &resource;
                message.nodes[2] = &roots[i];
                message.nodes[3] = &linkARoot;
                linkA(message.nodes);
                message.nodes[0] = linksB[i];
                message.nodes[1] = &resource;
                message.nodes[2] = &roots[i];
                message.nodes[3] = &linkBRoot;
                linkB(message.nodes);
                message.ribbon.object = ribbons[i];
                message.ribbon.parent = &resource;
                message.ribbon.buffer = ribbonData[i];
                message.ribbon.length = 64;
                message.ribbon.stride = 16;
                message.ribbon.link = linksB[i];
                initRibbon(&message.ribbon);
                message.nodes[0] = &passes[i];
                message.nodes[1] = &emitterManager;
                message.nodes[2] = ribbons[i];
                initPass(message.nodes);
                passes[i].priority = 4 + 3 * i;
            }
            roots[0].v.f[0] = -6000;
            roots[0].v.f[2] = 3000;
            roots[1].v.f[0] = 4000;
            roots[1].v.f[2] = 0;
            w->state = 20;
            w->count = 0;
            w->phaseTime = 0;
            w->frame = 0;
        }
        break;
    case 20: {
        int i = w->count;
        if (i < 4 && w->phaseTime >= 0.17f) {
            unsigned int angle = randInt();
            void *msg[4];
            Node *pos = &w->openingPos[i], *scale = &w->openingScale[i], *rot = &w->openingRot[i];
            Node *spin = &w->openingSpin[i], *growth = &w->openingGrowth[i];
            initChild(initNode, pos, &resource);
            copyVec(pos->v.f, leadPosition);
            pos->v.f[1] += 320;
            initChild(initNode, scale, &resource);
            copyVec(scale->v.f, unitScale);
            scale->v.f[1] = 2;
            scale->v.f[3] = 0;
            initChild(initRotation, rot, &resource);
            rot->v.i[0] = 0x8000;
            rot->v.i[1] = angle & 0xffff;
            rot->v.i[2] = 0;
            initChild(spinLink, spin, rot);
            spin->v.i[0] = 0;
            spin->v.i[1] = (angle & 0x400) + 512;
            spin->v.i[2] = 0;
            initChild(driftLink, growth, scale);
            copyVec(growth->v.f, zeroVector);
            growth->v.f[3] = (randFloat() - 0.99f) * 0.0004f + 0.0001f;
            transform(&w->openingTransforms[i], &p8, pos, rot, scale);
            msg[0] = w->openingDraws[i];
            msg[1] = &emitterManager;
            msg[2] = &w->openingTransforms[i];
            msg[3] = getResource(indexValue, 4, 0);
            openDraw(msg);
            w->openingDraws[i][39] = 0x40;
            w->phaseTime = 0;
            ++w->count;
        }
#ifdef SCENE_09196
        /* 09196 signals one frame before the camera transition. */
        if (w->frame == 44)
            phase = 10;
#else
        if ((int)w->frame >= 45)
            phase = 10;
#endif
        if ((int)w->frame >= 45) {
            int i;
            for (i = 0; i < 3; i++)
                cameraOffset[i] = zeroVector[i];
            cameraOffset[1] -= 200;
            cameraLink = &pc;
            cameraTransform = &secondCamera;
            motion(leadActor, 1, 179);
            blend(leadActor, 0);
            for (i = 0; i < 4; i++)
                closeItem(closeDraw, w->openingDraws[i]);
            for (i = 0; i < 2; i++) {
                closeItem(closeNode, &roots[i]);
                closeItem(closeA, linksA[i]);
                closeItem(closeB, linksB[i]);
                closeItem(closeRibbon, ribbons[i]);
                closeItem(closePass, &passes[i]);
            }
            w->phaseTime = 0;
            w->state = 30;
            w->frame = 0;
        }
        break;
    }
    case 30:
        w->state = 31;
        break;
    case 31:
        if ((int)w->frame >= 7) {
            void *output = &w->emitter;
            EmitterInit init;
            offsetY = 0;
            w->controls[1].v.f[1] = 0;
            w->controls[0].v.f[1] = 0;
            copyVec(w->translationNode.v.f, position);
            w->scaleNode.v.f[3] = 0.2f;
            w->translationNode.v.f[1] -= 7.5f;
            stopEmitter(&output);
            init.output = &w->emitter;
            init.manager = &emitterManager;
            init.transform = w->transform;
            init.resource = emitterResource;
            init.table = &emitterTable;
            init.count = 1;
            makeEmitter(&init);
            while (poll(2)) {
            }
            startEffect(&effect7, w->transform, 7);
            cue(getResource(indexValue, 6, 8), 0, 2);
            startEffect(&effect2, w->transform, 2);
            phase = 100;
            ++w->state;
        }
        break;
    case 32:
        if (w->controls[2].v.i[1] >= 0) {
            w->controls[2].v.i[1] -= 64;
            break;
        }
        if (w->frame == 119) {
            int count, i;
            unsigned char *list;
            phase = 20;
            closeItem(unlinkSpin, &w->controls[2]);
            cameraOffset[1] -= sourcePosition[1] * 150;
            w->controls[0].v.f[1] = 0;
            w->controls[1].v.f[1] = -0.012f;
            motion(leadActor, 1, 176);
            blend(leadActor, 0);
#ifdef SCENE_09196
            list = listCharacters(11, &count);
#else
            list = listCharacters(16, &count);
#endif
            for (i = 0; i < count; i++) {
#ifndef SCENE_09196
                if (list[i] == character || list[i] == otherCharacter)
                    continue;
#endif
                visible(list[i], 0);
            }
        }
        if ((int)w->frame < 120)
            break;
        if (!(w->emitter.flags & 4))
            closeItem(stopEmitter, &w->emitter);
        startEffect(&effect3, w->transform, 3);
        w->phaseTime = 0;
        w->state = 40;
        /* fall through */
    case 40:
        if (w->phaseTime < 1.3f)
            break;
        {
            int i;
            closeItem(unlinkDrift, &w->controls[1]);
            w->controls[0].v.f[1] = -0.7f;
            copyVec(w->scaleNode.v.f, unitScale);
            w->scaleNode.v.f[3] = 0.15f;
            w->translationNode.v.f[1] += 6;
            createEmitter(&w->emitter, w->transform, 6);
            sourcePosition[3] *= 4;
            loadActor(0x3010, 1);
            initChild(initNode, &w->pairPosition, &resource);
            setVector(w->pairPosition.v.f, 0, -0.1f, 205, 1);
            initChild(initNode, &w->pairScale, &resource);
            setVector(w->pairScale.v.f, 1, 1, 1, .1f);
            for (i = 0; i < 2; i++) {
                actors[i] = spawnActor(0x3010);
                actorOption(actors[i], 0);
                reset(actors[i]);
                actorOption2(actors[i], 0);
                initChild(initNode, &w->actorPosition[i], &resource);
                copyVec(w->actorPosition[i].v.f, position);
                initChild(driftLink, &w->actorDrift[i], &w->actorPosition[i]);
                w->actorDrift[i].v.f[0] = 0;
                w->actorDrift[i].v.f[1] = -.2f;
                w->actorDrift[i].v.f[2] = 0;
                initChild(initRotation, &w->actorRot[i], &resource);
                w->actorRot[i].v.i[0] = 0;
                w->actorRot[i].v.i[1] = baseAngle - (i * 16384 - 40960);
                w->actorRot[i].v.i[2] = 0;
                transform(&actorMeshes[i], &p8, &w->actorPosition[i], &w->actorRot[i], &scaleRoot);
                actorMeshes[i].enabled = 1;
                setMatrix(actors[i], (char *)&actorMeshes[i] + 0x20);
                motion(actors[i], 1, 176);
                blend(actors[i], 0);
                transform(&pairMeshes[i], &p8, &pairBase, &w->actorRot[i], &cameraScale);
                transform(w->pairTransforms[i], &pairMeshes[i], &w->pairPosition, &baseRotation,
                          &w->pairScale);
                createEmitter(w->pairEmitters[i], w->pairTransforms[i], 3);
            }
            phase = 30;
            w->state = 50;
        }
        /* fall through */
    case 50:
        if (!waitMotion(actors[0])) {
            if (battleMode())
                w->state = 54;
            else {
                w->frame = 0;
                ++w->state;
            }
        }
        break;
    case 51:
        if (w->frame == 1) {
#ifndef SCENE_09196
            phase = 40;
#endif
            copyVec(w->actorPosition[1].v.f, position);
            motion(actors[1], 1, 177);
            blend(actors[1], 0);
#ifdef SCENE_09196
            phase = 40;
#endif
        }
        if ((int)w->frame < 2)
            break;
        {
            void *node = &w->emitter;
            offsetY = sourcePosition[1] * -150.0f;
            stopEmitter(&node);
            createEmitter(&w->emitter, w->transform, 3);
            w->count = 8;
            w->phaseTime = 0;
            startEffect(&effect5, w->transform, 5);
            while (poll(2)) {
            }
            startEffect(&effect8, w->transform, 8);
            cue(getResource(indexValue, 6, 9), 1, 2);
            w->frame = 0;
            ++w->state;
        }
        /* fall through */
    case 52:
        burst(w, 1);
        if ((int)w->frame < 30)
            break;
        phase = 50;
        offsetY = sourcePosition[1] * -150.0f;
        copyVec(w->actorPosition[0].v.f, position);
        reset(actors[0]);
        motion(actors[0], 1, 177);
        blend(actors[0], 0);
        w->count = 8;
        w->phaseTime = 0;
        ++w->state;
        w->frame = 0;
        /* fall through */
    case 53:
        burst(w, 0);
        if ((int)w->frame < 30)
            break;
        ++w->state;
        /* fall through */
    case 54:
        phase = 60;
        visible(character, 1);
        motion(model, 1, 201);
        blend(model, 0);
        setMatrix(model, &orgMatrix);
        dispose(actors[0]);
        dispose(actors[1]);
        w->phaseTime = 0;
        w->frame = 0;
        ++w->state;
        break;
    case 55: {
        int i;
        void *node;
        EmitterInit init;
        for (i = 0; i < 2; ++i) {
            node = w->pairTransforms[i];
            unlinkTransform(&node);
            node = w->pairEmitters[i];
            stopEmitter(&node);
        }
        if (!battleMode())
            for (i = 0; i < 8; ++i) {
                node = &w->burstTransforms[i];
                unlinkTransform(&node);
                node = w->burstEmitters[i];
                stopEmitter(&node);
            }
        w->scaleNode.v.f[3] = 0.35f;
        w->translationNode.v.f[1] -= 2.0f;
        node = &w->emitter;
        stopEmitter(&node);
        init.output = &w->emitter;
        init.manager = &emitterManager;
        init.transform = w->transform;
        init.resource = emitterResource;
        init.table = &emitterTable;
        init.count = 2;
        makeEmitter(&init);
        ++w->state;
    }
    /* fall through */
    case 56: {
        void *record[6];
        record[0] = &camera;
        record[1] = &resource;
        record[2] = &p8;
        record[3] = &cameraBase;
        record[4] = &cameraRotation;
        record[5] = &cameraScale;
        setupTransform(record);
        w->controls[0].v.f[1] = 0;
        rotationY = 0;
        cameraLink = &pc;
        cameraTransform = &camera;
        cameraOffset[1] = sourcePosition[1] * -317.0f;
        cameraOffset[0] = sourcePosition[0] * 2.0f;
        cameraOffset[2] = sourcePosition[2] * 15.0f;
        motion(leadActor, 1, 177);
        blend(leadActor, 0);
        w->frame = 0;
        startEffect(&effect4, w->transform, 4);
        while (poll(2)) {
        }
        startEffect(&effect9, w->transform, 9);
        cue(getResource(indexValue, 6, 0), 0, 2);
        sound(soundOwner, 12, 12, 2);
        w->phaseTime = 0;
        ++w->state;
    }
    /* fall through */
    case 57:
        if (w->phaseTime < 1.2f)
            break;
        phase = 70;
        ++w->state;
        /* fall through */
    case 58:
        if (!(w->phaseTime < 4.45f)) {
            w->state = 70;
            w->controls[0].v.f[2] = -0.4f;
            w->controls[0].v.f[1] = -1.0f;
        }
        break;
    case 70:
        bindEffect(model);
        phase = 80;
        w->phaseTime = 0;
        ++w->state;
        break;
    case 71:
        if ((int)w->frame >= 178) {
            phase = 110;
            motion(model, 1, 200);
            blend(model, 0);
            while (poll(2)) {
            }
            startEffect(&effect, &p8, 0);
            w->frame = 0;
            w->state = 80;
        }
        break;
    case 80:
        if ((int)w->frame < 126)
            break;
        w->state = 10000;
        /* fall through */
    case 10000:
        phase = 10000;
        ++w->state;
        /* fall through */
    case 10001: {
        void *first = &child, *second = &child, *owner;
        reset(model);
        closeFirst(&first);
        closeSecond(&second);
        owner = args->owner;
        closeOwner(&owner);
        break;
    }
    }
#ifdef SCENE_09196
    sample(character, position);
    position[3] = 1.0f;
#endif
}
