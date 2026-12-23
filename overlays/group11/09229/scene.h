#ifndef OVL_09229_SCENE_H
#define OVL_09229_SCENE_H

#include "particle_runtime.h"

typedef float SceneVector[4] __attribute__((aligned(16)));
typedef SceneVector Mat4[4] __attribute__((aligned(16)));

typedef union {
    Mat4 matrix;
    u_long128 row[4];
} TargetTransform;

typedef struct {
    s32 id;
    struct Chr *chr;
    TargetTransform root;
    TargetTransform displaced;
} SceneTarget;

extern float eff_sin_t[];
extern Mat4 g_pppWorldMatrix;
extern Mat4 g_pppCameraMatrix;
extern Mat4 g_pppWorldViewMatrix;
extern Mat4 g_pppScreenMatrix;
extern Mat4 g_pppWorldScreenMatrix;
extern void *g_pppPacketPtr;
extern T6_PrOps D_01B00040[];
extern s32 D_01B00450;
extern s32 D_01B00454;
extern s32 D_01B00458;
extern s32 D_01B01A30;
extern s32 D_01B01A34;
extern s32 D_01B01A38;
extern Slot80 D_01B01A40;
extern Slot80 D_01B01AC0;
extern Slot80 D_01B01B40;
extern HeapMgr D_01B01BC0;
extern u8 D_01B01BF0[];
extern u8 D_01C01C00[];
extern s32 D_01D01C00;
extern s32 D_01D01C04;
extern struct Chr *D_01D01C08;
extern s32 D_01D01C0C;
extern SceneTarget D_01D01C10[];
extern SceneVector D_01D01DC0;
extern Mat4 D_01D01DD0;
extern Mat4 D_01D01E10;
extern Mat4 D_01D01E50;
extern Mat4 D_01D01E90;
extern s32 D_01D01ED0;
extern HeapCfg D_01D02EF0;
extern u8 D_01D0E790[];

void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct Chr *MsGetChrHandle(int arg);
int MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
float Ch_GetDir(struct Chr *chr);
void Ch_SetMotionSpeed(struct Chr *, s32);
void Ch_SetOrgMatrix(struct Chr *, float *);
void MsCopyCameraMatrix(void *);
void MsScreenOffset(float, float);
void MsCopyScreenMatrix(void *);
s32 MsSetDamage(s32, s32, s32);
s32 MsEffectMotionLevel(s32);
void MsEffectReady(int, int);
extern void MsEffectTerminate(int);
s32 MsEffectSetMotion(s32, s32);
void MsEffectEndMotion(s32, s32);
s32 MsTestCheckMotion(s32);
int _pppRunPart(Slot80 *, int);
void pppGetRotMatrixY(Mat4, s32);
s32 op_oef2_se_on(s32, s32, s32);
s32 op_et_cue_busy_check(s32);
void sceVu0ApplyMatrix(SceneVector, Mat4, SceneVector);
void sceVu0MulMatrix(Mat4, Mat4, Mat4);
void sceVu0AddVector(SceneVector, SceneVector, SceneVector);
void sceVu0ScaleVector(SceneVector, SceneVector, float);
void sceVu0CopyMatrix(void *, void *);
void opus_cue_oef2_tex_sound_shapes(void *);
void earthquake_draw_screen_blur(s32);
void earthquake_debris_clear(void);
void func_01B00BA8(void);
void earthquake_debris_emit(float *);

#endif
