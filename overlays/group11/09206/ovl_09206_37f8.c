#include "three_pass_mesh_state.h"

extern int D_01B0C6F8;
extern P8PppMgr D_01B0C700;
extern int D_01B0C744;
extern MeshEffect09206 *D_01B0C888;
extern int particle_mgr_update(void *, int);
extern void MsEffectTerminate(int);
void shiva_summon_particle_task(P8Task *task)
{
    MeshEffect09206 *w = D_01B0C888;
    if (particle_mgr_update(&D_01B0C700, D_01B0C744) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B0C6F8);
    }
}
