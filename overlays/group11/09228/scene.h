#ifndef OVL_09228_SCENE_H
#define OVL_09228_SCENE_H

#include "particle_runtime.h"

typedef float SceneVector[4] __attribute__((aligned(16)));
typedef SceneVector Mat4[4] __attribute__((aligned(16)));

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
extern char D_01B018F8[];
extern char D_01B01908[];
extern s32 D_01B01940;
extern void *D_01B01944;
extern void *D_01B01948;
extern void *D_01B0194C;
extern void *D_01B01950;
extern Slot80 D_01B01960;
extern Slot80 D_01B019E0;
extern Slot80 D_01B01A60;
extern Slot80 D_01B01AE0;
extern HeapMgr D_01B01B60;
extern u8 D_01B01B90[];
extern u8 D_01C01BC0[];
extern s32 D_01D023C0;
extern s32 D_01D023C4;
extern s32 D_01D023C8;
extern struct Chr *D_01D023CC;
extern struct Chr *D_01D023D0;
extern s32 D_01D023D4;
extern s32 D_01D023D8;
extern s16 D_01D023DC;
extern SceneVector D_01D023F0;
extern SceneVector D_01D02400;
extern SceneVector D_01D02410;
extern SceneVector D_01D02420;
extern SceneVector D_01D02430;
extern Mat4 D_01D02440;
extern Mat4 D_01D02480;
extern Mat4 D_01D024C0;
extern Mat4 D_01D02500;
extern Mat4 D_01D02580;
extern Mat4 D_01D025C0;
extern float D_01D02600;
extern HeapCfg D_01D02620;
extern u8 D_01D0C970[];

void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
void Ch_SetOrgMatrix(struct Chr *chr, float *v);
struct Chr *MsGetChrHandle(int arg);
float MsGetChrHeight(s32);
int MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
void Ch_ElemGetMatrix(struct Chr *chr, int i, void *dst);
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void MsCopyCameraMatrix(void *);
void MsCopyScreenMatrix(void *);
int MsSetChrVisibleAppear(s32, s32);
int MsGetChrPos(s32, SceneVector);
int MsSetDamage(s32, s32, s32);
s32 MsEffectMotionLevel(s32);
void MsEffectReady(int, int);
extern void MsEffectTerminate(int);
int MsEffectSetMotion(s32, s32);
void MsEffectEndMotion(s32, s32);
s32 MsTestCheckMotion(s32);
int _pppRunPart(Slot80 *, int);
void pppGetRotMatrixX(Mat4, s32);
void pppGetRotMatrixZ(Mat4, s32);
s32 op_oef2_se_on(void *, s32, s32);
void func_0029B810(s32, s32, s32);
s32 op_et_cue_busy_check(s32);
void sceVu0ApplyMatrix(SceneVector, Mat4, SceneVector);
void sceVu0MulMatrix(Mat4, Mat4, Mat4);
void sceVu0Normalize(SceneVector, SceneVector);
void sceVu0InterVector(SceneVector, SceneVector, SceneVector, float);
void sceVu0SubVector(SceneVector, SceneVector, SceneVector);
void sceVu0ScaleVector(SceneVector, SceneVector, float);
void sceVu0CopyMatrix(Mat4, Mat4);
void sceVu0UnitMatrix(Mat4);
int func_002EF240(char *fmt, ...);
void regurgitate_debris_clear(void);
void func_01B004E0(void);
void regurgitate_debris_emit(float *, s32, float, float);
void regurgitate_load_resources(void *);

static inline void SetBoneMidpoint(SceneVector dst, Vec4 *a, Vec4 *b)
{
    dst[0] = (a->x + b->x) * 0.5;
    dst[1] = (a->y + b->y) * 0.5;
    dst[2] = (a->z + b->z) * 0.5;
    dst[3] = 1.0f;
}

#endif
