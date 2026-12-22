/* tu_346 0x2d9188-0x2d9730: low; ~FFXGetHddEnable (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/op_sif_ext.h"

void func_002D9188(void) {
}

void TkDebugTagPrintNop(char *unusedFmt, char *unusedName, int unusedLen) {
}

typedef struct { s8 a; s8 b; } S2Bytes_2D9208;
extern S2Bytes_2D9208 g_TkMcPathSlash;

void TkMcMakeFilePath(char *arg0, char *arg1, int arg2)
{
    char sp[0x400];

    func_002F0008(sp, arg1, arg2);
    *(S2Bytes_2D9208 *)arg0 = g_TkMcPathSlash;
    func_002F032C(arg0, sp);
    func_002F032C(arg0, (const char *)&g_TkMcPathSlash);
    func_002F032C(arg0, sp);
}

/* DEBT(CAST) */
void TkMcMakePath(char *arg0, char *arg1) {
    char sp[0x400];
    char *temp_2;

    func_002F0008(sp, arg1, 0);
    *(S2Bytes_2D9208 *)arg0 = g_TkMcPathSlash;
    func_002F032C(arg0, sp);
    temp_2 = (char *)(func_002F0840(arg0) + (s32)arg0);
    *(temp_2 - 1) = '?';
    *(temp_2 - 2) = '?';
}

/* two trailing ASCII digits of the string -> number */
int TkParseLast2Digits(const char *s)
{
    const char *end;
    int tens, ones;

    end = &s[func_002F0840(s)];
    tens = *(end - 2) - '0';
    ones = *(end - 1) - '0';
    return ones + tens * 10;
}

int TkGetIopModLoadedMask(void)
{
    return g_TkIopModLoadedMask;
}

int FFXGetHddEnable(void)
{
    return D_005661EC;
}

int TkInitHddEnable(void)
{
    int ok = 1;
    int ret;

    if (FFXGetLang() == 0) {
        if (FFXGetAsiaMode() != 0) {
            ok = 0;
        }
    } else {
        ok = 0;
    }
    ret = func_002EF240(g_TkHddEnableFmt, ok);
    D_005661EC = ok;
    return ret;
}

/* copies src to dst turning '\n' into '\0'; returns length including the terminator */
int TkCopyIopModuleArgs(char *dst, const char *src)
{
    int len;
    u8 c, d;

    if (src == 0) {
        *dst = 0;
        return 0;
    }
    len = func_002F0840(src) + 1;
    do {
        c = *src++;
        d = c;
        if (d == '\n') {
            d = 0;
        }
        *dst++ = d;
    } while (c != 0);
    return len;
}

/* Module: sound driver wrappers (calls into the 0x25xxxx sound library; handle = bit31 flag + 31 bit id) */

typedef struct {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    s8 b5;
    u8 pad6[2];
    char *name;
    char *arg;
} IopModEntry; /* DEBT(NAME): 16-byte IOP module entry */

extern char g_TkIopCdDemoDirPath[];
extern char g_TkIopCdRootDirPath[];
extern char g_TkIopImagePathFmt[];
extern char g_TkIopImageFileName[];
extern char g_TkIopIrxHostPathFmt[];
extern char g_TkIopIrxHostProjPathFmt[];
extern char g_TkIopIrxCdPathFmt[];
extern const s8 _const_g_FFXPcFlag __asm__("g_FFXPcFlag"); /* DEBT(TYPE): const for loop hoisting */
extern s8 g_TkIopRebootFlag;
extern s8 g_TkIopModHostRootFlag;
extern s8 g_TkIopModFromHostFlag;
extern s8 g_TkIopCdMediaFlag;
extern IopModEntry g_TkIopModListSecondary[];
extern IopModEntry g_TkIopModListPrimary[];
extern void sceSifInitRpc(int);
extern int sceCdInit(int);
extern int sceSifRebootIop(char *);
extern int sceSifSyncIop(void);
extern int sceCdMmode(int);
extern int sceFsReset(void);
extern s32 func_00164A70(int);
extern void func_2031988(void);

void TkSg_IOPInit(void)
{
    char buf[0x40];
    char argbuf[0x100];
    IopModEntry *mods;
    int hdd_ok;
    char *dir;
    int hdd_flag;
    int cnt;
    int i;

    TkInitHddEnable();
    if (TkGetTGS() != 0) {
        dir = g_TkIopCdDemoDirPath;
    } else {
        dir = g_TkIopCdRootDirPath;
    }
    if (FFXGetHddEnable() != 0) {
        hdd_ok = 1;
        hdd_flag = 1;
    } else {
        hdd_ok = 0;
        hdd_flag = 0;
    }

    sceSifInitRpc(0);
    sceCdInit(0);
    func_002F0008(buf, g_TkIopImagePathFmt, dir, g_TkIopImageFileName);

    if (_const_g_FFXPcFlag == 0) {
        if (g_TkIopRebootFlag != 0) {
            while (sceSifRebootIop(buf) == 0) {
            }
            while (sceSifSyncIop() == 0) {
            }
            sceSifInitRpc(0);
            sceCdInit(0);
        }
        if (g_TkIopCdMediaFlag == 0) {
            sceCdMmode(2);
        } else {
            sceCdMmode(1);
        }
        sceFsReset();
    }

    g_TkIopModLoadedMask = 0;
    if (TkGetTGS() != 0) {
        cnt = 6;
        mods = g_TkIopModListSecondary;
    } else {
        cnt = 0xC;
        mods = g_TkIopModListPrimary;
    }

    for (i = 0; i < cnt; i++) {
        IopModEntry *m = &mods[i];
        int retry = m->b5;
        int arglen;
        char *argp;
        int r;

        if (ffx_debugmode == 0 && m->b0 != 0) {
            continue;
        }
        if (m->b4 > 0 && hdd_ok == 0) {
            continue;
        }
        if ((m->b3 != 0 && g_TkIopModFromHostFlag != 0) || _const_g_FFXPcFlag != 0) {
                if (m->b2 != 0 && g_TkIopModHostRootFlag != 0) {
                    func_002F0008(buf, g_TkIopIrxHostPathFmt, m->name);
                } else {
                    func_002F0008(buf, g_TkIopIrxHostProjPathFmt, m->name);
                }
            } else {
                char *p;

                func_002F0008(buf, g_TkIopIrxCdPathFmt, dir, m->name);
                p = buf + func_002F0840(dir);
                while (*p != 0) {
                    if ((u8)(*p - 'a') < 26) {
                        *p -= 0x20;
                    }
                    p++;
                }
            }

            arglen = TkCopyIopModuleArgs(argbuf, m->arg);
            argp = (arglen != 0) ? argbuf : 0;
            while ((r = sceSifLoadModule((int)buf, arglen, (int)argp)) < 0) { /* DEBT(TYPE): sceSifLoadModule ptr args */
                if (retry < 0) {
                    for (i = 0; i < 100000; i++) {
                    }
                } else {
                    if (retry > 0) {
                        retry--;
                    }
                    if (retry == 0) {
                        if (m->b4 == 1) {
                            hdd_ok = 0;
                            hdd_flag = 0;
                        }
                        if (m->b4 != 0) {
                            hdd_flag = 0;
                        }
                        break;
                    }
                }
            }
            if (r >= 0) {
                g_TkIopModLoadedMask |= 1 << i;
            }
        }

    func_001660B8();
    func_00164A70(hdd_flag);
    if (ffx_debugmode != 0) {
        func_2031988();
    }
}
