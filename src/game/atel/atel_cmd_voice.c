/* tu_055 0x12c788-0x12ce80: low; unk_12C788 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They add and remove party members
 * in the save data, stop the moves and turns of the own worker, and play the voice stream. Standby and start of a
 * voice first wait until the CD, the sound system and the movie player are free. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceVoiceAlreadyStandby[];
extern const char g_AtelTraceVoiceWait[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_00ca_PartyAdd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    MsSetSavePlyJoin(v, 1);
    return v;
}

int Native_00cb_PartyRemove(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    int v[3];
    int i;

    MsSetSavePlyJoin(id, 0);
    MsGetSavePartyMember(&v[0], &v[1], &v[2]);
    for (i = 0; i < 3; i++) {
        if (v[i] == id && id != 0xFF) {
            v[i] = 0xFF;
        }
    }
    MsSetSavePartyMember(v[0], v[1], v[2]);
    return id;
}

int Native_00cc_PartyIsJoined(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlyJoin(AtelPopStackInteger(a, ctx)) == 1;
}

int Native_00cd_WorkerInParty(Actor *a) {
    int v[3];
    int id = a->boundPcId;
    int i;

    MsGetSavePartyMember(&v[0], &v[1], &v[2]);
    for (i = 0; i < 3; i++) {
        if (id == v[i] && id != 0xFF) {
            return 1;
        }
    }
    return 0;
}

int Native_00e7_PartySwapIn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int w = AtelPopStackInteger(a, ctx);

    if (v == -1) {
        v = 0xFF;
    }
    MsExchangeSaveParty(v, w);
    return v;
}

int Native_00e6_PartyIsInSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    int v[3];
    int i;

    MsGetSavePartyMember(&v[0], &v[1], &v[2]);
    for (i = 0; i < 3; i++) {
        if (id == v[i] && id != 0xFF) {
            return 1;
        }
    }
    return 0;
}

void Native_00ce_SetMovementDelay(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->movementDelayFrames = AtelPopStackInteger(a, ctx);
}

void Native_00cf_SetScalar(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->scriptValues.scalar = AtelPopStackInteger(a, ctx);
}

int Native_00d0_GetScalar(Actor *a) {
    return a->scriptValues.scalar;
}

int Native_00d1_StopMoveAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_0036_WorkerStopMoveAll(a, op, ctx);
}

int Native_00d2_StopTurnAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_0037_WorkerStopTurnAll(a, op, ctx);
}

int Native_00d3_StopMove(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_0077_WorkerStopMove(a, op, ctx);
}

int Native_00d4_StopTurn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_0078_WorkerStopTurn(a, op, ctx);
}

void Native_00d5_VoiceStandby(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_00d5_VoiceStandby_Poll(void) {
    int r = 0;

    if (GetCD()->sync(1) == 0 && TkSndReportStatus() == 0) {
        if (MovieIsActive() == 0) {
            r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        }
    }
    if (AtelGetBindMaskStatus()) {
        r = 0;
    }
    return r;
}

s32 Native_00d5_VoiceStandby_Result(Actor *a, s32 *p, ScriptCtx *ctx)
{
    s32 v = *p;

    if (TkSndIsStandbyVoice() != 0) {
        ATEL_TRACE(g_AtelTraceVoiceAlreadyStandby);
    } else {
        SndStandbyStream(v);
    }
    return 0;
}

#ifndef FFX_TARGET_JP
void Native_024e_SetVoiceWait(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *g = AtelGetCurCtrlWork();

    g->voiceWait = AtelPopStackInteger(a, ctx);
}

void Native_00d6_VoiceStart(Actor *a, AtelOpState *op)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int v;

    op->args.v1 = 0;
    if (g->voiceWait < 0) {
        v = SndCalcVoiceWait();
    } else if (FFXGetVideoMode()) {
        v = g->voiceWait;
    } else {
        v = 0;
    }
    ATEL_TRACE(g_AtelTraceVoiceWait, v);
    op->args.v0 = v;
    g->voiceWait = -1;
}

#endif

int Native_00d6_VoiceStart_Poll(Actor *a, AtelOpState *op)
{
    int r = 0;
    SysVt *cd = GetCD();
    int v = SndSqsIopSoundSystemStatus();

#ifdef FFX_TARGET_JP
    if (!(v & 0x10000) && cd->sync(1) == 0 && TkSndReportStatus() == 0 && MovieIsActive() == 0) {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
#else
    switch (op->args.v1) {
    case 0:
        if (!(v & 0x10000) && cd->sync(1) == 0 && TkSndReportStatus() == 0 && MovieIsActive() == 0) {
            op->args.v1 = 1;
        case 1:
            if (op->args.v0 <= 0) {
                r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
            } else {
                op->args.v0--;
            }
        }
        break;
    }
#endif
    return r;
}

s32 Native_00d6_VoiceStart_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelGetVoicePan();

    SndStartStream2(v, AtelGetVagStreamVolume());
    return 0;
}

int Native_00d7_VoiceStop(void) {
    SndStopStream();
    return 0;
}

int Native_00d8_VoiceIsPlaying(void) {
    return SndGetStreamState() != 0;
}

int Native_00d9_SoundWait(void)
{
    int r;

    r = SndGetStreamState();
    if (r == 0) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
