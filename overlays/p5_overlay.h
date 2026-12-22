#ifndef FFX_P5_OVERLAY_H
#define FFX_P5_OVERLAY_H

/* Package p5: TU rank 1 (family F2) of docs/overlay-tus.tsv, the battle-effect character
 * command library shared by 113 containers (reference file09047, .text 0x01B04A98..0x01B07238).
 * This code is compiled with -O0 (s8 frame pointer, unfilled delay slots, every local on the
 * stack); the first parameter of every function is declared `register` (kept in s0). */

#include "effect_character.h"
#include "ffx/chr_shade.h"

extern float eff_sin_t[];
extern EgoClass D_01B02650; /* overlay .data (relocated per container) */

/* resident: chr */
int Ch_SetSequence(Chr *chr, int v);
void func_001072F8(Chr *chr, int i, void *dst);
void *Ch_GetRootGlobalMatrix(Chr *chr, void *src);
void func_00107428(Chr *chr, int bone, P5Vec *in, P5Vec *out);
void Ch_CalcElement(Chr *chr);
struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
void func_00108A28(Chr *chr, void *dst);
void Ch_DrawEnEffect(Chr *chr, s32 v);
void Ch_DrawSetSituation(Chr *chr, u8 v); /* DEBT(TYPE): resident decl has s8; these callers pass the byte unextended */
float Ch_GetJimen(Chr *chr);
void Ch_GetPos(Chr *chr, float *x, float *y, float *z);
float func_00110288(Chr *chr);
void func_00110300(Chr *chr, float v);
void Ch_ResetMotion(Chr *chr);
s32 Ch_EnClip(Chr *chr, s32 v);
s32 func_00110718(Chr *a, s32 b);
void Ch_SetScale(Chr *chr, s32 mask, float x, float y, float z);
float Ch_GetScaleX(Chr *chr);
float Ch_GetScaleY(Chr *chr);
float Ch_GetScaleZ(Chr *chr);
void func_001107D8(Chr *chr, float *x, float *y, float *z);
struct Chr;
void Ch_SetOrgMatrix(struct Chr *chr, void *v);

float func_00110AF0(Chr *chr);
s8 Ch_GetWaitMotion(Chr *chr);
void Ch_ClothReset2(Chr *chr);
Chr *func_0013B0F8(int a);

/* resident: battle (Ms*) */
Chr *MsGetChrHandle(int id);
Chr *MsGetWeaponHandle(int id, int n);
int MsGetChrFly(int id);
float MsGetChrGround(int id);
int MsSetChrVisible(int id, int b);
int MsSetChrTransparent(int id, float f, int b);
float MsGetChrWidth(int id);
int func_001B6790(int id, P5Vec *pos);
int MsGetChrTopPos(int id, P5Vec *pos);
int MsGetChrCenterPos(int id, P5Vec *pos);
int MsGetChrScale(int id, float *out);
int MsSetChrPos(int id, P5Vec *pos);
int MsSetChrGravity(int id, int on);
int func_001B6E48(int id, float *out);
int func_001B6EF8(int id, float v);
int MsGetChrBtlPos(int id, P5Vec *v);
float MsGetChrBtlPosHeight(int id);
int func_001CE050(int id, int motion);
int MsEffectCheckMotion(int v);
void MsEffectEndMotion(int id, int value);
int func_002985C0(Chr *key);
int func_002985E0(Chr *key);

/* resident: vector math */
void func_002DCFB8(P5Vec *dst, P5Vec *src, float f);
void func_002DD020(P5Vec *dst, P5Vec *a, P5Vec *b);
void func_002DD038(P5Vec *dst, P5Vec *a, P5Vec *b);
void func_002DD068(P5Vec *dst, P5Vec *v, float s);
void func_002DD0B0(P5Vec *dst, P5Vec *src);

#endif
