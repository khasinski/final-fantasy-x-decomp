#include "looping_particle.h"
/* Battle-effect overlay 09705: 0x01B02C58..0x01B02D3C */
#include "externs.h"

extern float g_flash_positions[][4];
extern char g_msg_s1_flash_init[];

void sceVu0CopyVector(float *, float *);
int celestial_mirror_find_active_slot(void);
int effect_debug_log(char *, ...);
void effect_debug_error(char *);

int celestial_mirror_flash_init(Slot80 *p)
{
    int slot;

    effect_debug_log(g_msg_s1_flash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        effect_debug_error(g_msg_weapon_num);
    }
    sceVu0CopyVector(&p->pose.position.x, g_flash_positions[slot]);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.127597004f);
    return 1;
}
