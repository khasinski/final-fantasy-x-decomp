/* tu_057 0x12d498-0x12dd60: low; unk_12D498 (config/tu_map.tsv) */
/* Field-script opcode handlers (module name unknown; no source-file string found). See ffx/w1.h. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int func_0012D498(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x800) | (on << 11);
    return on;
}

int func_0012D500(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_0012D5F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x1000) | (on << 12);
    return on;
}

int func_0012D660(void) {
    return AtelGetCurCtrlWork()->flags.b.b12;
}

int func_0012D688(Actor *a) {
    return a->slotIdx;
}

int func_0012D690(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    int v[3];
    int i;

    if (id == 0xFFFFFFFF) {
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

int func_0012D710(Actor *a) {
    return a->boundPcId;
}

int func_0012D718(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetBasicWork(AtelPopStackInteger(a, ctx))->flags34.b.b5;
}

int func_0012D748(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.b27 = on;
    return on;
}

int func_0012D790(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelExtraSignalPool *v = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    Atel_SetLineTable(a, v);
    return 1;
}

int func_0012D7D8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_001499C8(AtelPopStackInteger(a, ctx));
}

int func_0012D800(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_00149A30(AtelPopStackInteger(a, ctx));
}

int func_0012D828(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_00149A98(AtelPopStackInteger(a, ctx));
}

int func_0012D850(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetMode(v);
    return v;
}

void func_0012D888(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    op->args.v0 = x;
    op->args.v1 = (y > 0) ? y : 1;
}

int func_0012D8F8(Actor *a, AtelOpState *op)
{
    int x = op->args.v0;
    int y = op->args.v1;
    int r;

    if (x < 0) {
        r = 5;
    } else if (Atel_HasSignalFromLevel(x, y) != 0) {
        r = 0;
    } else {
        r = 5;
    }
    return r;
}

void func_0012D938(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    op->args.v0 = AtelGetPartyWorker(x);
    if (y <= 0) {
        y = 1;
    }
    op->args.v1 = y;
}

int func_0012D9B0(Actor *a, AtelOpState *op) {
    return func_0012D8F8(a, op);
}

int func_0012D9D0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    void *o = AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx));

    if (TkIsDebug()) {
        func_002EF0D0(o, c, n);
    }
    return n;
}

int func_0012DA60(void) {
    if (TkIsDebug()) {
        return TkGetEventNewGame();
    }
    return 1;
}

int func_0012DA98(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkSetEventNewGame(v);
    return v;
}

int func_0012DAD0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(v);
    return func_002075F8(v);
}

int func_0012DB08(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Atel_SetSaveEventBit(AtelPopStackInteger(a, ctx));
}

void func_0012DB30(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int func_0012DB60(void) {
    SysVt *vt = GetCD();
    int r = 0;

    if (TkSndReportStatus() == 0) {
        if (vt->f8(1) == 0) {
            r = 5;
        }
    }
    return r;
}

int func_0012DBB8(Actor *a, AtelOpState *op) {
    int v = op->args.v0;

    SndMusicRead(v);
    return v;
}

int func_0012DBE8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == v) {
        AtelRegistMusicNumber(-1);
    }
    SndMusicClear(v);
    SndMusicClear(0x8A);
    return 1;
}

int func_0012DC38(void) {
    int v = AtelGetMusicNumber();

    if (v >= 0) {
        SndMusicStop(v);
    }
    AtelRegistMusicNumber(-1);
    return 1;
}

int func_0012DC70(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (AtelGetMusicNumber() == v) {
        AtelRegistMusicNumber(-1);
    }
    SndMusicStop(v);
    return 1;
}

int func_0012DCB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(v);
    SndMusicStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int func_0012DD00(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int func_0012DD40(void) {
    func_002D85D0();
    return 1;
}
