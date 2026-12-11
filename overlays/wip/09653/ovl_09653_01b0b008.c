#include "scene_translation.h"
#include "character_node_init.h"
#include "effect_character.h"
#include "model_light_fade.h"
#include "camera_commands.h"
#define TARGET_GROUP_HEIGHT_OFFSET
#include "target_group.h"
#include "particle_tracker.h"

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




typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj7760Elem; /* size 0x30 */

extern s32 D_01B0090C;
extern u8 D_01B00A60[];
extern ComponentTransformNode D_01B00AC0;
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D60[];
extern ParticleTracker D_01B052D0;
extern u8 D_01B05310[];
extern TargetGroup D_01B05450;
extern SceneCharacterTransform D_01B06BE0;
extern ModelLight D_01B06D40;
extern u8 D_01B06E00[];
extern P5Chr D_01B070A0;
extern SceneTranslation D_01B07190[3];
extern SceneVectorNode D_01B07340[6];
extern Obj7760Elem D_01B07760[2];
extern ComponentTransformNode D_01B07FA0[];
extern ComponentTransformNode D_01B080F0;
extern u8 D_01B09BD8[];
extern u8 D_01B09DD0[];
extern float D_01B1B6E8;

extern s32 func_001B4E18(s32);
extern void func_001B5810(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A880(void *, void *);
extern void func_01B0ACA8(void *, void *);
extern void func_01B0D3C0(void *);
extern void func_01B0DFF0(void *);
extern void func_01B0E010(void *);
extern void func_01B0E090(CameraValue *);
extern void func_01B0E0A8(CameraValue *);
extern void func_01B0E250(CameraAngle *);
extern void func_01B0E2E0(CameraPosition *);
extern void func_01B0E430(CameraRange *);
extern void func_01B0E4C0(CameraInit *);
extern void func_01B0E5D0(void *);
extern void func_01B0EBD0(void *);
extern void func_01B10F60(void *);
extern void func_01B11078(void *);
extern void func_01B110E8(CharacterNodeInit *);
extern void func_01B13E88(ModelLightInit *);
extern void func_01B13FB8(void *);
extern void func_01B14B40(void *);
extern void func_01B15010(SceneTranslationInit *);
extern void func_01B156A8(void *);
extern void func_01B16360(ComponentTransformInit *);
extern void func_01B1A390(void *);

typedef union {
    struct { void *object, *argument; } args;
    float f[2];
} ObjectMessage;

typedef union {
    struct { void *object, *argument, *attachment; } args;
    float f[3];
    SceneTranslationInit translation;
} AttachmentMessage;

typedef struct { void *p0; void *p4; float f8; } MsgF1;
extern void func_01B0D728(TargetGroupInit *);

static inline void set_translation(SceneTranslation *node, float x, float y, float z) {
    node->translation[2] = z;
    node->translation[1] = y;
    node->translation[0] = x;
}

static inline void initCharacterNode(P5Chr *object, void *parent, u8 *base90c, u8 flags) {
    CharacterNodeInit m;
    CharacterNodeInit *mp = &m;
    s32 w8;

    w8 = *(s32 *)(base90c + 0x90C);
    /* DEBT(ORDER): Keep the resource-field store ahead of the call-argument move. */
    mp->parent = parent;
    __asm__ volatile("");

    m.object = object;
    m.characterId = w8;
    m.flags = flags;
    func_01B110E8(mp);
}
typedef struct { SceneVectorNode *object; u8 *parent; } AttachArg;
static inline void call_14b40(SceneVectorNode *p0, u8 *p4) {
    AttachArg m;
    m.object = p0;
    m.parent = p4;
    func_01B14B40(&m);
}
static inline void call_10f60(void *object, void *position) {
    ObjectMessage message = {{object, position}};
    func_01B10F60(&message);
}
static inline void call_10f60_p(void *object, void *position) {
    ObjectMessage message;
    message.args.object = object;
    message.args.argument = position;
    func_01B10F60(&message);
}
static inline void call_156a8_v(void *p0, void *p4) {
    /* DEBT(ORDER): Constrain the owner store ahead of the resource field for 156A8. */
    ObjectMessage m; ObjectMessage *mp = &m; *(void *volatile *)&m.args.object = p0; mp->args.argument = p4; func_01B156A8(mp);
}
static inline void call_15010_v(SceneTranslation *node, void *parent, ComponentTransformNode *source) {
    SceneTranslationInit m;
    m.object = node;
    /* DEBT(ORDER): Store the parent before the source in this constructor call. */
    m.parent = parent;
    m.source = source;
    func_01B15010(&m);
}
static inline void call_11078(void *p0, void *p4) {
    ObjectMessage message;
    message.args.object = p0;
    message.args.argument = p4;
    func_01B11078(&message);
}
static inline void initialize_transform(ComponentTransformNode *object, void *parent, void *componentData,
                                        SceneVectorNode *position, Obj7760Elem *rotation, void *scale)
{
    ComponentTransformInit command;
    command.position = position;
    command.object = object;
    command.parent = parent;
    command.scale = scale;
    command.componentData = componentData;
    command.rotation = rotation;
    func_01B16360(&command);
}
static inline void initialize_transform2(ComponentTransformNode *object, void *parent, void *componentData,
                                        SceneVectorNode *position, Obj7760Elem *rotation, void *scale)
{
    ComponentTransformInit command;
    command.position = position;
    command.scale = scale;
    command.object = object;
    rotation->w24 = -0x2000;
    rotation->w20 = 0;
    rotation->w28 = 0;
    command.parent = parent;
    command.componentData = componentData;
    command.rotation = rotation;
    func_01B16360(&command);
}
static inline void initModelLight(ModelLight *object, struct P6Node *parent) {
    ModelLightInit message;
    message.object = object;
    message.parent = parent;
    func_01B13E88(&message);
}
static inline void call_13fb8(void *p0, void *p4, float f8) {
    MsgF1 message;
    MsgF1 *mp = &message;
    message.p0 = p0;
    message.p4 = p4;
    mp->f8 = f8;
    func_01B13FB8(mp);
}
static inline void initialize_target_group(TargetGroup *group, void *parent, s32 sourceId, s32 groupArg, u8 flags, float heightOffset) {
    TargetGroupInit message;
    TargetGroupInit *command;

    /* DEBT(ORDER): Keep the D728 scalar and character-ID setup before the command address. */
    __asm__ volatile("");
    /* DEBT(ORDER): Set up a0 before the resource and ID stores. */
    command = &message; __asm__("" : "+r"(command));
    /* DEBT(ORDER): Scheduling fence. Set up a0 before the resource and ID stores. */
    __asm__ volatile("");
    message.parent = parent;
    message.sourceId = sourceId;
    /* DEBT(ORDER): Schedule the byte flag before the scalar store at offset 0x14. */
    message.flags = flags; __asm__ volatile("");
    /* DEBT(ORDER): Preserve the scalar store before setting the message owner. */
    *(float volatile *)&message.heightOffset = heightOffset;
    /* DEBT(ORDER): Schedule the owner store before writing the last integer argument. */
    message.group = group; __asm__ volatile("");
    message.w0C = groupArg;
    func_01B0D728(command);
}
static inline void call_0d3c0(void *p0, void *p4, void *p8) {
    AttachmentMessage message;
    message.args.object = p0;
    message.args.argument = p4;
    message.args.attachment = p8;
    func_01B0D3C0(&message);
}
static inline void call_15010(SceneTranslation *node, void *parent, ComponentTransformNode *source) {
    SceneTranslationInit m;
    m.object = node;
    m.parent = parent;
    m.source = source;
    func_01B15010(&m);
}
/* DEBT(FAKE): Split literal addresses reproduce the retail loads in this constructor call. */
static inline void call_15010_a(void) {
    AttachmentMessage m;
    /* DEBT(REG): Build the attachment address 01B06BE0 in a2 for message offset 8. */
    register u32 attachmentAddress __asm__("$6");
    /* DEBT(REG): Build the owner address 01B07190 in a3 for the first message field. */
    register u32 ownerAddress __asm__("$7");
    u8 *resource;
    /* DEBT(ORDER): Start the attachment address before materializing the owner-address high half. */
    attachmentAddress = 0x01B00000u; __asm__("" : "+r"(attachmentAddress));
    /* DEBT(ORDER): Start the owner address before completing the attachment pointer. */
    ownerAddress = 0x01B00000u; __asm__("" : "+r"(ownerAddress));
    attachmentAddress += 0x6BE0;
    ownerAddress += 0x7190;
    m.args.attachment = (void *)attachmentAddress;
    resource = D_01B00D00;
    m.args.object = (void *)ownerAddress;
    /* DEBT(ORDER): Keep the volatile resource store ahead of dispatch. */
    *(void *volatile *)&m.args.argument = resource; __asm__ volatile("");
    func_01B15010(&m.translation);
}

static inline void initialize_camera(void *object, void *parent, float distance)
{
    CameraInit message;
    message.parent = parent;
    message.distance = distance;
    message.object = object;
    func_01B0E4C0(&message);
}

static inline void set_camera_value_64(void *object, float value)
{
    CameraValue message;
    message.object = object;
    message.value = value;
    func_01B0E090(&message);
}

static inline void call_0dff0(void *p0, void *p4) {
    ObjectMessage m; m.args.object = p0; m.args.argument = p4; func_01B0DFF0(&m);
}
static inline void call_0e010(void *p0, void *p4) {
    ObjectMessage m; m.args.object = p0; m.args.argument = p4; func_01B0E010(&m);
}
static inline void camera_position(void *object, float *position) {
    CameraPosition m;
    m.object = object;
    m.position = position;
    func_01B0E2E0(&m);
}
static inline void camera_range(void *object, float distance, float rate, u32 mode) {
    CameraRange m;
    m.object = object;
    m.distance = distance;
    m.rate = rate;
    m.mode = mode;
    func_01B0E430(&m);
}
static inline void camera_angle(void *object, s32 angle) {
    CameraAngle m;
    m.object = object;
    m.angle = angle;
    func_01B0E250(&m);
}
static inline void set_camera_value_60(void *object, float value)
{
    CameraValue message;
    message.object = object;
    message.value = value;
    func_01B0E0A8(&message);
}

void func_01B0B008(ArgB008 *s0)
{
    float mat00[16];
    float vec40[4];
    /* The camera matrix and vector occupy 0x00 through 0x4F. Commands start at 0x70. */
    u8 pad50[0x20];
    SceneTranslation *p71e0;
    SceneVectorNode *p7430;
    u8 *p7430_b;
    P5Chr *p70a0;
    u8 *p70a0_b;
    Obj7760Elem *p7760;
    Obj7760Elem *p7790;
    ModelLight *p6d40;
    u8 *p5310;
    ParticleTracker *p52d0;
    SceneVectorNode *p7340;
    SceneTranslation *p7190;
    ComponentTransformNode *p80f0;
    u8 *p6e00;
    TargetGroup *p5450;
    ComponentTransformNode *p7fa0;
    SceneTranslation *p7230;
    ObjB008 *s3;
    s32 clob;
    p71e0 = &D_01B07190[1];
    p7430 = &D_01B07340[5];
    p7430_b = (u8 *)p7430 + 1;
    p70a0 = &D_01B070A0;
    p70a0_b = (u8 *)p70a0 + 1;
    p7760 = &D_01B07760[0];
    /* DEBT(FAKE): This output has no program value. Its sole consumer constrains allocation of the fog pointer. */
    __asm__("" : "=r"(clob));
    p7790 = p7760 + 1;
    p6d40 = &D_01B06D40;
    /* DEBT(FAKE): Tie the fog pointer to the dummy output to reproduce its live range at state dispatch. */
    __asm__("" : "+r"(p6d40) : "r"(clob));
    p52d0 = &D_01B052D0;
    p5310 = D_01B05310;
    p7340 = &D_01B07340[0];
    p7190 = &D_01B07190[0];
    p80f0 = &D_01B080F0;
    p6e00 = D_01B06E00;
    p5450 = &D_01B05450;
    p7fa0 = D_01B07FA0;
    p7230 = (p71e0 + 1);
    s3 = s0->obj;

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
            /* DEBT(FAKE): Reserve v0 as a dummy output to reproduce register pressure before loading the character ID. */
            /* DEBT(REG): Reserve v0 as a dummy output to reproduce register pressure before loading the character ID. */
            register s32 dv0 __asm__("$2");
            /* DEBT(FAKE): Reserve v1 as a second dummy output before loading the character ID. */
            /* DEBT(REG): Reserve v1 as a second dummy output before loading the character ID. */
            register s32 dv1 __asm__("$3");
            u8 *base90c;
            /* DEBT(FAKE): These empty outputs manufacture the v0/v1 dependencies for the ID-base expression. */
            __asm__ volatile("" : "=r"(dv0), "=r"(dv1));
            base90c = (u8 *)0x01B00000;
            /* DEBT(FAKE): Consume the dummy outputs while forming the base used to load D_01B0090C. */
            __asm__ volatile("" : "+r"(base90c) : "r"(dv0), "r"(dv1));
            initCharacterNode(p70a0, D_01B00D20, base90c, 0);
        }
        f1_0 = 1.0f;
        /* DEBT(FAKE): The two unused pointers one byte into each object reproduce register allocation across character setup. */
        __asm__("" : : "g"(p7430_b), "g"(p70a0_b));
        m40 = -40.0f;
        func_01B0A880(D_01B09DD0, p70a0);
        call_14b40(p7340, D_01B00D20);
        call_10f60(p70a0, &p7340->vector[0]);
        /* DEBT(ORDER): Constrain the scale store to occur between the output-vector and attachment calls. */
        *(float volatile *)&p7340->vector[3] = f1_0;
        call_156a8_v(&D_01B07760[0], D_01B00D20);
        call_11078(p70a0, &p7760->w20);
        initialize_transform(D_01B07FA0, D_01B00D20, &D_01B00AC0, p7340, &D_01B07760[0], D_01B00A60);
        initModelLight(p6d40, (struct P6Node *)D_01B00D60);
        p6d40->factors[3] = 0.5f;
        p6d40->factors[2] = 0.5f;
        p6d40->factors[1] = 0.5f;
        p6d40->factors[0] = 0.5f;
        p6d40->color[2] = 0.5f;
        p6d40->color[1] = 0.5f;
        p6d40->color[0] = 0.5f;
        call_13fb8(p6d40, 0, 1.0f);
        initialize_target_group(p5450, D_01B00D20, D_01B0090C, 0, 0, -112.0f);
        func_01B0ACA8(D_01B09BD8, p5450);
        call_0d3c0(p6e00, D_01B00D20, p5450);
        call_15010_a();
        set_translation(p7190, -0.55f, 15.0f, -0.1f);
        call_14b40(p7430, D_01B00D20);
        {
            float f28 = D_01B1B6E8;
            float f1 = -10.0f;
            float f0 = -18.0f;
            /* DEBT(ORDER): Prepare all three spatial components before writing the four-component vector. */
            __asm__("" : "+f"(f1), "+f"(f0), "+f"(f28));
            /* DEBT(ORDER): Write the 7430 vector starting with the first spatial component. */
            *(volatile float *)&p7430->vector[0] = f1;
            /* DEBT(ORDER): Write the second component between the first and third. */
            *(volatile float *)&p7430->vector[1] = f0;
            /* DEBT(ORDER): Write the ROM-sourced third component before the homogeneous coordinate. */
            *(volatile float *)&p7430->vector[2] = f28;
            /* DEBT(ORDER): Finish the vector with its homogeneous coordinate before the attachment call. */
            *(volatile float *)&p7430->vector[3] = f1_0;
        }
        call_156a8_v(p7790, D_01B00D20);
        initialize_transform2(&D_01B080F0, D_01B00D20, p7fa0, p7430, p7790, D_01B00A60);
        call_15010(p7230, D_01B00D20, p7fa0);
        {
            /* DEBT(ORDER): Load the source x coordinate before y and z. */
            float f2 = p7430->vector[0];
            /* DEBT(ORDER): Load y before z and before storing the destination. */
            float f0 = p7430->vector[1];
            /* DEBT(ORDER): Finish the source loads before copying the three coordinates. */
            float f1 = p7430->vector[2];
            /* DEBT(ORDER): Write the copied first coordinate before the other two. */
            p7230->translation[0] = f2;
            /* DEBT(ORDER): Keep the copied second coordinate between the first and third stores. */
            p7230->translation[1] = f0;
            /* DEBT(ORDER): Complete the copied vector before calling 15010. */
            p7230->translation[2] = f1;
        }
        call_15010_v(p71e0, D_01B00D20, p80f0);
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        p71e0->translation[2] = m40;
        initialize_camera(p5310, D_01B00D20, 786.0f);
        set_camera_value_64(p5310, 0.0f);
        call_0dff0(p5310, p7230);
        call_0e010(p5310, p71e0);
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
        p7790->w20 = -0x3000;
        p7790->w24 = 0x1000;
        p7790->w28 = 0;
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        {
            s32 cntA0;
            list = func_001E4F58(0x10, &cntA0);
            for (i = 0; i < cntA0; list++, i++) {
                s32 id = *list;
                if (id != D_01B0090C) {
                    s32 n = p5450->count;
                    s32 j;
                    for (j = 0; j < n; j++) {
                        Target *target = &p5450->targets[j];
                        if (id == target->character.id) {
                            goto next_chr;
                        }
                    }
                    switch (func_001B4E18(id)) {
                    case 0x106A:
                    case 0x10F8:
                    case 0x10FA:
                        break;
                    default:
                        func_001B5810(*list, 0);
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
        p71e0->translation[2] = -80.0f;
        p7430->vector[1] = -14.0f;
        p7430->vector[0] = 0.0f;
        p7430->vector[2] = 0.0f;
        p7790->w20 = -0x3000;
        p7790->w24 = 0x1000;
        p7790->w28 = 0;
        p71e0->translation[0] = 0.0f;
        p71e0->translation[1] = 0.0f;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        camera_position(p5310, vec40);
        camera_range(p5310, 786.0f, 0.0f, 0);
        camera_angle(p5310, 0);
        call_0dff0(p5310, p52d0);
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
            func_002DD0B0(p7230->translation, p52d0->position);
            call_0dff0(p5310, p7230);
            s3->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        float *f80;
        set_camera_value_60(p5310, 0.0f);
        f80 = (p71e0 + 1)->translation;
        func_002DD0B0(f80, p6e00 + 0x20);
        call_10f60_p(p70a0, vec40);
        p7230->translation[1] = vec40[1] - 20.0f;
        func_002DCF48(mat00, (p80f0 - 1)->matrix);
        func_002DCE08(p7430->vector, mat00, f80);
        p7790->w20 = 0x2000;
        p7790->w24 = -0x1000;
        p7790->w28 = 0;
        p71e0->translation[2] = 150.0f;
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
        func_01B0EBD0(&mA4);
        mA8 = p5310;
        func_01B0E5D0(&mA8);
        mAC = s0->p0;
        func_01B1A390(&mAC);
        break;
    }
    }

    s3->stateFrames = (s32)((u32)s3->stateFrames + 1U);
    s3->totalFrames = (s32)((u32)s3->totalFrames + 1U);
}
