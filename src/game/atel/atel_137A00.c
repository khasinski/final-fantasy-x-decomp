/* tu_066 0x137a00-0x138220: low; unk_137A00 (config/tu_map.tsv) */
/* Atel script functions of table 12, which the script interpreter calls by opcode. They read and write any value in
 * the save event data by its offset, copy a loaded save file over the current save data, allocate and free memory,
 * read a file from CD, stop a movie, print a number as debug text, and set the language. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTutorialSlotFmt[];
extern const char g_AtelTutorialPathUS[];
extern const char g_AtelTutorialPathDE[];
extern const char g_AtelTutorialPathFR[];
extern const char g_AtelTutorialPathIT[];
extern const char g_AtelTutorialPathES[];
extern const char g_AtelTutorialPathUK[];
extern const char g_AtelTutorialPathJP[];
extern const char g_AtelTraceTutorialSaved[];
extern const char g_AtelTraceTutorialCreateError[];
extern const char g_AtelTraceTutorialOpenError[];
extern const char g_AtelTraceVarAddress[];
extern const char g_AtelTraceGetCmdMenuPanel[];
extern const char g_AtelTraceSetCmdMenuPanel[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_c042_GetSoundType(void) {
    return SndGetSoundType();
}

int Native_c043_SepClearAll(void) {
    SndSepClearAll();
    return 1;
}

int Native_c044_RestartSyncH(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkFlushSyncH(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_c045_GetSyncH(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return TkGetSyncH(AtelPopStackInteger(a, ctx));
}

int Native_c046_DropArg(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkRestartSyncH(AtelPopStackInteger(a, ctx));
    return 0;
}

float Native_c047_SaveEventGetFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(float *)atelSaveEventField(off);
}

int Native_c049_SaveEventGetU32(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(int *)atelSaveEventField(off);
}

int Native_c04b_SaveEventGetI16(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(s16 *)atelSaveEventField(off);
}

int Native_c04d_SaveEventGetI8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(s8 *)atelSaveEventField(off);
}

float Native_c048_SaveEventSetFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(float *)atelSaveEventField(off) = f;
    return f;
}

int Native_c04a_SaveEventSetU32(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(int *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04c_SaveEventSetU16(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(s16 *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04e_SaveEventSetU8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(s8 *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04f_AlwaysTrue(void) {
    return 1;
}

int Native_c050_MovieStop(void) {
    if (MovieIsActive() != 0) {
        MovieStopAndRelease();
    }
    return 1;
}

int Native_c051_SetTgs(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    TkSetTGS(on);
    return on;
}

int Native_c052_GetTGS(void) {
    return TkGetTGS();
}

#ifdef FFX_TARGET_SEP28
extern char g_MenuSaveFilePath[];
int TkReadConfig(char *name, u8 *config, int size);
#endif

/* Sep28 exports a tutorial save to the host. Later builds retain the stack frame and discard the arguments. */
int Native_c053_DropFour(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char path[256];
    char name[256];

#ifdef FFX_TARGET_SEP28
    int size = AtelPopStackInteger(a, ctx);
    u8 *save = (u8 *)AtelPopStackInteger(a, ctx);
    int index = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);
    int read;

    sprintf(path, g_MenuSaveFilePath, slot);
    read = TkReadConfig(path, save, size);
    if (read) {
        const char *format;
        int fd;

        sprintf(name, g_AtelTutorialSlotFmt, index);
        switch (TOGetFFXLang()) {
        case 1: format = g_AtelTutorialPathUS; break;
        case 2: format = g_AtelTutorialPathDE; break;
        case 3: format = g_AtelTutorialPathFR; break;
        case 4: format = g_AtelTutorialPathIT; break;
        case 5: format = g_AtelTutorialPathES; break;
        case 6: format = g_AtelTutorialPathUK; break;
        default: format = g_AtelTutorialPathJP; break;
        }
        sprintf(path, format, name);
        fd = sceOpen(path, 0x203);
        if (fd >= 0) {
            sceWrite(fd, save, sizeof(SaveFile));
            sceClose(fd);
            ATEL_TRACE(g_AtelTraceTutorialSaved, path);
        } else {
            ATEL_TRACE(g_AtelTraceTutorialCreateError, path);
        }
    } else {
        ATEL_TRACE(g_AtelTraceTutorialOpenError, path);
    }
    return read;
#else
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    return 0;
#endif
}

sptr Native_c054_MemAlloc(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return (sptr)TkMalloc(AtelPopStackInteger(a, ctx));
}

int Native_c055_MemFree(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkFree((void *)AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_c057_CopyToSaveRam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveFile *src = (SaveFile *)AtelPopStackInteger(a, ctx);

#ifndef FFX_TARGET_JP
    printf(g_AtelMsgCopyToSaveRam);
#endif
    __builtin_memcpy(&g_SaveData, &src->body, sizeof(src->body));
    abmap_copy_to_save_ram_hook_stub();
    return 1;
}

int Native_c056_CdRead(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

#ifndef FFX_TARGET_JP
    printf(g_AtelCdReadDebugFmt, z, y, x);
#endif
    TkCdRead(z, y, (void *)x);
    return 1;
}

sptr Native_c058_GetVarAddress(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    void *ptr = AtelGetRealVarAdrs(a, v);

    ATEL_TRACE(g_AtelTraceVarAddress, ptr);
    return (sptr)ptr;
}

int Native_c059_SetCmdMenuPanel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int r;

    if (x != 0) {
        x = 1;
    }
    r = MsGetSaveCommandMenuPanel(y);
    ATEL_TRACE(g_AtelTraceGetCmdMenuPanel, y, y, r);
    ATEL_TRACE(g_AtelTraceSetCmdMenuPanel, y, y, x);
    MsSetSaveCommandMenuPanel(y, x);
    return r;
}

int Native_c05a_SndKickEvent(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndKickFoot(0xFF, y, 0, x);
    return 1;
}

int Native_c05b_DebugPs2String(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char buf[32];
    int v = AtelPopStackInteger(a, ctx);

    sprintf(buf, g_AtelDebugPs2DecFmt, a->id, v);
    AtelPs2DebugString2(buf);
    return v;
}

int Native_c05c_DebugPs2String(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char buf[32];
    int v = AtelPopStackInteger(a, ctx);

    sprintf(buf, g_AtelDebugPs2HexFmt, a->id, v);
    AtelPs2DebugString2(buf);
    return v;
}

#ifndef FFX_TARGET_JP
int Native_c05d_SetLang(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    FFXSetLang(v);
    return v;
}
#endif
