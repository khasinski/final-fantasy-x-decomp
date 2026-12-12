#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../camera_commands.h"
#include "../../blur_node.h"
#include "../../scene_translation.h"
#include "../../transform_node_init.h"
#include "../../color_and_scalar_fade.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;        /* 0x34 */
    s32 stateFrames;        /* 0x38 */
    u32 angularStep;        /* 0x3C */
} ObjB778;

typedef struct {
    void *node;
    ObjB778 *obj;
} ArgB778;

typedef struct {
    u8 pad00[0x1C];
    s8 b1C;         /* 0x1C */
    u8 pad1D[3];
    float f20;      /* 0x20 */
    s32 w24;        /* 0x24 */
} Obj4280;

typedef struct {
    P5Chr *character;
    const float *position;
} CharacterPositionInput;

typedef struct {
    P5Chr *character;
    float *vector;
} CharacterVectorOutput;

typedef struct {
    P5Chr *character;
    s32 *angles;
} CharacterAnglesOutput;

typedef struct {
    P5Chr *character;
    float value;
} CharacterScalar;

typedef union {
    CharacterPositionInput positionInput;
    CharacterVectorOutput vectorOutput;
    CharacterAnglesOutput anglesOutput;
    CharacterScalar scalar;
    CameraTarget target;
    BlurNodeInit blur;
    SceneTranslationInit translation;
    ComponentTransformInit transform;
    CameraVectorCommand vectorCommand;
    CameraAngularAxes angularAxes;
    CameraLinearAxes linearAxes;
    CameraFlag flag;
    CameraInit cameraInit;
    CameraValue cameraValue;
    CameraVectorBlend blend;
    CameraAngle cameraAngle;
    CameraPosition cameraPosition;
    CameraRange range;
    ColorAndScalarFade fade;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } p;
    CharacterNodeInit characterInit;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } flags;
    struct {
        void *p0;
        float f4;
        float f8;
        float fC;
    } floats;
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } pointerFloats;
    ColorTransitionMessage color;
    struct {
        void *p0;
        s32 w4;
        s32 w8;
        s32 wC;
    } integers;
    float f[4];
} SceneCommand;

extern u8 D_01B00964;
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern P6Node30 D_01B00CA0;
extern u8 D_01B00CD0[];
extern ComponentTransformNode D_01B00D30;
extern P6Node D_01B00F90;
extern u8 D_01B00FB0[];
extern SceneVectorNode D_01B00FF0;
extern SceneVectorNode D_01B01020;
extern SceneRotationNode D_01B01050;
extern ComponentTransformNode D_01B01080;
extern Obj4280 D_01B04280;
extern BlurNode D_01B04330;
extern CameraTargetState D_01B043B0;
extern ColorTransition D_01B04A90;
extern P5Chr D_01B04AF0;
extern SceneTranslation D_01B04C80[4];
extern SceneVectorNode D_01B04EB0[10];
extern SceneRotationNode D_01B05120[5];
extern ComponentTransformNode D_01B05210[12];

extern void Ch_MotionSetHokan(struct Chr *, int);
extern void func_001AF2E8(u_long128 *);
extern s32 func_001AF358(void);
extern int MsSetChrVisible(s32, s32);
extern s32 func_001CE050(s32, s32);
extern u8 *MsGetBattleList(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B10838(void *);
extern void func_01B10C80(void *);
extern void func_01B10CE8(CameraTarget *);
extern void func_01B10D08(CameraTarget *);
extern void func_01B10D28(CameraVectorCommand *);
extern void func_01B10D48(CameraVectorCommand *);
extern void func_01B10D68(CameraVectorCommand *);
extern void func_01B10D88(CameraValue *);
extern void func_01B10DA0(CameraValue *);
extern void func_01B10DB8(CameraAngularAxes *);
extern void func_01B10F48(CameraAngle *);
extern void func_01B10F88(CameraPosition *);
extern void func_01B10FB8(CameraLinearAxes *);
extern void func_01B11078(CameraVectorBlend *);
extern void func_01B110D8(CameraRange *);
extern void func_01B11120(CameraFlag *);
extern void func_01B11168(CameraInit *);
extern void func_01B11278(void *);
extern void func_01B11280(void *);
extern void func_01B11878(void *);
extern void func_01B121D0(BlurNodeInit *);
extern void func_01B12828(void *);
extern void func_01B12890(ColorAndScalarFade *);
extern void func_01B12918(void *);
extern void func_01B12B70(ColorTransitionMessage *);
extern void func_01B13648(void *);
extern void func_01B136B8(CharacterVectorOutput *);
extern void func_01B138B0(void *);
extern void func_01B13AE0(CharacterPositionInput *);
extern void func_01B13E28(CharacterVectorOutput *);
extern void func_01B13F08(CharacterScalar *);
extern void func_01B13F40(CharacterAnglesOutput *);
extern void func_01B13FB0(CharacterNodeInit *);
extern void func_01B14088(void *);
extern void func_01B17A08(void *);
extern void func_01B18468(SceneTranslationInit *);
extern void func_01B18B00(void *);
extern void func_01B197B8(ComponentTransformInit *);
extern void func_01B19840(void *);
extern void func_01B1D7E8(void *);

typedef struct { void *obj; } PtrMsg;

void ovl_09114_b778(ArgB778 *update)
{
    /* DEBT(PADDING): The retail frame leaves 64 bytes before its first live vector. */
    u8 reserved00[0x40];
    union {
        u_long128 quad;
        float components[4];
    } position;
    float vec50[4] __attribute__((aligned(16)));
    s32 vec60[4] __attribute__((aligned(16)));
    union {
        SceneCommand first;
        struct {
            float vector[4];
            SceneCommand command;
        } withVector;
    } work __attribute__((aligned(16)));
    void *mA0;
    s32 cntA4;
    SceneRotationNode *p51e0 = &D_01B05120[4];
    SceneTranslation *p4d70 = &D_01B04C80[3];
    ComponentTransformNode *p5b40 = &D_01B05210[7];
    CameraTargetState *p43b0 = &D_01B043B0;
    Obj4280 *p4280 = &D_01B04280;
    ColorTransition *p4a90 = &D_01B04A90;
    P5Chr *p4af0 = &D_01B04AF0;
    SceneVectorNode *p5060 = &D_01B04EB0[9];
    SceneTranslation *baseNode = p4d70 - 2;
    ComponentTransformNode *p5600 = &D_01B05210[3];
    BlurNode *p4330 = &D_01B04330;
    ObjB778 *controller = update->obj;

    switch (controller->state) {
    case 0:
        controller->state++;
        break;
    case 1:
        break;

    case 150: {
        SceneCommand *first = &work.first;
        SceneVectorNode *translation = p5060 - 9;
        SceneRotationNode *rotationNode = p51e0 - 4;
        u8 *list;
        s32 i;
        {
            CharacterNodeInit *message = &work.first.characterInit;
            work.first.characterInit.characterId = D_01B00B90;
            message->parent = &D_01B00F90;
            work.first.characterInit.object = p4af0;
            work.first.characterInit.flags = 0;
            func_01B13FB0(message);
        }
        func_001AF2E8(&position.quad);
        switch (func_001AF358()) {
        case 0x02350000:
        case 0x02360000:
            position.components[0] -= 40.0f;
            position.components[2] += 60.0f;
            break;
        case 0x02370000:
            position.components[2] -= 135.0f;
            break;
        case 0x02380000:
        case 0x018B0046:
            position.components[0] -= 40.0f;
            break;
        }
        first->positionInput.position = position.components;
        work.first.positionInput.character = p4af0;
        func_01B13AE0(&work.first.positionInput);
        work.first.scalar.character = p4af0;
        work.first.scalar.value = 0.0f;
        func_01B13F08(&work.first.scalar);
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = p4af0;
        func_01B14088(&work.first);
        work.first.p.p0 = translation;
        first->p.p4 = &D_01B00F90;
        func_01B17A08(&work.first);
        work.first.vectorOutput.vector = translation->vector;
        work.first.vectorOutput.character = p4af0;
        func_01B13E28(&work.first.vectorOutput);
        translation->vector[3] = 1.0f;
        work.first.p.p0 = rotationNode;
        first->p.p4 = &D_01B00F90;
        func_01B18B00(&work.first);
        work.first.anglesOutput.angles = rotationNode->angles;
        work.first.anglesOutput.character = p4af0;
        func_01B13F40(&work.first.anglesOutput);
        if (func_001AF358() == 0x02370000) {
            rotationNode->angles[1] = (s32)((u32)rotationNode->angles[1] - 0x4000U);
        }
        {
            ComponentTransformInit *command = &work.withVector.command.transform;
            work.withVector.command.transform.position = translation;
            work.withVector.command.transform.object = p5600;
            command->componentData = &D_01B00D30;
            command->rotation = rotationNode;
            work.withVector.command.transform.parent = &D_01B00F90;
            command->scale = D_01B00CD0;
            func_01B197B8(command);
        }
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = p5600;
        func_01B19840(&work.first);
        first->p.p4 = &D_01B00F90;
        work.first.p.p0 = &D_01B00FF0;
        func_01B17A08(&work.first);
        D_01B00FF0.vector[0] = 0.0f;
        D_01B00FF0.vector[1] = 0.0f;
        D_01B00FF0.vector[2] = 0.0f;
        D_01B00FF0.vector[3] = 1.0f;
        work.first.p.p0 = &D_01B01020;
        work.first.p.p4 = &D_01B00F90;
        func_01B17A08(&work.first);
        {
            CharacterVectorOutput *message = &work.first.vectorOutput;
            message->character = p4af0;
            message->vector = D_01B01020.vector;
            func_01B136B8(message);
        }
        first->p.p4 = &D_01B00F90;
        work.first.p.p0 = &D_01B01050;
        func_01B18B00(&work.first);
        {
            ComponentTransformInit *command = &work.first.transform;
            command->position = &D_01B00FF0;
            command->rotation = &D_01B01050;
            D_01B01050.angles[0] = 0;
            D_01B01050.angles[1] = 0;
            D_01B01050.angles[2] = 0;
            command->scale = &D_01B01020;
            command->object = &D_01B01080;
            command->parent = &D_01B00F90;
            command->componentData = p5600;
            func_01B197B8(command);
        }
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = &D_01B01080;
        func_01B19840(&work.first);
        first->p.p4 = &D_01B01080;
        work.first.p.p0 = p4af0;
        func_01B138B0(&work.first);
        mA0 = p4af0;
        func_01B13648(&mA0);
        func_001CE050(D_01B00B90, 0xD8);
        Ch_MotionSetHokan(p4af0->chr, 0);
        {
            SceneTranslationInit *message = &work.withVector.command.translation;
            message->parent = &D_01B00F90;
            message->source = p5600;
            work.withVector.command.translation.object = &D_01B04C80[2];
            func_01B18468(message);
        }
        D_01B04C80[2].translation[1] = -14.0f;
        {
            CameraInit *message = &work.withVector.command.cameraInit;
            message->parent = &D_01B00F90;
            message->distance = 700.0f;
            message->object = &D_01B043B0;
            func_01B11168(message);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            work.withVector.command.cameraValue.object = &D_01B043B0;
            work.withVector.command.cameraValue.value = 0.0f;
            func_01B10DA0(message);
        }
        work.withVector.command.target.target = &D_01B04C80[2];
        work.withVector.command.target.object = &D_01B043B0;
        func_01B10CE8(&work.withVector.command.target);
        work.withVector.vector[1] = -16.0f;
        work.withVector.vector[2] = -4.0f;
        work.withVector.vector[3] = 1.0f;
        work.withVector.vector[0] = 0.0f;
        func_002DCE08(work.withVector.vector, D_01B05210[3].matrix, work.withVector.vector);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = work.withVector.vector;
            message->object = &D_01B043B0;
            func_01B10D28(message);
        }
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = work.withVector.vector;
            work.withVector.vector[0] = 10.0f;
            message->object = &D_01B043B0;
            work.withVector.vector[1] = 0.0f;
            work.withVector.vector[2] = 0.0f;
            func_01B10F88(message);
        }
        if (func_001AF358() != 0x02370000) {
            list = MsGetBattleList(0x10, &cntA4);
            for (i = 0; i < cntA4; i++, list++) {
                if (*list != D_01B00B90 && *list != D_01B00B84 && *list != 0xFF) {
                    MsSetChrVisible(*list, 0);
                }
            }
        }
        controller->stateFrames = 0;
        controller->state++;
    }
    case 151: {
        position.components[1] = -1.0f;
        position.components[2] = -50.0f;
        position.components[0] = 0.0f;
        position.components[3] = 1.0f;
        func_002DCE08(position.components, p5600->matrix, position.components);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = position.components;
            work.withVector.command.vectorCommand.object = p43b0;
            func_01B10D48(&work.withVector.command.vectorCommand);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            message->value = 0.985f;
            func_01B10DA0(message);
        }
        {
            SceneCommand *message = &work.withVector.command;
            work.withVector.command.p.p0 = p4280;
            message->p.p4 = D_01B00FB0;
            func_01B10838(&work.withVector.command);
        }
        D_01B04280.f20 = 1.0f;
        D_01B04280.b1C = 0;
        D_01B04280.w24 = 0;
        work.withVector.command.flags.p0 = &D_01B043B0;
        work.withVector.command.flags.b5 = D_01B00964;
        func_01B11280(&work.withVector.command);
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 152: {
        s32 v = (s32)(((float)((s32)(70U - (u32)controller->stateFrames)) / 70.0f) * 110.0f);
        D_01B04280.b1C = (s8)v;
        if ((u8)v == 0) {
            controller->state++;
        }
        break;
    }
    case 153:
        break;

    case 160:
        controller->state = 161;
        controller->stateFrames = 0;
        break;

    case 161: {
        if (controller->stateFrames >= 25) {
            {
                SceneCommand *message = &work.withVector.command;
                work.withVector.command.p.p0 = p4a90;
                message->p.p4 = D_01B00FB0;
                func_01B12918(&work.withVector.command);
            }
            p4a90->target.r = 255.0f;
            p4a90->current.a = 128.0f;
            {
                ColorTransitionMessage *message = &work.withVector.command.color;
                p4a90->current.g = 255.0f;
                p4a90->current.r = 255.0f;
                p4a90->target.b = 255.0f;
                p4a90->target.g = 255.0f;
                p4a90->current.b = 255.0f;
                p4a90->target.a = 0.0f;
                message->transition = p4a90;
                message->repetitions = 1;
                message->step = 1.0f / 30.0f;
                func_01B12B70(message);
            }
            position.components[0] = -45.0f;
            position.components[1] = -30.0f;
            position.components[2] = -43.0f;
            position.components[3] = 1.0f;
            func_002DCE08(position.components, p5600->matrix, position.components);
            {
                CameraVectorCommand *message = &work.withVector.command.vectorCommand;
                message->vector = position.components;
                message->object = p43b0;
                func_01B10D48(message);
            }
            work.withVector.command.cameraValue.value = 0.0f;
            work.withVector.command.cameraValue.object = p43b0;
            func_01B10DA0(&work.withVector.command.cameraValue);
            controller->state = 200;
        }
        break;
    }

    case 162:
        break;

    /* The retail linear command consumes three floats per input. In states
     * 200, 411 and 900 the caller replaces only X/Y of some inputs. The Z
     * lane is retained from earlier writes or from the incoming stack. */
    case 200: {
        SceneCommand *sceneCommand = &work.withVector.command;
        work.withVector.command.p.p0 = p51e0;
        sceneCommand->p.p4 = &D_01B00F90;
        func_01B18B00(&work.withVector.command);
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0x6000;
        p51e0->angles[2] = 0;
        work.withVector.command.p.p0 = p5060;
        work.withVector.command.p.p4 = &D_01B00F90;
        func_01B17A08(&work.withVector.command);
        {
            ComponentTransformInit *command = &work.withVector.command.transform;
            work.withVector.command.transform.position = p5060;
            work.withVector.command.transform.componentData = p5600;
            command->rotation = p51e0;
            command->scale = D_01B00CD0;
            p5060->vector[1] = 0.0f;
            p5060->vector[2] = 0.0f;
            p5060->vector[3] = 1.0f;
            p5060->vector[0] = 0.0f;
            command->object = p5b40;
            command->parent = &D_01B00F90;
            func_01B197B8(command);
        }
        sceneCommand->translation.parent = &D_01B00F90;
        p5b40->state = 2;
        work.withVector.command.translation.source = p5b40;
        work.withVector.command.translation.object = p4d70;
        func_01B18468(&work.withVector.command.translation);
        p4d70->translation[1] = -10.0f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.target.target = p4d70;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[2] = 120.0f;
        work.withVector.command.target.object = p43b0;
        func_01B10D08(&work.withVector.command.target);
        {
            CameraAngularAxes *message = &work.withVector.command.angularAxes;
            message->angles = vec60;
            vec60[2] = 0xE000;
            vec60[0] = 0;
            vec60[1] = 0;
            position.components[1] = 0.0f;
            position.components[0] = 0.0f;
            position.components[2] = 0.98f;
            message->object = p43b0;
            message->rates = position.components;
            message->mode = 0;
            func_01B10DB8(message);
        }
        {
            CameraLinearAxes *message = &work.withVector.command.linearAxes;
            position.components[0] = 160.0f;
            position.components[1] = 0.0f;
            vec50[0] = 0.98f;
            vec50[1] = 0.0f;
            work.withVector.command.linearAxes.object = p43b0;
            message->values = position.components;
            message->rates = vec50;
            work.withVector.command.linearAxes.mode = 0;
            func_01B10FB8(message);
        }
        controller->f1C = 3.0f;
        controller->state++;
        break;
    }

    case 201:
        p4d70->translation[2] -= controller->f1C;
        controller->f1C *= 0.975f;
        if (p4d70->translation[2] <= 23.0f) {
            p4d70->translation[2] = 23.0f;
            controller->state = 202;
        }
        break;

    case 202:
        break;

    case 180:
        controller->state = 181;
        break;

    case 181:
        break;

    case 410: {
        work.withVector.command.blur.object = p4330;
        work.withVector.command.blur.parent = D_01B00FB0;
        work.withVector.command.blur.position = &D_01B00CA0;
        work.withVector.command.blur.transform = &D_01B00D30;
        func_01B121D0(&work.withVector.command.blur);
        p4330->fade.targetColor[0] = 128.0f;
        p4330->fade.targetColor[3] = 90.0f;
        {
            ColorAndScalarFade *message = &work.withVector.command.fade;
            p4330->fade.currentColor[2] = 128.0f;
            message->object = p4330;
            p4330->fade.currentColor[0] = 128.0f;
            p4330->fade.currentColor[3] = 0.0f;
            p4330->fade.targetColor[2] = 128.0f;
            p4330->fade.targetColor[1] = 128.0f;
            p4330->fade.currentScalar = 1.0f;
            p4330->fade.targetScalar = 1.0f;
            message->scalarRate = 1.0f;
            message->colorRate = 0.1f;
            p4330->fade.currentColor[1] = 128.0f;
            message->mode = 0;
            func_01B12890(message);
        }
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 411: {
        if (controller->stateFrames >= 10) {
            /* DEBT(REG): Keep the shared camera rate in f2 so f0 and f1 hold the two position components. */
            register float rate __asm__("$f2") = 0.98f;
            position.components[0] = -200.0f;
            vec50[0] = rate;
            vec50[1] = rate;
            {
                CameraLinearAxes *axes = &work.withVector.command.linearAxes;
                axes->object = p43b0;
                position.components[1] = -20.0f;
                axes->rates = vec50;
                axes->values = position.components;
                axes->mode = 0;
                func_01B10FB8(axes);
            }
            vec60[2] = 0x2000;
            position.components[2] = 0.025f;
            {
                CameraAngularAxes *message = &work.withVector.command.angularAxes;
                message->angles = vec60;
                message->rates = position.components;
                message->mode = 1;
                vec60[0] = 0;
                position.components[0] = 0.0f;
                vec60[1] = 0;
                position.components[1] = 0.0f;
                message->object = p43b0;
                func_01B10DB8(message);
            }
            work.withVector.command.cameraValue.value = 0.0f;
            work.withVector.command.cameraValue.object = p43b0;
            func_01B10DA0(&work.withVector.command.cameraValue);
            controller->state++;
        }
        break;
    }

    case 412:
        if (controller->stateFrames >= 25) {
            controller->angularStep = 0x10;
            controller->state++;
            controller->f1C = 0.0f;
        }
    case 413:
        controller->f1C += 0.05f;
        if (p4d70->translation[2] < 30.0f) {
            p4d70->translation[2] += controller->f1C;
        }
        controller->angularStep += 8;
        p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + controller->angularStep);
        break;

    case 400:
        controller->state = 401;
        controller->stateFrames = 0;
    case 401: {
        if (controller->stateFrames >= 4) {
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                p4330->fade.targetColor[3] = 0.0f;
                work.withVector.command.fade.object = p4330;
                message->colorRate = 0.05f;
                message->scalarRate = 1.0f;
                work.withVector.command.fade.mode = 0;
                func_01B12890(message);
            }
            controller->state++;
        }
    }
    case 402:
        controller->f1C += 0.05f;
        if (p4d70->translation[2] < 30.0f) {
            p4d70->translation[2] += controller->f1C;
        }
        controller->angularStep += 8;
        if (p51e0->angles[0] >= -0x7FF) {
            p51e0->angles[0] = (s32)((u32)p51e0->angles[0] - controller->angularStep);
        }
        if (p51e0->angles[1] < 0x5800) {
            p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + controller->angularStep);
        }
        break;

    case 700: {
        SceneCommand *sceneCommand = &work.withVector.command;
        float (*mat56a0)[4] = p5600->matrix;
        D_01B04280.f20 = 1.0f;
        {
            CameraFlag *message = &work.withVector.command.flag;
            work.withVector.command.flag.shift = 0;
            D_01B04280.b1C = 0;
            message->object = p43b0;
            message->set = 1;
            func_01B11120(message);
        }
        {
            CameraFlag *message = &work.withVector.command.flag;
            message->shift = 1;
            message->object = p43b0;
            work.withVector.command.flag.set = 0;
            func_01B11120(message);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        position.components[0] = 30.0f;
        position.components[1] = -9.0f;
        position.components[2] = -25.0f;
        position.components[3] = 0.0f;
        func_002DCE08(position.components, mat56a0, position.components);
        func_002DD020(position.components, &D_01B04C80[0].node.v, position.components);
        work.withVector.command.vectorCommand.object = p43b0;
        sceneCommand->vectorCommand.vector = position.components;
        func_01B10D48(&work.withVector.command.vectorCommand);
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->value = 0.0f;
            message->object = p43b0;
            func_01B10DA0(message);
        }
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        func_01B10D08(&work.withVector.command.target);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        func_01B10CE8(&work.withVector.command.target);
        position.components[0] = 0.0f;
        position.components[1] = 2.5f;
        position.components[2] = 0.0f;
        position.components[3] = 0.0f;
        func_002DCE08(position.components, mat56a0, position.components);
        func_002DD020(position.components, &baseNode->node.v, position.components);
        work.withVector.command.vectorCommand.object = p43b0;
        sceneCommand->vectorCommand.vector = position.components;
        func_01B10D68(&work.withVector.command.vectorCommand);
        position.components[0] = 60.0f;
        position.components[1] = -10.0f;
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            work.withVector.command.cameraPosition.object = p43b0;
            message->position = position.components;
            position.components[2] = 0.0f;
            func_01B10F88(message);
        }
        controller->state++;
        break;
    }

    case 701:
        break;

    case 702: {
        position.components[0] = 10.0f;
        position.components[2] = -70.0f;
        position.components[1] = 0.0f;
        position.components[3] = 0.0f;
        func_002DCE08(position.components, p5600->matrix, position.components);
        func_002DD020(position.components, &D_01B04C80[0].node.v, position.components);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            message->vector = position.components;
            func_01B10D48(&work.withVector.command.vectorCommand);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            message->value = 0.95f;
            func_01B10DA0(message);
        }
        {
            CameraRange *message = &work.withVector.command.range;
            work.withVector.command.range.object = p43b0;
            message->distance = 400.0f;
            message->rate = 0.95f;
            work.withVector.command.range.mode = 0;
            func_01B110D8(message);
        }
        controller->state++;
        break;
    }

    case 703:
        break;

    case 704:
        controller->state = 705;
        break;

    case 705:
        break;

    case 170: {
        position.components[0] = 0.0f;
        position.components[1] = -14.0f;
        position.components[2] = 0.0f;
        position.components[3] = 1.0f;
        func_002DCE08(position.components, p5600->matrix, position.components);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            message->vector = position.components;
            message->rate = 0.01f;
            message->object = p43b0;
            func_01B11078(message);
        }
        p5060->vector[0] = 0.0f;
        p5b40->state = 3;
        p5060->vector[1] = -14.0f;
        p5060->vector[2] = 0.0f;
        p4d70->translation[2] = 50.0f;
        p4d70->translation[3] = 1.0f;
        p51e0->angles[0] = 0x1400;
        p51e0->angles[1] = 0x1000;
        p51e0->angles[2] = 0;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[1] = 0.0f;
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        func_01B10DA0(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        func_01B10D08(&work.withVector.command.target);
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = position.components;
            position.components[0] = -2000.0f;
            position.components[1] = 0.0f;
            position.components[2] = 0.0f;
            message->object = p43b0;
            func_01B10F88(message);
        }
        controller->f1C = -100.0f;
        controller->state++;
    }
    case 171:
        controller->state++;
    case 172: {
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = position.components;
            p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + 0x60U);
            position.components[0] = controller->f1C;
            message->object = p43b0;
            position.components[1] = 0.0f;
            position.components[2] = 0.0f;
            func_01B10F88(message);
        }
        controller->f1C = (controller->f1C + 3.0f) - 1.0f;
        p4d70->translation[2] -= 0.45f;
        break;
    }

    case 1000: {
        SceneCommand *sceneCommand = &work.withVector.command;
        float *t18 = D_01B04C80[0].translation;
        work.withVector.command.flag.shift = 0;
        work.withVector.command.flag.object = p43b0;
        sceneCommand->flag.set = 1;
        func_01B11120(&work.withVector.command.flag);
        {
            CameraFlag *message = &work.withVector.command.flag;
            message->shift = 1;
            message->object = p43b0;
            work.withVector.command.flag.set = 0;
            func_01B11120(message);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        func_01B10CE8(&work.withVector.command.target);
        func_002DCE08(position.components, p5600->matrix, t18);
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        func_01B10D88(&work.withVector.command.cameraValue);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->object = p43b0;
            message->vector = position.components;
            func_01B10D68(message);
        }
        func_002DD0B0(p5060->vector, t18);
        p4d70->translation[0] = 15.0f;
        p4d70->translation[1] = -7.5f;
        p4d70->translation[2] = -22.5f;
        p4d70->translation[3] = 1.0f;
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0;
        p51e0->angles[2] = 0;
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            work.withVector.command.cameraValue.value = 0.0f;
            func_01B10DA0(message);
        }
        work.withVector.command.target.target = p4d70;
        work.withVector.command.target.object = p43b0;
        func_01B10D08(&work.withVector.command.target);
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->object = p43b0;
            position.components[0] = 160.0f;
            message->position = position.components;
            position.components[1] = 0.0f;
            position.components[2] = 0.0f;
            func_01B10F88(message);
        }
        controller->f1C = 0.05f;
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 1001:
        controller->state = 1002;
    case 1002: {
        if (controller->stateFrames >= 10) {
            p4330->fade.currentColor[3] = 0.0f;
            p4330->fade.targetColor[3] = 80.0f;
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                message->object = &D_01B04330;
                message->colorRate = 0.05f;
                message->scalarRate = 1.0f;
                message->mode = 0;
                func_01B12890(message);
            }
            controller->state++;
        }
    }
    case 1003:
        controller->f1C += 1.0f;
        p4d70->translation[0] += 2.0f;
        p4d70->translation[1] += 1.5f;
        p4d70->translation[2] -= 2.5f;
        if (controller->stateFrames >= 30) {
            controller->state++;
        }
    case 1004: {
        func_002DD0B0(position.components, D_01B04C80[0].translation);
        position.components[2] += 2.0f;
        position.components[1] -= controller->f1C;
        func_002DCE08(position.components, p5600->matrix, position.components);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = position.components;
            message->object = p43b0;
            func_01B10D68(message);
        }
        break;
    }

    case 800:
        controller->state = 801;
        break;

    case 801:
        break;

    case 900: {
        {
            ColorAndScalarFade *message = &work.withVector.command.fade;
            p4330->fade.targetColor[3] = 0.0f;
            message->object = p4330;
            message->mode = 0;
            message->colorRate = 1.0f;
            message->scalarRate = 1.0f;
            func_01B12890(message);
        }
        position.components[0] = -2.0f;
        position.components[1] = -20.0f;
        position.components[2] = -70.0f;
        position.components[3] = 1.0f;
        func_002DCE08(position.components, p5600->matrix, position.components);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            message->object = p43b0;
            message->rate = 0.01f;
            message->vector = position.components;
            func_01B11078(message);
        }
        p5060->vector[0] = -7.0f;
        p5060->vector[1] = -10.0f;
        p5060->vector[2] = -70.0f;
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0;
        p51e0->angles[2] = 0;
        p4d70->translation[2] = 130.0f;
        p4d70->translation[3] = 1.0f;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[1] = 0.0f;
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        func_01B10DA0(&work.withVector.command.cameraValue);
        work.withVector.command.target.target = p4d70;
        work.withVector.command.target.object = p43b0;
        func_01B10D08(&work.withVector.command.target);
        {
            CameraLinearAxes *message = &work.withVector.command.linearAxes;
            message->values = position.components;
            message->rates = vec50;
            position.components[0] = 0.0f;
            position.components[1] = 0.0f;
            vec50[0] = 0.0f;
            vec50[1] = 0.0f;
            message->object = p43b0;
            work.withVector.command.linearAxes.mode = 0;
            func_01B10FB8(message);
        }
        {
            CameraRange *message = &work.withVector.command.range;
            message->object = p43b0;
            message->distance = 400.0f;
            work.withVector.command.range.rate = 0.0f;
            work.withVector.command.range.mode = 0;
            func_01B110D8(message);
        }
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 901: {
        p4d70->translation[2] -= 1.2f;
        if (controller->stateFrames >= 70) {
            position.components[0] = -12.0f;
            position.components[1] = -25.0f;
            position.components[2] = -70.0f;
            position.components[3] = 1.0f;
            func_002DCE08(position.components, p5600->matrix, position.components);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->vector = position.components;
                message->rate = 0.01f;
                message->object = p43b0;
                func_01B11078(message);
            }
            {
                CameraRange *message = &work.withVector.command.range;
                message->distance = 800.0f;
                p5060->vector[2] = -70.0f;
                p5060->vector[1] = -5.0f;
                p51e0->angles[1] = 0x4400;
                p4d70->translation[2] = 35.0f;
                p51e0->angles[0] = 0;
                p51e0->angles[2] = 0;
                p4d70->translation[0] = 0.0f;
                p4d70->translation[1] = 0.0f;
                p4d70->translation[3] = 1.0f;
                p5060->vector[0] = 0.0f;
                message->object = p43b0;
                work.withVector.command.range.rate = 0.0f;
                work.withVector.command.range.mode = 0;
                func_01B110D8(message);
            }
            {
                CameraAngle *message = &work.withVector.command.cameraAngle;
                message->object = p43b0;
                message->angle = -0x800;
                func_01B10F48(message);
            }
            p4330->fade.targetColor[3] = 80.0f;
            p4330->fade.targetScalar = 0.95f;
            p4330->position = &baseNode->node;
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                p4330->fade.currentColor[3] = 0.0f;
                p4330->fade.currentScalar = 1.0f;
                message->object = p4330;
                message->colorRate = 1.0f / 45.0f;
                message->scalarRate = 1.0f;
                message->mode = 0;
                func_01B12890(message);
            }
            controller->f1C = 0.0f;
            controller->stateFrames = 0;
            controller->state++;
        }
        break;
    }

    case 902: {
        p4d70->translation[2] += controller->f1C;
        controller->f1C += 0.1f;
        if (controller->stateFrames >= 20) {
            position.components[0] = -7.0f;
            position.components[1] = -40.0f;
            position.components[2] = -70.0f;
            position.components[3] = 1.0f;
            func_002DCE08(position.components, p5600->matrix, position.components);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->object = p43b0;
                message->vector = position.components;
                message->rate = 1.0f;
                func_01B11078(message);
            }
            controller->state++;
        }
        break;
    }

    case 903: {
        if (controller->stateFrames >= 65) {
            position.components[0] = -7.0f;
            position.components[1] = -20.0f;
            position.components[2] = -70.0f;
            position.components[3] = 1.0f;
            func_002DCE08(position.components, p5600->matrix, position.components);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->object = p43b0;
                message->vector = position.components;
                message->rate = 0.4f;
                func_01B11078(message);
            }
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                p4330->fade.targetColor[3] = 0.0f;
                work.withVector.command.fade.object = p4330;
                message->colorRate = 0.05f;
                message->scalarRate = 1.0f;
                work.withVector.command.fade.mode = 0;
                func_01B12890(message);
            }
            controller->state++;
        }
        break;
    }

    case 904:
        break;

    case 10000: {
        /* Each cleanup callback gets its own one-pointer message. */
        PtrMsg m0, m1, m2, m3, m4;
        m0.obj = p4330;
        func_01B12828(&m0);
        m1.obj = &D_01B04280;
        func_01B10C80(&m1);
        m2.obj = p43b0;
        func_01B11878(&m2);
        m3.obj = p43b0;
        func_01B11278(&m3);
        m4.obj = update->node;
        func_01B1D7E8(&m4);
        break;
    }
    }

    controller->stateFrames = (s32)((u32)controller->stateFrames + 1U);
    controller->totalFrames = (s32)((u32)controller->totalFrames + 1U);
}
