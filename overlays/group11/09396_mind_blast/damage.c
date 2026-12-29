/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B04A28..0x01B04A34)
 * Load base: 0x01B00000, .text: 0x01B04A28..0x01B04A34 (1 function)
 */
#include "common.h"
#include "shared/battle/effect_api.h"


void effect_apply_damage_all(P8PObj *obj)
{
    effect_apply_damage(-5, 0);
}
