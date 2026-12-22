#ifndef OVL_09228_SCENE_H
#define OVL_09228_SCENE_H

#include "particle_runtime.h"

typedef float SceneVector[4] __attribute__((aligned(16)));
typedef SceneVector Mat4[4] __attribute__((aligned(16)));

extern float D_004F4610[];
extern Mat4 D_006A3930;
extern Mat4 D_006A3970;
extern Mat4 D_006A39B0;
extern Mat4 D_006A3A70;
extern Mat4 D_006A3AB0;
extern void *D_006A3BCC;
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
void Ch_SetOrgMatrix(struct Chr *chr, void *v);
struct Chr *MsGetChrHandle(int arg);
float MsGetChrHeight(s32);
int MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
void func_001072F8(struct Chr *chr, int i, void *dst);
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void func_00110830(struct Chr *, void *);
void func_001A9EE0(void *);
void func_001AACA0(void *);
int func_001B57F0(s32, s32);
int func_001B6790(s32, SceneVector);
int func_001C5E90(s32, s32, s32);
s32 func_001CDAF8(s32);
void func_001CDC58(s32, s32);
void func_001CDDD8(s32);
int func_001CE050(s32, s32);
void func_001CE2F0(s32, s32);
s32 func_001DC7C0(s32);
s32 func_00267FA0(Slot80 *, s32);
void func_0026BDE0(Mat4, s32);
void func_0026BEB0(Mat4, s32);
s32 func_00294B70(void *, s32, s32);
void func_0029B810(s32, s32, s32);
s32 func_0029B830(s32);
void func_002DCE08(SceneVector, Mat4, SceneVector);
void func_002DCE38(Mat4, Mat4, Mat4);
void func_002DCEC8(SceneVector, SceneVector);
void func_002DCFF8(SceneVector, SceneVector, SceneVector, float);
void func_002DD038(SceneVector, SceneVector, SceneVector);
void func_002DD068(SceneVector, SceneVector, float);
void func_002DD0C0(Mat4, Mat4);
void func_002DD128(Mat4);
int func_002EF240(char *fmt, ...);
void func_01B00468(void);
void func_01B004E0(void);
void func_01B00660(float *, s32, float, float);
void func_01B00800(void *);

static inline void SetBoneMidpoint(SceneVector dst, Vec4 *a, Vec4 *b)
{
    dst[0] = (a->x + b->x) * 0.5;
    dst[1] = (a->y + b->y) * 0.5;
    dst[2] = (a->z + b->z) * 0.5;
    dst[3] = 1.0f;
}

#endif
