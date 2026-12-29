/* tu_346 0x2d9188-0x2d9730: low; ~FFXGetHddEnable (config/tu_map.tsv) */
/* Start of the I/O processor and helpers for save file paths. TkSg_IOPInit, called by Sg_MainInit, can reboot the IOP
 * and loads its driver modules from a list, from the disc or in development from the host PC; it skips the hard disk
 * modules when the hard disk is not enabled, and keeps a mask of the loaded ones. The path helpers build the
 * directory and file name of a save on the memory card and read the slot number from its last two digits. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/op_sif_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_TkEntryNameFmt[], g_TkIopModuleFmt[], g_TkIopErrorFmt[], g_TkIopDoneMsg[], g_TkIopHddFmt[];
#endif

void func_002D9188(void) {
}

/* "/", copied with its terminator in one store */
typedef struct { char slash; char end; } McPathSlash;
extern McPathSlash g_TkMcPathSlash;

#ifdef FFX_TARGET_SEP28
extern char g_TkMcResultFmt[], g_TkMcSyncMsg[], g_TkOpenErrorMsg[];
int TkMcGetDebugLock(void);
void TkMcSetExecPort(int port);
int TkMcDelete(const char *path);
int TkMcChdir(const char *path);
void printf_unhooked(char *msg);

/* The development build stores diagnostic files as /name/name on the
 * second memory card. The same layout is used for the boot configuration. */
#define TK_MC_MAKE_DEBUG_PATH(path, name) \
    *(u16 *)(path) = *(u16 *)&g_TkMcPathSlash; \
    strcat(path, name); \
    strcat(path, (const char *)&g_TkMcPathSlash); \
    strcat(path, name)

void TkDebugTagPrintNop(char *name, char *data, int len)
{
    u32 type;
    int result;
    int status;
    int fd;

    if (TkMcGetDebugLock()) {
        return;
    }
    TkMcSetExecPort(1);
    do {
        status = TkMcGetInfo(1, &type, 0, 0);
        printf(g_TkMcResultFmt, status);
        if (status > 0) {
            MenuSave_McSync(0, 0, 0);
        }
        TkSyncV(0);
    } while (status != 0);
    MenuSave_McSync(0, 0, &result);
    if (result < -1 || type != 2) {
        return;
    }
    TkMcChdir((char *)&g_TkMcPathSlash);
    MenuSave_McSync(0, 0, &result);
    TkMcMkdir(name);
    MenuSave_McSync(0, 0, &result);
    if (result != 0 && result != -4) {
        return;
    }
    TkMcChdir(name);
    MenuSave_McSync(0, 0, &result);
    if (result != 0 || TkMcOpen(name, 3) != 0) {
        return;
    }
    MenuSave_McSync(0, 0, &result);
    fd = result;
    if (fd == -4) {
        if (TkMcOpen(name, 0x203) != 0) {
            return;
        }
        MenuSave_McSync(0, 0, &result);
        if (result < 0) {
            return;
        }
        fd = result;
    } else if (fd < 0) {
        return;
    }
    TkMcSeek(fd, 0, 2);
    MenuSave_McSync(0, 0, 0);
    MenuSave_McWrite(fd, data, len);
    MenuSave_McSync(0, 0, 0);
    TkMcClose(fd);
    MenuSave_McSync(0, 0, 0);
}

void TkDeleteDebugFile(char *name)
{
    char path[128];
    u32 type, format;
    int result;
    int status;

    if (!g_FFXPcFlag || TkMcGetDebugLock()) {
        return;
    }
    TkMcSetExecPort(1);
    TK_MC_MAKE_DEBUG_PATH(path, name);
    do {
        status = TkMcGetInfo(1, &type, 0, &format);
        if (status > 0) {
            MenuSave_McSync(0, 0, 0);
        }
        TkSyncV(0);
    } while (status != 0);
    MenuSave_McSync(0, 0, &result);
    if (result < -1 || !format || type != 2) {
        return;
    }
    TkMcDelete(path);
    MenuSave_McSync(0, 0, 0);
}

void TkMoveDebugFileToHost(char *dst, char *name)
{
    char path[128];
    char data[1024];
    u32 type, format;
    int result;
    int count;
    int status;
    int out, fd;

    if (!g_FFXPcFlag || TkMcGetDebugLock()) {
        return;
    }
    TkMcSetExecPort(1);
    TK_MC_MAKE_DEBUG_PATH(path, name);
    do {
        status = TkMcGetInfo(1, &type, 0, &format);
        if (status > 0) {
            printf(g_TkMcSyncMsg);
            MenuSave_McSync(0, 0, 0);
        }
        TkSyncV(0);
    } while (status != 0);
    MenuSave_McSync(0, 0, &result);
    if (result < -1 || !format || type != 2) {
        return;
    }
    TkMcOpen(path, 1);
    MenuSave_McSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return;
    }
    out = sceOpen(dst, 0x203);
    if (out < 0) {
        TkMcClose(fd);
        MenuSave_McSync(0, 0, 0);
        return;
    }
    sceLseek(out, 0, 2);
    do {
        count = TkMcRead(fd, data, 1024);
        MenuSave_McSync(0, 0, &count);
        sceWrite(out, data, count);
    } while (count > 0);
    TkMcClose(fd);
    MenuSave_McSync(0, 0, 0);
    sceClose(out);
    TkDeleteDebugFile(name);
}

int TkReadConfig(char *name, u8 *config, int size)
{
    char path[128];
    u32 type, format;
    int result;
    int status;
    int fd;

    TkMcSetExecPort(1);
    TK_MC_MAKE_DEBUG_PATH(path, name);
    do {
        status = TkMcGetInfo(1, &type, 0, &format);
        printf(g_TkMcResultFmt, status);
        if (status > 0) {
            MenuSave_McSync(0, 0, 0);
        }
        TkSyncV(0);
    } while (status != 0);
    MenuSave_McSync(0, 0, &result);
    if (result < -1 || !format || type != 2) {
        return 0;
    }
    TkMcOpen(path, 1);
    MenuSave_McSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    TkMcRead(fd, config, size);
    MenuSave_McSync(0, 0, &size);
    TkMcClose(fd);
    MenuSave_McSync(0, 0, 0);
    return 1;
}

void TkCopyDebugFileToCard(char *src, char *name)
{
    char data[4096];
    int fd, count;

    if (!g_FFXPcFlag || TkMcGetDebugLock()) {
        return;
    }
    fd = sceOpen(src, 1);
    if (fd < 0) {
        printf_unhooked(g_TkOpenErrorMsg);
        return;
    }
    TkDeleteDebugFile(name);
    do {
        count = sceRead(fd, data, 1024);
        TkDebugTagPrintNop(name, data, count);
    } while (count > 0);
    sceClose(fd);
}
#undef TK_MC_MAKE_DEBUG_PATH
#else
void TkDebugTagPrintNop(char *unusedFmt, char *unusedName, int unusedLen) {
}
#endif

/* Path of a save file: /name/name */
void TkMcMakeFilePath(char *path, char *format, int number)
{
    char name[0x400];

    sprintf(name, format, number);
    *(McPathSlash *)path = g_TkMcPathSlash;
    strcat(path, name);
    strcat(path, (const char *)&g_TkMcPathSlash);
    strcat(path, name);
}

/* Search pattern for all saves: the two digits of the slot become ?? */
void TkMcMakePath(char *path, char *format) {
    char name[0x400];
    int length;

    sprintf(name, format, 0);
    *(McPathSlash *)path = g_TkMcPathSlash;
    strcat(path, name);
    length = strlen(path);
    path[length - 1] = '?';
    path[length - 2] = '?';
}

/* two trailing ASCII digits of the string -> number */
int TkParseLast2Digits(const char *s)
{
    const char *end;
    int tens, ones;

    int len = strlen(s);

#ifdef FFX_TARGET_SEP28
    printf(g_TkEntryNameFmt, s);
#endif
    end = &s[len];
    tens = *(end - 2) - '0';
    ones = *(end - 1) - '0';
    return ones + tens * 10;
}

int TkGetIopModLoadedMask(void)
{
    return g_TkIopModLoadedMask;
}

#ifndef FFX_MSG_EARLY
int FFXGetHddEnable(void)
{
    return g_TkHddEnable;
}

int TkInitHddEnable(void)
{
#if defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
    int ok = FFXGetLang() == 0;
    int ret;
#else
    int ok = 1;
    int ret;

    if (FFXGetLang() == 0) {
        if (FFXGetAsiaMode() != 0) {
            ok = 0;
        }
    } else {
        ok = 0;
    }
#endif
    ret = printf(g_TkHddEnableFmt, ok);
    g_TkHddEnable = ok;
    return ret;
}
#endif

/* copies src to dst turning '\n' into '\0'; returns length including the terminator */
int TkCopyIopModuleArgs(char *dst, const char *src)
{
    int len;
    u8 c, d;

    if (src == 0) {
        *dst = 0;
        return 0;
    }
    len = strlen(src) + 1;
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

/* One IOP module to load, see TkSg_IOPInit. */
typedef struct {
    s8 debugOnly;               /* skipped unless ffx_debugmode is set */
    s8 unused1;
    s8 hostRoot;                /* on the host: in the root directory, not in that of the project */
    s8 fromHost;                /* may be loaded from the host */
    s8 hdd;                     /* 0 no part of the hard disk drivers, 1 if it fails the others are skipped too */
    s8 retries;                 /* negative: try until it is loaded */
    u8 pad6[2];
    char *name;
    char *arg;
} IopModEntry;

extern char g_TkIopCdDemoDirPath[];
extern char g_TkIopCdRootDirPath[];
extern char g_TkIopImagePathFmt[];
extern char g_TkIopImageFileName[];
extern char g_TkIopIrxHostPathFmt[];
extern char g_TkIopIrxHostProjPathFmt[];
extern char g_TkIopIrxCdPathFmt[];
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
extern void func_2031988(void);

enum { CD_MEDIA_CD = 1, CD_MEDIA_DVD = 2 };

void TkSg_IOPInit(void)
{
    char path[0x40];
    char args[0x100];
    IopModEntry *mods;
    int loadHdd;
    char *dir;
    int hddLoaded;
    int count;
    int i;

#ifndef FFX_MSG_EARLY
    TkInitHddEnable();
#endif
#ifndef FFX_TARGET_JP
    if (TkGetTGS() != 0) {
        dir = g_TkIopCdDemoDirPath;
    } else {
        dir = g_TkIopCdRootDirPath;
    }
#endif
#ifdef FFX_MSG_EARLY
    loadHdd = 1;
    hddLoaded = 1;
#else
    if (FFXGetHddEnable() != 0) {
        loadHdd = 1;
        hddLoaded = 1;
    } else {
        loadHdd = 0;
        hddLoaded = 0;
    }
#endif

    sceSifInitRpc(0);
    sceCdInit(0);
#ifndef FFX_TARGET_JP
    sprintf(path, g_TkIopImagePathFmt, dir, g_TkIopImageFileName);
#endif

    if (g_FFXPcFlag == 0) {
        if (g_TkIopRebootFlag != 0) {
#ifdef FFX_TARGET_JP
            while (sceSifRebootIop(g_TkIopImageFileName) == 0) {
#else
            while (sceSifRebootIop(path) == 0) {
#endif
            }
            while (sceSifSyncIop() == 0) {
            }
            sceSifInitRpc(0);
            sceCdInit(0);
        }
        if (g_TkIopCdMediaFlag == 0) {
            sceCdMmode(CD_MEDIA_DVD);
        } else {
            sceCdMmode(CD_MEDIA_CD);
        }
        sceFsReset();
    }

    g_TkIopModLoadedMask = 0;
#ifdef FFX_TARGET_JP
    for (i = 0; (u32)i < 12; i++) {
        IopModEntry *module = &g_TkIopModListPrimary[i];
#else
    if (TkGetTGS() != 0) {
        count = 6;
        mods = g_TkIopModListSecondary;
    } else {
        count = 12;
        mods = g_TkIopModListPrimary;
    }

    for (i = 0; i < count; i++) {
        IopModEntry *module = &mods[i];
#endif
        int retry = module->retries;
        int argBytes;
        char *argument;
        int id;

        if (ffx_debugmode == 0 && module->debugOnly != 0) {
            continue;
        }
        if (module->hdd > 0 && loadHdd == 0) {
            continue;
        }
        if ((module->fromHost != 0 && g_TkIopModFromHostFlag != 0) || g_FFXPcFlag != 0) {
            if (module->hostRoot != 0 && g_TkIopModHostRootFlag != 0) {
                sprintf(path, g_TkIopIrxHostPathFmt, module->name);
            } else {
                sprintf(path, g_TkIopIrxHostProjPathFmt, module->name);
            }
        } else {
#ifdef FFX_TARGET_JP
            u8 *letter;

            sprintf(path, g_TkIopIrxCdPathFmt, module->name);
            letter = (u8 *)path + 8;
#else
            char *letter;

            sprintf(path, g_TkIopIrxCdPathFmt, dir, module->name);
            letter = path + strlen(dir);
#endif
            while (*letter != 0) {
                if ((u8)(*letter - 'a') < 26) {
                    *letter -= 'a' - 'A';
                }
                letter++;
            }
        }

#ifdef FFX_TARGET_SEP28
        printf(g_TkIopModuleFmt, path);
#endif
        argBytes = TkCopyIopModuleArgs(args, module->arg);
        argument = (argBytes != 0) ? args : 0;
        while ((id = sceSifLoadModule(path, argBytes, argument)) < 0) {
            if (retry < 0) {
                for (i = 0; i < 100000; i++) {
                }
            } else {
                if (retry > 0) {
                    retry--;
                }
                if (retry == 0) {
                    if (module->hdd == 1) {
                        loadHdd = 0;
                        hddLoaded = 0;
                    }
                    if (module->hdd != 0) {
                        hddLoaded = 0;
                    }
                    break;
                }
            }
        }
        if (id >= 0) {
            g_TkIopModLoadedMask |= 1 << i;
        }
#ifdef FFX_TARGET_SEP28
        printf(id >= 0 ? g_TkIopDoneMsg : g_TkIopErrorFmt, id);
#endif
    }

    hdd_IopInitHookStub();
#ifdef FFX_TARGET_SEP28
    printf(g_TkIopHddFmt, hddLoaded);
#endif
    CdSetHddAvailable(hddLoaded);
    if (ffx_debugmode != 0) {
        func_2031988();
    }
}

#ifndef FFX_PARTIAL_EE
/* TkSg_IOPInit loads the named IRX modules in order. With TkGetTGS set
 * it omits the memory card and HDD stacks. The module names remain
 * shared with the read-only string pool. */
extern char g_TkIopModNameUsbd[], g_TkIopModNameSgMouse[], g_TkIopModNameSio2man[], g_TkIopModNamePadman[];
extern char g_TkIopModNameMcman[], g_TkIopModNameMcserv[], g_TkIopModNameDev9[], g_TkIopModNameAtad[];
extern char g_TkIopModNameHdd[], g_TkIopModNamePfs[], g_TkIopModNameLibsd[], g_TkIopModNameIopsound[];

static char hddArgs[] PAL_DATA("iop_hdd_args") = "-o\n1";
static char pfsArgs[] PAL_DATA("iop_pfs_args") = "-m\n1\n-o\n1\n-n\n8";

#define IOP_INPUT_MODULES \
    { .debugOnly = 1, .retries = -1, .name = g_TkIopModNameUsbd }, \
    { .debugOnly = 1, .retries = -1, .name = g_TkIopModNameSgMouse }, \
    { .retries = -1, .name = g_TkIopModNameSio2man }, \
    { .retries = -1, .name = g_TkIopModNamePadman }
#define IOP_SOUND_MODULES \
    { .retries = -1, .name = g_TkIopModNameLibsd }, \
    { .hostRoot = 1, .fromHost = 1, .retries = -1, .name = g_TkIopModNameIopsound }

IopModEntry g_TkIopModListPrimary[12] PAL_DATA("iop_primary") = {
    IOP_INPUT_MODULES,
    { .retries = -1, .name = g_TkIopModNameMcman },
    { .retries = -1, .name = g_TkIopModNameMcserv },
    { .unused1 = 1, .hostRoot = 1, .hdd = 1, .retries = 3, .name = g_TkIopModNameDev9 },
    { .unused1 = 1, .hostRoot = 1, .hdd = 1, .retries = 3, .name = g_TkIopModNameAtad },
    { .unused1 = 1, .hostRoot = 1, .hdd = 2, .retries = -1, .name = g_TkIopModNameHdd, .arg = hddArgs },
    { .unused1 = 1, .hostRoot = 1, .hdd = 2, .retries = -1, .name = g_TkIopModNamePfs, .arg = pfsArgs },
    IOP_SOUND_MODULES
};
IopModEntry g_TkIopModListSecondary[6] PAL_DATA("iop_secondary") = {
    IOP_INPUT_MODULES, IOP_SOUND_MODULES
};
#undef IOP_INPUT_MODULES
#undef IOP_SOUND_MODULES

s8 g_TkIopRebootFlag PAL_DATA("iop_reboot") = 1;
#endif
