/* Battle-effect overlay 09705: 0x01B02240..0x01B025B4 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct SlotPair {
    int a;
    int b;
} SlotPair;

typedef struct TtTask_09705_open_2240 {
    u8 pad[0x110];
} TtTask_09705_open_2240;

extern int g_active_tt_scene_index;
extern float g_first_sparkle_positions[][4];
extern float g_second_sparkle_positions[][4];
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_sparkle_parts[];
extern int g_effect_flags[28];
extern int g_tt_scene_ended[14];
extern int g_fill_flash_countdown;
extern TtTask_09705_open_2240 g_tt_scenes[14];
extern char g_msg_s1_fill_flash_init[];
extern char g_msg_s1_fill_flash_close[];
extern char g_msg_s1_kirakira2_init[];

void Sg_Flash(int, int, int, int);
int effect_debug_log(char *, ...);
void effect_debug_error(char *);
void timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);

int celestial_mirror_find_active_slot(void)
{
    int i;
    for (i = 0; i < 14; i++) {
        if (g_effect_flags[i * 2] == 1 && g_effect_flags[i * 2 + 1] == 0) {
            return i;
        }
    }
    return -1;
}

void celestial_mirror_update_weapon_rings(void)
{
    int i, k;

    for (i = 0; i < 28; i++) {
        g_effect_flags[i] = AtelGetEffectFlag(i);
    }
    for (i = 0, k = 0; i < 14; i++, k += 2) {
        if (g_effect_flags[k] != 0 && g_tt_scene_ended[i] == 0) {
            timed_effect_ring_update(&g_tt_scenes[i]);
        }
    }
    for (i = 0, k = 0; i < 14; i++, k += 2) {
        if (g_effect_flags[k + 1] != 0 && g_tt_scene_ended[i] == 0) {
            timed_effect_ring_end(&g_tt_scenes[i]);
            g_tt_scene_ended[i]++;
        }
    }
    g_active_tt_scene_index = celestial_mirror_find_active_slot();
}

int celestial_mirror_fill_flash_init(void)
{
    effect_debug_log(g_msg_s1_fill_flash_init, g_effect_frame);
    g_fill_flash_countdown = 0x80;
    Sg_Flash(0x2C, 0xDC, 0xF2, 0xFF);
    return 1;
}

int celestial_mirror_fill_flash_update(void)
{
    g_fill_flash_countdown -= 2;
    g_fill_flash_countdown = (g_fill_flash_countdown < 0) ? 0 : (g_fill_flash_countdown > 0x80) ? 0x80 : g_fill_flash_countdown;
    return g_fill_flash_countdown != 0;
}

int celestial_mirror_fill_flash_close(void)
{
    effect_debug_log(g_msg_s1_fill_flash_close, g_effect_frame);
    return 1;
}

int celestial_mirror_sparkle2_init(Slot80 *p)
{
    int idx;
    int slot;

    effect_debug_log(g_msg_s1_kirakira2_init, g_effect_frame);
    idx = p - g_sparkle_parts;
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        effect_debug_error(g_msg_weapon_num);
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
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
