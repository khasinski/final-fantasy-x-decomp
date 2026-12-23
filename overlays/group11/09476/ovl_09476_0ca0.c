#include "common.h"

#include "../../types/Ovl09476Work.h"
#include "externs.h"

extern int D_01B08798;
extern Ovl09476Work *D_01B08868;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void wakizashi_particle_task(void)
{
    Ovl09476Work *s0 = D_01B08868;

    if (particle_mgr_update(D_01B087A0, D_01B087E4) == 1 && s0->w3388 == 1) {
        MsEffectTerminate(D_01B08798);
    }
}
