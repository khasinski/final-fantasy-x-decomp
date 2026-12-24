/* Battle-effect overlay 09705: 0x01B02690..0x01B02774 */
#include "particle_runtime.h"
#include "externs.h"

extern float g_flash_positions[][4];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_flash2_init[];

void sceVu0CopyVector(float *, float *);
int celestial_mirror_find_active_slot(void);
int effect_debug_log(char *, ...);
void effect_debug_error(char *);

int celestial_mirror_flash2_init(Slot80 *p)
{
    int slot;

    effect_debug_log(g_msg_s1_flash2_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        effect_debug_error(g_msg_weapon_num);
    }
    sceVu0CopyVector(&p->pose.position.x, g_flash_positions[slot]);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
