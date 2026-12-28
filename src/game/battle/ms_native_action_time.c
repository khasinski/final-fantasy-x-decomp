/* One ATEL script function: returns the number of frames since the last battle action ended, or since the battle
 * started. ms_battle_loop.c counts it up every frame of a battle and sets it back to 0 at the end of an action. */
#include "common.h"
#include "ffx/menu_caption.h"

float Native_70f0_btlGetCameraCount(void)
{
    return g_BtlFramesSinceAction;
}
