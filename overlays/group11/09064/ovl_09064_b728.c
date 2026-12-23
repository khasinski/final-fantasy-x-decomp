#include "common.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x14];
    int w14;
    void **w18;
    char *w1C;
} ParticleData_09064_b728;

typedef struct {
    u8 pad00[0x20];
    int w20;
    void **w24;
    char *w28;
} ParticleEnvironment_09064_b728;

extern u8 D_01B72620[], D_01B10610[], D_01B00040[];
extern u8 *D_01B00450;
extern void *D_01B00454;
extern void *D_01B00458;
extern void *D_01B004EC;
extern int D_01B0045C, D_01B00468, D_01B0A7B0, D_01B0A7A8, D_01B0A7AC, D_01B00340;
extern void *D_01B004F0, *D_01B00470[], *D_01B00338[];
extern ParticleData_09064_b728 *D_01B004F4;
extern ParticleEnvironment_09064_b728 D_01B004F8;
extern u8 D_01B0A7C0[], D_01B0A8D0[], D_01B0A9E0[], D_01B0AAF0[];
extern u8 D_01B00358[], D_01B00370[], D_01B00388[], D_01B003D0[];
extern u8 *D_01B00464;

extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern void timed_effect_ring_init_quiet(void *, void *, int);
extern u8 *MsGetTargetLinkList(int, int *);
extern void *MsGetWeaponHandle(int, int);
extern int Sg_GetFocus(int);
extern int MsMenuBitStatus2(int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void get_targets(u8 **slot, int id, int *count)
{
    *slot = MsGetTargetLinkList(id, count);
}

static __inline__ void init_resources(u8 **work, int id, void **middle, u8 *arena, int *id_slot, void **end)
{
    *work = arena;
    *middle = arena + 0x80000;
    *end = arena + 0x100000;
    *(void *volatile *)&D_01B004EC = D_01B10610;
    *id_slot = id;
}

int func_01B0B728(int id)
{
    volatile int effect_flag; /* DEBT(FAKE): volatile keeps stack slot and load order */
    volatile int target_flag; /* DEBT(FAKE): volatile keeps stack slot and load order */
    int flags[4] __attribute__((aligned(16)));
    int i;

    init_resources(&D_01B00450, id, &D_01B00454, D_01B72620, &D_01B0045C, &D_01B00458);
    op_oef2_set2((char *)D_01B10610);
    op_oef2_sound_cue_multi(D_01B004EC, 0, 1000, 0x2000);
    load_se(&D_01B004F0, D_01B004EC, 0);
    D_01B004F4 = op_oef2_a_get(D_01B004EC, 8, 0);
    _pppInitData(D_01B004F4, D_01B00040);
    pppInitEnv(&D_01B004F8, D_01B004F4, D_01B00450, 0x80000);
    D_01B004F8.w20 = D_01B004F4->w14;
    D_01B004F8.w24 = D_01B004F4->w18;
    D_01B004F8.w28 = D_01B004F4->w1C;
    timed_effect_ring_init_quiet(D_01B0A7C0, D_01B00358, 1);
    timed_effect_ring_init_quiet(D_01B0A8D0, D_01B00370, 1);
    timed_effect_ring_init_quiet(D_01B0A9E0, D_01B00388, 3);
    timed_effect_ring_init_quiet(D_01B0AAF0, D_01B003D0, 1);
    D_01B0A7B0 = 0;
    get_targets(&D_01B00464, D_01B0045C, &D_01B00468);
    for (i = 0; i < D_01B00468; i++) {
        D_01B00470[i] = MsGetChrHandle(D_01B00464[i]);
    }
    D_01B00338[0] = MsGetWeaponHandle(*D_01B00464, 0);
    D_01B00338[1] = MsGetWeaponHandle(*D_01B00464, 1);
    D_01B0A7A8 = Sg_GetFocus(0);
    D_01B0A7AC = Sg_GetFocus(1);
    MsGetDamageStatus(D_01B0045C, *D_01B00464, 0, 0, flags, 0, 0, 0);
    effect_flag = flags[0] & 1;
    target_flag = MsMenuBitStatus2(*D_01B00464) & 1;
    if (effect_flag == 0 && target_flag == 0) {
        D_01B00340 = 0;
    } else {
        D_01B00340 = 1;
    }
    return 1;
}
