/* tu_373 0x2ff270-0x2fffd0: medium; unk_2FF270 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#include "ffx/sif_rpc.h"


int _lf_bind(void)
{
    int i;

    if (g_SceLoadFileBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&D_795340, 0x80000006, 0) < 0) {
                return -1;
            }
            if (D_795340.serve != 0) {
                g_SceLoadFileBindState = 0;
                if (sceSifCallRpc(&D_795340, 0xFF, 0, 0, 0, &g_LoadFileBuf, 4, 0, 0) < 0) {
                    return -0x10001;
                }
                __builtin_memcpy(D_795368, &g_LoadFileBuf, 4);
                return 0;
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        }
    }
    return 0;
}

int _lf_version(void)
{
    u8 *p = g_SifRpcVersionString;
    int ret = 0;

    if (memcmp(D_795368, p, 4) != 0) {
#ifdef FFX_TARGET_JP
        ret = memcmp(D_795368, g_SceLoadFileVersionString, 4) != 0;
#else
        if (memcmp(D_795368, g_SceLoadFileVersionString, 4) != 0) {
            ret = memcmp(p, g_SceLoadFileVersionString, 4) != 0;
        }
#endif
    }
    return ret;
}

int sceSifLoadFileReset(void)
{
    g_SceLoadFileBindState = -1;
    memset(D_795368, 0, 4);
    return 0;
}

int _sceSifLoadModuleBuffer(int id, int arglen, int args_i, int *res)
{
    const char *args = (const char *)args_i;
#ifdef FFX_TARGET_JP
    enum { reply_size = 4 };
#else
    enum { reply_size = 8 };
#endif

    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    g_LoadFileBuf.r.i = id;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(g_LoadFileBuf.arg, args, 0xFC);
            g_LoadFileBuf.w4 = 0xFC;
        } else {
            memcpy(g_LoadFileBuf.arg, args, arglen);
            g_LoadFileBuf.w4 = arglen;
        }
    } else {
        g_LoadFileBuf.w4 = 0;
    }
    if (sceSifCallRpc(&D_795340, 6, 0, &g_LoadFileBuf, 0x200, &g_LoadFileBuf, reply_size, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = g_LoadFileBuf.r.i;
        *res = g_LoadFileBuf.w4;
        return ret;
    }
}

#ifndef FFX_TARGET_JP
int sceSifStopModule(int id, int arglen, const char *args, int *res)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    g_LoadFileBuf.r.i = id;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(g_LoadFileBuf.arg, args, 0xFC);
            g_LoadFileBuf.w4 = 0xFC;
        } else {
            memcpy(g_LoadFileBuf.arg, args, arglen);
            g_LoadFileBuf.w4 = arglen;
        }
    } else {
        g_LoadFileBuf.w4 = 0;
    }
    if (sceSifCallRpc(&D_795340, 7, 0, &g_LoadFileBuf, 0x200, &g_LoadFileBuf, 8, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = g_LoadFileBuf.r.i;
        *res = g_LoadFileBuf.w4;
        return ret;
    }
}

int sceSifUnloadModule(int id)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    g_LoadFileBuf.r.i = id;
    if (sceSifCallRpc(&D_795340, 8, 0, &g_LoadFileBuf, 4, &g_LoadFileBuf, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return g_LoadFileBuf.r.i;
}

int sceSifSearchModuleByName(const char *path)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    strncpy(g_LoadFileBuf.u.path, path, 0xFC);
    g_LoadFileBuf.u.path[0xFB] = 0;
    if (sceSifCallRpc(&D_795340, 9, 0, &g_LoadFileBuf, 0x200, &g_LoadFileBuf, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return g_LoadFileBuf.r.i;
}

int sceSifSearchModuleByAddress(int id)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    g_LoadFileBuf.r.i = id;
    if (sceSifCallRpc(&D_795340, 0xA, 0, &g_LoadFileBuf, 4, &g_LoadFileBuf, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return g_LoadFileBuf.r.i;
}

int sceSifLoadModuleBuffer(int a, int b, int c)
{
    int out;

    return _sceSifLoadModuleBuffer(a, b, c, &out);
}

int sceSifLoadStartModuleBuffer(int a, int b, int c, int *d)
{
    return _sceSifLoadModuleBuffer(a, b, c, d);
}
#endif

int _sceSifLoadModule(const char *path, int arglen, const char *args, int *res, int rpc)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    strncpy(g_LoadFileBuf.u.path, path, 0xFC);
    g_LoadFileBuf.u.path[0xFB] = 0;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(g_LoadFileBuf.arg, args, 0xFC);
            g_LoadFileBuf.r.i = 0xFC;
        } else {
            memcpy(g_LoadFileBuf.arg, args, arglen);
            g_LoadFileBuf.r.i = arglen;
        }
    } else {
        g_LoadFileBuf.arg[0] = 0;
        g_LoadFileBuf.r.i = 0;
    }
    if (sceSifCallRpc(&D_795340, rpc, 0, &g_LoadFileBuf, 0x200, &g_LoadFileBuf, 8, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = g_LoadFileBuf.r.i;
        *res = g_LoadFileBuf.w4;
        return ret;
    }
}

int sceSifLoadModule(const char *a, int b, const char *c)
{
    int out;

    return _sceSifLoadModule(a, b, c, &out, 0);
}

int sceSifLoadStartModule(const char *a, int b, const char *c, int *d)
{
    return _sceSifLoadModule(a, b, c, d, 0);
}

int _sceSifLoadElfPart(const char *path, const char *arg, int *result, int rpc)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    strncpy(g_LoadFileBuf.u.path, path, 0xFC);
    g_LoadFileBuf.u.path[0xFB] = 0;
    strncpy(g_LoadFileBuf.arg, arg, 0xFC);
    g_LoadFileBuf.arg[0xFB] = 0;
    if (sceSifCallRpc(&D_795340, rpc, 0, &g_LoadFileBuf, 0x200, &g_LoadFileBuf, 0x10, 0, 0) < 0) {
        return -0x10001;
    }
    if (g_LoadFileBuf.r.i == 0) {
        return -0x10003;
    }
    result[0] = g_LoadFileBuf.r.i;
    result[1] = g_LoadFileBuf.w4;
    return 0;
}

int sceSifLoadElfPart(const char *a, const char *b, int *c)
{
    return _sceSifLoadElfPart(a, b, c, 1);
}

int sceSifLoadElf(const char *a, int *c)
{
    return _sceSifLoadElfPart(a, g_SifLoadElfAllSectionName, c, 1);
}

int sceSifGetIopAddr(int addr, void *out, u32 type)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (type >= 3) {
        return -0x10002;
    }
    g_LoadFileBuf.r.i = addr;
    g_LoadFileBuf.w4 = type;
    if (sceSifCallRpc(&D_795340, 3, 0, &g_LoadFileBuf, 0x20, &g_LoadFileBuf, 0x20, 0, 0) < 0) {
        return -0x10001;
    }
    if (type == 0) {
        *(u8 *)out = g_LoadFileBuf.r.b;
    } else if (type == 1) {
        *(u16 *)out = g_LoadFileBuf.r.h;
    } else if (type == 2) {
        *(u32 *)out = g_LoadFileBuf.r.i;
    } else {
        return -0x10002;
    }
    return 0;
}

int sceSifSetIopAddr(int addr, void *data, int type)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    g_LoadFileBuf.r.i = addr;
    g_LoadFileBuf.w4 = type;
    if (type == 0) {
        g_LoadFileBuf.u.b = *(u8 *)data;
    } else if (type == 1) {
        g_LoadFileBuf.u.h = *(u16 *)data;
    } else if (type == 2) {
        g_LoadFileBuf.u.w = *(u32 *)data;
    } else {
        return -0x10002;
    }
    if (sceSifCallRpc(&D_795340, 2, 0, &g_LoadFileBuf, 0x20, &g_LoadFileBuf, 0x10, 0, 0) < 0) {
        return -0x10001;
    }
    return 0;
}

#ifndef FFX_PARTIAL_EE
/* The load-file client checks this four-byte version when binding to the IOP. */
extern u8 g_SceLoadFileVersionText[];
int g_SceLoadFileBindState PAL_DATA("load_file_bind") = -1;
void *g_SceLoadFileVersionString PAL_DATA("load_file_version") = g_SceLoadFileVersionText;
#endif
