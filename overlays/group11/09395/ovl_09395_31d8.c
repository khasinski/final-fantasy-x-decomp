#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x14];
    int first;
    void **second;
    char *third;
} ParticleData_09395;

typedef struct {
    u8 pad00[0x20];
    int first;
    void **second;
    char *third;
} ParticleEnvironment_09395;

extern u8 D_01BCB380[], D_01B079B0[], D_01B00040[], D_01B00790[];
extern u8 *D_01B009A0, *D_01B009A4, *D_01B009A8, *D_01B009AC, *D_01B009B0, *D_01B009B8;
extern int D_01B009BC;
extern void *D_01B009C0, *D_01B009CC, *D_01B009C8, *D_01B009C4, *D_01B00ED0;
extern ParticleData_09395 *D_01B009D0;
extern ParticleEnvironment_09395 D_01B009D8;
extern u8 *D_01B00F54;
extern int D_01B00F58, D_01B00F60[3], D_01B00F6C, D_01B011EC, D_01B011F8;
extern float D_01B00F70[4];
extern int op_oef2_sound_cue_multi(void *, u16, u16, int);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern int Ch_DataRead(int);
extern void ChN_ReadSystemMGRPstart(int, int);
extern u8 *MsGetTargetSortList(int, int *, int);
extern void func_01B04608(void *, void *, int);

static __inline__ void load_se(void **slot, void *res, int i)
{
    *slot = op_oef2_a_get(res, 6, i);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena,
                                     int *id_slot, u8 **third, u8 **fourth, u8 **fifth, u8 **last)
{
    *work = arena;
    *id_slot = id;
    *middle = arena + 0x80000;
    *third = arena + 0x100000;
    *fourth = arena + 0x180000;
    *fifth = arena + 0x200000;
    *last = arena + 0x280000;
    *(void *volatile *)&D_01B009C0 = D_01B079B0;
}

static __inline__ void apply_resources(int first, void **slot, void **second, void *arena, char *third)
{
    D_01B009D8.first = first;
    D_01B009D8.second = second;
    D_01B009D8.third = third;
    *slot = arena;
}

int func_01B031D8(int effect)
{
    int i;
    u32 hit;

    init_resources(&D_01B009A0, effect, &D_01B009A4, D_01BCB380,
                   &D_01B009BC, &D_01B009A8, &D_01B009B0, &D_01B009B8, &D_01B009AC);
    op_oef2_set2((char *)D_01B079B0);
    op_oef2_tex_clut_cue_multi(D_01B009C0, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B009C0, 0, 1000, 0x2000);
    load_se(&D_01B009CC, D_01B009C0, 0);
    load_se(&D_01B009C8, D_01B009C0, 1);
    load_se(&D_01B009C4, D_01B009C0, 2);
    D_01B009D0 = op_oef2_a_get(D_01B009C0, 8, 0);
    _pppInitData(D_01B009D0, D_01B00040);
    pppInitEnv(&D_01B009D8, D_01B009D0, D_01B009A0, 0x80000);
    apply_resources(D_01B009D0->first, &D_01B00ED0, D_01B009D0->second,
                    D_01B009B8, D_01B009D0->third);
    Ch_DataRead(0x3015);
    ChN_ReadSystemMGRPstart(0x3015, 1);
    D_01B00F54 = MsGetTargetSortList(D_01B009BC, &D_01B00F58, 0);
    func_002EF0D0(D_01B00F60, 0, sizeof(D_01B00F60));
    for (i = 0; i < D_01B00F58; i++) {
        MsGetDamageStatus(D_01B009BC, D_01B00F54[i], &hit, 0, 0, 0, 0, 0);
        D_01B00F60[i] = hit & 1;
    }
    /* The original performs a separate pass over the target count here. */
    for (i = 0; i < D_01B00F58; i++) {
    }
    D_01B00F6C = 1;
    for (i = 0; i < D_01B00F58; i++) {
        if (D_01B00F60[i]) {
            D_01B00F6C = 0;
        }
    }
    D_01B011EC = 0;
    func_01B04608(&D_01B011F8, D_01B00790, 16);
    D_01B00F70[0] = 0.0f;
    D_01B00F70[1] = -30.0f;
    D_01B00F70[2] = -54.0f;
    D_01B00F70[3] = 0.0f;
    MsEffectSetCameraBufFloat(0, D_01B00F70[0]);
    MsEffectSetCameraBufFloat(1, D_01B00F70[1]);
    MsEffectSetCameraBufFloat(2, D_01B00F70[2]);
    return 1;
}
