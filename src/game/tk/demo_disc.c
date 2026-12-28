/* Demo disc launcher. The nested parser receives the parent's static chain in
 * v0. The launcher owns the writable mode string in argv[9]. */
#include "common.h"

extern int g_TkDemoArgc;
extern char **g_TkDemoArgv;
extern char g_TkDemoModeFmt[], g_TkDemoLauncher[];
extern int sprintf(char *, const char *, ...);
extern int LoadExecPS2(const char *, int, char **);

void TkReadDemoArgs(int argc, char **argv, u16 *a, u16 *b, u16 *c, u16 *d, u16 *e, u16 *f, u16 *g, u16 *h)
{
    void TkParseDemoNumber(char *str, u16 *out)
    {
        int i = 0;
        *out = 0;
        while (str[i]) {
            *out = *out * 10 + str[i] - '0';
            i++;
        }
    }

    g_TkDemoArgc = argc;
    g_TkDemoArgv = argv;
    if (argc >= 9) {
        TkParseDemoNumber(argv[1], a);
        TkParseDemoNumber(argv[2], b);
        TkParseDemoNumber(argv[3], c);
        TkParseDemoNumber(argv[4], d);
        TkParseDemoNumber(argv[5], e);
        TkParseDemoNumber(argv[6], f);
        TkParseDemoNumber(argv[7], g);
        TkParseDemoNumber(argv[8], h);
    }
}

void TkLaunchDemoDisc(int mode)
{
    char *arg = g_TkDemoArgv[9];
    /* Disable background colour and display output before returning to SCE_DD. */
    *(volatile unsigned long long *)0x120000e0 = 0;
    *(volatile unsigned long long *)0x12000000 = 0;
    sprintf(arg, g_TkDemoModeFmt, mode);
    LoadExecPS2(g_TkDemoLauncher, g_TkDemoArgc, g_TkDemoArgv);
}
