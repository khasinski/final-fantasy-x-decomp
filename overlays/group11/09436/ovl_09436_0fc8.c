#include "common.h"
#include "externs.h"

extern u32 D_01B09288;
extern u32 D_01B0934C;

int particle_mgr_update(void *a0, void *a1);
extern void MsEffectTerminate(int);
int effect_target_get_chr_id(int a0);
int MsGetDamageLimit(u32 a0, int a1);
void effect_caster_face_target(int a0, int a1, int a2);

void energy_rain_particle_task(void)
{
    u8 *s0 = D_01B09358;

    if (particle_mgr_update(D_01B09290, D_01B092D4) == 1) {
        if (*(int *)(s0 + 0x54C8) == 1) {
            MsEffectTerminate(D_01B09288);
        }
    }
}

void energy_rain_init_state(void)
{
    u8 *s1 = D_01B09358;

    *(int *)(s1 + 0x54C0) = MsGetDamageLimit(D_01B09288, effect_target_get_chr_id(0));
    effect_caster_face_target(*(int *)(s1 + 0x54A4), 10, 4);
    *(int *)(s1 + 0x54C8) = 0;
    *(int *)(s1 + 0x54BC) = -1;
    D_01B0934C = 1;
}
