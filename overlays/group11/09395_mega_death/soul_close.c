#include "shared/particle/particle_step.h"
#include "common.h"
#include "ffx/particle_slot.h"
#include "families/death_magic/reaper_scale_globals.h"

extern u8 g_particle_heap_mgr[];
extern Slot80 g_soul_parts[];


s32 mega_death_soul_spline_close(Slot80 *part) {
    s32 idx = part - g_soul_parts;

    if (idx > g_target_count - 1) {
        return 1;
    }
    if (g_target_death_flags[idx] == 0) {
        return 1;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(part);
    return 1;
}
