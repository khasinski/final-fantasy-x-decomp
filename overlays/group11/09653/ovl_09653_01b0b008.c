#include "group_position.h"
#include "scene_transform.h"
#include "../../scene_translation.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../model_light_fade.h"
#include "../../camera_commands.h"
#include "../../particle_tracker.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x18];
    s32 totalFrames;        /* 0x34 */
    s32 stateFrames;        /* 0x38 */
} ObjB008;

typedef struct {
    void *p0;
    ObjB008 *obj;
} ArgB008;

extern ComponentTransformNode D_01B00AC0;
extern EgoNode D_01B00D60;
extern ParticleTracker D_01B052D0;
extern CameraTargetState D_01B05310;
extern TargetGroup D_01B05450;
extern ModelLight D_01B06D40;
extern EgoChr D_01B070A0;
extern SceneTranslation D_01B07190[3];
extern SceneVectorNode D_01B07340[6];
extern ComponentTransformNode D_01B080F0;
extern u8 D_01B09BD8[];
extern u8 D_01B09DD0[];
extern float D_01B1B6E8;


extern void thors_hammer_short_caster_start(void *, void *);
extern void thors_hammer_short_hits_start(void *, void *);
extern void EgoGrpPos_init(GroupPositionInit *);
extern void EgoCam_set_eye_src(CameraTarget *);
extern void EgoCam_set_target_src(CameraTarget *);
extern void EgoCam_set_target_damp(CameraValue *);
extern void EgoCam_set_eye_damp(CameraValue *);
extern void EgoCam_set_roll(CameraAngle *);
extern void EgoCam_set_screen_offset(CameraPosition *);
extern void EgoCam_start_depth_ramp(CameraRange *);
extern void EgoCam_init(CameraInit *);
extern void func_01B0E5D0(void *);
extern void EgoNode_detach(void *);
extern void func_01B11078(void *);
extern void func_01B110E8(CharacterNodeInit *);
extern void func_01B13E88(ModelLightInit *);
extern void EgoBgVal_start_fade(LightFadeSetup *);
extern void func_01B14B40(VectorNodeInit *);
extern void func_01B15010(SceneTranslationInit *);
extern void func_01B16360(SceneTransformInit *);

typedef union {
    struct { EgoChr *character; float *position; } query;
    struct { SceneRotationNode *object; EgoNode *parent; } rotation;
    CameraTarget camera;
} SceneCommand_09653;

extern void func_01B10F60(SceneCommand_09653 *);
extern void func_01B156A8(SceneCommand_09653 *);

extern void EgoTgts_init_height_offset(TargetGroupInit *);

static inline void set_translation(SceneTranslation *node, float x, float y, float z) {
    node->translation[2] = z;
    node->translation[1] = y;
    node->translation[0] = x;
}

static inline void initCharacterNode(EgoChr *object, void *parent, u8 *base90c, u8 flags) {
    CharacterNodeInit m;
    CharacterNodeInit *mp = &m;
    s32 w8;

    w8 = *(s32 *)(base90c + 0x90C);
    mp->parent = parent;
    m.object = object;
    /* DEBT(ORDER): The object store is pinned behind the call-argument move and ahead of the ID store. */
    __asm__("" : "+m"(m.object));
    m.characterId = w8;
    m.flags = flags;
    func_01B110E8(mp);
}

static inline void initVectorNode(SceneVectorNode *object, EgoNode *parent) {
    VectorNodeInit m;
    /* DEBT(REG): The argument register is live before the message stores, so reload skips a0 for them. */
    register VectorNodeInit *ap __asm__("$4") = &m;
    /* DEBT(ORDER): Establish the command address before filling the attachment. */
    __asm__("" : "+r"(ap));
    m.object = object;
    m.parent = parent;
    func_01B14B40(ap);
}

static inline void queryInitialPosition(EgoChr *object, float *position) {
    SceneCommand_09653 message = {{object, position}};
    func_01B10F60(&message);
}

static inline void queryPosition(EgoChr *object, float *position) {
    SceneCommand_09653 message;
    message.query.character = object;
    message.query.position = position;
    func_01B10F60(&message);
}

typedef struct { SceneRotationNode *object; EgoNode *parent; } TypedRotationInit;
static inline void initRotation(SceneRotationNode *object, EgoNode *parent) {
    TypedRotationInit message;
    message.object = object;
    message.parent = parent;
    func_01B156A8((SceneCommand_09653 *)&message);
}
typedef struct { EgoChr *character; s32 *angles; } CharacterRotation;
static inline void queryRotation(EgoChr *p0, s32 *p4) {
    CharacterRotation message;
    message.character = p0;
    message.angles = p4;
    func_01B11078(&message);
}

static inline void initialize_transform(ComponentTransformNode *object, EgoNode *parent, ComponentTransformNode *componentData,
                                        SceneVectorNode *position, SceneRotationNode *rotation, SceneVectorNode *scale)
{
    SceneTransformInit command;
    /* DEBT(FAKE): The empty output orders both node addresses before the
       component data store. The assignment below supplies the actual value. */
    __asm__("" : "=m"(command.componentData) : "r"(position), "r"(object));
    command.position = position;
    command.object = object;
    /* DEBT(ORDER): Keep rotation and parent live at the position store so
       the rotation address is complete before the scale address is loaded. */
    __asm__("" : "+m"(command.position) : "r"(rotation), "r"(parent));
    command.componentData = componentData;
    command.rotation = rotation;
    command.parent = parent;
    command.scale = scale;
    func_01B16360(&command);
}

static inline void initialize_transform2(ComponentTransformNode *object, EgoNode *parent, ComponentTransformNode *componentData,
                                        SceneVectorNode *position, SceneRotationNode *rotation, SceneVectorNode *scale)
{
    SceneTransformInit command;
    command.position = position;
    command.scale = scale;
    rotation->angles[1] = -0x2000;
    rotation->angles[0] = 0;
    rotation->angles[2] = 0;
    command.object = object;
    command.parent = parent;
    command.componentData = componentData;
    command.rotation = rotation;
    func_01B16360(&command);
}

static inline void initModelLight(ModelLight *object, struct EgoNode *parent) {
    ModelLightInit message;
    message.object = object;
    message.parent = parent;
    func_01B13E88(&message);
}

static inline void start_light_fade(ModelLight *object, float rate) {
    LightFadeSetup message;
    message.object = object;
    /* DEBT(ORDER): Order the mode clear after the preceding light stores without blocking argument setup. */
    __asm__("" : "=m"(message.mode) : : "memory");
    /* DEBT(TYPE): Clear the mode through a float view so the store stays ordered before the rate store. */
    *(float *)&message.mode = 0.0f;
    message.rate = rate;
    EgoBgVal_start_fade(&message);
}

static inline void initialize_target_group(TargetGroup *group, void *parent, s32 sourceId, s32 groupArg, u8 flags, float heightOffset) {
    TargetGroupInit message;
    TargetGroupInit *command;

    command = &message;
    __asm__ volatile("" : "+r"(command));
    message.parent = parent;
    message.sourceId = sourceId;
    message.flags = flags; 
    message.heightOffset = heightOffset;
    message.group = group; 
    message.w0C = groupArg;
    EgoTgts_init_height_offset(command);
}

static inline void initGroupPosition(GroupPosition *object, EgoNode *parent, TargetGroup *group) {
    GroupPositionInit message;
    message.object = object;
    message.parent = parent;
    message.group = group;
    EgoGrpPos_init(&message);
}

static inline void call_15010(SceneTranslation *node, void *parent, ComponentTransformNode *source) {
    SceneTranslationInit m;
    m.object = node;
    m.parent = parent;
    m.source = source;
    func_01B15010(&m);
}

static inline void call_15010_a(void *object, void *source) {
    SceneTranslationInit m;
    m.source = source;
    m.object = object;
    /* DEBT(ORDER): A parent store keeps the argument move in the call delay slot. */
    *(EgoNode *volatile *)&m.parent = (EgoNode *)D_01B00D00;
    func_01B15010(&m);
}

static inline void initialize_camera(void *object, void *parent, float distance)
{
    CameraInit message;
    message.parent = parent;
    message.distance = distance;
    message.object = object;
    EgoCam_init(&message);
}

static inline void set_camera_value_64(void *object, float value)
{
    CameraValue message;
    message.object = object;
    message.value = value;
    EgoCam_set_target_damp(&message);
}

static inline void setCameraSource30(CameraTargetState *camera, void *target) {
    SceneCommand_09653 message;
    message.camera.object = camera;
    message.camera.target = target;
    EgoCam_set_eye_src(&message.camera);
}

static inline void setCameraSource50(CameraTargetState *camera, void *target) {
    SceneCommand_09653 message;
    message.camera.object = camera;
    message.camera.target = target;
    EgoCam_set_target_src(&message.camera);
}

static inline void camera_position(void *object, float *position) {
    CameraPosition m;
    m.position = position;
    m.object = object;
    EgoCam_set_screen_offset(&m);
}

static inline void camera_range(void *object, float distance, float rate, u32 mode) {
    CameraRange m;
    m.object = object;
    m.distance = distance;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_depth_ramp(&m);
}

static inline void camera_angle(void *object, s32 angle) {
    CameraAngle m;
    m.object = object;
    m.angle = angle;
    EgoCam_set_roll(&m);
}

static inline void set_camera_value_60(void *object, float value)
{
    CameraValue message;
    message.object = object;
    message.value = value;
    EgoCam_set_eye_damp(&message);
}

void thors_hammer_short_camera_task(ArgB008 *s0)
{
    float mat00[16];
    float vec40[4];
    /* The camera matrix and vector occupy 0x00 through 0x4F. Commands start at 0x70. */
    u8 pad50[0x20];
    SceneTranslation *p71e0;
    SceneVectorNode *p7430;
    u8 *p7430_b;
    EgoChr *p70a0;
    SceneRotationNode *p7760;
    SceneRotationNode *p7790;
    ModelLight *p6d40;
    CameraTargetState *p5310;
    ParticleTracker *p52d0;
    SceneVectorNode *p7340;
    SceneTranslation *p7190;
    SceneCharacterTransform *p6be0;
    ComponentTransformNode *p80f0;
    GroupPosition *p6e00;
    TargetGroup *p5450;
    ComponentTransformNode *p7fa0;
    SceneTranslation *p7230;
    ObjB008 *s3;
    s32 clob;
    u8 *p6e00_b;
    p5450 = &D_01B05450;
    /* DEBT(TYPE): Preserve the group-relative relocation of the character transform. */
    p6be0 = (SceneCharacterTransform *)((u8 *)p5450 + 0x1790);
    p7430 = &D_01B07340[5];
    p7430_b = (u8 *)p7430 + 1;
    p71e0 = &D_01B07190[1];
    p80f0 = &D_01B080F0;
    /* DEBT(TYPE): The original derives the adjacent transform address
     * from the relocation for the second object. */
    p7fa0 = p80f0 - 1;
    p6e00 = &D_01B06E00;
    p6e00_b = (u8 *)p6e00 + 1;
    p7760 = &D_01B07760[0];
    /* DEBT(FAKE): This output has no program value. Its sole consumer constrains scheduling of the character pointer. */
    __asm__("" : "=r"(clob));
    p7790 = p7760 + 1;
    p70a0 = &D_01B070A0;
    /* DEBT(FAKE): Tie the character pointer to the dummy output to reproduce its live range at state dispatch. */
    __asm__("" : "+r"(p70a0) : "r"(clob));
    p6d40 = &D_01B06D40;
    p5310 = &D_01B05310;
    p52d0 = &D_01B052D0;
    p7340 = &D_01B07340[0];
    p7190 = &D_01B07190[0];
    p7230 = (p71e0 + 1);
    s3 = s0->obj;
    /* DEBT(FAKE): Clobber a0 to schedule the 410 constant before the state load. */
    __asm__("" : "+r"(s3) : : "$4");

    switch (s3->state) {
    case 0:
        s3->state = 1;
        break;
    case 1:
        break;

    case 410: {
        u8 *list;
        s32 i;
        float f1_0;
        float m40;
        {
            u8 *base90c = (u8 *)0x01B00000;
            /* DEBT(ORDER): Reserve v0/v1 while forming the base used to load D_01B0090C. */
            __asm__("" :  :  : "$2", "$3");
            initCharacterNode(p70a0, &D_01B00D20, base90c, 0);
        }
        f1_0 = 1.0f;
        /* DEBT(FAKE): The two unused pointers one byte into each object reproduce register allocation across character setup. */
        __asm__("" : : "g"(p7430_b), "g"(p6e00_b));
        m40 = -40.0f;
        thors_hammer_short_caster_start(D_01B09DD0, p70a0);
        initVectorNode(p7340, &D_01B00D20);
        queryInitialPosition(p70a0, &p7340->vector[0]);
        p7340->vector[3] = f1_0;
        initRotation(&D_01B07760[0], &D_01B00D20);
        queryRotation(p70a0, &p7760->angles[0]);
        initialize_transform(p7fa0, &D_01B00D20, &D_01B00AC0, p7340, p7760, &D_01B00A60);
        initModelLight(p6d40, &D_01B00D60);
        p6d40->factors[3] = 0.5f;
        p6d40->factors[2] = 0.5f;
        p6d40->factors[1] = 0.5f;
        p6d40->factors[0] = 0.5f;
        p6d40->color[2] = 0.5f;
        p6d40->color[1] = 0.5f;
        p6d40->color[0] = 0.5f;
        start_light_fade(p6d40, 1.0f);
        initialize_target_group(p5450, &D_01B00D20, D_01B0090C, 0, 0, -112.0f);
        thors_hammer_short_hits_start(D_01B09BD8, p5450);
        initGroupPosition(p6e00, &D_01B00D20, p5450);
        call_15010_a(p7190, p6be0);
        set_translation(p7190, -0.55f, 15.0f, -0.1f);
        initVectorNode(p7430, &D_01B00D20);
        p7430->vector[0] = -10.0f;
        p7430->vector[1] = -18.0f;
        p7430->vector[2] = D_01B1B6E8;
        p7430->vector[3] = f1_0;
        initRotation(p7790, &D_01B00D20);
        initialize_transform2(&D_01B080F0, &D_01B00D20, p7fa0, p7430, p7790, &D_01B00A60);
        call_15010(p7230, &D_01B00D20, p7fa0);
        p7230->translation[0] = p7430->vector[0];
        p7230->translation[1] = p7430->vector[1];
        p7230->translation[2] = p7430->vector[2];
        call_15010(p71e0, &D_01B00D20, p80f0);
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        p71e0->translation[2] = m40;
        initialize_camera(p5310, &D_01B00D20, 786.0f);
        set_camera_value_64(p5310, 0.0f);
        setCameraSource30(p5310, p7230);
        setCameraSource50(p5310, p71e0);
        {
            float f0 = 11.155029296875f;
            /* DEBT(REG): Carry the final camera position X value in f3 until the vector store. */
            register float f3 __asm__("$f3");
            /* DEBT(REG): Carry the final camera position Y value in f1 until the vector store. */
            register float f1 __asm__("$f1");
            float f2;
            /* DEBT(ORDER): Write the final Z coordinate before preparing X and Y. */
            *(float volatile *)&p7230->translation[2] = f0;
            f3 = -2.04531002044677734375f;
            f1 = -35.2983856201171875f;
            /* DEBT(ORDER): Clear the 80F0 object flag between the position constants and the vector stores. */
            *(u8 volatile *)&p80f0->state = 0;
            f2 = -14.0f;
            p7230->translation[0] = f3;
            p7230->translation[1] = f1;
            p7430->vector[0] = 0.0f;
            p7430->vector[1] = f2;
            p7430->vector[2] = 0.0f;
            p71e0->translation[2] = m40;
            /* DEBT(ORDER): Publish the attachment after writing the camera position and vertical offset. */
            *(void *volatile *)&p7230->source = p7fa0;
        }
        p7790->angles[0] = -0x3000;
        p7790->angles[1] = 0x1000;
        p7790->angles[2] = 0;
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        {
            s32 cntA0;
            list = MsGetBattleList(0x10, &cntA0);
            for (i = 0; i < cntA0; list++, i++) {
                s32 id = *list;
                if (id != D_01B0090C) {
                    s32 n = p5450->count;
                    s32 j;
                    for (j = 0; j < n; j++) {
                        Target *target = &p5450->targets[j];
                        if (id == target->character.id) {
                            goto next_chr; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                    }
                    switch (MsGetChrModelID(id)) {
                    case 0x106A:
                    case 0x10F8:
                    case 0x10FA:
                        break;
                    default:
                        MsSetChrVisible(*list, 0);
                        break;
                    }
                }
next_chr:
                ;
            }
        }
        s3->state++;
        /* fallthrough */
    }
    case 411:
        s3->stateFrames = 0;
        s3->state++;
        /* fallthrough */
    case 412:
        p71e0->translation[2] -= 1.0f;
        if (s3->stateFrames >= 40) {
            s3->state++;
        }
        break;

    case 413:
        break;

    case 400:
        p7430->vector[1] = -14.0f;
        p7430->vector[0] = 0.0f;
        p7430->vector[2] = 0.0f;
        p7790->angles[0] = -0x3000;
        p7790->angles[1] = 0x1000;
        p7790->angles[2] = 0;
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        p71e0->translation[2] = -80.0f;
        camera_position(p5310, vec40);
        camera_range(p5310, 786.0f, 0.0f, 0);
        camera_angle(p5310, 0);
        setCameraSource30(p5310, p52d0);
        s3->state++;
        break;

    case 401:
        set_camera_value_60(p5310, 0.9f);
        s3->state++;
        /* fallthrough */
    case 402:
        p52d0->sampleTime += 7.0f;
        if (p52d0->flags & 1) {
            p7230->source = &D_01B00AC0;
            sceVu0CopyVector(p7230->translation, p52d0->position);
            setCameraSource30(p5310, p7230);
            s3->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        float *f80;
        set_camera_value_60(p5310, 0.0f);
        f80 = (p71e0 + 1)->translation;
        sceVu0CopyVector(f80, p6e00->position);
        queryPosition(p70a0, vec40);
        p7230->translation[1] = vec40[1] - 20.0f;
        {
            sceVu0InversMatrix(mat00, p7fa0->matrix);
        }
        sceVu0ApplyMatrix(p7430->vector, mat00, f80);
        p71e0->translation[2] = 150.0f;
        p7790->angles[0] = 0x2000;
        p7790->angles[1] = -0x1000;
        p7790->angles[2] = 0;
        p71e0->translation[1] = 0.0f;
        p71e0->translation[0] = 0.0f;
        s3->state++;
        break;
    }

    case 701:
        break;

    case 10000: {
        void *mA4 = p5310;
        void *mA8;
        void *mAC;
        EgoNode_detach(&mA4);
        mA8 = p5310;
        func_01B0E5D0(&mA8);
        mAC = s0->p0;
        EgoListItm_unlink(&mAC);
        break;
    }
    }

    s3->stateFrames = (s32)((u32)s3->stateFrames + 1U);
    s3->totalFrames = (s32)((u32)s3->totalFrames + 1U);
}
