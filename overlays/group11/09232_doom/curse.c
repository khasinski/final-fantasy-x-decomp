#include "shared/particle/looping_particle.h"
#include "common.h"

extern int g_doom_inflicted;
extern float g_curse_part_scale;


int doom_target_curse_part1_update(Slot80 *slot)
{
    if (g_doom_inflicted == 0) {
        return 0;
    }
    {
        float f = g_curse_part_scale;
        slot->pose.scale[3] = 1.0f;
        slot->pose.scale[0] = f;
        slot->pose.scale[1] = f;
        slot->pose.scale[2] = f;
    }
    return RunPart(slot);
}
