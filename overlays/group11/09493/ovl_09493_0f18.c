#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x5730];
    int w5730;
} Ovl09493Work_0f18;

extern Ovl09493Work_0f18 *D_01B08E28;

extern void MsEffectTerminate(int);
extern void effect_target_set_org_mtx(int, void *);
extern int particle_mgr_update(void *, void *);

void energy_rain_uw_particle_task(void)
{
    Ovl09493Work_0f18 *s0 = D_01B08E28;

    if (particle_mgr_update(D_01B08D60, D_01B08DA4) == 1 && s0->w5730 == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(D_01B08D58);
    }
}
