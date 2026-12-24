/* Battle-effect overlay 09540: 0x01B02978..0x01B02AA8 */
#include "particle_runtime.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_vib_parts[];
extern float g_smoke_vib_pos_table[][4];
extern int g_effect_frame;
extern char g_msg_s1_smk_vib_init[];

int effect_debug_log(char *, ...);
int rand(void);

/* A random number from 0 to 1, and one from -1 to 1. */
static __inline__ float random_unit(void)
{
    return (float)(rand() & 0x7FFF) / 32767.0f;
}

static __inline__ float random_signed(void)
{
    return (random_unit() - 0.5f) * 2.0f;
}

int kilika_port_smoke_vib_init(Slot80 *p)
{
    int idx;
    float s;

    effect_debug_log(g_msg_s1_smk_vib_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    idx = p - g_smoke_vib_parts;
    p->pose.position.x = g_smoke_vib_pos_table[idx][0];
    p->pose.position.y = g_smoke_vib_pos_table[idx][1];
    p->pose.position.z = g_smoke_vib_pos_table[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = random_signed() * 0.0625f + 0.1875f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    return 1;
}
