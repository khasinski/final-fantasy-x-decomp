#ifndef OVL_09228_SCENE_H
#define OVL_09228_SCENE_H

#include "shared/particle/particle_resource_bindings.h"

typedef float SceneVector[4] __attribute__((aligned(16)));
typedef SceneVector Mat4[4] __attribute__((aligned(16)));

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
extern char g_msg_file_line[];
extern char g_src_file_name[];
extern s32 g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern void *g_sound_cue_2;
extern void *g_sound_cue_3;
extern Slot80 g_spit_part;
extern Slot80 g_landing_part;
extern Slot80 g_flight_part;
extern Slot80 g_windup_part;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];
extern s32 g_effect_frame;
extern s32 g_caster_id;
extern s32 g_target_id;
extern struct Chr *g_caster_chr;
extern struct Chr *g_target_chr;
extern s32 D_01D023D4;
extern s32 D_01D023D8;
extern s16 g_target_spin_angle;
extern SceneVector g_target_home_pos;
extern SceneVector g_landing_pos;
extern SceneVector g_debris_emit_offset;
extern SceneVector g_mouth_pos;
extern SceneVector g_launch_pos;
extern Mat4 g_spit_mtx;
extern Mat4 g_landing_mtx;
extern Mat4 g_flight_mtx;
extern Mat4 g_windup_mtx;
extern Mat4 g_target_org_mtx;
extern Mat4 g_target_base_mtx;
extern float g_target_pivot_height;
extern HeapCfg g_particle_cfg_data;
extern u8 g_effect_oef2_data[];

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
int printf(char *fmt, ...);
void regurgitate_debris_clear(void);
void regurgitate_debris_draw(void);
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
