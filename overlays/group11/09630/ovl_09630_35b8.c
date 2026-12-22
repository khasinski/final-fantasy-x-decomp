#include "ffx/model_work.h"
#include "three_pass_mesh_state.h"

#include "ovl_resident.h"
extern int D_01B0BF40;
extern P8PppMgr D_01B0BF48;
extern int D_01B0BF8C;
extern MeshEffect09630 *D_01B0C0B0;
extern void *D_01B0C0B8;
extern void *D_01B0C0BC;

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern int particle_mgr_update(void *, int);

void func_01B035B8(void)
{
    MeshEffect09630 *w = D_01B0C0B0;
    if (particle_mgr_update(&D_01B0BF48, D_01B0BF8C) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B0BF40);
    }
}

void func_01B03628(void)
{
    struct Chr *h = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0C0B8, h, 1, 0);
}

void func_01B03688(void)
{
    struct Chr *h = effect_target_get_handle(1);
    Ch_TextureSetImageBase(h, -1, 0x3C00);
    Ch_TextureSetClutBase(h, -1, 0x2EE0);
    op_mdc_all_make_delhide(D_01B0C0BC, h, 1, 0);
}
