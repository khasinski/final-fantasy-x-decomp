#include "paired_scene.h"

extern u8 *D_01B101EC;
extern Scene9478 *D_01B102F0;
extern u8 D_01B101A8[];
extern int D_01B101A0;

extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void zanmato_particle_task(void)
{
    Scene9478 *st = D_01B102F0;

    if (particle_mgr_update(D_01B101A8, D_01B101EC) == 1 && st->finished == 1) {
        MsEffectTerminate(D_01B101A0);
    }
}
