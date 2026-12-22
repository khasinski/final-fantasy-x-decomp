/* tu_373 0x2ff270-0x2fffd0: medium; unk_2FF270 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#include "ffx/sif_rpc.h"

typedef struct {
    u8 b[4];
} B4;


int _lf_bind(void)
{
    int i;

    if (D_00568E8C < 0) {
        while (1) {
            if (sceSifBindRpc(&D_795340, 0x80000006, 0) < 0) {
                return -1;
            }
            if (D_795340.serve != 0) {
                D_00568E8C = 0;
                if (sceSifCallRpc(&D_795340, 0xFF, 0, 0, 0, &D_00795140, 4, 0, 0) < 0) {
                    return -0x10001;
                }
                /* DEBT(CAST): D_795368 is declared int (v7.h) but is copied as 4 unaligned bytes */
                *(B4 *)&D_795368 = *(B4 *)&D_00795140;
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
    u8 *p = D_0056862C;
    int ret = 0;

    if (func_002EEE88(&D_795368, p, 4) != 0) {
        if (func_002EEE88(&D_795368, D_00568E90, 4) != 0) {
            ret = func_002EEE88(p, D_00568E90, 4) != 0;
        }
    }
    return ret;
}

int sceSifLoadFileReset(void)
{
    D_00568E8C = -1;
    func_002EF0D0(&D_795368, 0, 4);
    return 0;
}

int _sceSifLoadModuleBuffer(int id, int arglen, int args_i, int *res)
{
    const char *args = (const char *)args_i;

    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    D_00795140.r.i = id;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(D_00795140.arg, args, 0xFC);
            D_00795140.w4 = 0xFC;
        } else {
            func_002EEF1C(D_00795140.arg, args, arglen);
            D_00795140.w4 = arglen;
        }
    } else {
        D_00795140.w4 = 0;
    }
    if (sceSifCallRpc(&D_795340, 6, 0, &D_00795140, 0x200, &D_00795140, 8, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = D_00795140.r.i;
        *res = D_00795140.w4;
        return ret;
    }
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int sceSifStopModule(int id, int arglen, const char *args, int *res)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    D_00795140.r.i = id;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(D_00795140.arg, args, 0xFC);
            D_00795140.w4 = 0xFC;
        } else {
            func_002EEF1C(D_00795140.arg, args, arglen);
            D_00795140.w4 = arglen;
        }
    } else {
        D_00795140.w4 = 0;
    }
    if (sceSifCallRpc(&D_795340, 7, 0, &D_00795140, 0x200, &D_00795140, 8, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = D_00795140.r.i;
        *res = D_00795140.w4;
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
    D_00795140.r.i = id;
    if (sceSifCallRpc(&D_795340, 8, 0, &D_00795140, 4, &D_00795140, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return D_00795140.r.i;
}

int sceSifSearchModuleByName(const char *path)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    func_002F0C10(D_00795140.u.path, path, 0xFC);
    D_00795140.u.path[0xFB] = 0;
    if (sceSifCallRpc(&D_795340, 9, 0, &D_00795140, 0x200, &D_00795140, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return D_00795140.r.i;
}

int sceSifSearchModuleByAddress(int id)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    D_00795140.r.i = id;
    if (sceSifCallRpc(&D_795340, 0xA, 0, &D_00795140, 4, &D_00795140, 4, 0, 0) < 0) {
        return -0x10001;
    }
    return D_00795140.r.i;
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

int _sceSifLoadModule(int path_i, int arglen, int args_i, int *res, int rpc)
{
    const char *path = (const char *)path_i;
    const char *args = (const char *)args_i;

    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    func_002F0C10(D_00795140.u.path, path, 0xFC);
    D_00795140.u.path[0xFB] = 0;
    if (args != 0) {
        if (arglen >= 0xFD) {
            __builtin_memcpy(D_00795140.arg, args, 0xFC);
            D_00795140.r.i = 0xFC;
        } else {
            func_002EEF1C(D_00795140.arg, args, arglen);
            D_00795140.r.i = arglen;
        }
    } else {
        D_00795140.arg[0] = 0;
        D_00795140.r.i = 0;
    }
    if (sceSifCallRpc(&D_795340, rpc, 0, &D_00795140, 0x200, &D_00795140, 8, 0, 0) < 0) {
        return -0x10001;
    }
    {
        int ret = D_00795140.r.i;
        *res = D_00795140.w4;
        return ret;
    }
}

int sceSifLoadModule(int a, int b, int c)
{
    int out;

    return _sceSifLoadModule(a, b, c, &out, 0);
}

int sceSifLoadStartModule(int a, int b, int c, int *d)
{
    return _sceSifLoadModule(a, b, c, d, 0);
}

int _sceSifLoadElfPart(const char *path, const char *arg, int result, int rpc)
{
    int *res = (int *)result; /* DEBT(TYPE): shared prototype passes the result pointer as int */

    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    func_002F0C10(D_00795140.u.path, path, 0xFC);
    D_00795140.u.path[0xFB] = 0;
    func_002F0C10(D_00795140.arg, arg, 0xFC);
    D_00795140.arg[0xFB] = 0;
    if (sceSifCallRpc(&D_795340, rpc, 0, &D_00795140, 0x200, &D_00795140, 0x10, 0, 0) < 0) {
        return -0x10001;
    }
    if (D_00795140.r.i == 0) {
        return -0x10003;
    }
    res[0] = D_00795140.r.i;
    res[1] = D_00795140.w4;
    return 0;
}

int sceSifLoadElfPart(const char *a, const char *b, int c)
{
    return _sceSifLoadElfPart(a, b, c, 1);
}

int sceSifLoadElf(const char *a, int c)
{
    return _sceSifLoadElfPart(a, D_00578D68, c, 1);
}

int sceSifGetIopAddr(int addr, void *out, u32 type)
{
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (type >= 3) {
        return -0x10002;
    }
    D_00795140.r.i = addr;
    D_00795140.w4 = type;
    if (sceSifCallRpc(&D_795340, 3, 0, &D_00795140, 0x20, &D_00795140, 0x20, 0, 0) < 0) {
        return -0x10001;
    }
    if (type == 0) {
        *(u8 *)out = D_00795140.r.b;
    } else if (type == 1) {
        *(u16 *)out = D_00795140.r.h;
    } else if (type == 2) {
        *(u32 *)out = D_00795140.r.i;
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
    D_00795140.r.i = addr;
    D_00795140.w4 = type;
    if (type == 0) {
        D_00795140.u.b = *(u8 *)data;
    } else if (type == 1) {
        D_00795140.u.h = *(u16 *)data;
    } else if (type == 2) {
        D_00795140.u.w = *(u32 *)data;
    } else {
        return -0x10002;
    }
    if (sceSifCallRpc(&D_795340, 2, 0, &D_00795140, 0x20, &D_00795140, 0x10, 0, 0) < 0) {
        return -0x10001;
    }
    return 0;
}
