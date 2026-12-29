#include "ffx/model_work.h"
#include "group11/09206_shiva_summon/three_pass_mesh_state.h"

#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern int g_ppp_packet_buf;
extern MeshEffect09630 *g_scene_work;
extern void *g_shiva_mdc;
extern void *g_prop_mdc;

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern int particle_mgr_update(void *, int);

void shiva_summon_particle_task(P8Task *task)
{
    MeshEffect09630 *work = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void shiva_summon_capture_shiva_mdc(void)
{
    struct Chr *chr = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_shiva_mdc, chr, 1, 0);
}

void shiva_summon_capture_prop_mdc(void)
{
    struct Chr *chr = effect_target_get_handle(1);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_prop_mdc, chr, 1, 0);
}
