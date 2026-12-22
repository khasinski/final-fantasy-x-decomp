#include "three_pass_mesh_state.h"

extern int D_01B0C6F8;
extern P8PppMgr D_01B0C700;
extern int D_01B0C744;
extern MeshEffect09206 *D_01B0C888;
extern int func_01B07F60(void *, int);
extern void MsEffectTerminate(int);
void func_01B037F8(P8Task *task)
{
    MeshEffect09206 *w = D_01B0C888;
    if (func_01B07F60(&D_01B0C700, D_01B0C744) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B0C6F8);
    }
}
