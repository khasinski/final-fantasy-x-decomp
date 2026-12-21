/* tu_059 0x12f2f8-0x12f740: low; unk_12F2F8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void func_0012F2F8(Actor *a, void *b, ScriptCtx *c, s32 d)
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
    func_00129F60(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, 0);
    func_00129FF8(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, value3);
    func_00129D68(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, 0);
    func_0012A058(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, value5);
    AtelPushStackInteger(a, c, saved1);
    func_0012A1B8(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, saved0 | 2);
    func_0012A238(a, b, c);
    AtelPushStackInteger(a, c, value4);
    func_0012A4E8(a, b, c);
}

void func_0012F540(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    func_0012F2F8(a, b, c, 0);
}

s32 func_0012F548(Actor *a, AtelOpState *op)
{
    return func_0012A5D8(a, op);
}

s32 func_0012F568(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_0012A6B0(a, op, ctx);
}

void func_0012F588(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    func_0012F2F8(a, b, c, 8);
}

s32 func_0012F590(Actor *a, AtelOpState *op)
{
    return func_0012A5D8(a, op);
}

s32 func_0012F5B0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_0012A6B0(a, op, ctx);
}

void Native_013d_SndTransSepGroup(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    op->sound.group = AtelPopStackInteger(a, ctx);
    op->sound.delay = 2;
    op->sound.phase = 0;
}

int func_002D6768(void);
int AtelSndTransSepSPKDataGroup(ScrBlobQ *a, AtelSepHeader *b, int c);
void SndStandbySepWave(void);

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

            if (func_002D6768() == 0 && cd->f8(1) == 0) {
                AtelSndTransSepSPKDataGroup(ctrl->script, ctrl->sepHeader, val);
                state = 1;
            }
        }
        break;
    case 1:
        if (func_002D6768() == 0) {
            SndStandbySepWave();
            state = 2;
        }
        break;
    case 2:
        if (func_002D6768() == 0) {
            state = 3;
        }
        break;
    case 3:
        if (--op->sound.delay <= -1) {
            ret = 1;
        }
        break;
    }
    op->sound.phase = state;
    return ret;
}
