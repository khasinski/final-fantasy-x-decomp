#include "ego_init.h"

#include "ovl_resident.h"

/* Scene of the summoning; the first object is the vector that the light follows. */
typedef struct AnimaScene {
    EgoVec offset;
    u8 pad030[0xB20];
    EgoNdPart part;             /* 0x0B50 */
    EgoStdMat transform;        /* 0x0C50 */
    EgoVec position;            /* 0x0DA0 */
    EgoVec scale;               /* 0x0DD0 */
    u8 padE00[0x1BE8];
    u32 state;                  /* 0x29E8 */
    float time;                 /* 0x29EC seconds */
    float phaseTime;            /* 0x29F0 seconds */
    u32 pad29F4;
    s32 frames;                 /* 0x29F8 */
} AnimaScene;

extern struct Oef2Hdr *D_01B00730;
extern struct Oef2Hdr *D_01B00734;
extern int D_01B00740;
extern EgoVec D_01B00860;       /* default position */
extern EgoVec D_01B00890;        /* default scale */
extern EgoIVec D_01B008C0;      /* default rotation */
extern EgoStdMat D_01B008F0;    /* world */
extern int D_01B00B2C;
extern EgoNode D_01B00B30;      /* parent of the transforms */
extern EgoNode D_01B00B70;      /* parent of the drawn objects */
extern struct Chr *D_01B00BAC;
extern EgoFloat4 D_01B00BB0;    /* position of the summoner */
extern EgoStdMat D_01B01220;
extern EgoVec *D_01B01F74;
extern EgoVec D_01B01F80;
extern s32 D_01B02004;
extern float D_01B020B0[16];
extern EgoStdMat *D_01B0213C;
extern struct Chr *D_01B02400;
extern EgoVec D_01B02410;
extern EgoIVec D_01B02470;
extern float D_01B024C0[16];
extern EgoVec D_01B025F0;
extern EgoVec D_01B02680;
extern u8 D_01B02830[];
extern EgoSe D_01B02AF0[];
extern struct HeapMgr D_01B150A0;
extern EgoPartRes *D_01B150CC;

extern s8 Ch_SetShadowMode(struct Chr *chr, int v);
extern void Ch_ResetMotion(void *);
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void Ch_SetSysMotion(void *, s32, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern void op_et_bindeff(void *);

extern void func_01B0EC30(void *);
extern void func_01B0A900(void *);
extern void func_01B0A7F8(void *);

static __inline__ void vec_add_init(EgoVec *add, EgoVec *vec)
{
    struct { EgoVec *add; EgoVec *vec; } m;
    m.add = add;
    m.vec = vec;
    func_01B0EC30(&m);
}

static __inline__ void node_a900(void *node)
{
    void *m = node;
    func_01B0A900(&m);
}

static __inline__ void node_a7f8(void *node)
{
    void *m = node;
    func_01B0A7F8(&m);
}

static __inline__ void scene_se_start(EgoSe *se, EgoStdMat *frame, int index)
{
    ego_se_init(se, &D_01B00B30, frame, &D_01B00860, D_01B00734, index);
    se->flags |= 6;
    ego_se_start(se, 0);
}

void unused_anima_summon_scene_task(EgoTaskCall *call)
{
    AnimaScene *scene = call->context;
    u8 *light = D_01B02830;

    scene->time += 1.0f / 30.0f;
    scene->phaseTime += 1.0f / 30.0f;
    scene->frames++;

again:
    switch (scene->state) {
    case 0:
        scene->state = 0x36;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 0x36:
        ChN_ReadSystemMGRP(0x300F, 1);
        D_01B00BAC = Ch_Allocate(0x300F);
        Ch_SetShadowMode(D_01B00BAC, 0);
        Ch_ResetMotion(D_01B00BAC);
        Ch_EnClip(D_01B00BAC, 0);
        Ch_SetHideEffect(D_01B00BAC, 1);
        Ch_SetOrgMatrix(D_01B00BAC, D_01B020B0);
        D_01B02680.v.x = 100.0f;
        D_01B02680.v.y = 0.0f;
        D_01B02680.v.z = -50.0f;
        Ch_SetHideEffect(D_01B00BAC, 0);
        Ch_SetSysMotion(D_01B00BAC, 1, 0xB2);
        Ch_MotionSetHokan(D_01B00BAC, 0);
        vec_add_init(&scene->offset, &D_01B01F80);
        scene->offset.v.x = 0.0f;
        scene->offset.v.y = 3.0f;
        scene->offset.v.z = 0.0f;
        scene->offset.v.w = 0.0f;
        MsSetChrVisible(D_01B00740, 1);
        Ch_SetSysMotion(D_01B02400, 1, 0xC9);
        Ch_MotionSetHokan(D_01B02400, 0);
        Ch_SetOrgMatrix(D_01B02400, D_01B024C0);
        D_01B02410.v.w *= 4.0f;
        scene->frames = 0;
        scene->state++;
        scene->phaseTime = 0.0f;

    case 0x37:
        ego_vec_init(&scene->position, &D_01B00B30);
        sceVu0CopyVector(&scene->position.v, &D_01B00BB0);
        scene->position.v.y -= 3.5f;
        ego_vec_init(&scene->scale, &D_01B00B30);
        scene->scale.v.z = scene->scale.v.y = scene->scale.v.x = 1.0f;
        scene->scale.v.w = 0.35f;
        ego_std_mat_init(&scene->transform, &D_01B00B30, &D_01B008F0, &scene->position, &D_01B008C0, &scene->scale);
        ego_part_init(&scene->part, &D_01B00B70, &scene->transform, D_01B150CC, &D_01B150A0, 2);
        scene->state++;

    case 0x38:
        ego_std_mat_init(&D_01B01220, &D_01B00B30, &D_01B008F0, &D_01B025F0, &D_01B02470, &D_01B00890);
        scene->offset.v.y = 0.0f;
        D_01B0213C = &D_01B01220;
        D_01B02004 = 0;
        D_01B01F74 = &D_01B00860;
        D_01B01F80.v.x = D_01B02410.v.x * 2.0f;
        D_01B01F80.v.z = D_01B02410.v.z * 15.0f;
        D_01B01F80.v.y = D_01B02410.v.y * -317.0f;
        Ch_SetSysMotion(D_01B00BAC, 1, 0xB1);
        Ch_MotionSetHokan(D_01B00BAC, 0);
        scene->frames = 0;
        scene_se_start(&D_01B02AF0[0], &scene->transform, 0);
        scene_se_start(&D_01B02AF0[5], &scene->transform, 1);
        op_oef2_tex_clut_cue_multi(D_01B00730, 0xC, 0xC, 2);
        scene->state++;
        scene->phaseTime = 0.0f;

    case 0x39:
        if (scene->phaseTime < 1.2f) {
            break;
        }
        D_01B00B2C = 0x46;
        scene->state++;
    case 0x3A:
        if (scene->phaseTime < 4.45f) {
            break;
        }
        scene->offset.v.z = -0.4f;
        scene->offset.v.y = -1.0f;
        scene->state = 0x46;
        break;

    case 0x46:
        op_et_bindeff(D_01B02400);
        D_01B00B2C = 0x50;
        scene->state++;
        scene->phaseTime = 0.0f;
        break;

    case 0x47:
        if (scene->frames < 0xB2) {
            break;
        }
        D_01B00B2C = 0x6E;
        Ch_SetSysMotion(D_01B02400, 1, 0xC8);
        Ch_MotionSetHokan(D_01B02400, 0);
        scene_se_start(&D_01B02AF0[1], &scene->transform, 2);
        scene->state = 0x50;
        scene->frames = 0;
        break;

    case 0x50:
        if (scene->frames < 0x7E) {
            break;
        }
        scene->state = 0x2710;
    case 0x2710:
        D_01B00B2C = 0x2710;
        scene->state++;
    case 0x2711:
        Ch_ResetMotion(D_01B02400);
        node_a900(light);
        node_a7f8(light);
        ego_task_unlink(call->task);
        break;
    }
}
