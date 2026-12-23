typedef struct { void * v; } ASlot;
#include "ffx/oef2.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 D_01B8BE20[], D_01B06B70[];
extern T6_PrOps D_01B00040[];
extern u8 *D_01B0084C;
extern u8 *D_01B00850;
extern u8 *D_01B00854;
extern u8 *D_01B00858;
extern void *D_01B00860;
extern int D_01B0085C;
extern void *D_01B00864, *D_01B00868;
extern HeapCfg *D_01B00874;
extern HeapMgr D_01B00878;
extern int D_01B00AB8, D_01B00A98;
extern void *D_01B00B30, *D_01B00A9C;
extern float D_01B00B70[4];
extern u8 D_01B00C48[], D_01B00660[];
extern int MsGetEff2Chr(int);
extern void timed_effect_ring_init_quiet(void *, void *, int);

extern void *D_01B0086C, *D_01B00870;
extern int D_01B00B34, D_01B00AB4;
extern float D_01B00B60, D_01B00B64, D_01B00C40;
extern float D_01B00AC0[4], D_01B00AE0[4], D_01B00B40[4], D_01B00B50[4], D_01B00C00[4], D_01B00C10[4], D_01B00C20[4], D_01B00C30[4];
extern u8 D_01B00AF0[], D_01B00D58[], D_01B00720[];
extern float Ch_GetThicknessBtl(void *);
extern int effect_chr_get_team_side(int);
extern void death_compute_target_front_pos(void *, void *);
extern void death_compute_caster_to_target_pos(void *, void *);
extern void death_build_reaper_mtx(void *, void *);
extern void death_compute_cardinal_offsets(void *);
static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena, int *id_slot, u8 **end, u8 **last)
{
    *work = arena;
    *middle = arena + 0x80000;
    *end = arena + 0x100000;
    *last = arena + 0x180000;
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    *(void *volatile *)&(D_01B00860) = D_01B06B70;
    *id_slot = id;
}

int death_effect_setup(int id)
{
    float transform[4][4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    volatile int source_type, target_type;
    struct { int count; int flags; } info __attribute__((aligned(16)));
    u8 *targets;
    init_resources(&D_01B0084C, id, &D_01B00850, D_01B8BE20, &D_01B0085C, &D_01B00854, &D_01B00858);
    op_oef2_set2((char *)D_01B06B70);
    op_oef2_tex_clut_cue_multi(D_01B00860, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B00860, 0, 1000, 0x2000);
    load_se(&D_01B00864, D_01B00860, 0);
    load_se(&D_01B00868, D_01B00860, 1);
    load_se(&D_01B0086C, D_01B00860, 2);
    load_se(&D_01B00870, D_01B00860, 3);
    D_01B00874 = op_oef2_a_get(D_01B00860, 8, 0);
    _pppInitData(D_01B00874, D_01B00040);
    pppInitEnv(&D_01B00878, D_01B00874, D_01B0084C, 0x80000);
    BindParticleResources(&D_01B00878, D_01B00874);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    Ch_DataRead(0x3015);
    D_01B00AB8 = MsGetEff2Chr(D_01B0085C);
    targets = MsGetTargetList(D_01B0085C, &info.count);
    D_01B00B34 = *targets;
    D_01B00B30 = MsGetChrHandle(D_01B00B34);
    Ch_GetRootGlobalMatrix(D_01B00B30, transform);
    sceVu0CopyVector(D_01B00B50, transform[2]);
    sceVu0Normalize(D_01B00B50, D_01B00B50);
    sceVu0ScaleVectorXYZ(D_01B00B50, D_01B00B50, -1.0f);
    sceVu0CopyVector(D_01B00B40, transform[3]);
    D_01B00B60 = Ch_GetThicknessBtl(D_01B00B30);
    D_01B00B64 = Ch_GetFixHeight(D_01B00B30);
    source_type = effect_chr_get_team_side(D_01B00AB8);
    target_type = effect_chr_get_team_side(D_01B00B34);
    if (source_type == 1 && target_type == 1) { death_compute_target_front_pos(D_01B00AC0, D_01B00B30); } else if (source_type == 0 && target_type == 0) { death_compute_target_front_pos(D_01B00AC0, D_01B00B30); } else { death_compute_caster_to_target_pos(D_01B00AC0, D_01B00B30); }
    *((float *)((u8 *)scale + 0)) = 0.0010000001f;
    D_01B00AE0[0] = 1.0f;
    D_01B00AE0[1] = 1.0f;
    *((float *)((u8 *)scale + 4)) = 0.0010000001f;
    D_01B00AE0[2] = 1.0f;
    scale[2] = 0.0010000001f;
    D_01B00AE0[3] = 1.0f;
    scale[3] = 1.0f;
    Ch_OptposGet((void *)(((ASlot *)&D_01B00B30)->v), 0x10, D_01B00B70);
    death_build_reaper_mtx(D_01B00AF0, scale);
    death_compute_cardinal_offsets(D_01B00AF0);
    MsEffectSetCameraBufFloat(0, D_01B00AC0[0]);
    MsEffectSetCameraBufFloat(1, D_01B00AC0[1]);
    MsEffectSetCameraBufFloat(2, D_01B00AC0[2]);
    MsEffectSetCameraBufFloat(3, D_01B00B70[0]);
    MsEffectSetCameraBufFloat(4, D_01B00B70[1]);
    MsEffectSetCameraBufFloat(5, D_01B00B70[2]);
    MsEffectSetCameraBufFloat(6, D_01B00C00[0]);
    MsEffectSetCameraBufFloat(7, D_01B00C00[2]);
    MsEffectSetCameraBufFloat(8, D_01B00C10[0]);
    MsEffectSetCameraBufFloat(9, D_01B00C10[2]);
    MsEffectSetCameraBufFloat(10, D_01B00C30[0]);
    MsEffectSetCameraBufFloat(11, D_01B00C30[2]);
    MsEffectSetCameraBufFloat(12, D_01B00C20[0]);
    MsEffectSetCameraBufFloat(13, D_01B00C20[2]);
    MsEffectSetCameraBufFloat(14, D_01B00C40);
    MsGetDamageStatus(D_01B0085C, D_01B00B34, &info.flags, 0, 0, 0, 0, 0);
    D_01B00AB4 = info.flags & 1;
    if (D_01B00AB4 != 0) {
        timed_effect_ring_init_quiet(D_01B00C48, D_01B00660, 8);
    } else {
        timed_effect_ring_init_quiet(D_01B00D58, D_01B00720, 6);
    }
    return 1;
}
