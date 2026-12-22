/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B05FF0..0x01B06020)
 * Load base: 0x01B00000, .text: 0x01B05FF0..0x01B06020 (1 function)
 */
#include "common.h"

float MsCameraGetScrDpt(void);

float func_01B05FF0(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}
