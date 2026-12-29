#ifndef P7_OVERLAY_H
#define P7_OVERLAY_H

#include "ffx/oef2.h"

/* P7: F3 family (docs/overlay-families.tsv), the battle-effect "target" helper library that is
 * linked next to ovl_09053_pool into ~215 containers. Names are file09053 addresses.
 * Overlay-internal addresses are relocated per container (overlays/units/p7.py). */

#include "common.h"
#include "ffx/chr_shade.h"
#include "shared/battle/effect_types.h"

/* Target set of the running effect (file09053: g_targets, .bss). */
typedef struct P7Targets {
    int chr;            /* 0x000 effect owner (MsGetEff2Chr) */
    int count;          /* 0x004 number of targets */
    u8 *list;           /* 0x008 target chr ids (MsGetTargetList result or ids[]) */
    int mode;           /* 0x00C 0: battle chr ids, 1: ids[] / handles[] set by effect_targets_init_field */
    struct Chr *handle; /* 0x010 owner handle */
    u8 ids[48];         /* 0x014 */
    sptr handles[48];   /* 0x044 indexed by chr id: handles, Chr * (the loop over `count` loads it again after each store) */
    P8Dmg dmg[8];       /* 0x104 indexed by target list position */
    int total;          /* 0x1E4 sum of damage amounts */
    int arg;            /* 0x1E8 */
} P7Targets;

extern P7Targets g_targets;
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
void effect_target_get_bone_mtx(int idx, int a1, void *a2);
void effect_targets_get_center_pos(float *out);
int effect_target_is_party(int idx);
void effect_target_set_motion_speed(int idx, int speed);
void effect_target_set_hide_effect(int idx, int a1);
void effect_set_opponents_visible(int visible);
void effect_set_party_visible(int visible);
float effect_target_get_data_scale(int idx);
struct Chr *effect_chr_get_handle(int chr);
void effect_targets_fill_damage_info(int arg, P7Targets *t, u8 *list);

/* resident */
int MsGetEff2Chr(int arg);
u8 *MsGetTargetList(int arg, int *count);
u8 *MsGetTargetSortList(int arg, int *count, int a2);
void *MsGetWeaponHandle(int id, int n);
float Ch_GetRot(void *h);
void Ch_SetRot(void *h, float dir);
void Ch_GetPos(void *h, float *x, float *y, float *z);
void Ch_OptposGet(void *h, int a1, float *out);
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
signed char Ch_ModelSetHide(void *h, int a1, int a2);
int MsSetChrShadow(int chr, int a1);
void Ch_DrawEnEffect(void *h, int a1);
int op_et_draw_flags_save(void *h);
int op_et_draw_flags_restore(void *h);
int Ch_SetCalcNorm(void *h, int a1);
void MsChrSEfoot(int chr, int a1);
void MsSetBtlChrWeight(int chr, int a1);
int MsSetChrMoveFlag(int chr, int a1);
void op_et_bindeff(void *h);
void op_et_bindeff_off_signal(void *h);
int op_et_bindeff_draw_on(void *h);
int op_et_bindeff_draw_off(void *h);
int Ch_EffectGetEffectLevel(void *h);
void Ch_EffectSetEffectLevel(void *h, int a1);
int MsGetChrMotionLevel(int chr);
int MsSetChrMotionLevel(int chr, int a1);
s32 Ch_SetHideEffect(void *a, s32 b);
int MsSetChrVisibleAppear(int chr, int a1);
int MsSetChrTransparent(int chr, float f, int a1);
int MsGetChrPos(int chr, float *pos);
void Ch_SetOrgMatrix(struct Chr *chr, void *v);
int MsSetChrDirTarget(int chr, int a1, int a2, int target, int a4, int a5);
int MsSetChrGravity(int chr, int a1);
int MsSetDamage(int chr, int a1, int a2);
void MsDamageSetMotion(int chr, int a1, int a2);
void MsGetMapCenter(float *out);

void Ch_ClothReset2(void *h);
int Ch_DataRead(int a0);
void ChN_ReadSystemMGRPstart(int a0, int a1);
int Ch_DataReadSync(int a0);
int ChN_ReadSystemMGRPsync(int a0, int a1);
struct Chr *Ch_Allocate(s32 id);
void ChN_ReadSystemMGRP(int a0, int a1);
void ChN_DisposeSystemMGRP(int a0, int a1);
int ChN_DataDispose(int a0, int a1);
struct Oef2Hdr;
int op_oef2_tex_clut_cue_multi(struct Oef2Hdr *p, u16 start, u16 end, int mask);
int op_oef2_tex_clut_cue_check(int a0);
void op_oef2_tex_clut_cue_trans(int a0);
void MsBattleSpecialCameraPause(int a0);
void MsCopyScreenMatrix(void *a0);
void MsCopyCameraMatrix(void *a0);
void sceVu0UnitMatrix(float *m);
void Ch_SetOrgMatrixScale(void *h, float f);
void MsEffectEndMotion(int id, int a);
void Sg_Blur(int a0);
void MsScreenOffset(float a, float b);
void yiGetColorScale(void *p);
void yiGetColorOffsetInt(void *p);
void yiGetBackColor(void *p);
void yiSetColorScale(void *p);
void yiSetColorOffset(void *p);
void yiSetBackColor(void *p);
void yiRenderEnable(int a0);
void yiRenderDisable(int a0);
void TkSetVibrateStream(int a0, int a1, void *a2);
struct Chr *AtelGetCharHandleFromBindPC(int chr);

#endif /* P7_OVERLAY_H */
