/* tu_056 0x12ce80-0x12d498: low; unk_12CE80 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. The first ones load an event
 * effect, start it and wait for its end, with the event effect code of the battle module. The others play, stop, fade
 * and pan sound effects (sep); two of them do not start a sound again that is already playing, but can slide its
 * volume to the new value. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceFieldEffectStart[];
extern const char g_AtelTraceEffectStandby[];
extern const char g_AtelTraceEffectStandbyDone[];
extern const char g_AtelTraceEffectAppearError[];
extern const char g_AtelTraceEventEffectStart[];
extern const char g_AtelTraceEventEffectStartDone[];
extern const char g_AtelTraceSepAlreadyPlaying[];
extern const char g_AtelTraceSepVolumeTranslate[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void Native_00db_EventEffectRead(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *ctrl;
    int id = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceFieldEffectStart, id);
    op->args.v0 = id;
    AtelAllClearEffectFlag();
    AtelSetEffectState(1);
    ctrl = AtelGetCurCtrlWork();
    ATEL_TRACE(g_AtelTraceEffectStandby, ctrl->activeFrames);
}

s32 Native_00db_EventEffectRead_Poll(Actor *a, s32 *op, ScriptCtx *ctx)
{
    s32 r = 0;

    AtelEventEffectRead(op[0]);
    if (MsEventEffectGetStat() == 1) {
        EvGameState *ctrl = AtelGetCurCtrlWork();
        ATEL_TRACE(g_AtelTraceEffectStandbyDone, ctrl->activeFrames);
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else {
        ATEL_TRACE(g_AtelTraceEffectAppearError);
    }
    return r;
}

void Native_00dc_EventEffectStart(void) {
    ATEL_TRACE(g_AtelTraceEventEffectStart);
}

s32 Native_00dc_EventEffectStart_Poll(Actor *a)
{
    s32 v = AtelCheckEventEffectStart(a->id);

    if (v & ATEL_POLL_DONE) {
        EvGameState *ctrl = AtelGetCurCtrlWork();
        ATEL_TRACE(g_AtelTraceEventEffectStartDone, ctrl->activeFrames);
    }
    return v;
}

s32 Native_00dd_EventEffectGetStat(void)
{
    s32 r = MsEventEffectGetStat();

    switch (r) {
    case 0:
    case 6:
        r = 0;
        break;
    case 1:
    case 3:
    case 5:
        r = 1;
        break;
    }
    return r;
}

int Native_00de_EventEffectWaitEnd(Actor *a) {
    return Atel_EffectEndPoll(a->id);
}

int Native_00df_SfxPlay(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndSepPlaySimple(v);
    return v;
}

int SndIsSepPlay(int a);
void SndSepVolumeTranslate(int a, int b, int c);

int Native_0193_SndTrackRequest(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int flag;
    u8 b28;
    int i;
    int n;
    int vol;

    if (SndIsSepPlay(v) == 0) {
        SndSepPlaySimple(v);
    } else {
        flag = 0;
        b28 = TkGetSaveEventAddress()->effectMode;
        ATEL_TRACE(g_AtelTraceSepAlreadyPlaying);
        i = 0;
        n = AtelGetBinHdrSepCount(a->blob);
        for (; i < n; i++) {
            int x = AtelGetBinHdrSepId(a->blob, i);
            int y = AtelGetBinHdrSepFlags(a->blob, i);
            if (x == v) {
                flag = y;
                break;
            }
        }
        vol = 0x7F;
        if (b28 != 0) {
            vol = 0x3F;
        }
        if ((flag & 0x40) == 0) {
            ATEL_TRACE(g_AtelTraceSepVolumeTranslate, v, 0xC, vol);
            SndSepVolumeTranslate(v, 0xC, vol);
        }
    }
    return v;
}

void SndSepPanTranslate(int a, int b, int c);

int Native_01a0_SndSepPlay(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int vol = AtelPopStackInteger(a, ctx);
    int pan = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int flag;
    u8 b28;
    int i;
    int n;

    if (SndIsSepPlay(v) == 0) {
        SndSepPlay(v, pan, vol);
    } else {
        flag = 0;
        b28 = TkGetSaveEventAddress()->effectMode;
        ATEL_TRACE(g_AtelTraceSepAlreadyPlaying);
        i = 0;
        n = AtelGetBinHdrSepCount(a->blob);
        for (; i < n; i++) {
            int x = AtelGetBinHdrSepId(a->blob, i);
            int y = AtelGetBinHdrSepFlags(a->blob, i);
            if (x == v) {
                flag = y;
                break;
            }
        }
        if (b28 != 0) {
            vol /= 2;
        }
        if ((flag & 0x40) == 0) {
            ATEL_TRACE(g_AtelTraceSepVolumeTranslate, v, 0xC, vol);
            SndSepVolumeTranslate(v, 0xC, vol);
            SndSepPanTranslate(v, 0xC, pan);
        }
    }
    return v;
}

int Native_00fd_SfxPlayEx(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndSepPlay(z, y, x);
    return z;
}

int Native_00fe_SndSepVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndSepVolumeDirect(y, x);
    return x;
}

int Native_00ff_SndSepPanDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndSepPanDirect(y, x);
    return x;
}

int Native_0100_SndSepVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndSepVolumeTranslate(z, y, x);
    return x;
}

int Native_0101_SndSepPanTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndSepPanTranslate(z, y, x);
    return x;
}

int Native_00e0_SndSepStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndSepStop(v);
    return v;
}
