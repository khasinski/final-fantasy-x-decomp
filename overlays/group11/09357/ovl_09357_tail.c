/* EE Battle-Effect Overlay: group 0x11, file 09357
 * .text: 0x01B01068..0x01B01100 (7 functions, 152B).
 */
#include "rcef_overlay.h"

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B010E0(void)
{
    return 0;
}

int func_01B010E8(void)
{
    return 0;
}

int func_01B010F0(void)
{
    return 0;
}

int func_01B010F8(void)
{
    return 0;
}
