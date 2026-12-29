#ifndef OVL_09229_SCENE_H
#define OVL_09229_SCENE_H

#include "shared/particle/particle_resource_bindings.h"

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
extern T6_PrOps g_particle_prop_ops[];
extern s32 g_cue_done;
extern s32 g_ready_sent;
extern s32 g_motion_ready;
extern s32 g_effect_id;
extern s32 g_sound_cue_0;
extern s32 g_sound_cue_1;
extern Slot80 g_center_part;
extern Slot80 g_pos_x_part;
extern Slot80 g_neg_x_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern s32 g_effect_frame;
extern s32 g_caster_id;
extern struct Chr *g_caster_chr;
extern s32 g_target_count;
extern SceneTarget g_targets[];
extern SceneVector g_caster_root_pos;
extern Mat4 g_caster_rot_mtx;
extern Mat4 g_caster_part_mtx;
extern Mat4 g_pos_x_part_mtx;
extern Mat4 g_neg_x_part_mtx;
extern s32 g_caster_yaw16;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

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
void earthquake_debris_draw(void);
void earthquake_debris_emit(float *);

#endif
