#include "paired_scene.h"

extern u8 g_sym_d9d8[];
extern u32 g_sym_da1c;
extern Scene9654 *g_state_db20;
extern int g_sym_d9d0;

extern u32 particle_mgr_update(void *, u32);
extern void MsEffectTerminate(int);
void zanmato_particle_task(void)
{
    Scene9654 *st = g_state_db20;
    u32 r = particle_mgr_update(g_sym_d9d8, g_sym_da1c);

    if (r == 1 && st->finished == r) {
        MsEffectTerminate(g_sym_d9d0);
    }
}
