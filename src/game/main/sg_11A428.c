/* tu_028 0x11a428-0x11a538: low; ~Sg (config/tu_map.tsv) */
/* Start arguments of the debug build. In debug mode the first argument of the program is kept as the user name; the
 * start also clears the viewer mode and the flag for the effect matrices. The user name goes into the paths of the
 * screen captures (sg_11F8D0.c), and read_debug.c puts it, or a fixed name in viewer mode, in place of $USER$ in file
 * names. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

s8 func_0011A428(void)
{
    return D_00580822;
}

void Sg_SetUserName(const char *s)
{
    g_SgUserName = (sptr)Sg_StrDupD(s);
}

s8 Sg_GetViewerMode(void)
{
    return g_SgViewerMode;
}

char *Sg_GetUserName(void)
{
    return (char *)g_SgUserName;
}

char *Sg_GetUserName2(void)
{
    return Sg_GetViewerMode() ? g_SgViewerUserName : (char *)g_SgUserName;
}

void Sg_InitViewerArgs(int argc, char **argv)
{
    Sg_SetLRButtonMode(0);
    D_00580822 = -1;
    g_SgEffectMatrix = 0;
    g_SgViewerMode = 0;
    if (ffx_debugmode != 0 && argc >= 2) {
        Sg_SetUserName(argv[1]);
    }
}
