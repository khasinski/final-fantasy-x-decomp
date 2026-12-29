/* tu_057 0x12d498-0x12dd60: low; unk_12D498 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. The main groups: party members and
 * the party character of the own worker; flags and corner of the minimap; waiting until another worker or party
 * character has no more signals of a given level or higher; and loading, starting and stopping music while the number
 * of the current track is kept. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_00e5_MsgSetSelectLocksControl(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x800) | (on << 11);
    return on;
}

int Native_00e8_PartyGetMembers(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelVarRef v3;
    AtelVarRef v2;
    AtelVarRef v1;

    v3.id = AtelPopStackInteger(a, ctx);
    v2.id = AtelPopStackInteger(a, ctx);
    v1.id = AtelPopStackInteger(a, ctx);

    v3.integer = AtelGetRealVarAdrs(a, v3.id);
    v2.integer = AtelGetRealVarAdrs(a, v2.id);
    v1.integer = AtelGetRealVarAdrs(a, v1.id);
    MsGetSavePartyMember(v1.integer, v2.integer, v3.integer);
    if (*v1.integer == 0xFF) {
        *(u32 *)v1.integer = 0xFFFFFFFF;
    }
    if (*v2.integer == 0xFF) {
        *(u32 *)v2.integer = 0xFFFFFFFF;
    }
    if (*v3.integer == 0xFF) {
        *(u32 *)v3.integer = 0xFFFFFFFF;
    }
    return 1;
}

int Native_00e9_SetHyoukaMenuEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x1000) | (on << 12);
    return on;
}

int Native_00ea_GetHyoukaMenuEnable(void) {
    return AtelGetCurCtrlWork()->flags.init.hyoukaMenu;
}

int Native_00eb_GetSlotIndex(Actor *a) {
    return a->slotIdx;
}

int Native_00ec_PartyGetSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    int v[3];
    int i;

    if (id == ATEL_PC_NONE) {
        return -1;
    }
    MsGetSavePartyMember(&v[0], &v[1], &v[2]);
    for (i = 0; i < 3; i++) {
        if (id == v[i] && id != 0xFF) {
            return i;
        }
    }
    return -1;
}

int Native_00ed_GetBoundPcId(Actor *a) {
    return a->boundPcId;
}

int Native_00ee_WorkerIsUserControlled(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetBasicWork(AtelPopStackInteger(a, ctx))->flags34.b.userControlled;
}

int Native_00ef_MinimapSetOwnVisible(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.minimapVisible = on;
    return on;
}

int Native_00f0_LineSetTable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelExtraSignalPool *v = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    Atel_SetLineTable(a, v);
    return 1;
}

int Native_00f2_MinimapSetDrawFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelSetGuideMapDrawBlizFlag(AtelPopStackInteger(a, ctx));
}

int Native_015e_MinimapSetForceDraw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelSetGuideMapDrawFlag(AtelPopStackInteger(a, ctx));
}

int Native_015d_MinimapSetBlizFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelSetGuideMapForceDrawFlag(AtelPopStackInteger(a, ctx));
}

int Native_00f3_MinimapSetCorner(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetMode(v);
    return v;
}

void Native_00f6_WaitWorkerSignal(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    op->args.v0 = x;
    op->args.v1 = (y > 0) ? y : 1;
}

int Native_00f6_WaitWorkerSignal_Poll(Actor *a, AtelOpState *op)
{
    int x = op->args.v0;
    int y = op->args.v1;
    int r;

    if (x < 0) {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else if (Atel_HasSignalFromLevel(x, y) != 0) {
        r = 0;
    } else {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return r;
}

void Native_00f7_WaitPartySignal(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    op->args.v0 = AtelGetPartyWorker(x);
    if (y <= 0) {
        y = 1;
    }
    op->args.v1 = y;
}

int Native_00f7_WaitPartySignal_Poll(Actor *a, AtelOpState *op) {
    return Native_00f6_WaitWorkerSignal_Poll(a, op);
}

int Native_00f8_DebugVarMemset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    void *o = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    if (TkIsDebug()) {
        memset(o, c, n);
    }
    return n;
}

int Native_00f9_GetEventNewGame(void) {
    if (TkIsDebug()) {
        return TkGetEventNewGame();
    }
    return 1;
}

int Native_00fa_SetEventNewGame(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkSetEventNewGame(v);
    return v;
}

int Native_00fb_MsgGetInputCursor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(v);
    return TOGetMessageInputCursor(v);
}

int Native_00fc_SetSaveEventBit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Atel_SetSaveEventBit(AtelPopStackInteger(a, ctx));
}

void Native_0102_MusicLoad(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_0102_MusicLoad_Poll(void) {
    SysVt *vt = GetCD();
    int r = 0;

    if (TkSndReportStatus() == 0) {
        if (vt->f8(1) == 0) {
            r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        }
    }
    return r;
}

int Native_0102_MusicLoad_Result(Actor *a, AtelOpState *op) {
    int v = op->args.v0;

    SndMusicRead(v);
    return v;
}

int Native_0103_MusicClearIfTrack(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == v) {
        AtelRegistMusicNumber(-1);
    }
    SndMusicClear(v);
    SndMusicClear(0x8A);
    return 1;
}

int Native_016c_MusicStopCurrent(void) {
    int v = AtelGetMusicNumber();

    if (v >= 0) {
        SndMusicStop(v);
    }
    AtelRegistMusicNumber(-1);
    return 1;
}

int Native_016d_MusicStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == v) {
        AtelRegistMusicNumber(-1);
    }
    SndMusicStop(v);
    return 1;
}

int Native_0104_MusicPlay(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(v);
    SndMusicStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int Native_0166_MusicStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int Native_0167_MusicSetReplayPoint(void) {
    SndMusicReplayPointSet();
    return 1;
}
