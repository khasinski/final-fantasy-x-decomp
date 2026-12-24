#ifndef FFX_P5_OVERLAY_H
#define FFX_P5_OVERLAY_H

/* Package p5: TU rank 1 (family F2) of docs/overlay-tus.tsv, the battle-effect character
 * command library shared by 113 containers (reference file09047, .text 0x01B04A98..0x01B07238).
 * This code is compiled with -O0 (s8 frame pointer, unfilled delay slots, every local on the
 * stack); the first parameter of every function is declared `register` (kept in s0). */

#include "effect_character.h"
#include "ffx/chr_shade.h"

extern float eff_sin_t[];
extern EgoClass g_ego_chr_class; /* overlay .data (relocated per container) */

/* resident: chr */
int Ch_SetSequence(Chr *chr, int v);
void Ch_ElemGetMatrix(Chr *chr, int i, void *dst);
void *Ch_GetRootGlobalMatrix(Chr *chr, void *src);
void Ch_ElemGetPos(Chr *chr, int bone, P5Vec *in, P5Vec *out);
void Ch_CalcElement(Chr *chr);
struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
void Ch_OptposGetBottom(Chr *chr, void *dst);
void Ch_DrawEnEffect(Chr *chr, s32 v);
void Ch_DrawSetSituation(Chr *chr, u8 v); /* DEBT(TYPE): resident decl has s8; these callers pass the byte unextended */
float Ch_GetJimen(Chr *chr);
void Ch_GetPos(Chr *chr, float *x, float *y, float *z);
float Ch_GetRot(Chr *chr);
void Ch_SetRot(Chr *chr, float v);
void Ch_ResetMotion(Chr *chr);
s32 Ch_EnClip(Chr *chr, s32 v);
s32 Ch_SetHideEffect(Chr *a, s32 b);
void Ch_SetScale(Chr *chr, s32 mask, float x, float y, float z);
float Ch_GetScaleX(Chr *chr);
float Ch_GetScaleY(Chr *chr);
float Ch_GetScaleZ(Chr *chr);
void Ch_GetScale(Chr *chr, float *x, float *y, float *z);
struct Chr;
void Ch_SetOrgMatrix(struct Chr *chr, void *v);

float Ch_GetDataScale(Chr *chr);
s8 Ch_GetWaitMotion(Chr *chr);
void Ch_ClothReset2(Chr *chr);
Chr *AtelGetCharHandleFromBindPC(int a);

/* resident: battle (Ms*) */
Chr *MsGetChrHandle(int id);
Chr *MsGetWeaponHandle(int id, int n);
int MsGetChrFly(int id);
float MsGetChrGround(int id);
int MsSetChrVisible(int id, int b);
int MsSetChrTransparent(int id, float f, int b);
float MsGetChrWidth(int id);
int MsGetChrPos(int id, P5Vec *pos);
int MsGetChrTopPos(int id, P5Vec *pos);
int MsGetChrCenterPos(int id, P5Vec *pos);
int MsGetChrScale(int id, float *out);
int MsSetChrPos(int id, P5Vec *pos);
int MsSetChrGravity(int id, int on);
int MsGetChrDir(int id, float *out);
int MsSetChrRot(int id, float v);
int MsGetChrBtlPos(int id, P5Vec *v);
float MsGetChrBtlPosHeight(int id);
int MsEffectSetMotion(int id, int motion);
int MsEffectCheckMotion(int v);
void MsEffectEndMotion(int id, int value);
int op_et_draw_flags_save(Chr *key);
int op_et_draw_flags_restore(Chr *key);

/* resident: vector math */
void sceVu0DivVector(P5Vec *dst, P5Vec *src, float f);
void sceVu0AddVector(P5Vec *dst, P5Vec *a, P5Vec *b);
void sceVu0SubVector(P5Vec *dst, P5Vec *a, P5Vec *b);
void sceVu0ScaleVector(P5Vec *dst, P5Vec *v, float s);
void sceVu0CopyVector(P5Vec *dst, P5Vec *src);

#endif
