#include "particle_runtime.h"
#include "ovl_resident.h"

extern float g_target_part_scale;
extern Slot80 g_target_parts[];
extern s32 g_target_count;
extern s32 g_target_death_flags[];

extern HeapCfg *g_particle_cfg;
extern int g_effect_id;
extern HeapMgr g_particle_heap_mgr;
extern u8 *g_target_chr_ids;
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

int mega_death_target_part2_init(Slot80 *p)
{
    int index = p - g_target_parts;
    void *actor;
    float scale;

    if (g_target_count - 1 < index) {
        return 1;
    }
    if (!g_target_death_flags[index]) {
        MsSetDamage(g_effect_id, g_target_chr_ids[index], 0);
        return 1;
    }
    actor = MsGetChrHandle(g_target_chr_ids[index]);
    {
        HeapCfg *cfg;
        DISC_WORD(PppPdt) *args;
        HeapMgr **slot;
        slot = &g_PppCurrentHeapMgr;
        cfg = g_particle_cfg;
        args = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        *slot = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, args[2]), 1);
    }
    Ch_OptposGet(actor, 16, &p->pose.position.x);
    p->pose.angles[0] = 0;
    scale = g_target_part_scale;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = scale;
    p->pose.scale[1] = scale;
    p->pose.scale[2] = scale;
    p->pose.scale[3] = 1.0f;
    return 1;
}
