/* tu_028 0x11a428-0x11a538: low; ~Sg (config/tu_map.tsv) */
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
    D_00307F08 = (s32)Sg_StrDupD(s); /* DEBT(TYPE): D_00307F08 holds a char * */
}

s8 Sg_GetViewerMode(void)
{
    return g_SgViewerMode;
}

char *Sg_GetUserName(void)
{
    return (char *)D_00307F08;
}

char *Sg_GetUserName2(void)
{
    return Sg_GetViewerMode() ? g_SgViewerUserName : (char *)D_00307F08; /* DEBT(TYPE): D_00307F08 is declared s32 but holds a string pointer */
}

void Sg_InitViewerArgs(int argc, char **argv)
{
    ((int (*)(s32))Sg_SetLRButtonMode)(0); /* DEBT(CAST): caller expects int return */
    D_00580822 = -1;
    g_SgEffectMatrix = 0;
    g_SgViewerMode = 0;
    if (ffx_debugmode != 0 && argc >= 2) {
        Sg_SetUserName(argv[1]);
    }
}
