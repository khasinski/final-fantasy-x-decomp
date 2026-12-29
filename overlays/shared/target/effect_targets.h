#ifndef P7_OVERLAY_H
#define P7_OVERLAY_H

#include "ffx/oef2.h"

/* Battle-effect target helpers linked alongside the task pool.
 * The manifest supplies local addresses for each container. */

#include "common.h"
#include "ffx/chr_shade.h"
#include "shared/battle/effect_types.h"
#include "shared/target/target_set.h"

extern int g_single_target_focus_scenes[];    /* -1 terminated */
extern int g_flying_model_ids[];    /* -1 terminated */
extern int g_keep_opponents_visible_scenes[];    /* -1 terminated */

/* library functions (file09053 addresses) */
int effect_target_get_chr_id(int idx);
void *effect_target_get_handle(int idx);
float effect_target_get_rot(int idx);
void effect_target_set_rot(int idx, float dir);
void effect_target_get_pos(int idx, float *out, int kind);
float effect_target_get_height(int idx);
int effect_target_get_model_id(int idx);
void effect_target_get_bone_mtx(int idx, int bone, void *out);
void effect_targets_get_center_pos(float *out);
int effect_target_is_party(int idx);
void effect_target_set_motion_speed(int idx, int speed);
void effect_target_set_hide_effect(int idx, int on);
void effect_set_opponents_visible(int visible);
void effect_set_party_visible(int visible);
float effect_target_get_data_scale(int idx);
struct Chr *effect_chr_get_handle(int chr);
void effect_targets_fill_damage_info(int arg, P7Targets *t, u8 *list);

/* resident */
int MsGetEff2Chr(int effect_key);
u8 *MsGetTargetList(int chr_id, int *count);
u8 *MsGetTargetSortList(int chr_id, int *count, int mode);
void *MsGetWeaponHandle(int id, int n);
float Ch_GetRot(void *h);
void Ch_SetRot(void *h, float dir);
void Ch_GetPos(void *h, float *x, float *y, float *z);
void Ch_OptposGet(void *h, int opt_index, float *out);
float Ch_GetJimen(void *h);
int MsSetChrPos(int chr, float *pos);
signed char Ch_GetGravMode(void *h);
void Ch_SetPos(void *h, float x, float z);
void Ch_SetPos3(void *h, float x, float y, float z);
int MsGetChrBtlPos(int chr, float *pos);
float Ch_GetDataScale(void *h);
float Ch_GetScaleX(void *h);
float Ch_GetScaleY(void *h);
float Ch_GetScaleZ(void *h);
void Ch_SetScale(void *h, int flags, float x, float y, float z);
float Ch_GetFixHeight(void *h);
float MsGetChrWidth(int chr);
float Ch_GetThicknessBtl(void *h);
int MsGetChrModelID(int chr);
struct Chr;
struct Vec4;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
void Ch_ElemGetMatrix(struct Chr *chr, int i, void *dst);
void sceVu0ScaleVectorXYZ(float *dst, float *src, float s);
int MsGetBattleScene(void);
u8 *MsGetBattleList(int kind, int *count);
struct Chr *MsGetChrHandle(int chr);
int MsGetChrFly(int chr);
int MsCheckChrDisableMove(int chr);
int MsCheckChrDisableJump(int chr);
int MsGetRamChrMonster(int chr);
void MsEffectSetSpeed(int chr, int speed);
void Ch_SetMotionSpeed(void *h, int speed);
int MsGetChrMotionSpeedNormal(int chr);

int MsSetChrVisible(int chr, int visible);
signed char Ch_ModelSetHide(void *h, int model, int hide);
int MsSetChrShadow(int chr, int entry);
void Ch_DrawEnEffect(void *h, int on);
int op_et_draw_flags_save(void *h);
int op_et_draw_flags_restore(void *h);
int Ch_SetCalcNorm(void *h, int on);
void MsChrSEfoot(int chr, int on);
void MsSetBtlChrWeight(int chr, int dir);
int MsSetChrMoveFlag(int chr, int flag);
void op_et_bindeff(void *h);
void op_et_bindeff_off_signal(void *h);
int op_et_bindeff_draw_on(void *h);
int op_et_bindeff_draw_off(void *h);
int Ch_EffectGetEffectLevel(void *h);
void Ch_EffectSetEffectLevel(void *h, int level);
int MsGetChrMotionLevel(int chr);
int MsSetChrMotionLevel(int chr, int level);
s32 Ch_SetHideEffect(void *h, s32 on);
int MsSetChrVisibleAppear(int chr, int visible);
int MsSetChrTransparent(int chr, float opacity, int frames);
int MsGetChrPos(int chr, float *pos);
void Ch_SetOrgMatrix(struct Chr *chr, void *v);
int MsSetChrDirTarget(int chr, int mode, int keep_turn_side, int target, int ramp_frames, int hold_frames);
int MsSetChrGravity(int chr, int mode);
int MsSetDamage(int chr, int target_selector, int flags);
void MsDamageSetMotion(int chr, int kind, int motion_flags);
void MsGetMapCenter(float *out);

void Ch_ClothReset2(void *h);
int Ch_DataRead(int id);
void ChN_ReadSystemMGRPstart(int chr_id, int group);
int Ch_DataReadSync(int id);
int ChN_ReadSystemMGRPsync(int chr_id, int group);
struct Chr *Ch_Allocate(s32 id);
void ChN_ReadSystemMGRP(int chr_id, int group);
void ChN_DisposeSystemMGRP(int chr_id, int group);
int ChN_DataDispose(int id, int quiet);
struct Oef2Hdr;
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
int op_oef2_tex_clut_cue_check(int mask);
void op_oef2_tex_clut_cue_trans(int unused_mask);
void MsBattleSpecialCameraPause(int paused);
void MsCopyScreenMatrix(void *dst);
void MsCopyCameraMatrix(void *dst);
void sceVu0UnitMatrix(float *m);
void Ch_SetOrgMatrixScale(void *h, float f);
void MsEffectEndMotion(int id, int end_mode);
void Sg_Blur(int alpha);
void MsScreenOffset(float x, float y);
void yiGetColorScale(void *p);
void yiGetColorOffsetInt(void *p);
void yiGetBackColor(void *p);
void yiSetColorScale(void *p);
void yiSetColorOffset(void *p);
void yiSetBackColor(void *p);
void yiRenderEnable(int flags);
void yiRenderDisable(int flags);
void TkSetVibrateStream(int slot, int effect, void *bank);
struct Chr *AtelGetCharHandleFromBindPC(int chr);

#endif /* P7_OVERLAY_H */
