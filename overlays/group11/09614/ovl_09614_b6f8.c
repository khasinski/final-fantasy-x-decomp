#include "../../camera_commands.h"
#include "../../color_transition.h"
#include "../../blur_node.h"
#include "../../scene_translation.h"
#include "../../character_node_init.h"
#include "../../scene_transform.h"
/* Group 11 effect 09614. State controller at 0x01B0B6F8. */
#include "../../color_and_scalar_fade.h"

#include "ovl_resident.h"
#include "externs.h"
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames; /* 0x34 */
    s32 stateFrames; /* 0x38 */
    u32 angularStep;        /* 0x3C */
} ObjB6F8;

typedef struct {
    void *p0;
    ObjB6F8 *obj;
} ArgB6F8;

typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
    s32 w24;
} Obj4280_09614;

extern void MsGetMapCenter(void *);
extern int MsSetChrVisible(s32, s32);
extern u8 *MsGetBattleList(s32, s32 *);

extern void EgdBlur_init_zero_flag(void *);
extern void func_01B104A8(void *);
extern void EgoCam_set_eye_src(CameraTarget *);
extern void EgoCam_set_target_src(CameraTarget *);
extern void EgoCam_set_target(CameraVectorCommand *);
extern void EgoCam_set_target_goal(CameraVectorCommand *);
extern void EgoCam_set_eye(CameraVectorCommand *);
extern void EgoCam_set_eye_damp(CameraValue *);
extern void EgoCam_set_target_damp(CameraValue *);
extern void EgoCam_start_orbit(CameraAngularAxes *);
extern void EgoCam_set_roll(CameraAngle *);
extern void EgoCam_set_screen_offset(CameraPosition *);
extern void EgoCam_start_screen_offset(CameraLinearAxes *);
extern void EgoCam_start_eye_ramp(CameraVectorBlend *);
extern void EgoCam_start_depth_ramp(CameraRange *);
extern void EgoCam_set_flag(CameraFlag *);
extern void EgoCam_init(CameraInit *);
extern void func_01B10AA0(void *);
extern void func_01B110A0(void *);
extern void EgdBlur2_init(BlurNodeInit *);
extern void func_01B11830(BlurNode **);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
extern void func_01B12650(void *);
extern void func_01B12F10(void *);
extern void func_01B12F48(void *);
extern void func_01B12FB8(CharacterNodeInit *);
extern void func_01B13090(void *);
extern void func_01B16EE0(SceneTranslationInit *);
extern void func_01B18230(ComponentTransformInit *);

extern s32 D_01B00B84;
extern EgoVec D_01B00CA0;
extern SceneVectorNode D_01B00CD0;
extern ComponentTransformNode D_01B00D30;
extern EgoNode D_01B00F90;
extern SceneVectorNode D_01B00FF0;
extern SceneVectorNode D_01B01020;
extern SceneRotationNode D_01B01050;
extern ComponentTransformNode D_01B01080;
extern Obj4280_09614 D_01B04280;
extern BlurNode D_01B04330;
extern CameraTargetState D_01B043B0;
extern ColorTransition D_01B04A90;
extern u8 D_01B04AF0[];
extern SceneTranslation D_01B04C80[4];
extern SceneVectorNode D_01B04EB0[10];
extern SceneRotationNode D_01B05120[5];
extern ComponentTransformNode D_01B05210[];

typedef struct {
    SceneRotationNode *object;
    EgoNode *parent;
} RotationNodeInit_09614_b6f8;

typedef struct {
    u8 *object;
    ComponentTransformNode *transform;
} CharacterTransformBind;

typedef struct {
    Obj4280_09614 *object;
    u8 *parent;
} GlowInit;

/* DEBT(ORDER): Taking the address of a command member keeps the EE compiler
 * from rescheduling its stores across the other scene setup writes. */
typedef union {
    RotationNodeInit_09614_b6f8 rotationInit;
    CharacterTransformBind bind;
    GlowInit glow;
    VectorNodeInit vectorInit;
    ComponentTransformInit commandData;
    SceneTransformInit component;
    CameraInit cameraInit;
    BlurNodeInit blur;
    SceneTranslationInit translation;
    CameraValue cameraValue;
    CameraVectorBlend blend;
    ColorTransitionMessage color;
    CameraTarget target;
    CameraVectorCommand vectorCommand;
    CameraAngle cameraAngle;
    CameraPosition cameraPosition;
    CameraRange range;
    CameraAngularAxes angularAxes;
    CameraLinearAxes linearAxes;
    CameraFlag flag;
    ColorAndScalarFade fade;
    void *args[6];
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
    } b1;
    float v[4];
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } pointerFloats;
    struct {
        void *p0;
        s32 w4;
        s32 w8;
    } integers;
} CameraMessage;

typedef union {
    CameraMessage head;
    struct {
        float vector[4];
        CameraMessage command;
    } withVector;
} SceneWork_09614;

void dark_ixion_summon_camera_task(ArgB6F8 *arg)
{
    /* DEBT(PADDING): The retail frame places its first working vector at sp + 0x40. */
    u8 reserved00[0x40];
    float vec40[4] __attribute__((aligned(16)));
    float vec50[4];
    s32 vec60[4];
    SceneWork_09614 work;
    void *mA0;
    s32 cntA4;
    BlurNode *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
    s32 cntBC;
    SceneTranslation *p4d70 = &D_01B04C80[3];
    SceneRotationNode *p51e0 = &D_01B05120[4];
    Obj4280_09614 *p4280 = &D_01B04280;
    SceneVectorNode *p5060 = &D_01B04EB0[9];
    u8 *p4af0 = D_01B04AF0;
    ColorTransition *p4a90 = &D_01B04A90;
    SceneTranslation *p4d20 = &D_01B04C80[2];
    ComponentTransformNode *p5b40 = &D_01B05210[7];
    SceneTranslation *p4cd0 = &D_01B04C80[1];
    /* DEBT(REG): Carry the state controller in $23 across scene callbacks. */
    register ObjB6F8 *s __asm__("$23") = arg->obj;
    CameraTargetState *p43b0 = &D_01B043B0;
    BlurNode *p4330 = &D_01B04330;
    ComponentTransformNode *p5600 = &D_01B05210[3];

    switch (s->state) {
    case 0:
        s->state++;
        break;
    case 1:
        break;

    case 150: {
        CameraMessage *m = &work.head;
        CameraMessage *m8;
        SceneVectorNode *p4eb0 = p5060 - 9;
        SceneRotationNode *p5120 = p51e0 - 4;
        u8 *list;
        m->characterInit.parent = &D_01B00F90;
        work.head.characterInit.object = p4af0;
        work.head.characterInit.characterId = D_01B00B90;
        work.head.characterInit.flags = 0;
        func_01B12FB8(&m->characterInit);
        cntBC = 0;
        MsGetMapCenter(vec40);
        work.head.p.p0 = p4af0;
        m->p.p4 = vec40;
        func_01B12AE8(m);
        work.head.p.p0 = p4af0;
        work.head.p.p4 = NULL;
        func_01B12F10(m);
        work.head.b1.p0 = p4af0;
        work.head.b1.b5 = D_01B00F6C;
        func_01B13090(m);
        work.head.p.p0 = p4eb0;
        m->p.p4 = &D_01B00F90;
        func_01B16A10(m);
        work.head.p.p0 = p4af0;
        work.head.p.p4 = &p4eb0->vector[0];
        func_01B12E30(m);
        p4eb0->vector[3] = 1.0f;
        (&m->rotationInit)->object = p5120;
        (&m->rotationInit)->parent = &D_01B00F90;
        func_01B17578(m);
        work.head.p.p0 = p4af0;
        work.head.p.p4 = &p5120->angles[0];
        func_01B12F48(m);
        m8 = &work.withVector.command;
        (&work.withVector.command.component)->object = p5600;
        (&m8->component)->parent = &D_01B00F90;
        (&m8->component)->componentData = &D_01B00D30;
        (&work.withVector.command.component)->position = p4eb0;
        (&work.withVector.command.component)->rotation = p5120;
        (&m8->component)->scale = &D_01B00CD0;
        func_01B18230(&m8->commandData);
        work.head.b1.p0 = p5600;
        work.head.b1.b5 = D_01B00F6C;
        func_01B182B8(m);
        (&m->vectorInit)->object = &D_01B00FF0;
        (&m->vectorInit)->parent = &D_01B00F90;
        func_01B16A10(m);
        D_01B00FF0.vector[0] = 0.0f;
        D_01B00FF0.vector[1] = 0.0f;
        D_01B00FF0.vector[2] = 0.0f;
        D_01B00FF0.vector[3] = 1.0f;
        (&m->vectorInit)->object = &D_01B01020;
        (&m->vectorInit)->parent = &D_01B00F90;
        func_01B16A10(m);
        work.head.p.p0 = p4af0;
        m->p.p4 = &D_01B01020.vector[0];
        func_01B126C0(m);
        m->p.p4 = &D_01B00F90;
        work.head.p.p0 = &D_01B01050;
        func_01B17578(m);
        D_01B01050.angles[0] = 0;
        D_01B01050.angles[1] = 0;
        D_01B01050.angles[2] = 0;
        {
            SceneTransformInit *frame = &m->component;
            frame->object = &D_01B01080;
            frame->parent = &D_01B00F90;
            frame->position = &D_01B00FF0;
            frame->rotation = &D_01B01050;
            frame->scale = &D_01B01020;
            (&work.head.component)->componentData = p5600;
            func_01B18230(&m->commandData);
        }
        work.head.b1.p0 = &D_01B01080;
        work.head.b1.b5 = D_01B00F6C;
        func_01B182B8(m);
        (&m->bind)->transform = &D_01B01080;
        work.head.p.p0 = p4af0;
        func_01B128B8(m);
        mA0 = p4af0;
        func_01B12650(&mA0);
        m8->translation.parent = &D_01B00F90;
        m8->translation.source = p5600;
        work.withVector.command.translation.object = p4d20;
        func_01B16EE0(&m8->translation);
        p4d20->translation[1] = -14.0f;
        m8->cameraInit.parent = &D_01B00F90;
        m8->cameraInit.distance = 700.0f;
        work.withVector.command.cameraInit.object = p43b0;
        EgoCam_init(&m8->cameraInit);
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&m8->cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d20;
        EgoCam_set_eye_src(&m8->target);
        work.withVector.vector[0] = 0.0f;
        work.withVector.vector[1] = -16.0f;
        work.withVector.vector[2] = -4.0f;
        work.withVector.vector[3] = 1.0f;
        sceVu0ApplyMatrix(work.withVector.vector, p5600->matrix, work.withVector.vector);
        m8->vectorCommand.vector = work.withVector.vector;
        work.withVector.command.vectorCommand.object = p43b0;
        EgoCam_set_target(&m8->vectorCommand);
        ((CameraPosition *)m8)->position = work.withVector.vector;
        work.withVector.vector[0] = 10.0f;
        work.withVector.vector[1] = 0.0f;
        work.withVector.vector[2] = 0.0f;
        work.withVector.command.cameraPosition.object = p43b0;
        EgoCam_set_screen_offset(&m8->cameraPosition);
        list = MsGetBattleList(0x10, &cntA4);
        if (cntBC < cntA4) {
            do {
                if (*list != D_01B00B90 && *list != D_01B00B84 && *list != 0xFF) {
                    MsSetChrVisible(*list, 0);
                }
                cntBC++;
                list++;
            } while (cntBC < cntA4);
        }
        s->stateFrames = 0;
        s->state++;
        /* fallthrough */
    }
    case 151:
        vec40[0] = 0.0f;
        vec40[1] = -1.0f;
        vec40[2] = -50.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = vec40;
            message->object = p43b0;
            EgoCam_set_target_goal(message);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            work.withVector.command.cameraValue.object = p43b0;
            message->value = 0.985f;
            EgoCam_set_target_damp(message);
        }
        {
            GlowInit *glow = &work.withVector.command.glow;
            glow->object = p4280;
            glow->parent = D_01B00FB0;
            EgdBlur_init_zero_flag(glow);
        }
        p4280->w24 = 0;
        p4280->f20 = 1.0f;
        p4280->b1C = 0;
        s->stateFrames = 0;
        s->state++;
        break;

    case 152:
        p4280->b1C = (u8)(s32)(((float)((s32)(70U - (u32)s->stateFrames)) / 70.0f) * 110.0f);
        if (p4280->b1C == 0) {
            s->state++;
        }
        break;

    case 153:
        break;

    case 160:
        s->state++;
        s->stateFrames = 0;
        break;

    case 161:
        if (s->stateFrames >= 25) {
            {
                void **msg = work.withVector.command.args;
                work.withVector.command.p.p0 = p4a90;
                msg[1] = D_01B00FB0;
                EgoFlash_init(msg);
            }
            p4a90->current.b = 255.0f;
            p4a90->current.g = 255.0f;
            p4a90->current.r = 255.0f;
            p4a90->current.a = 128.0f;
            p4a90->target.b = 255.0f;
            p4a90->target.g = 255.0f;
            p4a90->target.r = 255.0f;
            p4a90->target.a = 0.0f;
            {
                ColorTransitionMessage *msg = &work.withVector.command.color;
                msg->transition = p4a90;
                msg->step = 1.0f / 30.0f;
                msg->repetitions = 1;
                EgoFlash_start_fade_and_detach(msg);
            }
            vec40[0] = -45.0f;
            vec40[1] = -30.0f;
            vec40[2] = -43.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorCommand *message = &work.withVector.command.vectorCommand;
                message->object = p43b0;
                message->vector = vec40;
                EgoCam_set_target_goal(message);
            }
            work.withVector.command.cameraValue.object = p43b0;
            work.withVector.command.cameraValue.value = 0.0f;
            EgoCam_set_target_damp(&work.withVector.command.cameraValue);
            s->state = 200;
        }
        break;

    case 162:
        break;

    /* The retail linear command consumes three floats per input. In states
     * 200, 411, 700 and 900 the caller replaces only X/Y of some inputs. The Z
     * lane is retained from earlier writes or from the incoming stack. */
    case 200: {
        CameraMessage *m = &work.withVector.command;
        work.withVector.command.p.p0 = p51e0;
        m->p.p4 = &D_01B00F90;
        func_01B17578(m);
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0x6000;
        p51e0->angles[2] = 0;
        (&m->vectorInit)->object = p5060;
        (&m->vectorInit)->parent = &D_01B00F90;
        func_01B16A10(m);
        p5060->vector[0] = 0.0f;
        p5060->vector[1] = 0.0f;
        p5060->vector[2] = 0.0f;
        p5060->vector[3] = 1.0f;
        work.withVector.command.component.componentData = p5600;
        work.withVector.command.component.position = p5060;
        work.withVector.command.component.rotation = p51e0;
        m->component.scale = &D_01B00CD0;
        (&work.withVector.command.component)->object = p5b40;
        (&m->component)->parent = &D_01B00F90;
        func_01B18230(&m->commandData);
        p5b40->state = 2;
        m->translation.parent = &D_01B00F90;
        work.withVector.command.translation.object = p4d70;
        work.withVector.command.translation.source = p5b40;
        func_01B16EE0(&m->translation);
        p4d70->translation[0] = 0.0f;
        p4d70->translation[1] = -10.0f;
        p4d70->translation[2] = 120.0f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        EgoCam_set_target_src(&m->target);
        {
            CameraAngularAxes *axes = &m->angularAxes;
            axes->angles = vec60;
            vec60[2] = 0xE000;
            vec60[0] = 0;
            vec40[0] = 0.0f;
            vec60[1] = 0;
            vec40[1] = 0.0f;
            vec40[2] = 0.98f;
            axes->object = p43b0;
            axes->rates = vec40;
            ((CameraAngularAxes *)&work.withVector.command)->mode = 0;
            EgoCam_start_orbit(axes);
        }
        vec40[0] = 160.0f;
        vec40[1] = 0.0f;
        vec50[0] = 0.98f;
        vec50[1] = 0.0f;
        {
            CameraLinearAxes *message = &m->linearAxes;
            message->object = p43b0;
            message->values = vec40;
            message->rates = vec50;
            ((CameraLinearAxes *)&work.withVector.command)->mode = 0;
            EgoCam_start_screen_offset(message);
        }
        s->f1C = 3.0f;
        s->state++;
        break;
    }

    case 201:
        p4d70->translation[2] -= s->f1C;
        s->f1C *= 0.975f;
        if (p4d70->translation[2] <= 23.0f) {
            p4d70->translation[2] = 23.0f;
            s->state = 202;
        }
        break;

    case 202:
        break;

    case 180:
        s->state = 181;
        break;

    case 181:
        break;

    case 410:
        {
            BlurNodeInit *msg = &work.withVector.command.blur;
            work.withVector.command.blur.object = p4330;
            msg->parent = D_01B00FB0;
            msg->position = &D_01B00CA0;
            msg->transform = &D_01B00D30;
            EgdBlur2_init(msg);
        }
        p4330->fade.currentColor[2] = 128.0f;
        p4330->fade.currentColor[1] = 128.0f;
        p4330->fade.currentColor[0] = 128.0f;
        p4330->fade.currentColor[3] = 0.0f;
        p4330->fade.targetColor[2] = 128.0f;
        p4330->fade.targetColor[1] = 128.0f;
        p4330->fade.targetColor[0] = 128.0f;
        p4330->fade.targetColor[3] = 90.0f;
        p4330->fade.currentScalar = 1.0f;
        p4330->fade.targetScalar = 1.0f;
        {
            ColorAndScalarFade *fade = &work.withVector.command.fade;
            fade->object = p4330;
            ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
            fade->colorRate = 0.1f;
            fade->scalarRate = 1.0f;
            ego_color_scalar_fade_start(fade);
        }
        s->stateFrames = 0;
        s->state++;
        break;

    case 411:
        if (s->stateFrames >= 10) {
            vec40[0] = -200.0f;
            vec50[0] = 0.98f;
            vec40[1] = -20.0f;
            vec50[1] = 0.98f;
            {
                CameraLinearAxes *axes = &work.withVector.command.linearAxes;
                axes->object = p43b0;
                axes->rates = vec50;
                axes->values = vec40;
                ((CameraLinearAxes *)&work.withVector.command)->mode = 0;
                EgoCam_start_screen_offset(axes);
            }
            vec60[2] = 0x2000;
            vec40[2] = 0.025f;
            {
                CameraAngularAxes *message = &work.withVector.command.angularAxes;
                CameraMessage *cm = &work.withVector.command;
                /* DEBT(REG): retail materializes the angular mode in a1. */
                register s32 modeA1 __asm__("$5");
                cm->angularAxes.angles = vec60;
                cm->angularAxes.rates = vec40;
                modeA1 = 1;
                message->mode = modeA1;
                vec60[0] = 0;
                vec40[0] = 0.0f;
                vec60[1] = 0;
                vec40[1] = 0.0f;
                message->object = p43b0;
                EgoCam_start_orbit(message);
            }
            work.withVector.command.cameraValue.object = p43b0;
            work.withVector.command.cameraValue.value = 0.0f;
            EgoCam_set_target_damp(&work.withVector.command.cameraValue);
            s->state++;
        }
        break;

    case 412:
        if (s->stateFrames >= 25) {
            s->angularStep = 0x10;
            s->f1C = 0.0f;
            s->state++;
        }
    case 413:
        s->f1C += 0.05f;
        if (p4d70->translation[2] < 30.0f) {
            p4d70->translation[2] += s->f1C;
        }
        s->angularStep += 8;
        p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + s->angularStep);
        break;

    case 400:
        s->state++;
        s->stateFrames = 0;
    case 401:
        if (s->stateFrames >= 4) {
            p4330->fade.targetColor[3] = 0.0f;
            {
                ColorAndScalarFade *fade = &work.withVector.command.fade;
                work.withVector.command.fade.object = p4330;
                fade->colorRate = 0.05f;
                fade->scalarRate = 1.0f;
                work.withVector.command.fade.mode = 0;
                ego_color_scalar_fade_start(fade);
            }
            s->state++;
        }
    case 402:
        s->f1C += 0.05f;
        if (p4d70->translation[2] < 30.0f) {
            p4d70->translation[2] += s->f1C;
        }
        s->angularStep += 8;
        if (p51e0->angles[0] >= -0x7FF) {
            p51e0->angles[0] = (s32)((u32)p51e0->angles[0] - s->angularStep);
        }
        if (p51e0->angles[1] < 0x5800) {
            p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + s->angularStep);
        }
        break;

    case 700:
        vec40[0] = -200.0f;
        vec40[1] = -20.0f;
        vec50[0] = 0.0f;
        vec50[1] = 0.0f;
        {
            CameraLinearAxes *axes = &work.withVector.command.linearAxes;
            axes->object = p43b0;
            axes->values = vec40;
            ((CameraLinearAxes *)&work.withVector.command)->mode = 0;
            axes->rates = vec50;
            EgoCam_start_screen_offset(axes);
        }
        {
            CameraAngularAxes *axes = &work.withVector.command.angularAxes;
            CameraMessage *cm = &work.withVector.command;
            vec60[2] = 0x2000;
            cm->angularAxes.angles = vec60;
            vec60[0] = 0;
            vec40[0] = 0.0f;
            vec60[1] = 0;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            axes->object = p43b0;
            axes->rates = vec40;
            cm->angularAxes.mode = 1;
            EgoCam_start_orbit(axes);
        }
        p4280->b1C = 0;
        p4280->f20 = 1.0f;
        {
            CameraFlag *flag = &work.withVector.command.flag;
            flag->object = p43b0;
            work.withVector.command.flag.shift = 0;
            flag->set = 1;
            EgoCam_set_flag(flag);
        }
        {
            CameraFlag *flag = &work.withVector.command.flag;
            flag->object = p43b0;
            flag->shift = 1;
            work.withVector.command.flag.set = 0;
            EgoCam_set_flag(flag);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        vec40[0] = 30.0f;
        vec40[1] = -9.0f;
        vec40[2] = -25.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        sceVu0AddVector(vec40, &D_01B04C80[0].node.v, vec40);
        {
            CameraVectorCommand *msg = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            msg->vector = vec40;
            EgoCam_set_target_goal(msg);
        }
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = NULL;
        EgoCam_set_target_src(&work.withVector.command.target);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = NULL;
        EgoCam_set_eye_src(&work.withVector.command.target);
        vec40[0] = 0.0f;
        vec40[1] = 2.5f;
        vec40[2] = 0.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        sceVu0AddVector(vec40, &p4cd0->node.v, vec40);
        {
            CameraVectorCommand *msg = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            msg->vector = vec40;
            EgoCam_set_eye(msg);
        }
        vec40[0] = 60.0f;
        vec40[1] = -10.0f;
        vec40[2] = 0.0f;
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->object = p43b0;
            message->position = vec40;
            EgoCam_set_screen_offset(message);
        }
        s->state++;
        break;

    case 701:
        break;

    case 702:
        vec40[0] = 10.0f;
        vec40[1] = 0.0f;
        vec40[2] = -70.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        sceVu0AddVector(vec40, &D_01B04C80[0].node.v, vec40);
        {
            CameraVectorCommand *msg = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            msg->vector = vec40;
            EgoCam_set_target_goal(msg);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            work.withVector.command.cameraValue.object = p43b0;
            message->value = 0.95f;
            EgoCam_set_target_damp(message);
        }
        {
            CameraRange *range = &work.withVector.command.range;
            work.withVector.command.range.object = p43b0;
            range->distance = 400.0f;
            range->rate = 0.95f;
            work.withVector.command.range.mode = 0;
            EgoCam_start_depth_ramp(range);
        }
        s->state++;
        break;

    case 703:
        break;

    case 704:
        s->state++;
        break;

    case 705:
        break;

    case 170:
        vec40[0] = 0.0f;
        vec40[1] = -14.0f;
        vec40[2] = 0.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            message->vector = vec40;
            message->object = p43b0;
            message->rate = 0.01f;
            EgoCam_start_eye_ramp(message);
        }
        p5060->vector[1] = -14.0f;
        p5060->vector[0] = 0.0f;
        p5b40->state = 3;
        p5060->vector[2] = 0.0f;
        p51e0->angles[0] = 0x1400;
        p51e0->angles[1] = 0x1000;
        p51e0->angles[2] = 0;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[1] = 0.0f;
        p4d70->translation[2] = 50.0f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        EgoCam_set_target_src(&work.withVector.command.target);
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            vec40[0] = -2000.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            message->position = vec40;
            work.withVector.command.cameraPosition.object = p43b0;
            EgoCam_set_screen_offset(message);
        }
        s->f1C = -100.0f;
        s->state++;
    case 171:
        s->state++;
    case 172: {
        CameraPosition *message = &work.withVector.command.cameraPosition;
        message->position = vec40;
        p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + 0x60U);
        vec40[0] = s->f1C;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        work.withVector.command.cameraPosition.object = p43b0;
        EgoCam_set_screen_offset(message);
        s->f1C += 3.0f;
        s->f1C -= 1.0f;
        p4d70->translation[2] -= 0.45f;
        break;
    }

    case 1000:
        {
            CameraFlag *flag = &work.withVector.command.flag;
            flag->object = p43b0;
            work.withVector.command.flag.shift = 0;
            flag->set = 1;
            EgoCam_set_flag(flag);
        }
        {
            CameraFlag *flag = &work.withVector.command.flag;
            flag->object = p43b0;
            flag->shift = 1;
            work.withVector.command.flag.set = 0;
            EgoCam_set_flag(flag);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = NULL;
        EgoCam_set_eye_src(&work.withVector.command.target);
        sceVu0ApplyMatrix(vec40, p5600->matrix, D_01B04C80[0].translation);
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_eye_damp(&work.withVector.command.cameraValue);
        {
            CameraVectorCommand *msg = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            msg->vector = vec40;
            EgoCam_set_eye(msg);
        }
        sceVu0CopyVector(&p5060->vector[0], D_01B04C80[0].translation);
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0;
        p51e0->angles[2] = 0;
        p4d70->translation[0] = 15.0f;
        p4d70->translation[1] = -7.5f;
        p4d70->translation[2] = -22.5f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        EgoCam_set_target_src(&work.withVector.command.target);
        vec40[0] = 160.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            work.withVector.command.cameraPosition.object = p43b0;
            message->position = vec40;
            EgoCam_set_screen_offset(message);
        }
        s->stateFrames = 0;
        s->f1C = 0.05f;
        s->state++;
        break;

    case 1001:
        s->state++;
    case 1002:
        if (s->stateFrames >= 10) {
            p4330->fade.currentColor[3] = 0.0f;
            p4330->fade.targetColor[3] = 80.0f;
            {
                ColorAndScalarFade *fade = &work.withVector.command.fade;
                fade->object = p4330;
                ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
                fade->colorRate = 0.05f;
                fade->scalarRate = 1.0f;
                ego_color_scalar_fade_start(fade);
            }
            s->state++;
        }
    case 1003:
        s->f1C += 1.0f;
        p4d70->translation[0] += 2.0f;
        p4d70->translation[1] += 1.5f;
        p4d70->translation[2] -= 2.5f;
        if (s->stateFrames >= 30) {
            s->state++;
        }
    case 1004: {
        SceneTranslation *p4c80 = &D_01B04C80[0];
        sceVu0CopyVector(vec40, p4c80->translation);
        vec40[2] += 2.0f;
        vec40[1] -= s->f1C;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorCommand *command = &work.withVector.command.vectorCommand;
            command->vector = vec40;
            work.withVector.command.vectorCommand.object = p43b0;
            EgoCam_set_eye(command);
        }
        break;
    }

    case 800:
        s->state = 801;
        break;

    case 801:
        break;

    case 900:
        {
            BlurNodeInit *msg = &work.withVector.command.blur;
            work.withVector.command.blur.object = p4330;
            msg->parent = D_01B00FB0;
            msg->position = &D_01B00CA0;
            msg->transform = &D_01B00D30;
            EgdBlur2_init(msg);
        }
        p4330->fade.currentColor[2] = 128.0f;
        p4330->fade.currentColor[1] = 128.0f;
        p4330->fade.currentColor[0] = 128.0f;
        p4330->fade.currentColor[3] = 0.0f;
        p4330->fade.targetColor[2] = 128.0f;
        p4330->fade.targetColor[1] = 128.0f;
        p4330->fade.currentScalar = 1.0f;
        p4330->fade.targetScalar = 1.0f;
        p4330->fade.targetColor[0] = 128.0f;
        p4330->fade.targetColor[3] = 0.0f;
        {
            ColorAndScalarFade *fade = &work.withVector.command.fade;
            fade->object = p4330;
            ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
            fade->colorRate = 1.0f;
            fade->scalarRate = 1.0f;
            ego_color_scalar_fade_start(fade);
        }
        vec40[0] = -2.0f;
        vec40[1] = -20.0f;
        vec40[2] = -70.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            work.withVector.command.blend.object = p43b0;
            message->vector = vec40;
            message->rate = 0.01f;
            EgoCam_start_eye_ramp(message);
        }
        p5060->vector[0] = -7.0f;
        p5060->vector[1] = -10.0f;
        p5060->vector[2] = -70.0f;
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0;
        p51e0->angles[2] = 0;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[1] = 0.0f;
        p4d70->translation[2] = 130.0f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        EgoCam_set_target_src(&work.withVector.command.target);
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec50[0] = 0.0f;
        vec50[1] = 0.0f;
        {
            CameraLinearAxes *axes = &work.withVector.command.linearAxes;
            axes->object = p43b0;
            axes->values = vec40;
            axes->rates = vec50;
            work.withVector.command.linearAxes.mode = 0;
            EgoCam_start_screen_offset(axes);
        }
        {
            CameraRange *range = &work.withVector.command.range;
            work.withVector.command.range.object = p43b0;
            range->distance = 400.0f;
            work.withVector.command.range.rate = 0.0f;
            work.withVector.command.range.mode = 0;
            EgoCam_start_depth_ramp(range);
        }
        s->stateFrames = 0;
        s->state++;
        break;

    case 901:
        p4d70->translation[2] -= 1.2f;
        if (s->stateFrames >= 70) {
            vec40[0] = -12.0f;
            vec40[1] = -25.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->object = p43b0;
                message->vector = vec40;
                message->rate = 0.01f;
                EgoCam_start_eye_ramp(message);
            }
            p5060->vector[0] = 0.0f;
            p5060->vector[1] = -5.0f;
            p5060->vector[2] = -70.0f;
            p51e0->angles[0] = 0;
            p51e0->angles[1] = 0x4400;
            p51e0->angles[2] = 0;
            p4d70->translation[0] = 0.0f;
            p4d70->translation[1] = 0.0f;
            p4d70->translation[2] = 35.0f;
            p4d70->translation[3] = 1.0f;
            {
                CameraRange *range = &work.withVector.command.range;
                range->object = p43b0;
                range->distance = 800.0f;
                work.withVector.command.range.rate = 0.0f;
                work.withVector.command.range.mode = 0;
                EgoCam_start_depth_ramp(range);
            }
            {
                CameraAngle *msg = &work.withVector.command.cameraAngle;
                msg->object = p43b0;
                msg->angle = -0x800;
                EgoCam_set_roll(msg);
            }
            p4330->fade.currentColor[3] = 0.0f;
            p4330->fade.targetColor[3] = 80.0f;
            p4330->fade.currentScalar = 1.0f;
            p4330->fade.targetScalar = 0.95f;
            p4330->position = &p4cd0->node;
            {
                ColorAndScalarFade *fade = &work.withVector.command.fade;
                fade->object = p4330;
                ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
                fade->colorRate = 1.0f / 45.0f;
                fade->scalarRate = 1.0f;
                ego_color_scalar_fade_start(fade);
            }
            s->f1C = 0.0f;
            s->stateFrames = 0;
            s->state++;
        }
        break;

    case 902:
        p4d70->translation[2] += s->f1C;
        s->f1C += 0.1f;
        if (s->stateFrames >= 20) {
            vec40[0] = -7.0f;
            vec40[1] = -40.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->vector = vec40;
                message->object = p43b0;
                message->rate = 1.0f;
                EgoCam_start_eye_ramp(message);
            }
            s->state++;
        }
        break;

    case 903:
        if (s->stateFrames >= 65) {
            vec40[0] = -7.0f;
            vec40[1] = -20.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                work.withVector.command.blend.object = p43b0;
                message->vector = vec40;
                message->rate = 0.4f;
                EgoCam_start_eye_ramp(message);
            }
            p4330->fade.targetColor[3] = 0.0f;
            {
                ColorAndScalarFade *fade = &work.withVector.command.fade;
                fade->object = p4330;
                ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
                fade->colorRate = 0.05f;
                fade->scalarRate = 1.0f;
                ego_color_scalar_fade_start(fade);
            }
            s->state++;
        }
        break;

    case 904:
        break;

    case 10000:
        mA8 = p4330;
        func_01B11830(&mA8);
        mAC = p4280;
        func_01B104A8(&mAC);
        mB0 = p43b0;
        func_01B110A0(&mB0);
        mB4 = p43b0;
        func_01B10AA0(&mB4);
        mB8 = arg->p0;
        EgoListItm_unlink(&mB8);
        break;
    }

    s->stateFrames = (s32)((u32)s->stateFrames + 1U);
    s->totalFrames = (s32)((u32)s->totalFrames + 1U);
}
