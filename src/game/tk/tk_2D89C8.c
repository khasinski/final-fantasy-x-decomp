/* tu_345 0x2d89c8-0x2d9188: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

void func_002D89C8(int v)
{
    D_0078BC0C = v;
}

int func_002D89D8(void)
{
    return D_0078BC0C;
}

void func_002D89E8(int i, int v)
{
    D_0078BC10[i] = v;
}

int func_002D8A00(int i)
{
    return D_0078BC10[i];
}

int func_002D8A18(int mode, int a, int b)
{
    int v0;
    int v1;
    int r;
    int t;

    if (TkGetTGS() != 0) {
        return 1;
    }
    r = sceMcSync(mode, &v0, &v1);
    if (r == 1 && v0 == 1 && v1 < 0) {
        if (func_002D8A00(D_0078BC08) >= 0) {
            func_002D89E8(D_0078BC08, -1);
        }
    }
    t = v0;
    if (a != 0) {
        *(int *)a = t;
    }
    if (b != 0) {
        *(int *)b = v1;
    }
    return r;
}

int func_002D8AC8(int mode, int a, int b)
{
    int r;

    if (mode == 0) {
        do {
            r = func_002D8A18(1, a, b);
            func_002D1D68(1000000);
        } while (r == 0);
        return r;
    }
    return func_002D8A18(mode, a, b);
}

int func_002D8B40(const char *name, McTblGetDir *info, u32 flags)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcSetFileInfo(D_0078BC04, 0, name, info, flags);
}

int func_002D8BB8(int a, int b, int c)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcSeek(a, b, c);
}

int func_002D8C10(const char *path, const char *newName)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcRename(D_0078BC04, 0, path, newName);
}

int func_002D8C78(int fd, void *buffer, int size)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcWrite(fd, buffer, size);
}

int func_002D8CD0(int fd, void *buffer, int size)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcRead(fd, buffer, size);
}

int func_002D8D28(const char *path, int flags)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcOpen(D_0078BC04, 0, path, flags);
}

int func_002D8D90(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcMkdir(D_0078BC04, 0, path);
}

int func_002D8DE8(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetEntSpace(D_0078BC04, 0, path);
}

int func_002D8E40(const char *name, int flags, int maxent, McTblGetDir *table)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetDir(D_0078BC04, 0, name, flags, maxent, table);
}

int func_002D8EC8(void)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcFormat(D_0078BC04, 0);
}

int func_002D8F10(int a)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcFlush(a);
}

int func_002D8F48(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcDelete(D_0078BC04, 0, path);
}

int func_002D8FA0(int a)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcClose(a);
}

int func_002D8FD8(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcChdir(D_0078BC04, 0, path, 0);
}

void func_002D9030(int v)
{
    D_0078BC04 = v;
}

int func_002D9040(void)
{
    return D_0078BC04;
}

int func_002D9050(int port, u32 *type, u32 *free, u32 *format)
{
    D_0078BC08 = port;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetInfo(port, 0, type, free, format);
}

/* DEBT(FAKE): second alias prevents CSE from merging the address and value of D_0078BC00 */
extern u32 _D_0078BC00 __asm__("D_0078BC00");

void func_002D90C0(void)
{
    D_0078BC08 = D_0078BC00;
    if (TkGetTGS() == 0) {
        func_002D9050(D_0078BC00, &_D_0078BC00, 0, 0);
    }
}

void func_002D9118(void)
{
    func_002D9030(0);
    D_0078BC00 = 0;
    func_002D89C8(0);
}

void TkInitMc(void)
{
    if (TkGetTGS() == 0) {
        sceMcInit();
        func_002D9118();
        func_002EF240(D_00576350);
    }
}
