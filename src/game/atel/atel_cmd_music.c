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
#include "ffx/inventory_ids.h"

int Native_00e5_MsgSetSelectLocksControl(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *flags = &AtelGetCurCtrlWork()->flags.w;
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~ATEL_CTRL_BLOCK_ON_CHOICE) | (enabled << ATEL_CTRL_BLOCK_ON_CHOICE_SHIFT);
    return enabled;
}

int Native_00e8_PartyGetMembers(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelVarRef third, second, first;

    third.id = AtelPopStackInteger(a, ctx);
    second.id = AtelPopStackInteger(a, ctx);
    first.id = AtelPopStackInteger(a, ctx);

    third.integer = AtelGetRealVarAdrs(a, third.id);
    second.integer = AtelGetRealVarAdrs(a, second.id);
    first.integer = AtelGetRealVarAdrs(a, first.id);
    MsGetSavePartyMember(first.integer, second.integer, third.integer);
    /* A vacant member occupies one byte in the save and a full script word.
     * The unsigned writes keep the EE's lui/ori pair instead of li -1. */
    if (*first.integer == SLOT_EMPTY) {
        *(u32 *)first.integer = ATEL_PC_NONE;
    }
    if (*second.integer == SLOT_EMPTY) {
        *(u32 *)second.integer = ATEL_PC_NONE;
    }
    if (*third.integer == SLOT_EMPTY) {
        *(u32 *)third.integer = ATEL_PC_NONE;
    }
    return 1;
}

int Native_00e9_SetHyoukaMenuEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *flags = &AtelGetCurCtrlWork()->flags.w;
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~ATEL_CTRL_HYOUKA_MENU) | (enabled << ATEL_CTRL_HYOUKA_MENU_SHIFT);
    return enabled;
}

int Native_00ea_GetHyoukaMenuEnable(void) {
    return AtelGetCurCtrlWork()->flags.init.hyoukaMenu;
}

int Native_00eb_GetSlotIndex(Actor *a) {
    return a->slotIdx;
}

int Native_00ec_PartyGetSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);
    int party[ATEL_PARTY_SIZE];
    int slot;

    if (pcId == ATEL_PC_NONE) {
        return -1;
    }
    MsGetSavePartyMember(&party[0], &party[1], &party[2]);
    for (slot = 0; slot < ATEL_PARTY_SIZE; slot++) {
        if (pcId == party[slot] && pcId != SLOT_EMPTY) {
            return slot;
        }
    }
    return -1;
}

int Native_00ed_GetBoundPcId(Actor *a) {
    return a->boundPcId;
}

int Native_00ee_WorkerIsUserControlled(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    return AtelGetBasicWork(workerId)->flags34.b.userControlled;
}

int Native_00ef_MinimapSetOwnVisible(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.minimapVisible = on;
    return on;
}

int Native_00f0_LineSetTable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int tableId = AtelPopStackInteger(a, ctx);
    AtelExtraSignalPool *table = AtelGetRealVarAdrs(a, tableId);

    Atel_SetLineTable(a, table);
    return 1;
}

int Native_00f2_MinimapSetBlizFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx);

    return AtelSetGuideMapDrawBlizFlag(enabled);
}

int Native_015e_MinimapSetDrawFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx);

    return AtelSetGuideMapDrawFlag(enabled);
}

int Native_015d_MinimapSetForceDraw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx);

    return AtelSetGuideMapForceDrawFlag(enabled);
}

int Native_00f3_MinimapSetCorner(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int corner = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetMode(corner);
    return corner;
}

void Native_00f6_WaitWorkerSignal(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);
    int minLevel = AtelPopStackInteger(a, ctx);

    op->waitSignal.worker = workerId;
    op->waitSignal.minLevel = (minLevel > 0) ? minLevel : 1;
}

int Native_00f6_WaitWorkerSignal_Poll(Actor *a, AtelOpState *op)
{
    int workerId = op->waitSignal.worker;
    int minLevel = op->waitSignal.minLevel;
    int poll;

    if (workerId < 0) {
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else if (Atel_HasSignalFromLevel(workerId, minLevel) != 0) {
        poll = 0;
    } else {
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return poll;
}

void Native_00f7_WaitPartySignal(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);
    int minLevel = AtelPopStackInteger(a, ctx);

    op->waitSignal.worker = AtelGetPartyWorker(pcId);
    if (minLevel <= 0) {
        minLevel = 1;
    }
    op->waitSignal.minLevel = minLevel;
}

int Native_00f7_WaitPartySignal_Poll(Actor *a, AtelOpState *op) {
    return Native_00f6_WaitWorkerSignal_Poll(a, op);
}

int Native_00f8_DebugVarMemset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int byteCount = AtelPopStackInteger(a, ctx);
    int fill = AtelPopStackInteger(a, ctx);
    int variableId = AtelPopStackInteger(a, ctx);
    void *destination = AtelGetRealVarAdrs(a, variableId);

    if (TkIsDebug()) {
        memset(destination, fill, byteCount);
    }
    return byteCount;
}

int Native_00f9_GetEventNewGame(void) {
    if (TkIsDebug()) {
        return TkGetEventNewGame();
    }
    return 1;
}

int Native_00fa_SetEventNewGame(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int newGame = AtelPopStackInteger(a, ctx);

    TkSetEventNewGame(newGame);
    return newGame;
}

int Native_00fb_MsgGetInputCursor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int window = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(window);
    return TOGetMessageInputCursor(window);
}

int Native_00fc_SetSaveEventBit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int eventBit = AtelPopStackInteger(a, ctx);

    return Atel_SetSaveEventBit(eventBit);
}

void Native_0102_MusicLoad(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    op->args.v0 = track;
}

/* Wait for the sound and disc queues before submitting the read. */
int Native_0102_MusicLoad_Poll(void) {
    SysVt *cd = GetCD();
    int poll = 0;

    if (TkSndReportStatus() == 0) {
        if (cd->sync(1) == 0) {
            poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        }
    }
    return poll;
}

int Native_0102_MusicLoad_Result(Actor *a, AtelOpState *op) {
    int track = op->args.v0;

    SndMusicRead(track);
    return track;
}

int Native_0103_MusicClearIfTrack(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == track) {
        AtelRegistMusicNumber(ATEL_MUSIC_NONE);
    }
    SndMusicClear(track);
    SndMusicClear(ATEL_MUSIC_FANFARE);
    return 1;
}

int Native_016c_MusicStopCurrent(void) {
    int track = AtelGetMusicNumber();

    if (track >= 0) {
        SndMusicStop(track);
    }
    AtelRegistMusicNumber(ATEL_MUSIC_NONE);
    return 1;
}

int Native_016d_MusicStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == track) {
        AtelRegistMusicNumber(ATEL_MUSIC_NONE);
    }
    SndMusicStop(track);
    return 1;
}

int Native_0104_MusicPlay(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(track);
    SndMusicStart(track);
    AtelRegistMusicNumber(track);
    return 1;
}

int Native_0166_MusicStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    SndMusicStart(track);
    AtelRegistMusicNumber(track);
    return 1;
}

int Native_0167_MusicSetReplayPoint(void) {
    SndMusicReplayPointSet();
    return 1;
}
