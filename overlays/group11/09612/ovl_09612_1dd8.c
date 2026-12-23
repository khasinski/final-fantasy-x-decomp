#include "particle_part_scene.h"
#include "externs.h"


extern void *D_01B0A404;
extern u8 D_01B0A408[];
extern u8 D_01B0A448[];
extern PartScene9612 *D_01B0A568;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void ifrit_summon_particles_task(void)
{
    PartScene9612 *s = D_01B0A568;
    int r0, r1, r2;

    r0 = particle_mgr_update(D_01B0A3C0, D_01B0A404);
    r1 = particle_mgr_update(D_01B0A408, 0);
    r2 = particle_mgr_update(D_01B0A448, 0);
    if (r0 == 1 && r1 == 1 && r2 == 1 && s->finished == 1) {
        MsEffectTerminate(D_01B0A3B8);
    }
}
