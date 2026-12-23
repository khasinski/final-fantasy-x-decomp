#include "common.h"
#include "externs.h"


extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void diamond_dust_particle_task(void)
{
    u8 *st = D_01B0BD58;

    if (particle_mgr_update(D_01B0BC30, D_01B0BC74) == 1 && *(int *)(st + 0x62B0) == 1) {
        MsEffectTerminate(D_01B0BC28);
    }
}
