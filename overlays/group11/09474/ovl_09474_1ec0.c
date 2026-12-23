#include "common.h"

#include "../../types/Ovl09474Work.h"

extern int D_01B0A2F0;
extern u8 D_01B0A2F8[];
extern void *D_01B0A33C;
extern Ovl09474Work *D_01B0A480;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void yojimbo_summon_particle_task(void)
{
    Ovl09474Work *s0 = D_01B0A480;

    if (particle_mgr_update(D_01B0A2F8, D_01B0A33C) == 1 && s0->wEDC == 1) {
        MsEffectTerminate(D_01B0A2F0);
    }
}
