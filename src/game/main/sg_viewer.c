/* tu_028 0x11a428-0x11a538: low; ~Sg (config/tu_map.tsv) */
/* Start arguments of the debug build. In debug mode the first argument of the program is kept as the user name; the
 * start also clears the viewer mode and the flag for the effect matrices. The user name goes into the paths of the
 * screen captures (sg_capture.c), and read_debug.c puts it, or a fixed name in viewer mode, in place of $USER$ in file
 * names. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

/* Viewer selector. OPM distinguishes the main, effect, effect test and 2D map programs. */
s8 Sg_GetViewerProgram(void)
{
    return g_SgViewerProgram;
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

#ifdef FFX_TARGET_OPM
#include "ffx/globals.h"
extern char g_SgViewerInit[], g_SgViewerMain[], g_SgViewerVMain[], g_SgViewerPar[];
extern char g_SgViewerParTest[], g_SgViewerPre[], g_SgViewerMainMsg[], g_SgViewerEffectMsg[];
extern char g_SgViewerParTestMsg[], g_SgViewerPreMsg[], g_SgViewerUserFmt[];
void DebugPrintf(char *fmt, ...);
char *strrchr(char *s, int c);
void Sg_MapSetName(const char *s, int on);
void Sg_LoadElfSymbols(char *filename);
#endif

void Sg_InitViewerArgs(int argc, char **argv)
{
#ifdef FFX_TARGET_OPM
#if defined(_R5900) || defined(__R5900__)
    /* DEBT(REG): keep the argument vector in s4 across the mode checks. */
    register char **args __asm__("$20") = argv;
    __asm__("" : "+r"(args));
#else
    char **args = argv;
#endif
#endif
    Sg_SetLRButtonMode(0);
    g_SgViewerProgram = SG_VIEWER_NONE;
    g_SgEffectMatrix = 0;
    g_SgViewerMode = 0;
#ifdef FFX_TARGET_OPM
    if (ffx_debugmode != 0) {
        char *name;
        char *slash;

        DebugPrintf(g_SgViewerInit);
        strcpy(g_SgStringWorkBuf, args[0]);
        name = g_SgStringWorkBuf;
        slash = strrchr(name, '/');
        if (slash != 0) {
            name = slash + 1;
        }
        if (strcmp(name, g_SgViewerMain) == 0 || strcmp(name, g_SgViewerVMain) == 0) {
            DebugPrintf(g_SgViewerMainMsg);
            g_SgViewerMode = 1;
            Sg_SetLRButtonMode(1);
            g_SgViewerProgram = SG_VIEWER_MAIN;
        } else if (strcmp(name, g_SgViewerPar) == 0) {
            DebugPrintf(g_SgViewerEffectMsg);
            g_SgEffectMatrix = 1;
            g_SgViewerMode = 1;
            g_SgViewerProgram = SG_VIEWER_EFFECT;
        } else if (strcmp(name, g_SgViewerParTest) == 0) {
            DebugPrintf(g_SgViewerParTestMsg);
            g_SgEffectMatrix = 1;
            g_SgViewerProgram = SG_VIEWER_EFFECT_TEST;
        } else if (strcmp(name, g_SgViewerPre) == 0) {
            DebugPrintf(g_SgViewerPreMsg);
            g_SgViewerMode = 1;
            g_SgViewerProgram = SG_VIEWER_PRE;
        }
        if (argc >= 2) {
            g_SgUserName = (sptr)args[1];
            Sg_SetUserName((char *)g_SgUserName);
            Sg_MapSetName((char *)g_SgUserName, 0);
            if (g_SgUserName != 0) {
                DebugPrintf(g_SgViewerUserFmt, (char *)g_SgUserName);
            }
        }
        Sg_LoadElfSymbols(args[0]);
    }
#else
    if (ffx_debugmode != 0 && argc >= 2) {
        Sg_SetUserName(argv[1]);
    }
#endif
}

#ifndef FFX_PARTIAL_EE
/* The initial name is an empty string until Sg_SetUserName duplicates it. */
extern char g_SgUserNameSugimoto[];
sptr g_SgUserName PAL_DATA("sg_user_name") = (sptr)g_SgUserNameSugimoto;
#endif
