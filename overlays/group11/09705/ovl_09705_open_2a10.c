/* Battle-effect overlay 09705: 0x01B02A10..0x01B02B7C */
#include "particle_runtime.h"
#include "externs.h"

extern float g_first_sparkle_positions[][4];
extern float g_second_sparkle_positions[][4];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_sparkle_parts[];
extern char g_msg_s1_kirakira_init[];

void sceVu0CopyVector(float *, float *);
int celestial_mirror_find_active_slot(void);
int effect_debug_log(char *, ...);
void effect_debug_error(char *);

int celestial_mirror_sparkle_init(Slot80 *p)
{
    int idx;
    int slot;

    effect_debug_log(g_msg_s1_kirakira_init, g_effect_frame);
    idx = p - g_sparkle_parts;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 2), 1);
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        effect_debug_error(g_msg_weapon_num);
    }
    if (idx == 0) {
        sceVu0CopyVector(&p->pose.position.x, g_first_sparkle_positions[slot]);
    } else {
        sceVu0CopyVector(&p->pose.position.x, g_second_sparkle_positions[slot]);
    }
    if ((u32)(slot - 2) < 4) {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = -0x4000;
        p->pose.angles[3] = 1;
    } else if ((u32)(slot - 12) < 2) {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x4718;
        p->pose.angles[2] = 0x4718;
        p->pose.angles[3] = 1;
    } else {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
    }
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
