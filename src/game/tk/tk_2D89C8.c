/* tu_345 0x2d89c8-0x2d9188: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

void TkMcSetDebugLock(int v)
{
    D_0078BC0C = v;
}

int TkMcGetDebugLock(void)
{
    return D_0078BC0C;
}

void TkMcSetLoadFilePos(int i, int v)
{
    D_0078BC10[i] = v;
}

int TkMcGetLoadFilePos(int i)
{
    return D_0078BC10[i];
}

int TkMcSync(int mode, int a, int b)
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
        if (TkMcGetLoadFilePos(D_0078BC08) >= 0) {
            TkMcSetLoadFilePos(D_0078BC08, -1);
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

int MenuSave_McSync(int mode, int a, int b)
{
    int r;

    if (mode == 0) {
        do {
            r = TkMcSync(1, a, b);
            TkBusyWait(1000000);
        } while (r == 0);
        return r;
    }
    return TkMcSync(mode, a, b);
}

int TkMcSetFileInfo(const char *name, McTblGetDir *info, u32 flags)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcSetFileInfo(D_0078BC04, 0, name, info, flags);
}

int TkMcSeek(int a, int b, int c)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcSeek(a, b, c);
}

int TkMcRename(const char *path, const char *newName)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcRename(D_0078BC04, 0, path, newName);
}

int MenuSave_McWrite(int fd, void *buffer, int size)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcWrite(fd, buffer, size);
}

int TkMcRead(int fd, void *buffer, int size)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcRead(fd, buffer, size);
}

int TkMcOpen(const char *path, int flags)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcOpen(D_0078BC04, 0, path, flags);
}

int TkMcMkdir(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcMkdir(D_0078BC04, 0, path);
}

int TkMcGetEntSpace(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetEntSpace(D_0078BC04, 0, path);
}

int TkMcGetDir(const char *name, int flags, int maxent, McTblGetDir *table)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetDir(D_0078BC04, 0, name, flags, maxent, table);
}

int TkMcFormat(void)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcFormat(D_0078BC04, 0);
}

int TkMcFlush(int a)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcFlush(a);
}

int TkMcDelete(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcDelete(D_0078BC04, 0, path);
}

int TkMcClose(int a)
{
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcClose(a);
}

int TkMcChdir(const char *path)
{
    D_0078BC08 = D_0078BC04;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcChdir(D_0078BC04, 0, path, 0);
}

void TkMcSetExecPort(int v)
{
    D_0078BC04 = v;
}

int TkMcGetExecPort(void)
{
    return D_0078BC04;
}

int TkMcGetInfo(int port, u32 *type, u32 *free, u32 *format)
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
        TkMcGetInfo(D_0078BC00, &_D_0078BC00, 0, 0);
    }
}

void TkMcResetPorts(void)
{
    TkMcSetExecPort(0);
    D_0078BC00 = 0;
    TkMcSetDebugLock(0);
}

void TkInitMc(void)
{
    if (TkGetTGS() == 0) {
        sceMcInit();
        TkMcResetPorts();
        func_002EF240(D_00576350);
    }
}
