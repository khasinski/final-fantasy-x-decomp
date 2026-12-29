#ifndef OVL_RESIDENT_H
#define OVL_RESIDENT_H

/* Shared prototypes for the most frequently called resident ELF functions in overlays.
 * Uses only standard C89 types so this header can be included before or without common.h. */

/* VU0 / vector and matrix math */
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void sceVu0OuterProduct(void *, void *, void *);
extern void sceVu0Normalize(void *, void *);
extern void sceVu0InversMatrix(void *, void *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(void *, void *, void *);
extern void sceVu0ScaleVector(void *, void *, float);
extern void sceVu0CopyVector(void *, void *);
extern void sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixZ(void *, void *, float);
extern void sceVu0RotMatrixX(void *, void *, float);
extern void sceVu0RotMatrixY(void *, void *, float);
extern void sceVu0ScaleVectorXYZ(void *, void *, float);

/* Scalar math, trig, and libc */
extern float op_random(float);
extern float op_random_p(float);
extern double sqrt(double);
extern void *memset(void *, int, int);
extern int rand(void);

/* Battle, character, camera, and OEF runtime */
extern void Ch_Dispose(void *);
extern void Ch_ElemGetMatrix(void *, int, void *);
extern int Sg_GetCurExecFrames(void);
extern void Sg_SetFocus(int, int);
extern int AtelGetEffectFlag(int);
extern void TkSetVibrateStream(int, int, void *);
extern void MsCopyCameraMatrix(void *);
extern void MsCopyScreenMatrix(void *);
extern int MsRnd(void);
extern float frnd(void);
extern int MsGetBattleScene(void);
struct Chr;
extern struct Chr *MsGetChrHandle(int);
extern int MsSetChrVisible(int, int);
extern int MsGetChrPos(int, void *);
extern int MsSetDamage(int, int, int);
extern int MsEffectSetMotion(int, int);
struct Oef2Hdr;
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, unsigned short, unsigned short, int);
extern int op_et_cue_busy_check(int);
extern void op_vram_clear(int, int);
extern void op_oef2_set2(void *);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int op_oef2_tex_clut_cue_multi(void *, unsigned short, unsigned short, int);
extern int sceGsSyncPath(int, int);

extern void MsEffectReady(int, int);
extern int MsEffectMotionLevel(int);
extern void MsEffectTerminate(int);
extern void op_oef2_set2(void *);
extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern int Sg_GetCurExecFrames(void);
extern void *Sg_PacketGetPtr(void);

/* Additional frequently referenced resident functions */
extern void sceVu0TransMatrix(void *, void *, void *);
extern int sceVu0ClipScreen(void *);
extern float TkDegtoRad(float);
extern void Ch_DrawMainSituation(int);
extern void ChN_ReadSystemMGRP(int, int);
extern void *Ch_GetRootGlobalMatrix(struct Chr *, void *);
extern void Ch_OptposGet(struct Chr *, int, void *);
extern void Ch_DrawSetSituation(void *, int);
extern void Ch_TextureLoadImage(struct Chr *, int);
extern void Sg_PLightDispose(void);
extern void Ch_PLightSetEnable(void *, int);
extern int Ch_EnClip(void *, int);
extern float Ch_GetFixHeight(void *);
extern void Sg_Blur(int);
struct SgDBuffDc;
extern struct SgDBuffDc *Sg_GetDBuffDC(int *);
extern void Sg_SetPause(signed char);
extern signed char Sg_GetPause(void);
extern void yiRenderEnable(int);
extern void yiRenderDisable(int);
extern int yiRectToOMD(void *, int, void *, int, void *, void *, void *, int);
extern void rcefMainFini(void *);
extern void rcefMainKickPar(void *, void *, int, int);
extern void rcefGetChrElemPos(int, int, void *, void *);
extern void rcefGetChrPosOpt(int, int, void *);
extern void MsCameraSetScrDpt(int, float);
extern int MsGetChrBtlPos(int, float *);
extern int MsGetDamageInfo(int, int, int *, int *, int *);
extern int MsGetDamageStatus(int, int, void *, void *, void *, void *, void *, void *);
extern void MsDamageSetMotion(int, int, int);
extern int MsGetEff2Chr(int);
extern int MsEffectCheckMotion(int);
extern void MsEffectSetCameraBuf(int, int);
extern unsigned char *MsGetBattleList(int, int *);
extern unsigned char *MsGetTargetList(int, int *);
extern void KeThResHd_Init(void *, unsigned char, unsigned char);
extern int op_oef2_stream_cue(void *, int, int);
extern int op_oef2_sound_cue_check(int);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *, const float *, int);
extern int op_et_weapon_afterimage(void *, int, int, int, int, int, int);
extern void op_et_weapon_afterimage_fade(int);
extern int op_mdc_size_get(void *, int, int);
extern void op_zbuf_fill(int);
extern void op_packet_add_ot_after_ppp(void *, int, int, int);
extern void op_wot_triger(int);
extern void func_002B37A0(void);
extern void op_oef2_set(void *, void *);
extern void op_spline_xyz_table(float *, float *, int);


extern void ChN_ReadSystemMGRPstart(int, int);
extern void Ch_BindToElem(void *, void *, int);
extern int Ch_DataRead(int);
extern void Ch_ClutDispose(void *);
extern void yiSetDrawMask(unsigned int);
extern unsigned int yiGetDrawMask(void);
extern void rcefSetTargets(int a, int b, int c, int d);
extern float rcefTargetGetDist(int);
extern float rcefTargetGetOriginAngle(void);
extern float rcefTargetGetHeight(int);
extern void rcefSetMove(int chr_id, int mode, int target_id, int frames, int accel_ratio, int brake_ratio,
                        float initial_speed, float target_offset, float f14, float height_scale, float vertical_accel);
extern void rcefGetChrPosOptY0(int, int, float *);
extern float MsCameraGetScrDpt(void);
extern int MsGetDamageLimit(int, int);
extern void MsEffectPlayEndMotion(int);
extern signed char MsEffectGetTargetFlag(unsigned char);
extern void MsEffectCameraEnd(int);
extern void MsEffectSetCameraBufFloat(int, float);
extern void pppFpIDon(unsigned int);
extern void op_et_notice3_origin_off(void);
extern void op_oef2_tex_clut_ovl_trans(int);
extern void op_oef2_tex_clut_ovl_clear(int);
extern int DIntr(void);
extern int EIntr(void);

/* Resident functions that overlays call and no other shared header declares */
struct Vec4;
extern struct Chr *Ch_Allocate(int);
extern void Ch_ElemGetPos(struct Chr *, int, struct Vec4 *, struct Vec4 *);
extern int Ch_SetCalcNorm(struct Chr *, int);
extern void Ch_SetFieldMode(struct Chr *, int);
extern void Ch_SetGravMode(struct Chr *, int);
extern int Ch_SetHideEffect(struct Chr *, int);
extern void Ch_SetMotionType(struct Chr *, int);
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void Ch_TextureLoadClut(struct Chr *, int);
extern int Ch_TextureSetClutBase(struct Chr *, int, int);
extern int Ch_TextureSetImageBase(struct Chr *, int, int);
extern void FlushCache(int);
extern void MsEffectEndMotion(int, int);
extern int MsGetColorStatus(int);
extern void Sg_PLightAllocate(int);
extern int printf(const char *, ...); /* printf */
extern void op_mul_m(void *, const void *, const void *);
extern void op_spline_draw_path3(float *, float *, int, void *, unsigned char *);
extern void pppGetRotMatrixY(void *, unsigned int);
extern int rcefGetChrElemNo(int, int);
extern void rcefSetVibrate(int, int);
extern void sceVu0RotMatrix(void *, void *, float *);
extern void yiSetBackColor(const int *);
extern void yiSetColorOffset(int *);
extern void yiSetColorScale(void *);
#endif /* OVL_RESIDENT_H */
