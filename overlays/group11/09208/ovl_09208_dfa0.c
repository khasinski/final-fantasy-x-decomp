struct Oef2Hdr;
#include "ego_init.h"
#include "p8_particle_setup.h"
#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../blur_node.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_controller_state.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames; /* 0x28 */
    s32 stateFrames; /* 0x2C */
    float position[4]; /* 0x30 */
    float savedVector[4]; /* 0x40 */
} SceneController_09208;

typedef struct {
    EgoVec node;
    float translation[4];
    EgoStdMat *source;
    u8 pad44[0x0C];
} SceneTrans;

typedef struct {
    u8 pad00[0x16B0];
    float position[4];
} ScenePositionSource;

typedef union {
    EgoVec position;
    ParticleTracker tracker;
} ScenePositionEffect;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850;
extern s32 D_01B00854;
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B00904;
extern u8 D_01B00910;
extern EgoVec D_01B00A20;
extern EgoVec D_01B00A50;
extern EgoStdMat D_01B00AB0;
extern EgoNode D_01B00CF0;
extern EgoNode D_01B00D30;
struct Pool;
extern struct Pool D_01B00D70;
extern struct Pool D_01B025D0;
extern ParticleNode D_01B06F20;
extern ParticleNode D_01B06F80;
extern LinkedEffectNode D_01B06FE0;
extern LinkedEffectNode D_01B07030;
extern ScenePositionEffect D_01B07080[2];
extern ScenePositionSource D_01B07240;
extern EgoBoneMat D_01B089E0;
extern ModelLight D_01B08B40;
extern EgoVec D_01B08C00;
extern BlurNode D_01B08C40;
extern ColorTransition D_01B08D40;
extern EgoChr D_01B08E00;
extern EgoChr D_01B08EA0;
extern SceneTrans D_01B08F40[2];
extern EgoVec D_01B09080[9];
extern EgoIVec D_01B09560;
extern EgoStdMat D_01B095C0[6];
extern EgoNdPart D_01B0AAC0[6];
extern EgoSe D_01B0B8C0[5];
extern SceneControllerState D_01B0B9D8;
extern SceneControllerState D_01B0BA10;
extern SceneControllerState D_01B0BC08;
extern SceneControllerState D_01B0BC50;
extern struct HeapMgr D_01B1E340;
extern EgoPartRes *D_01B1E36C;

extern s32 MsGetSummonerNum(s32);
extern void sceVu0AddVector(void *, void *, void *);

extern void thors_hammer_arcs_start(void *, void *, void *, void *, void *, void *);
extern void EgoThLine_init(void *);
extern void func_01B0FD48(void *);
extern void EgoThLine_detach(void *);
extern void EgoGrpPos_init(void *);
extern void EgoThCst_init(void *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void EgoThTgt_init(void *);
extern void func_01B11D90(void *);
extern void EgoThTgt_detach(void *);
extern void EgdBlur2_init(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B13830(void *);
extern void func_01B13DD8(void *);
extern void func_01B13EE0(void *);
extern void func_01B16AD8(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B17C60(void *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);

static __inline__ void call_bgval_init(ModelLight *obj, EgoNode *parent)
{
    struct { ModelLight *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    func_01B16AD8(&m);
}

static __inline__ void call_bgval_start_fade(ModelLight *obj, s32 mode, float rate)
{
    struct { ModelLight *obj; s32 mode; float rate; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_bgval_start_fade_thresh(ModelLight *obj, s32 mode, float rate, float thresh)
{
    struct { ModelLight *obj; s32 mode; float rate; float thresh; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_grp_pos_init(EgoVec *obj, EgoNode *parent, void *src)
{
    struct { EgoVec *obj; EgoNode *parent; void *src; } m;
    m.obj = obj;
    m.parent = parent;
    m.src = src;
    EgoGrpPos_init(&m);
}

static __inline__ void call_scene_trans_init(SceneTrans *obj, EgoNode *parent, EgoStdMat *source)
{
    struct { SceneTrans *obj; EgoNode *parent; EgoStdMat *source; } m;
    m.obj = obj;
    m.parent = parent;
    m.source = source;
    func_01B17C60(&m);
}

static __inline__ void call_thtgt_init(LinkedEffectNode *node, EgoNode *parent, void *source, LinkedEffectNode *link)
{
    struct { LinkedEffectNode *node; EgoNode *parent; void *source; LinkedEffectNode *link; } m;
    m.node = node;
    m.parent = parent;
    m.source = source;
    m.link = link;
    EgoThTgt_init(&m);
}

static __inline__ void call_thcst_init(ParticleNode *node, EgoNode *parent, LinkedEffectNode *p4C, SceneTrans *p44,
                                       struct Pool *pool, void *p40, EgoBoneMat *p48)
{
    struct {
        ParticleNode *node;
        EgoNode *parent;
        LinkedEffectNode *p4C;
        SceneTrans *p44;
        struct Pool *pool;
        void *p40;
        EgoBoneMat *p48;
    } m;
    m.node = node;
    m.parent = parent;
    m.p4C = p4C;
    m.p44 = p44;
    m.pool = pool;
    m.p40 = p40;
    m.p48 = p48;
    EgoThCst_init(&m);
}

static __inline__ void call_thline_init(ParticleTracker *node, EgoNode *parent, ParticleNode *particle)
{
    struct { ParticleTracker *node; EgoNode *parent; ParticleNode *particle; } m;
    m.node = node;
    m.parent = parent;
    m.particle = particle;
    EgoThLine_init(&m);
}

static __inline__ void call_bone_pos(EgoChr *obj, s32 bone, float *pos)
{
    struct { EgoChr *obj; s32 bone; float *pos; } m;
    m.obj = obj;
    m.bone = bone;
    m.pos = pos;
    func_01B13830(&m);
}

static __inline__ void call_flash_init(ColorTransition *obj, EgoNode *parent)
{
    struct { ColorTransition *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void call_flash_start_fade(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade(&m);
}

static __inline__ void call_flash_start_fade_detach(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade_and_detach(&m);
}

static __inline__ void call_blur_init(BlurNode *obj, EgoNode *parent, EgoVec *pos, EgoStdMat *transform)
{
    struct { BlurNode *obj; EgoNode *parent; EgoVec *pos; EgoStdMat *transform; } m;
    m.obj = obj;
    m.parent = parent;
    m.pos = pos;
    m.transform = transform;
    EgdBlur2_init(&m);
}

static __inline__ void call_blur_fade_start(BlurNode *obj, s32 mode, float colorRate, float scalarRate)
{
    struct { BlurNode *obj; s32 mode; float colorRate; float scalarRate; } m;
    m.obj = obj;
    m.mode = mode;
    m.colorRate = colorRate;
    m.scalarRate = scalarRate;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_190a8(EgoStdMat *p) { EgoStdMat *m = p; func_01B190A8(&m); }
static __inline__ void call_19000(EgoStdMat *p) { EgoStdMat *m = p; func_01B19000(&m); }
static __inline__ void call_125c0(BlurNode *p) { BlurNode *m = p; func_01B125C0(&m); }
static __inline__ void call_11ff0(BlurNode *p) { BlurNode *m = p; func_01B11FF0(&m); }
static __inline__ void call_thline_detach(ParticleTracker *p) { ParticleTracker *m = p; EgoThLine_detach(&m); }
static __inline__ void call_fd48(ParticleTracker *p) { ParticleTracker *m = p; func_01B0FD48(&m); }
static __inline__ void call_11cb8(ParticleNode *p) { ParticleNode *m = p; func_01B11CB8(&m); }
static __inline__ void call_11ad0(ParticleNode *p) { ParticleNode *m = p; func_01B11AD0(&m); }
static __inline__ void call_thtgt_detach(LinkedEffectNode *p) { LinkedEffectNode *m = p; EgoThTgt_detach(&m); }
static __inline__ void call_11d90(LinkedEffectNode *p) { LinkedEffectNode *m = p; func_01B11D90(&m); }
static __inline__ void call_13ee0(EgoChr *p) { EgoChr *m = p; func_01B13EE0(&m); }
static __inline__ void call_13dd8(EgoChr *p) { EgoChr *m = p; func_01B13DD8(&m); }

void thors_hammer_scene_task(EgoTaskCall *arg)
{
    u8 pad00[0x50];
    EgoVec *center = &D_01B09080[4];
    EgoVec *particleScale = center + 3;
    EgoStdMat *particleTransform2 = &D_01B095C0[2];
    EgoStdMat *particleTransform3 = &D_01B095C0[3];
    EgoStdMat *particleTransform4 = &D_01B095C0[4];
    EgoNdPart *particleObject0 = &D_01B0AAC0[0];
    EgoNdPart *particleObject1 = &D_01B0AAC0[1];
    EgoNdPart *particleObject2 = &D_01B0AAC0[2];
    EgoNdPart *particleObject4 = &D_01B0AAC0[4];
    EgoVec *scaleNode0 = &D_01B09080[0];
    EgoVec *scaleNode1 = &D_01B09080[1];
    EgoVec *copiedPosition = &D_01B09080[2];
    EgoVec *scaleNode3 = &D_01B09080[3];
    EgoVec *vectorNode1 = &D_01B09080[5];
    EgoVec *node91a0 = &D_01B09080[6];
    EgoVec *node9200 = &D_01B09080[8];
    SceneTrans *translation0 = &D_01B08F40[0];
    SceneTrans *translation1 = &D_01B08F40[1];
    ScenePositionEffect *positionEffect0 = &D_01B07080[0];
    ScenePositionEffect *positionEffect1 = &D_01B07080[1];
    EgoVec *node8c00 = &D_01B08C00;
    EgoBoneMat *characterTransform = &D_01B089E0;
    LinkedEffectNode *linked0 = &D_01B06FE0;
    LinkedEffectNode *linked1 = &D_01B07030;
    ParticleNode *particle0 = &D_01B06F20;
    ParticleNode *particle1 = &D_01B06F80;
    struct Pool *pool0 = &D_01B00D70;
    struct Pool *pool1 = &D_01B025D0;
    EgoNdPart *particleObject3 = &D_01B0AAC0[3];
    EgoNdPart *particleObject5 = &D_01B0AAC0[5];
    EgoStdMat *particleTransform0 = &D_01B095C0[0];
    EgoStdMat *particleTransform1 = &D_01B095C0[1];
    EgoStdMat *particleTransform5 = &D_01B095C0[5];
    EgoChr *chr8ea0 = &D_01B08EA0;
    BlurNode *blur = &D_01B08C40;
    EgoIVec *rotation = &D_01B09560;
    ScenePositionSource *source7240 = &D_01B07240;
    u8 *path0 = D_01B00860;
    u8 *path1 = D_01B008B0;
    ModelLight *lighting = &D_01B08B40;
    EgoChr *sceneCharacter = &D_01B08E00;
    ColorTransition *color = &D_01B08D40;
    SceneController_09208 *object = arg->context;

dispatch:
    switch (object->state) {
    case 0: {
        float *position;
        float *effectVector;
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            ego_chr_init(sceneCharacter, &D_01B00CF0, 1, 0);
        } else {
            ego_chr_init(sceneCharacter, &D_01B00CF0, MsGetSummonerNum(D_01B00904), 0);
        }
        position = object->position;
        effectVector = source7240->position;
        call_bgval_init(lighting, &D_01B00D30);
        lighting->factors[3] = 0.3f;
        lighting->factors[2] = 0.3f;
        lighting->factors[1] = 0.3f;
        lighting->factors[0] = 0.3f;
        lighting->color[2] = 0.3f;
        lighting->color[1] = 0.3f;
        lighting->color[0] = 0.3f;
        call_bgval_start_fade(lighting, 0, 0.02f);

        {
            float adjusted[4];
            float offset[4];
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            offset[3] = 0.0f;
            MsGetChrPos(D_01B00910, position);
            sceVu0CopyVector(object->savedVector, effectVector);
            if (MsGetBattleScene() == 0x01590000) {
                offset[2] += 80.0f;
                sceVu0AddVector(adjusted, position, offset);
                MsSetChrPos(D_01B00910, adjusted);
                sceVu0AddVector(effectVector, effectVector, offset);
            }
        }

        call_grp_pos_init(node8c00, &D_01B00CF0, source7240);
        ego_bone_mat_init(characterTransform, &D_01B00CF0, &D_01B00A20, rotation, &D_01B00A50);
        characterTransform->chr = chr8ea0->chr;
        characterTransform->bone = 114;

        call_scene_trans_init(translation0, &D_01B00CF0, &characterTransform->base);
        translation0->translation[0] = -0.05f;
        translation0->translation[1] = 3.8f;
        translation0->translation[2] = -0.1f;

        call_scene_trans_init(translation1, &D_01B00CF0, &characterTransform->base);
        translation1->translation[0] = -0.55f;
        translation1->translation[1] = 15.0f;
        translation1->translation[2] = -0.1f;

        call_thtgt_init(linked0, &D_01B00CF0, node8c00, 0);
        call_thtgt_init(linked1, &D_01B00CF0, translation1, linked0);

        KeThResHd_Init(pool0, 1, 128);
        KeThResHd_Init(pool1, 4, 96);

        call_thcst_init(particle0, &D_01B00D30, linked1, translation0, pool0, path0, characterTransform);
        call_thcst_init(particle1, &D_01B00D30, linked1, translation0, pool1, path1, characterTransform);

        call_thline_init(&positionEffect0->tracker, &D_01B00D30, particle0);
        call_thline_init(&positionEffect1->tracker, &D_01B00D30, particle0);

        thors_hammer_arcs_start(&D_01B0BC08, particle0, particle1, linked0, linked1, positionEffect0);

        ego_se_init(&D_01B0B8C0[0], &D_01B00CF0, &D_01B00AB0, center, D_01B00848, 0);
        ego_se_start(&D_01B0B8C0[0], 0);

        D_01B0B9D8.state = 10;
        object->state = 10;
        object->stateFrames = 0;
        goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        if (object->stateFrames >= 15) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00848, 5, 0));
            object->state++;
        }
        break;

    case 11:
        if (object->stateFrames >= 25) {
            ego_vec_init(scaleNode0, &D_01B00CF0);
            scaleNode0->v.x = 1.0f;
            scaleNode0->v.y = 1.0f;
            scaleNode0->v.z = 1.0f;
            scaleNode0->v.w = 0.08000000566244125f;
            ego_std_mat_init(particleTransform0, &D_01B00CF0, &D_01B00AB0, &translation0->node, rotation, scaleNode0);
            ego_part_init(particleObject0, &D_01B00D30, particleTransform0, D_01B1E36C, &D_01B1E340, 5);
            object->state++;
        }
        break;

    case 12:
        if (object->stateFrames >= 53) {
            ego_vec_init(particleScale, &D_01B00CF0);
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.05f;
            ego_vec_init(node91a0, &D_01B00CF0);
            call_bone_pos(chr8ea0, D_01B00854, &node91a0->v.x);
            node91a0->v.w = 1.0f;
            ego_std_mat_init(particleTransform4, &D_01B00CF0, &D_01B00AB0, node91a0, rotation, particleScale);
            ego_part_init(particleObject4, &D_01B00D30, particleTransform4, D_01B1E36C, &D_01B1E340, 8);
            object->state++;
        }
        break;

    case 13:
        if (object->stateFrames >= 54) {
            ego_vec_init(vectorNode1, &D_01B00CF0);
            call_bone_pos(chr8ea0, D_01B00850, &vectorNode1->v.x);
            vectorNode1->v.w = 1.0f;
            ego_std_mat_init(particleTransform3, &D_01B00CF0, &D_01B00AB0, vectorNode1, rotation, particleScale);
            ego_part_init(particleObject3, &D_01B00D30, particleTransform3, D_01B1E36C, &D_01B1E340, 8);
            object->state = 20;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        object->stateFrames = 0;
        object->state = 21;
        /* fallthrough */
    case 21:
        if (object->stateFrames >= 15) {
            D_01B0BC50.state = 150;
            object->state++;
        }
        break;

    case 22:
        if (object->stateFrames >= 20) {
            ego_vec_init(scaleNode1, &D_01B00CF0);
            scaleNode1->v.x = 1.0f;
            scaleNode1->v.y = 1.0f;
            scaleNode1->v.z = 1.0f;
            scaleNode1->v.w = 0.03f;
            ego_std_mat_init(particleTransform1, &D_01B00CF0, &D_01B00AB0, &translation0->node, rotation, scaleNode1);
            ego_part_init(particleObject1, &D_01B00D30, particleTransform1, D_01B1E36C, &D_01B1E340, 7);
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 23:
        if (object->stateFrames >= 30) {
            object->state++;
        }
        break;

    case 24:
        if (object->stateFrames >= 73) {
            object->state = 30;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        object->state = 31;
        object->stateFrames = 0;
        /* fallthrough */
    case 31:
        if (object->stateFrames >= 5) {
            D_01B0B9D8.state = 30;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 32:
        if (object->stateFrames >= 9) {
            call_flash_init(color, &D_01B00D30);
            color->current.b = 255.0f;
            color->current.a = 128.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 0.0f;
            call_flash_start_fade(color, 1.0f / 24.0f, 1);

            ego_vec_init(copiedPosition, &D_01B00CF0);
            sceVu0CopyVector(&copiedPosition->v, &translation0->node.v);

            ego_vec_init(scaleNode3, &D_01B00CF0);
            scaleNode3->v.x = 1.0f;
            scaleNode3->v.y = 1.0f;
            scaleNode3->v.z = 1.0f;
            scaleNode3->v.w = 0.048f;
            ego_std_mat_init(particleTransform2, &D_01B00CF0, &D_01B00AB0, &translation0->node, rotation, scaleNode3);
            ego_part_init(particleObject2, &D_01B00D30, particleTransform2, D_01B1E36C, &D_01B1E340, 2);

            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.4f;
            particleTransform3->n0 = &translation0->node;
            ego_part_stop(particleObject3);
            ego_part_init(particleObject3, &D_01B00D30, particleTransform3, D_01B1E36C, &D_01B1E340, 9);

            ego_se_init(&D_01B0B8C0[1], &D_01B00CF0, &D_01B00AB0, &translation0->node, D_01B00848, 1);
            ego_se_start(&D_01B0B8C0[1], 0);

            D_01B0BC08.state = 10;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 33:
        if (object->stateFrames >= 15) {
            object->state = 40;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 40:
        ego_vec_init(node9200, &D_01B00CF0);
        node9200->v.x = 1.0f;
        node9200->v.y = 1.0f;
        node9200->v.z = 1.0f;
        node9200->v.w = 0.12f;
        ego_std_mat_init(particleTransform5, &D_01B00CF0, &D_01B00AB0, node8c00, rotation, node9200);
        ego_part_init(particleObject5, &D_01B00D30, particleTransform5, D_01B1E36C, &D_01B1E340, 3);
        D_01B0BA10.state = 30;
        object->stateFrames = 0;
        object->state++;
        break;

    case 41:
        if (object->stateFrames >= 30) {
            D_01B0BC50.state = 200;
            object->state++;
        }
        break;

    case 42:
        if (object->stateFrames >= 50) {
            D_01B0B9D8.state = 50;
            object->state++;
        }
        break;

    case 43:
        if (object->stateFrames >= 70) {
            D_01B0BA10.state = 10;
            D_01B0BC50.state = 180;
            object->stateFrames = 0;
            object->state++;
        }
        break;

    case 44:
        if (object->stateFrames >= 120) {
            object->state = 50;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        object->state = 51;
        /* fallthrough */
    case 51:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
        D_01B0BC50.state = 410;
        scaleNode0->v.x = 1.0f;
        scaleNode0->v.y = 1.0f;
        scaleNode0->v.z = 1.0f;
        scaleNode0->v.w = 0.0385f;
        ego_part_stop(particleObject0);
        ego_part_init(particleObject0, &D_01B00D30, particleTransform0, D_01B1E36C, &D_01B1E340, 4);
        ego_se_init(&D_01B0B8C0[2], &D_01B00CF0, &D_01B00AB0, &translation0->node, D_01B00848, 2);
        ego_se_start(&D_01B0B8C0[2], 0);
        object->stateFrames = 0;
        object->state++;
        break;

    case 52:
        if (scaleNode3->v.w > 0.03f) {
            scaleNode3->v.w -= 0.001f;
        }
        if (object->stateFrames >= 67) {
            D_01B0B9D8.state = 60;
            D_01B0BC08.state = 30;
            D_01B0BC50.state = 400;
            particleScale->v.x = 1.0f;
            particleScale->v.y = 1.0f;
            particleScale->v.z = 1.0f;
            particleScale->v.w = 0.044999998062849045f;
            particleTransform4->n0 = &positionEffect0->position;
            ego_part_stop(particleObject4);
            ego_part_init(particleObject4, &D_01B00D30, particleTransform4, D_01B1E36C, &D_01B1E340, 6);
            ego_se_init(&D_01B0B8C0[4], &D_01B00CF0, &D_01B00AB0, &positionEffect0->position, D_01B00848, 5);
            ego_se_start(&D_01B0B8C0[4], 0);
            object->state++;
        }
        break;

    case 53:
        if (positionEffect0->tracker.flags & 1) {
            ego_part_free(particleObject4);
            ego_part_stop(particleObject4);
            call_190a8(particleTransform4);
            call_19000(particleTransform4);
            object->state = 60;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        object->state = 61;
        /* fallthrough */
    case 61:
        particleScale->v.x = 1.0f;
        particleScale->v.y = 1.0f;
        particleScale->v.z = 1.0f;
        particleScale->v.w = 0.28f;
        sceVu0CopyVector(&vectorNode1->v, &positionEffect0->position.v);
        particleTransform3->n0 = vectorNode1;
        ego_part_stop(particleObject3);
        ego_part_init(particleObject3, &D_01B00D30, particleTransform3, D_01B1E36C, &D_01B1E340, 0);
        ego_se_init(&D_01B0B8C0[3], &D_01B00CF0, particleTransform3, &D_01B00A20, D_01B00848, 3);
        ego_se_start(&D_01B0B8C0[3], 0);
        object->stateFrames = 0;
        object->state++;
        break;

    case 62:
        if (object->stateFrames >= 8) {
            call_blur_init(blur, &D_01B00D30, vectorNode1, &D_01B00AB0);
            blur->fade.currentColor[2] = 64.0f;
            blur->fade.currentColor[1] = 64.0f;
            blur->fade.currentColor[0] = 64.0f;
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[2] = 128.0f;
            blur->fade.targetColor[1] = 128.0f;
            blur->fade.targetColor[0] = 128.0f;
            blur->fade.targetColor[3] = 64.0f;
            blur->fade.currentScalar = 1.0f;
            blur->fade.targetScalar = 0.9f;
            call_blur_fade_start(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);
            object->stateFrames = 0;
            object->state++;
        }
        /* fallthrough */
    case 63:
        if (object->stateFrames >= 30) {
            color->current.b = 255.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->current.a = 0.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 128.0f;
            call_flash_start_fade_detach(color, 1.0f / 30.0f, 1);
            object->state++;
        }
        break;

    case 64:
        if (object->stateFrames >= 58) {
            MsSetChrPos(D_01B00910, object->position);
            sceVu0CopyVector(source7240->position, object->savedVector);
            object->state = 70;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 70:
        MsEffectEndMotion(chr8ea0->id, 0);
        D_01B0BA10.state = 20;
        D_01B0BC50.state = 700;
        object->stateFrames = 0;
        object->state++;
        break;

    case 71:
        if (object->stateFrames > 0) {
            call_125c0(blur);
            call_11ff0(blur);
            ego_part_free(particleObject5);
            ego_part_stop(particleObject5);
            ego_part_free(particleObject3);
            ego_part_stop(particleObject3);
            call_thline_detach(&positionEffect0->tracker);
            call_fd48(&positionEffect0->tracker);
            call_thline_detach(&positionEffect1->tracker);
            call_fd48(&positionEffect1->tracker);
            call_11cb8(particle0);
            call_11ad0(particle0);
            call_11cb8(particle1);
            call_11ad0(particle1);
            call_thtgt_detach(linked0);
            call_11d90(linked0);
            call_thtgt_detach(linked1);
            call_11d90(linked1);
            object->state++;
        }
        break;

    case 72:
        if (object->stateFrames >= 2) {
            color->current.b = 255.0f;
            color->current.a = 128.0f;
            color->current.g = 255.0f;
            color->current.r = 255.0f;
            color->target.b = 255.0f;
            color->target.g = 255.0f;
            color->target.r = 255.0f;
            color->target.a = 0.0f;
            call_flash_start_fade_detach(color, 0.1f, 1);

            MsSetDamage(D_01B00904, -5, 0);

            lighting->factors[3] = 1.0f;
            lighting->factors[2] = 1.0f;
            lighting->factors[1] = 1.0f;
            lighting->factors[0] = 1.0f;
            lighting->color[2] = 1.0f;
            lighting->color[1] = 1.0f;
            lighting->color[0] = 1.0f;
            call_bgval_start_fade_thresh(lighting, 0, 0.02f, 1.0f);

            object->state++;
        }
        break;

    case 73:
        if (object->stateFrames >= 50) {
            object->state = 10000;
            goto dispatch; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        D_01B0B9D8.state = 10000;
        D_01B0BA10.state = 10000;
        D_01B0BC08.state = 10000;
        D_01B0BC50.state = 10000;
        call_13ee0(sceneCharacter);
        call_13dd8(sceneCharacter);
        ego_task_unlink(arg->task);
        break;
    }

    object->stateFrames++;
    object->totalFrames++;
}
