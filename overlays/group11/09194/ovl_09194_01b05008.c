#include "common.h"

#include "ovl_resident.h"
#include "energy_ray.h"

typedef EnergyRayBeam Obj5008;

#include "../../types/TaskCtx5008.h"

extern s32 g_sym_0040;
extern void *g_sym_0668;
extern int g_sym_0680;
extern u8 g_sym_0800[];
extern u8 g_sym_0830[];
extern u8 g_sym_0a78[];
extern u8 g_sym_0ab8[];
extern u8 g_sym_0cb0[];
extern s32 g_sym_11e0;
extern u8 g_sym_14c8[];
extern u8 g_sym_7b58[];
extern void *g_sym_7b84;

extern void fn_01b12740(void *);
extern void fn_01b14e70(void *);

#define BASE30(s, i)  ((Obj5008 *)((i) * sizeof(VecNode5008) + (u8 *)(s)))
#define BASE150(s, i) ((Obj5008 *)((i) * sizeof(EgoStdMat) + (u8 *)(s)))
/* DEBT(ORDER): pointer addition flips addu v0,v0,s6 to addu v0,s6,v0 at 0x22c/0x310. */
#define BASE100(s, i) ((Obj5008 *)((uptr)((i) << 8) + (uptr)(s)))

#include "../../types/AliasP5008.h"

/* Field names used by the damage task shared with 09647. */
#define f460 emitter.samples
#define fE78 strip.effect.gapOpacity
#define SHARED_FN energy_ray_beam_damage_task
#include "shared/ovl_09194_01b05008_09194.inc.c"
#undef SHARED_FN
#undef fE78
#undef f460
