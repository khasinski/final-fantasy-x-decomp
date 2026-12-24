#include "common.h"

#include "ovl_resident.h"
#include "../../types/VecNode5008.h"
#include "../../types/MtxNode5008.h"
#include "../../types/DrawNode5008.h"

typedef struct {
    u8 pad0[0x460];
    float f460[10][4];          /* 0x460 */
    u8 pad500[0x978];
    float fE78;                 /* 0xE78 */
    u8 padE7C[0x24];
    VecNode5008 fEA0[10];       /* 0xEA0 (stride 0x30) */
    MtxNode5008 f1080[10];      /* 0x1080 (stride 0x150) */
    DrawNode5008 f1DA0[10];     /* 0x1DA0 (stride 0x100) */
    VecNode5008 f27A0[10];      /* 0x27A0 (stride 0x30) */
    u8 pad2980[0x1BC];
    s32 f2C8C;                  /* 0x2C8C */
    s32 f2C90;                  /* 0x2C90 */
    s32 f2C94;                  /* 0x2C94 */
    float f2C98;                /* 0x2C98 */
    float f2C9C;                /* 0x2C9C */
} Obj5008_09647;
typedef Obj5008_09647 Obj5008;

typedef struct {
    void *task;
    Obj5008 *obj;
} TaskCtx5008;

extern s32 g_update_paused;
extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_target_center[];
extern s32 g_target_model_kind;
extern u8 g_hit_ses[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);

#define BASE30(s, i)  ((Obj5008 *)((i) * sizeof(VecNode5008) + (u8 *)(s)))
#define BASE150(s, i) ((Obj5008 *)((i) * sizeof(MtxNode5008) + (u8 *)(s)))
/* DEBT(ORDER): pointer addition flips addu v0,v0,s6 to addu v0,s6,v0 at 0x22c/0x310. */
#define BASE100(s, i) ((Obj5008 *)((uptr)((i) << 8) + (uptr)(s)))

typedef union {
    u8 b[4];
    void *p;
} AliasP5008;

#define SHARED_FN energy_ray_beam_damage_task
#include "shared/ovl_09194_01b05008_09194.inc.c"
#undef SHARED_FN
