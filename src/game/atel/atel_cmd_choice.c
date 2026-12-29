/* tu_059 0x12f2f8-0x12f740: low; unk_12F2F8 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. Two of them do a whole choice
 * window in one call: place, text, first and cancel choice, open, wait and return the choice of the player; the Ex
 * version also applies the window size that was set before. The last one loads a group of the sound effects of the
 * event and waits until the transfer is done. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceReadSepGroup[];
extern const char g_AtelTraceReadSepGroupDone[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void Atel_MsgSelectStart(Actor *a, void *b, ScriptCtx *c, s32 d)
{
    s32 saved0;
    s32 saved1;
    s32 value0;
    s32 value1;
    s32 value2;
    s32 value3;
    s32 value4;
    s32 value5;

    saved0 = d;
    value2 = AtelPopStackInteger(a, c);
    value1 = AtelPopStackInteger(a, c);
    value0 = AtelPopStackInteger(a, c);
    saved1 = AtelPopStackInteger(a, c);
    value5 = AtelPopStackInteger(a, c);
    value3 = AtelPopStackInteger(a, c);
    value4 = AtelPopStackInteger(a, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, value0);
    AtelPushStackInteger(a, c, value1);
    AtelPushStackInteger(a, c, value2);
    Native_0065_MsgSetPos(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, 0);
    Native_0066_MsgSetStyle(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, value3);
    Native_0064_MsgSetText(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, 0);
    Native_009d_MsgSetFlags(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, value5);
    AtelPushStackInteger(a, c, saved1);
    Native_0069_MsgSetInitialCancelChoice(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, saved0 | 2);
    Native_006a_MsgOpen(a, b, c);
    AtelPushStackInteger(a, c, value4);
    Native_007d_MsgSelect(a, b, c);
}

void Native_013b_MsgChoice(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_MsgSelectStart(a, b, c, 0);
}

s32 Native_013b_MsgChoice_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_013b_MsgChoice_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Native_007d_MsgSelect_Result(a, op, ctx);
}

void Native_013c_MsgChoiceEx(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_MsgSelectStart(a, b, c, 8);
}

s32 Native_013c_MsgChoiceEx_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_013c_MsgChoiceEx_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Native_007d_MsgSelect_Result(a, op, ctx);
}

void Native_013d_SndTransSepGroup(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int group = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceReadSepGroup, group);
    op->sound.group = group;
    op->sound.delay = 2;
    op->sound.phase = 0;
}

int SndIsReadStatus_thunk(void);
int AtelSndTransSepSPKDataGroup(ScrBlobQ *a, AtelSepHeader *b, int c);

int Native_013d_SndTransSepGroup_Poll(Actor *a, AtelOpState *op)
{
    int ret = 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();
    int state = op->sound.phase;
    int val = op->sound.group;

    switch (state) {
    case 0:
        {
            SysVt *cd = GetCD();

            if (SndIsReadStatus_thunk() == 0 && cd->sync(1) == 0) {
                AtelSndTransSepSPKDataGroup(ctrl->script, ctrl->sepHeader, val);
                state = 1;
            }
        }
        break;
    case 1:
        if (SndIsReadStatus_thunk() == 0) {
            SndStandbySepWave();
            state = 2;
        }
        break;
    case 2:
        if (SndIsReadStatus_thunk() == 0) {
            state = 3;
        }
        break;
    case 3:
        if (--op->sound.delay <= -1) {
            ATEL_TRACE(g_AtelTraceReadSepGroupDone);
            ret = ATEL_POLL_DONE;
        }
        break;
    }
    op->sound.phase = state;
    return ret;
}
