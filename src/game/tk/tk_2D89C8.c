/* tu_345 0x2d89c8-0x2d9188: low; ~Tk (config/tu_map.tsv) */
/* Memory card access: thin wrappers around the Sony library libmc. Calls with a path use the port chosen with
 * TkMcSetExecPort; none does anything when the TGS flag is set. When a card info request returns an error or a
 * changed card, TkMcSync also forgets the load file position kept for that port. Used by the save and load screen in
 * menu/tk/tk_23CBD0.c and by the card code of the event scripts in atel_12F740.c. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

void TkMcSetDebugLock(int v)
{
    g_TkMcDebugLock = v;
}

int TkMcGetDebugLock(void)
{
    return g_TkMcDebugLock;
}

void TkMcSetLoadFilePos(int i, int v)
{
    g_TkMcLoadFilePos[i] = v;
}

int TkMcGetLoadFilePos(int i)
{
    return g_TkMcLoadFilePos[i];
}

int TkMcSync(int mode, int *command, int *result)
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
        if (TkMcGetLoadFilePos(g_TkMcLastPort) >= 0) {
            TkMcSetLoadFilePos(g_TkMcLastPort, -1);
        }
    }
    t = v0;
    if (command != 0) {
        *command = t;
    }
    if (result != 0) {
        *result = v1;
    }
    return r;
}

int MenuSave_McSync(int mode, int *command, int *result)
{
    int r;

    if (mode == 0) {
        do {
            r = TkMcSync(1, command, result);
            TkBusyWait(1000000);
        } while (r == 0);
        return r;
    }
    return TkMcSync(mode, command, result);
}

int TkMcSetFileInfo(const char *name, McTblGetDir *info, u32 flags)
{
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcSetFileInfo(g_TkMcExecPort, 0, name, info, flags);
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
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcRename(g_TkMcExecPort, 0, path, newName);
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
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcOpen(g_TkMcExecPort, 0, path, flags);
}

int TkMcMkdir(const char *path)
{
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcMkdir(g_TkMcExecPort, 0, path);
}

int TkMcGetEntSpace(const char *path)
{
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetEntSpace(g_TkMcExecPort, 0, path);
}

int TkMcGetDir(const char *name, int flags, int maxent, McTblGetDir *table)
{
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetDir(g_TkMcExecPort, 0, name, flags, maxent, table);
}

int TkMcFormat(void)
{
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcFormat(g_TkMcExecPort, 0);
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
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcDelete(g_TkMcExecPort, 0, path);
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
    g_TkMcLastPort = g_TkMcExecPort;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcChdir(g_TkMcExecPort, 0, path, 0);
}

void TkMcSetExecPort(int v)
{
    g_TkMcExecPort = v;
}

int TkMcGetExecPort(void)
{
    return g_TkMcExecPort;
}

int TkMcGetInfo(int port, u32 *type, u32 *free, u32 *format)
{
    g_TkMcLastPort = port;
    if (TkGetTGS() != 0) {
        return 0;
    }
    return sceMcGetInfo(port, 0, type, free, format);
}

/* DEBT(FAKE): second alias prevents CSE from merging the address and value of g_TkMcPortSel */
extern u32 _g_TkMcPortSel __asm__("g_TkMcPortSel");

void TkMcGetInfoPortSel(void)
{
    g_TkMcLastPort = g_TkMcPortSel;
    if (TkGetTGS() == 0) {
        TkMcGetInfo(g_TkMcPortSel, &_g_TkMcPortSel, 0, 0);
    }
}

void TkMcResetPorts(void)
{
    TkMcSetExecPort(0);
    g_TkMcPortSel = 0;
    TkMcSetDebugLock(0);
}

void TkInitMc(void)
{
    if (TkGetTGS() == 0) {
        sceMcInit();
        TkMcResetPorts();
        printf(g_TkInitMcDoneMsg);
    }
}
