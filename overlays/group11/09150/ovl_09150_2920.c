/* EE Battle-Effect Overlay: group 0x11, file 09150 (0x01B02920..0x01B02940)
 * Shared across open battle-effect containers (32 bytes each)
 */
#include "common.h"

void op_et_notice3_origin_on(void);

int ultima_cleanup(void)
{
    op_et_notice3_origin_on();
    return 0;
}
