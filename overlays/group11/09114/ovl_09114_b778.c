/* Group 11 effect 09114. Camera controller at 0x01B0B778. */
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../camera_commands.h"
#include "../../blur_node.h"
#include "../../scene_translation.h"
#include "../../scene_transform.h"
#include "../../color_and_scalar_fade.h"

#include "ovl_resident.h"
#include "externs.h"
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
} Obj4280_09114_b778;

typedef struct {
    EgoChr *character;
    const float *position;
} CharacterPositionInput;

typedef struct {
    EgoChr *character;
    float *vector;
} CharacterVectorOutput;

typedef struct {
    EgoChr *character;
    s32 *angles;
} CharacterAnglesOutput;

typedef struct {
    EgoChr *character;
    float value;
} CharacterScalar;

/* DEBT(ORDER): Taking the address of a command member keeps the EE compiler
 * from rescheduling its stores across the other scene setup writes. */
typedef union {
    CharacterPositionInput positionInput;
    CharacterVectorOutput vectorOutput;
    CharacterAnglesOutput anglesOutput;
    CharacterScalar scalar;
    CameraTarget target;
    BlurNodeInit blur;
    SceneTranslationInit translation;
    VectorNodeInit vectorInit;
    ComponentTransformInit commandData;
    SceneTransformInit transform;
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

extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern SceneVectorNode g_ego_unit_scale;
extern ComponentTransformNode g_root_mat;
extern EgoNode D_01B00F90;
extern u8 g_effect_root[];
extern SceneVectorNode g_target_org_pos;
extern SceneVectorNode g_target_org_scale;
extern SceneRotationNode g_target_org_rot;
extern ComponentTransformNode g_target_org_mat;
extern Obj4280_09114_b778 g_opening_blur;
extern BlurNode g_camera_blur;
extern CameraTargetState g_ego_cam;
extern ColorTransition g_camera_flash;
extern EgoChr g_target_ego_chr;
extern SceneTranslation g_offset_positions[4];
extern SceneVectorNode D_01B04EB0[10];
extern SceneRotationNode g_scene_rots[5];
extern ComponentTransformNode g_scene_mats[12];

extern void Ch_MotionSetHokan(struct Chr *, int);
extern void MsGetMapCenter(u_long128 *);
extern int MsSetChrVisible(s32, s32);
extern u8 *MsGetBattleList(s32, s32 *);

extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);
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
extern void EgoCam_free(void *);
extern void EgoCam_visit(void *);
extern void EgoCam_detach(void *);
extern void EgdBlur2_init(BlurNodeInit *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
extern void EgoChr_get_scale_thunk(CharacterVectorOutput *);
extern void EgoChr_set_pos_thunk(CharacterPositionInput *);
extern void EgoChr_get_ground_pos_thunk(CharacterVectorOutput *);
extern void EgoChr_set_rot_thunk(CharacterScalar *);
extern void EgoChr_get_yaw16_thunk(CharacterAnglesOutput *);
extern void EgoChr_init(CharacterNodeInit *);
extern void EgoChr_visit_thunk(void *);
extern void EgoRtPos2_init(SceneTranslationInit *);
extern void EgoStdMat_init(ComponentTransformInit *);

typedef struct { void *obj; } PtrMsg_09114_b778;

void ixion_summon_camera_task(ArgB778 *update)
{
    /* DEBT(PADDING): The retail frame leaves 64 bytes before its first live vector. */
    u8 reserved00[0x40];
    float vec40[4] __attribute__((aligned(16)));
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
    CameraTargetState *p43b0 = &g_ego_cam;
    SceneRotationNode *p51e0 = &g_scene_rots[4];
    SceneTranslation *p4d70 = &g_offset_positions[3];
    ComponentTransformNode *p5b40 = &g_scene_mats[7];
    Obj4280_09114_b778 *p4280 = &g_opening_blur;
    ColorTransition *p4a90 = &g_camera_flash;
    SceneVectorNode *p5060 = &D_01B04EB0[9];
    SceneTranslation *baseNode = p4d70 - 2;
    ComponentTransformNode *p5600 = &g_scene_mats[3];
    BlurNode *p4330 = &g_camera_blur;
    ObjB778 *controller = update->obj;

    switch (controller->state) {
    case 0:
        controller->state++;
        break;
    case 1:
        break;

    case 150: {
        EgoChr *p4af0 = &g_target_ego_chr;
        /* DEBT(REG): Retain the position buffer in s4 across the scene lookup. */
        register float *characterPosition __asm__("$20");
        SceneCommand *first = &work.first;
        SceneVectorNode *translation = p5060 - 9;
        SceneRotationNode *rotationNode = p51e0 - 4;
        u8 *list;
        s32 i;
        ComponentTransformNode *src5600;
        SceneCommand *transformMessage;
        {
            CharacterNodeInit *message = &work.first.characterInit;
            message->parent = &D_01B00F90;
            work.first.characterInit.characterId = g_target_ids;
            work.first.characterInit.object = p4af0;
            work.first.characterInit.flags = 0;
            EgoChr_init(message);
        }
        MsGetMapCenter((u_long128 *)vec40);
        characterPosition = vec40;
        switch (MsGetBattleScene()) {
        case 0x02350000:
        case 0x02360000:
            vec40[0] -= 40.0f;
            vec40[2] += 60.0f;
            break;
        case 0x02370000:
            vec40[2] -= 135.0f;
            break;
        case 0x02380000:
        case 0x018B0046:
            vec40[0] -= 40.0f;
            break;
        }
        first->positionInput.position = characterPosition;
        work.first.positionInput.character = p4af0;
        EgoChr_set_pos_thunk(&work.first.positionInput);
        work.first.scalar.character = p4af0;
        work.first.scalar.value = 0.0f;
        EgoChr_set_rot_thunk(&work.first.scalar);
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = p4af0;
        EgoChr_visit_thunk(&work.first);
        work.first.p.p0 = translation;
        first->p.p4 = &D_01B00F90;
        EgoVec_init(&work.first);
        work.first.vectorOutput.vector = translation->vector;
        work.first.vectorOutput.character = p4af0;
        EgoChr_get_ground_pos_thunk(&work.first.vectorOutput);
        translation->vector[3] = 1.0f;
        work.first.p.p0 = rotationNode;
        first->p.p4 = &D_01B00F90;
        EgoIVec_init(&work.first);
        work.first.anglesOutput.angles = rotationNode->angles;
        work.first.anglesOutput.character = p4af0;
        EgoChr_get_yaw16_thunk(&work.first.anglesOutput);
        if (MsGetBattleScene() == 0x02370000) {
            rotationNode->angles[1] = (s32)((u32)rotationNode->angles[1] - 0x4000U);
        }
        transformMessage = &work.withVector.command;
        (&work.withVector.command.transform)->object = p5600;
        (&transformMessage->transform)->parent = &D_01B00F90;
        (&transformMessage->transform)->componentData = &g_root_mat;
        (&work.withVector.command.transform)->position = translation;
        (&work.withVector.command.transform)->rotation = rotationNode;
        (&transformMessage->transform)->scale = &g_ego_unit_scale;
        EgoStdMat_init(&transformMessage->commandData);
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = p5600;
        EgoStdMat_visit_thunk(&work.first);
        first->p.p4 = &D_01B00F90;
        work.first.p.p0 = &g_target_org_pos;
        EgoVec_init(&work.first);
        g_target_org_pos.vector[0] = 0.0f;
        g_target_org_pos.vector[1] = 0.0f;
        g_target_org_pos.vector[2] = 0.0f;
        g_target_org_pos.vector[3] = 1.0f;
        (&first->vectorInit)->object = &g_target_org_scale;
        (&first->vectorInit)->parent = &D_01B00F90;
        EgoVec_init(&work.first);
        {
            CharacterVectorOutput *message = &work.first.vectorOutput;
            message->character = p4af0;
            message->vector = g_target_org_scale.vector;
            EgoChr_get_scale_thunk(message);
        }
        first->p.p4 = &D_01B00F90;
        work.first.p.p0 = &g_target_org_rot;
        EgoIVec_init(&work.first);
        g_target_org_rot.angles[0] = 0;
        g_target_org_rot.angles[1] = 0;
        g_target_org_rot.angles[2] = 0;
        {
            SceneTransformInit *frame = &first->transform;
            frame->object = &g_target_org_mat;
            frame->parent = &D_01B00F90;
            frame->position = &g_target_org_pos;
            frame->rotation = &g_target_org_rot;
            frame->scale = &g_target_org_scale;
            (&work.first.transform)->componentData = p5600;
            EgoStdMat_init(&first->commandData);
        }
        work.first.b.b5 = D_01B00964;
        work.first.b.p0 = &g_target_org_mat;
        EgoStdMat_visit_thunk(&work.first);
        first->p.p4 = &g_target_org_mat;
        work.first.p.p0 = p4af0;
        EgoChr_set_org_mtx_thunk(&work.first);
        mA0 = p4af0;
        EgoChr_cloth_reset_thunk(&mA0);
        MsEffectSetMotion(g_target_ids, 0xD8);
        Ch_MotionSetHokan(p4af0->chr, 0);
        src5600 = &g_scene_mats[3];
        {
            SceneTranslationInit *message = &work.withVector.command.translation;
            message->parent = &D_01B00F90;
            message->source = src5600;
            work.withVector.command.translation.object = &g_offset_positions[2];
            EgoRtPos2_init(message);
        }
        g_offset_positions[2].translation[1] = -14.0f;
        {
            CameraInit *message = &work.withVector.command.cameraInit;
            message->parent = &D_01B00F90;
            message->distance = 700.0f;
            message->object = &g_ego_cam;
            EgoCam_init(message);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            work.withVector.command.cameraValue.object = &g_ego_cam;
            work.withVector.command.cameraValue.value = 0.0f;
            EgoCam_set_target_damp(message);
        }
        work.withVector.command.target.target = &g_offset_positions[2];
        work.withVector.command.target.object = &g_ego_cam;
        EgoCam_set_eye_src(&work.withVector.command.target);
        work.withVector.vector[1] = -16.0f;
        work.withVector.vector[2] = -4.0f;
        work.withVector.vector[3] = 1.0f;
        work.withVector.vector[0] = 0.0f;
        sceVu0ApplyMatrix(work.withVector.vector, src5600->matrix, work.withVector.vector);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = work.withVector.vector;
            message->object = &g_ego_cam;
            EgoCam_set_target(message);
        }
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = work.withVector.vector;
            work.withVector.vector[0] = 10.0f;
            message->object = &g_ego_cam;
            work.withVector.vector[1] = 0.0f;
            work.withVector.vector[2] = 0.0f;
            EgoCam_set_screen_offset(message);
        }
        if (MsGetBattleScene() != 0x02370000) {
            list = MsGetBattleList(0x10, &cntA4);
            for (i = 0; i < cntA4; i++, list++) {
                if (*list != g_target_ids && *list != g_caster_id && *list != 0xFF) {
                    MsSetChrVisible(*list, 0);
                }
            }
        }
        controller->stateFrames = 0;
        controller->state++;
    }
    case 151: {
        vec40[1] = -1.0f;
        vec40[2] = -50.0f;
        vec40[0] = 0.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = vec40;
            work.withVector.command.vectorCommand.object = p43b0;
            EgoCam_set_target_goal(&work.withVector.command.vectorCommand);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            message->value = 0.985f;
            EgoCam_set_target_damp(message);
        }
        {
            SceneCommand *message = &work.withVector.command;
            work.withVector.command.p.p0 = p4280;
            message->p.p4 = g_effect_root;
            EgdBlur_init_zero_flag(&work.withVector.command);
        }
        {
            u8 flag;
            flag = D_01B00964;
            p4280->w24 = 0;
            p4280->f20 = 1.0f;
            p4280->b1C = 0;
            work.withVector.command.flags.p0 = &g_ego_cam;
            work.withVector.command.flags.b5 = flag;
        }
        EgoCam_visit(&work.withVector.command);
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 152: {
        s32 v = (s32)(((float)((s32)(70U - (u32)controller->stateFrames)) / 70.0f) * 110.0f);
        g_opening_blur.b1C = (s8)v;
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
                message->p.p4 = g_effect_root;
                EgoFlash_init(&work.withVector.command);
            }
            p4a90->current.b = 255.0f;
            p4a90->current.a = 128.0f;
            {
                ColorTransitionMessage *message = &work.withVector.command.color;
                p4a90->current.g = 255.0f;
                p4a90->current.r = 255.0f;
                p4a90->target.b = 255.0f;
                p4a90->target.g = 255.0f;
                p4a90->target.r = 255.0f;
                p4a90->target.a = 0.0f;
                message->transition = p4a90;
                message->repetitions = 1;
                message->step = 1.0f / 30.0f;
                EgoFlash_start_fade_and_detach(message);
            }
            vec40[0] = -45.0f;
            vec40[1] = -30.0f;
            vec40[2] = -43.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorCommand *message = &work.withVector.command.vectorCommand;
                message->vector = vec40;
                message->object = p43b0;
                EgoCam_set_target_goal(message);
            }
            work.withVector.command.cameraValue.value = 0.0f;
            work.withVector.command.cameraValue.object = p43b0;
            EgoCam_set_target_damp(&work.withVector.command.cameraValue);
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
        EgoIVec_init(&work.withVector.command);
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0x6000;
        p51e0->angles[2] = 0;
        (&sceneCommand->vectorInit)->object = p5060;
        (&sceneCommand->vectorInit)->parent = &D_01B00F90;
        EgoVec_init(sceneCommand);
        p5060->vector[0] = 0.0f;
        p5060->vector[1] = 0.0f;
        p5060->vector[2] = 0.0f;
        p5060->vector[3] = 1.0f;
        work.withVector.command.transform.componentData = p5600;
        work.withVector.command.transform.position = p5060;
        work.withVector.command.transform.rotation = p51e0;
        sceneCommand->transform.scale = &g_ego_unit_scale;
        (&work.withVector.command.transform)->object = p5b40;
        (&sceneCommand->transform)->parent = &D_01B00F90;
        EgoStdMat_init(&sceneCommand->commandData);
        sceneCommand->translation.parent = &D_01B00F90;
        p5b40->state = 2;
        work.withVector.command.translation.source = p5b40;
        work.withVector.command.translation.object = p4d70;
        EgoRtPos2_init(&work.withVector.command.translation);
        p4d70->translation[1] = -10.0f;
        p4d70->translation[3] = 1.0f;
        work.withVector.command.target.target = p4d70;
        p4d70->translation[0] = 0.0f;
        p4d70->translation[2] = 120.0f;
        work.withVector.command.target.object = p43b0;
        EgoCam_set_target_src(&work.withVector.command.target);
        {
            CameraAngularAxes *axes = &sceneCommand->angularAxes;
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
            CameraLinearAxes *message = &sceneCommand->linearAxes;
            message->object = p43b0;
            message->values = vec40;
            message->rates = vec50;
            ((CameraLinearAxes *)&work.withVector.command)->mode = 0;
            EgoCam_start_screen_offset(message);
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
        SceneCommand *sceneCommand = &work.withVector.command;
        work.withVector.command.blur.object = p4330;
        sceneCommand->blur.parent = g_effect_root;
        sceneCommand->blur.position = &g_root_pos;
        sceneCommand->blur.transform = &g_root_mat;
        EgdBlur2_init(&sceneCommand->blur);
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
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 411: {
        if (controller->stateFrames >= 10) {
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
                SceneCommand *angularCommand = &work.withVector.command;
                /* DEBT(REG): retail materializes the angular mode in a1. */
                register s32 modeA1 __asm__("$5");
                angularCommand->angularAxes.angles = vec60;
                angularCommand->angularAxes.rates = vec40;
                modeA1 = 1;
                message->mode = modeA1;
                vec60[0] = 0;
                vec40[0] = 0.0f;
                vec60[1] = 0;
                vec40[1] = 0.0f;
                message->object = p43b0;
                EgoCam_start_orbit(message);
            }
            work.withVector.command.cameraValue.value = 0.0f;
            work.withVector.command.cameraValue.object = p43b0;
            EgoCam_set_target_damp(&work.withVector.command.cameraValue);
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
                ego_color_scalar_fade_start(message);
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
        g_opening_blur.f20 = 1.0f;
        {
            CameraFlag *message = &work.withVector.command.flag;
            work.withVector.command.flag.shift = 0;
            g_opening_blur.b1C = 0;
            message->object = p43b0;
            message->set = 1;
            EgoCam_set_flag(message);
        }
        {
            CameraFlag *message = &work.withVector.command.flag;
            message->shift = 1;
            message->object = p43b0;
            work.withVector.command.flag.set = 0;
            EgoCam_set_flag(message);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        vec40[0] = 30.0f;
        vec40[1] = -9.0f;
        vec40[2] = -25.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, mat56a0, vec40);
        sceVu0AddVector(vec40, &g_offset_positions[0].node.v, vec40);
        work.withVector.command.vectorCommand.object = p43b0;
        sceneCommand->vectorCommand.vector = vec40;
        EgoCam_set_target_goal(&work.withVector.command.vectorCommand);
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        EgoCam_set_target_src(&work.withVector.command.target);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        EgoCam_set_eye_src(&work.withVector.command.target);
        vec40[0] = 0.0f;
        vec40[1] = 2.5f;
        vec40[2] = 0.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, mat56a0, vec40);
        sceVu0AddVector(vec40, &baseNode->node.v, vec40);
        work.withVector.command.vectorCommand.object = p43b0;
        sceneCommand->vectorCommand.vector = vec40;
        EgoCam_set_eye(&work.withVector.command.vectorCommand);
        vec40[0] = 60.0f;
        vec40[1] = -10.0f;
        vec40[2] = 0.0f;
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->object = p43b0;
            message->position = vec40;
            EgoCam_set_screen_offset(message);
        }
        controller->state++;
        break;
    }

    case 701:
        break;

    case 702: {
        vec40[0] = 10.0f;
        vec40[2] = -70.0f;
        vec40[1] = 0.0f;
        vec40[3] = 0.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        sceVu0AddVector(vec40, &g_offset_positions[0].node.v, vec40);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            work.withVector.command.vectorCommand.object = p43b0;
            message->vector = vec40;
            EgoCam_set_target_goal(&work.withVector.command.vectorCommand);
        }
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            message->value = 0.95f;
            EgoCam_set_target_damp(message);
        }
        {
            CameraRange *message = &work.withVector.command.range;
            work.withVector.command.range.object = p43b0;
            message->distance = 400.0f;
            message->rate = 0.95f;
            work.withVector.command.range.mode = 0;
            EgoCam_start_depth_ramp(message);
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
        vec40[0] = 0.0f;
        vec40[1] = -14.0f;
        vec40[2] = 0.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            message->vector = vec40;
            message->rate = 0.01f;
            message->object = p43b0;
            EgoCam_start_eye_ramp(message);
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
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = p4d70;
        EgoCam_set_target_src(&work.withVector.command.target);
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = vec40;
            vec40[0] = -2000.0f;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            message->object = p43b0;
            EgoCam_set_screen_offset(message);
        }
        controller->f1C = -100.0f;
        controller->state++;
    }
    case 171:
        controller->state++;
    case 172: {
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->position = vec40;
            p51e0->angles[1] = (s32)((u32)p51e0->angles[1] + 0x60U);
            vec40[0] = controller->f1C;
            message->object = p43b0;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            EgoCam_set_screen_offset(message);
        }
        controller->f1C = (controller->f1C + 3.0f) - 1.0f;
        p4d70->translation[2] -= 0.45f;
        break;
    }

    case 1000: {
        SceneCommand *sceneCommand = &work.withVector.command;
        float *t18 = g_offset_positions[0].translation;
        work.withVector.command.flag.shift = 0;
        work.withVector.command.flag.object = p43b0;
        sceneCommand->flag.set = 1;
        EgoCam_set_flag(&work.withVector.command.flag);
        {
            CameraFlag *message = &work.withVector.command.flag;
            message->shift = 1;
            message->object = p43b0;
            work.withVector.command.flag.set = 0;
            EgoCam_set_flag(message);
        }
        p43b0->flags = (s32)p43b0->flags & ~8;
        work.withVector.command.target.object = p43b0;
        work.withVector.command.target.target = 0;
        EgoCam_set_eye_src(&work.withVector.command.target);
        sceVu0ApplyMatrix(vec40, p5600->matrix, t18);
        work.withVector.command.cameraValue.object = p43b0;
        work.withVector.command.cameraValue.value = 0.0f;
        EgoCam_set_eye_damp(&work.withVector.command.cameraValue);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->object = p43b0;
            message->vector = vec40;
            EgoCam_set_eye(message);
        }
        sceVu0CopyVector(p5060->vector, t18);
        p51e0->angles[0] = 0;
        p51e0->angles[1] = 0;
        p51e0->angles[2] = 0;
        p4d70->translation[0] = 15.0f;
        p4d70->translation[1] = -7.5f;
        p4d70->translation[2] = -22.5f;
        p4d70->translation[3] = 1.0f;
        {
            CameraValue *message = &work.withVector.command.cameraValue;
            message->object = p43b0;
            work.withVector.command.cameraValue.value = 0.0f;
            EgoCam_set_target_damp(message);
        }
        work.withVector.command.target.target = p4d70;
        work.withVector.command.target.object = p43b0;
        EgoCam_set_target_src(&work.withVector.command.target);
        {
            CameraPosition *message = &work.withVector.command.cameraPosition;
            message->object = p43b0;
            vec40[0] = 160.0f;
            message->position = vec40;
            vec40[1] = 0.0f;
            vec40[2] = 0.0f;
            EgoCam_set_screen_offset(message);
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
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                p4330->fade.currentColor[3] = 0.0f;
                work.withVector.command.fade.object = p4330;
                p4330->fade.targetColor[3] = 80.0f;
                message->colorRate = 0.05f;
                message->scalarRate = 1.0f;
                work.withVector.command.fade.mode = 0;
                ego_color_scalar_fade_start(message);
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
        SceneTranslation *src = &g_offset_positions[0];
        sceVu0CopyVector(vec40, src->translation);
        vec40[2] += 2.0f;
        vec40[1] -= controller->f1C;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorCommand *message = &work.withVector.command.vectorCommand;
            message->vector = vec40;
            message->object = p43b0;
            EgoCam_set_eye(message);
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
            ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
            message->colorRate = 1.0f;
            message->scalarRate = 1.0f;
            ego_color_scalar_fade_start(message);
        }
        vec40[0] = -2.0f;
        vec40[1] = -20.0f;
        vec40[2] = -70.0f;
        vec40[3] = 1.0f;
        sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
        {
            CameraVectorBlend *message = &work.withVector.command.blend;
            message->object = p43b0;
            message->rate = 0.01f;
            message->vector = vec40;
            EgoCam_start_eye_ramp(message);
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
        EgoCam_set_target_damp(&work.withVector.command.cameraValue);
        work.withVector.command.target.target = p4d70;
        work.withVector.command.target.object = p43b0;
        EgoCam_set_target_src(&work.withVector.command.target);
        {
            CameraLinearAxes *message = &work.withVector.command.linearAxes;
            message->values = vec40;
            message->rates = vec50;
            vec40[0] = 0.0f;
            vec40[1] = 0.0f;
            vec50[0] = 0.0f;
            vec50[1] = 0.0f;
            message->object = p43b0;
            work.withVector.command.linearAxes.mode = 0;
            EgoCam_start_screen_offset(message);
        }
        {
            CameraRange *message = &work.withVector.command.range;
            message->object = p43b0;
            message->distance = 400.0f;
            work.withVector.command.range.rate = 0.0f;
            work.withVector.command.range.mode = 0;
            EgoCam_start_depth_ramp(message);
        }
        controller->stateFrames = 0;
        controller->state++;
        break;
    }

    case 901: {
        p4d70->translation[2] -= 1.2f;
        if (controller->stateFrames >= 70) {
            vec40[0] = -12.0f;
            vec40[1] = -25.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->vector = vec40;
                message->rate = 0.01f;
                message->object = p43b0;
                EgoCam_start_eye_ramp(message);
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
                EgoCam_start_depth_ramp(message);
            }
            {
                CameraAngle *message = &work.withVector.command.cameraAngle;
                message->object = p43b0;
                message->angle = -0x800;
                EgoCam_set_roll(message);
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
                ((ColorAndScalarFade *)&work.withVector.command)->mode = 0;
                ego_color_scalar_fade_start(message);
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
            vec40[0] = -7.0f;
            vec40[1] = -40.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->object = p43b0;
                message->vector = vec40;
                message->rate = 1.0f;
                EgoCam_start_eye_ramp(message);
            }
            controller->state++;
        }
        break;
    }

    case 903: {
        if (controller->stateFrames >= 65) {
            vec40[0] = -7.0f;
            vec40[1] = -20.0f;
            vec40[2] = -70.0f;
            vec40[3] = 1.0f;
            sceVu0ApplyMatrix(vec40, p5600->matrix, vec40);
            {
                CameraVectorBlend *message = &work.withVector.command.blend;
                message->object = p43b0;
                message->vector = vec40;
                message->rate = 0.4f;
                EgoCam_start_eye_ramp(message);
            }
            {
                ColorAndScalarFade *message = &work.withVector.command.fade;
                p4330->fade.targetColor[3] = 0.0f;
                work.withVector.command.fade.object = p4330;
                message->colorRate = 0.05f;
                message->scalarRate = 1.0f;
                work.withVector.command.fade.mode = 0;
                ego_color_scalar_fade_start(message);
            }
            controller->state++;
        }
        break;
    }

    case 904:
        break;

    case 10000: {
        /* Each cleanup callback gets its own one-pointer message. */
        PtrMsg_09114_b778 m0, m1, m2, m3, m4;
        m0.obj = p4330;
        EgdBlur2_detach(&m0);
        m1.obj = &g_opening_blur;
        EgdBlur_detach(&m1);
        m2.obj = p43b0;
        EgoCam_detach(&m2);
        m3.obj = p43b0;
        EgoCam_free(&m3);
        m4.obj = update->node;
        EgoListItm_unlink(&m4);
        break;
    }
    }

    controller->stateFrames = (s32)((u32)controller->stateFrames + 1U);
    controller->totalFrames = (s32)((u32)controller->totalFrames + 1U);
}
