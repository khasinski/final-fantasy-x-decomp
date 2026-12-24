#ifndef OVL_09227_EXTERNS_H
#define OVL_09227_EXTERNS_H

/* Shared extern declarations for overlay container 09227. */
extern int g_motion_ready;
extern int g_effect_id;
extern void *g_sound_cue_0;
extern void *g_sound_cue_1;
extern int g_effect_frame;
extern int g_caster_id;
extern int g_target_id;
struct Chr;
extern struct Chr *g_caster_chr;
extern int g_target_saved_shadow_mode;
extern float g_target_start_pos[4];
extern float g_target_half_height;
extern float g_pull_distance;
extern float g_mouth_dir[4];
extern float g_swallow_pos[4];

extern void op_oef2_set2(void *res);
extern void *MsGetWeaponHandle(int id, int n);
extern float MsGetChrHeight(int id);
extern int MsSetChrVisible(int id, int v);
extern int MsEffectMotionLevel(int id);
extern void MsEffectEndMotion(int h, int v);
extern int MsEffectSetMotion(int h, int v);
extern int op_oef2_se_on(void *h, int a, int b);
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *dst);
extern signed char Ch_SetShadowMode(struct Chr *chr, int v);
extern void pppGetRotMatrixZ(void *m, int angle);
extern void sceVu0ApplyMatrix(void *out, void *m, void *in);
extern void func_01B00938(float *p, float scale);

#endif /* OVL_09227_EXTERNS_H */
