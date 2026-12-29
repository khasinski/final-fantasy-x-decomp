#include "shared/particle/particle_resource_bindings.h"
#include "common.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_scale;
extern float g_finger_beam_scale;
extern float g_finger_beam_offset_y;
extern Oef2SoundCue *g_sound_cue_0;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_pos[4];


s32 doom_finger_beam_part0_init(Slot80 *s0) {
    float pos[4];
    /* DEBT(REG): retain the configuration in a2 until the part table load. */
    register HeapCfg *cfg __asm__("$6") = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    s0->pose.angles[0] = 0;
    f = g_finger_beam_scale;
    s0->pose.scale[3] = 1.0f;
    s0->pose.angles[3] = 1;
    s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = f;
    s0->pose.angles[2] = 0;
    s0->pose.angles[1] = 0;
    sceVu0CopyVector(pos, g_reaper_pos);
    pos[1] = g_reaper_pos[1] + g_finger_beam_offset_y * g_reaper_scale;
    op_oef2_se_3d_on(g_sound_cue_0, pos, 0x100);
    return 1;
}
