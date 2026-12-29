/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B05FF0..0x01B06020)
 * Load base: 0x01B00000, .text: 0x01B05FF0..0x01B06020 (1 function)
 */
#include "common.h"
#include "shared/battle/resident_api.h"


float effect_camera_get_depth_scale(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}
