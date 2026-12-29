/* Battle-effect overlay 09540: 0x01B02978..0x01B02AA8 */
#include "shared/particle/looping_particle.h"
#include "shared/math/random_unit.h"

extern Slot80 g_smoke_vib_parts[];
extern float g_smoke_vib_pos_table[][4];
extern int g_effect_frame;
extern char g_msg_s1_smk_vib_init[];

int effect_debug_log(char *, ...);
int rand(void);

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
    SetPartAngles(p, 0, 0, 0);
    s = RANDOM_SIGNED() * 0.0625f + 0.1875f;
    SetPartScale(p, s);
    return 1;
}
