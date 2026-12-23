/* Shared 09427-cluster active slot setter/getter (68 B, 2 funcs). */

#include "common.h"

typedef struct {
    u8 pad00[0x140];
    int active;
    u8 pad144[0x0C];
} SlotObj;

extern int g_active_camera_index;
extern SlotObj g_effect_cameras[];

int effect_camera_set_active(int idx)
{
    int prev = g_active_camera_index;
    g_active_camera_index = idx;
    ((SlotObj *)((u8 *)g_effect_cameras + prev * sizeof(SlotObj)))->active = 0;
    ((SlotObj *)((u8 *)g_effect_cameras + idx * sizeof(SlotObj)))->active = 1;
    return prev;
}

int effect_camera_get_active(void)
{
    return g_active_camera_index;
}
