#include "scene.h"

extern s32 D_01B0DC24;
extern int D_01B0DBD8;
extern s32 D_01B0100C;

extern s32 effect_target_get_chr_id(s32 a0);
extern void effect_caster_weapon_show(void);
extern void MsEffectTerminate(int);
extern u8 *MsGetTargetListWakka(int a0, s32 *a1, s32 a2, s32 *a3);

void reels_overdrive_particles_task(void)
{
    Scene9688 *w = D_01B0DCA8;

    if (particle_mgr_update(&D_01B0DBE0, D_01B0DC24) == 1 && w->done == 1) {
        effect_caster_weapon_show();
        MsEffectTerminate(D_01B0DBD8);
    }
}

void reels_overdrive_build_target_slots(void)
{
    s32 sp00;
    s32 sp04;
    Scene9688 *w = D_01B0DCA8;
    s32 max_idx = D_01B0100C;
    SceneSlot *slot = w->slots;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *buf = MsGetTargetListWakka(D_01B0DBD8, &sp00, i, &sp04);
        if (sp04 != 0) {
            s32 j;
            slot->scriptIndex = sp04;
            slot->count = sp00;
            for (j = 0; j < sp00; j++) {
                s32 k;
                for (k = 0; k < max_idx; k++) {
                    if (buf[j] == effect_target_get_chr_id(k)) {
                        slot->targets[j] = k;
                        break;
                    }
                }
            }
            count++;
            slot++;
        }
    }

    w->num_slots = count;
}
