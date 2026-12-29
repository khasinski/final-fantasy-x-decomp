#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_timeline[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_vram_backup_1;
extern void *g_vram_backup_2;
extern void *g_unused_work_block_1;
extern void *g_unused_work_block_2;
extern void *g_effect_oef2;
extern int g_effect_id;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_tt_scene[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void timed_effect_ring_init_quiet(void *, void *, int);

static __inline__ void init_resources(int id, void **block0, int *id_slot)
{
#ifdef FFX_TARGET_INTL
    *block0 = g_work_mem;
    g_effect_oef2 = g_effect_oef2_data;
    g_ppp_packet_buf = (u8 *)*block0 + 0x80000;
    g_vram_backup_1 = (u8 *)g_ppp_packet_buf + 0x80000;
    g_vram_backup_2 = (u8 *)g_vram_backup_1 + 0x40000;
    g_unused_work_block_1 = (u8 *)g_vram_backup_2 + 0x40000;
    g_unused_work_block_2 = (u8 *)g_unused_work_block_1 + 0x40000;
#else
    g_effect_oef2 = g_effect_oef2_data;
    *block0 = g_work_mem;
    g_ppp_packet_buf = g_work_mem + 0x80000;
    g_vram_backup_1 = g_work_mem + 0x100000;
    g_vram_backup_2 = g_work_mem + 0x140000;
    g_unused_work_block_1 = g_work_mem + 0x180000;
    g_unused_work_block_2 = g_work_mem + 0x1C0000;
#endif
    *id_slot = id;
}

#ifdef FFX_EFFECT_JP
extern int effect_debug_log(char *, ...);
extern char g_msg_op_effect_init[];
#endif

int title_init(int effect_id) {
#ifdef FFX_EFFECT_JP
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x80000;
    g_vram_backup_1 = (u8 *)g_ppp_packet_buf + 0x80000;
    g_vram_backup_2 = (u8 *)g_vram_backup_1 + 0x40000;
    g_unused_work_block_1 = (u8 *)g_vram_backup_2 + 0x40000;
    g_unused_work_block_2 = (u8 *)g_unused_work_block_1 + 0x40000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = effect_id;
#else
    init_resources(effect_id, &g_particle_heap_buf, &g_effect_id);
#endif
    op_oef2_set2(g_effect_oef2_data);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init_quiet(g_tt_scene, g_effect_timeline, 1);
    return 1;
}
