/* 9647 copy of the 9194 06F20 effect setup; the character handle is fetched after the
 * centre is computed. Overlay-local data keeps the 9194 names (D_01B00xxx at their 9194
 * addresses); units.json maps them to the 9647 layout. */
#include "ego_objects.h"
#include "vector_ops.h"
#include "ffx/oef2.h"
#include "ovl_resident.h"

/* Transform like EgoStdMat, of another class. */
typedef struct TurnMat {
    EgoStdMat base;
} TurnMat;

struct HeapMgr;
extern void *D_01B0004C;
extern u8 D_01B00050[];
extern struct Oef2Hdr *D_01B00668;
extern s32 D_01B00680;
extern s32 D_01B00684;
extern float D_01B00688;
extern u8 D_01B00690[];
extern EgoVec D_01B007A0;               /* origin */
extern EgoVec D_01B007D0;
extern EgoIVec D_01B00800;              /* no rotation */
extern EgoStdMat D_01B00830;            /* world */
extern void *D_01B00A40;
extern EgoTaskTag D_01B00A48;
extern EgoTaskTag D_01B00A60;
extern u8 D_01B00A74;
extern EgoNode D_01B00A78;
extern EgoNode D_01B00A98;
extern EgoNode D_01B00AB8;
extern EgoNode D_01B00AD8;
extern EgoVec D_01B00B00;               /* position of the caster */
extern EgoIVec D_01B00B30;              /* rotation of the caster */
extern TurnMat D_01B00B60;              /* transform of the caster */
extern EgoVec D_01B00CB0;               /* center of the targets */
extern EgoVec D_01B00F80;
extern float D_01B00FB0[4];
extern float D_01B00FC0[4];
extern float D_01B00FD0[4];
extern float D_01B00FE0[4];
extern Chr *D_01B00FF0;
extern SceneTranslation D_01B01000;     /* mouth of the caster */
extern EgoBoneMat D_01B01050;
extern EgoVec D_01B011B0;
extern s32 D_01B011E0;
extern s32 D_01B011E4;
extern EgoVec D_01B011F0;               /* scale of the caster */
extern u8 D_01B015C0[];
extern u8 D_01B17B58[];
extern void *D_01B17B84;
extern u8 D_01C0B2A0[];
extern u8 D_01C8B2A0[];

void Ch_GetPos(struct Chr *, float *, float *, float *);
float Ch_GetScaleX(struct Chr *);
float Ch_GetScaleY(struct Chr *);
float Ch_GetScaleZ(struct Chr *);
float Ch_GetDataScale(struct Chr *chr);
int MsGetChrModelID(s32);
int MsGetChrDir(s32, float *);
int MsGetChrMotionLevel(int);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);

void ego_targets_init_battle(void);
void energy_ray_short_camera_start(void);
void energy_ray_short_scene_start(void *);
void func_01B11318(void *);
void func_01B113A0(void *);

static __inline__ void turn_mat_init(TurnMat *mat, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                     EgoIVec *rotation, EgoVec *scale)
{
    struct { TurnMat *mat; EgoNode *parent; EgoStdMat *parentMat; EgoVec *position; EgoIVec *rotation; EgoVec *scale; } m;
    m.mat = mat;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    func_01B11318(&m);
}

static __inline__ void turn_mat_visit(TurnMat *mat, u8 mark)
{
    struct { TurnMat *mat; u8 done, mark; } m;
    m.mat = mat;
    m.mark = mark;
    func_01B113A0(&m);
}

#define SHARED_FN calc_center
#include "shared/calc_center_09194.inc.c"
#undef SHARED_FN

s32 energy_ray_short_init(void)
{
    float dir[4];
    float ofs[4];
    float angle;

    /* DEBT(FAKE): an empty asm that claims to write dir[0]. It emits nothing, but the call
       below must wait for it, which delays that call one issue slot in the first scheduling
       pass and gives retail's order for the setup that follows it. */
    __asm__("" : "=m"(dir[0]));
    ego_targets_init_battle();
    {
        u8 *base = D_01C8B2A0;
        D_01B00A40 = base;
        D_01B0004C = base + 0x48000;
    }
    ego_task_tag_init(&D_01B00A60);
    ego_task_tag_init(&D_01B00A48);
    ego_ctrl_init(&D_01B00A78, 0);
    D_01B00A78.b1B = 1;
    ego_ctrl_init(&D_01B00A98, 0);
    D_01B00A98.b1B = 1;
    ego_ctrl_init(&D_01B00AB8, 0);
    ego_ctrl_init(&D_01B00AD8, 0);
    MsGetChrPos(D_01B00680, D_01B00FB0);
    D_01B00FB0[3] = 1.0f;
    ego_vec_init(&D_01B00F80, &D_01B00A78);
    sceVu0CopyVector(&D_01B00F80.v, D_01B00FB0);
    D_01B00F80.v.y = D_01B00688;
    ego_vec_init(&D_01B00CB0, &D_01B00A78);

    calc_center(&D_01B00CB0.v);
    D_01B00FF0 = MsGetChrHandle(D_01B00680);
    ego_ivec_init(&D_01B00B30, &D_01B00A78);
    D_01B00B30.v.x = 0;
    MsGetChrDir(D_01B00680, &angle);
    D_01B00B30.v.z = 0;
    D_01B00B30.v.y = (s32)((4.712389f - angle) * 32768.0f / 3.1415927f);
    ego_vec_init(&D_01B00B00, &D_01B00A78);
    Ch_GetPos(D_01B00FF0, &D_01B00B00.v.x, &D_01B00B00.v.y, &D_01B00B00.v.z);
    D_01B00B00.v.w = 1.0f;
    ego_vec_init(&D_01B011F0, &D_01B00A78);
    D_01B011F0.v.x = Ch_GetScaleX(D_01B00FF0);
    D_01B011F0.v.y = Ch_GetScaleY(D_01B00FF0);
    D_01B011F0.v.z = Ch_GetScaleZ(D_01B00FF0);
    D_01B011F0.v.w = Ch_GetDataScale(D_01B00FF0);
    turn_mat_init(&D_01B00B60, &D_01B00A78, &D_01B00830, &D_01B00B00, &D_01B00B30, &D_01B011F0);
    D_01B00B60.base.order = 1;
    turn_mat_visit(&D_01B00B60, D_01B00A74);
    ego_bone_mat_init(&D_01B01050, &D_01B00A78, &D_01B007A0, &D_01B00800, &D_01B007D0);
    D_01B01050.bone = 0x10;
    D_01B01050.chr = D_01B00FF0;
    ego_rt_pos2_init(&D_01B01000, &D_01B00A78, &D_01B01050.base);
    D_01B01000.translation[0] = -0.3f;
    D_01B01000.translation[1] = -0.2f;
    D_01B01000.translation[2] = 0.0f;
    sceVu0SubVector(D_01B00FC0, &D_01B00CB0.v, D_01B00FB0);
    ego_vec_init(&D_01B011B0, &D_01B00A78);
    sceVu0Normalize(dir, D_01B00FC0);
    dir[3] = dir[0];
    dir[0] = dir[2];
    dir[2] = -dir[3];
    ofs[1] = D_01B00688;
    ofs[3] = 0.0f;

    switch (D_01B011E4 = MsGetChrModelID(D_01B00690[0])) {
    case 0x1088:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * 300.0f;
        ofs[2] = dir[2] * 300.0f;
        sceVu0AddVector(D_01B00FD0, &D_01B00CB0.v, ofs);
        ofs[0] = dir[0] * 200.0f;
        ofs[2] = dir[2] * 200.0f;
        sceVu0SubVector(ofs, &D_01B00CB0.v, ofs);
        break;
    case 0x1089:
        D_01B011E0 = 1;
        ofs[0] = dir[0] * -200.0f;
        ofs[2] = dir[2] * -200.0f;
        sceVu0AddVector(D_01B00FD0, &D_01B00CB0.v, ofs);
        ofs[0] = dir[0] * -300.0f;
        ofs[2] = dir[2] * -300.0f;
        sceVu0SubVector(ofs, &D_01B00CB0.v, ofs);
        break;
    case 0x108C:
        D_01B011E0 = 1;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1071:
        D_01B011E0 = 1;
        switch (MsGetChrMotionLevel(D_01B00690[0])) {
        case 0:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v.y -= 160.0f;
            sceVu0AddVector(D_01B00FD0, &D_01B00CB0.v, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, &D_01B00CB0.v, ofs);
            break;
        case 2:
            ofs[0] = dir[0] * 220.0f;
            ofs[2] = dir[2] * 220.0f;
            D_01B00CB0.v.y -= 120.0f;
            sceVu0AddVector(D_01B00FD0, &D_01B00CB0.v, ofs);
            ofs[0] = dir[0] * 10.0f;
            ofs[2] = dir[2] * 10.0f;
            sceVu0SubVector(ofs, &D_01B00CB0.v, ofs);
            break;
        default:
            goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x106B:
        D_01B011E0 = 2;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    default:
        D_01B011E0 = 0;
    common:
        ofs[0] = dir[0] * 90.0f;
        ofs[2] = dir[2] * 90.0f;
        sceVu0AddVector(D_01B00FD0, &D_01B00CB0.v, ofs);
        ofs[0] = dir[0] * 120.0f;
        ofs[2] = dir[2] * 120.0f;
        sceVu0SubVector(ofs, &D_01B00CB0.v, ofs);
        break;
    }
    sceVu0SubVector(D_01B00FE0, ofs, D_01B00FD0);
    D_01B00FE0[1] = 0.0f;

    op_oef2_set2(D_01B00668);
    D_01B17B84 = op_oef2_a_get(D_01B00668, 8, 0);

    _pppInitData(D_01B17B84, D_01B00050);

    pppInitEnv(D_01B17B58, D_01B17B84, D_01C0B2A0, 0x80000);

    op_oef2_tex_clut_cue_multi(D_01B00668, 0, 1000, 2);

    op_oef2_sound_cue_multi(D_01B00668, 0, 1000, 2);

    op_oef2_stream_cue(op_oef2_a_get(D_01B00668, 6, 4), 0, 2);

    energy_ray_short_scene_start(D_01B015C0);

    energy_ray_short_camera_start();

    Ch_EnClip(D_01B00FF0, 0);
    return 0;
}
