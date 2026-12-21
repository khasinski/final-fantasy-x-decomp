/* tu_058 0x12dd60-0x12f2f8: low; unk_12DD60 (config/tu_map.tsv) */
/* Field-script opcode handlers (module name unknown; no source-file string found). See ffx/w1.h. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void func_0012DD60(void) {
}

int func_0012DD68(void)
{
    int a = SndSyncMusicStandby(0);
    int r = a | func_002D6768();

    if (r != 0) {
        r = 0;
    } else {
        r = 5;
    }
    return r;
}

int func_0012DDA8(void)
{
    return SndSyncMusicStandby(0);
}

int func_0012DDC8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int o = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int k = AtelPopStackInteger(a, ctx);
    Snd3dWork *r;

    o = (int)AtelGetRealVarAdrs(a, o); /* DEBT(CAST): reuse the offset register for the resolved sound parameters across the slot lookup. */
    r = AtelGetSnd3dWork(k);
    r->sep = v;
    r->param = (Snd3dParam *)o;
    return 1;
}

int func_0012DE58(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    Snd3dWork *e = AtelGetSnd3dWork(AtelPopStackInteger(a, ctx));

    if (e->param) {
        e->param->flags |= ATEL_SOUND_ACTOR;
        e->source.actorId = n;
    }
    return 1;
}

int func_0012DED0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float x, y, z;
    int k;
    Snd3dWork *r;

    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    k = AtelPopStackInteger(a, ctx);
    r = AtelGetSnd3dWork(AtelPopStackInteger(a, ctx));

    if (r->param != 0) {
        r->param->flags &= ~ATEL_SOUND_ACTOR;
        if (k) {
            r->source.pos.end[0] = x;
            r->source.pos.end[1] = y;
            r->source.pos.end[2] = z;
        } else {
            r->source.pos.start[0] = x;
            r->source.pos.start[1] = y;
            r->source.pos.start[2] = z;
        }
    }
    return 1;
}

int func_0012DFB0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    Snd3dWork *e = AtelGetSnd3dWork(n);

    if (e->sep) {
        SndSepStop(e->sep);
        AtelClearSnd3dWork(n);
    }
    return 1;
}

s32 func_0012E000(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Snd3dWork *p = AtelGetSnd3dWork(AtelPopStackInteger(a, ctx));

    if (p->sep != 0) {
        AtelCalcSound(p, 1);
    }
    return 1;
}

s32 func_0012E040(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 v = AtelPopStackInteger(a, ctx);

    if (v < 0xFF) {
        TkMsImportantSet(v + 0xA004);
        return 1;
    }
    return 0;
}

s32 func_0012E080(void)
{
    return func_002023C0();
}

int func_0012E0A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int w = AtelPopStackInteger(a, ctx);
    int cancelDigit = AtelPopStackInteger(a, ctx);
    int initialDigit = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(id);

    e->initialDigit = initialDigit;
    e->cancelDigit = cancelDigit;
    e->initialValue = w;
    return id;
}

s32 func_0012E140(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_00207A80(AtelPopStackInteger(a, ctx));
}

s32 func_0012E168(void)
{
    return AtelPushMember();
}

s32 func_0012E188(void)
{
    return AtelPopMember();
}

s32 func_0012E1A8(void)
{
    return func_0014A330();
}

int func_0012E1C8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int t = 0;
    int r = 1;

    if (x) {
        t = 1;
    }
    g->flags.b.b17 = t;
    if (!y) {
        r = 0;
    }
    g->flags.b.b18 = r;
    return r;
}

int func_0012E270(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x80000) | (on << 19);
    return on;
}

s32 func_0012E2D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.bits.queuedCycles = 1;
    return v;
}

s32 func_0012E330(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.bits.queuedCycles = 2;
    return v;
}

s32 func_0012E388(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.bits.propagateCycle = 1;
    e->flags34.bits.queuedCycles = 1;
    return v;
}

s32 func_0012E3E8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int k;

    if (n >= 0) {
        if (n > 1) {
            k = 1;
        } else {
            k = n;
        }
    } else {
        k = 0;
    }
    return AtelGetElemId(a->boundPcId, k);
}

int func_0012E438(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int k = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    int n;

    if (k >= 0) {
        n = k;
        if (n > 1) {
            n = 1;
        }
    } else {
        n = 0;
    }
    if ((u32)o->boundPcId < 8) {
        return AtelGetElemId(o->boundPcId, n);
    }
    return 0;
}

int func_0012E4D0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int texture;
    int size;
    int buffer;

    texture = AtelPopStackInteger(a, ctx);
    size = AtelPopStackInteger(a, ctx);
    buffer = AtelPopStackInteger(a, ctx);
    texture = (int)AtelGetRealVarAdrs(a, texture); /* DEBT(CAST): reuse the operand register until the buffer is resolved */
    func_0014C7F8(AtelGetRealVarAdrs(a, buffer), size, (struct OpTim2 *)texture);
    return 1;
}

int func_0012E568(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int m = AtelPopStackInteger(a, ctx);

    AtelRegistShape(m, AtelGetRealVarAdrs(a, n));
    return m;
}

s32 func_0012E5D8(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    Atel_ClearSprite(v);
    return v;
}

s32 func_0012E610(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteAlpha(second, first);
    return second;
}

int func_0012E670(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteColor(v, b, d, c);
    return v;
}

s32 func_0012E708(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteFlag(second, first);
    return second;
}

s32 func_0012E768(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    func_0014C8D8(second, first);
    return second;
}

int func_0012E7C8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpritePos(v, b, c);
    return v;
}

int func_0012E848(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteScale(v, x, y);
    return v;
}

int func_0012E8C8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);

    if (n < 0) {
        n = 0;
    }
    if (n > 13) {
        n = 13;
    }
    return TkGetControlerAnalog(0, 0, TkGetControlerBindAnalogIndex(0, 0, n));
}

int func_0012E918(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    if (v < 0) {
        v = 0;
    }
    return TkGetControlerAnalog(0, 0, v < 14 ? v : 13);
}

s32 func_0012E958(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx);
}

s32 func_0012E978(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx);
}

int func_0012E998(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f = AtelPopStackFloat(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    ActorState *s = AtelGetPosWorkAdrs(a);
    ActorState *t = AtelGetPosWorkAdrs(o);

    return Math_InRadius(f, s->x - t->x, s->y - t->y, s->z - t->z);
}

int func_0012EA30(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackFloat(a, ctx, AtelGetPosWorkAdrs(a)->contactRadius);
    return func_0012E998(a, op, ctx);
}

int func_0012EA90(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x400000) | (on << 22);
    return on;
}

int func_0012EAF8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *ev = AtelGetCurCtrlWork();
    int x = AtelPopStackInteger(a, ctx);

    ev->h6 = AtelPopStackInteger(a, ctx);
    ev->h4 = x;
    return 1;
}

int func_0012EB68(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    SaveData *r = TkGetSaveEventAddress();
    int k;

    if (n >= 0) {
        if (n > 7) {
            k = 7;
        } else {
            k = n;
        }
    } else {
        k = 0;
    }
    return r->loveParams[k];
}

int func_0012EBC0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    SaveData *p = TkGetSaveEventAddress();
    int k;

    if (i >= 0) {
        if (i > 7) {
            k = 7;
        } else {
            k = i;
        }
    } else {
        k = 0;
    }
    n += p->loveParams[k];
    p->loveParams[k] = n;
    return n;
}

int func_0012EC50(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    SaveData *p = TkGetSaveEventAddress();
    int k;

    if (i >= 0) {
        if (i > 7) {
            k = 7;
        } else {
            k = i;
        }
    } else {
        k = 0;
    }
    n = p->loveParams[k] - n;
    if (n < 0) {
        n = 0;
    }
    p->loveParams[k] = n;
    return n;
}

static inline int Clamp8(int i)
{
    int k;

    if (i >= 0) {
        if (i > 7) {
            k = 7;
        } else {
            k = i;
        }
    } else {
        k = 0;
    }
    return k;
}

int func_0012ECE8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    SaveData *p;

    i = Clamp8(i);
    p = TkGetSaveEventAddress();

    if (v < 0) {
        v = 0;
    }
    p->loveParams[i] = v;
    return i;
}

int func_0012ED78(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *p = TkGetSaveEventAddress();
    u32 v = AtelPopStackInteger(a, ctx);
    int bit = v & 0x1F;
    u32 i = v >> 5;

    if (i < 20) {
        p->loveEventBits[i] &= ~(1U << bit);
    }
    return 1;
}

int func_0012EDF8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *p = TkGetSaveEventAddress();
    u32 v = AtelPopStackInteger(a, ctx);
    int bit = v & 0x1F;
    u32 i = v >> 5;

    if (i < 20) {
        p->loveEventBits[i] |= 1U << bit;
    }
    return 1;
}

int func_0012EE78(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *p = TkGetSaveEventAddress();
    u32 v = AtelPopStackInteger(a, ctx);
    int bit = v & 0x1F;
    u32 i = v >> 5;
    u32 r = 0;

    if (i < 20) {
        r = p->loveEventBits[i] & (1U << bit);
    }
    return r != 0;
}

s32 func_0012EEF0(void)
{
    return MsGetGIL();
}

s32 func_0012EF10(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 _r;
    s32 _m1;
    _r = MsPayGIL(-AtelPopStackInteger(arg0, arg2));
    _m1 = -1;
    return _m1 < _r;
}

s32 func_0012EF40(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 _r;
    s32 _m1;
    _r = MsPayGIL(AtelPopStackInteger(arg0, arg2));
    _m1 = -1;
    return _m1 < _r;
}

s32 func_0012EF70(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    MsSetGIL(AtelPopStackInteger(a, ctx));
    return MsGetGIL();
}

void func_0012EFA0(Actor *a, void *b, ScriptCtx *c, s32 d)
{
    s32 saved0;
    s32 saved1;
    s32 saved2;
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
    saved2 = AtelPopStackInteger(a, c);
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
    AtelPushStackInteger(a, c, saved2);
    func_0012E0A0(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, saved0 | 0x42);
    func_0012A238(a, b, c);
    AtelPushStackInteger(a, c, value4);
    func_0012A4E8(a, b, c);
}

s32 func_0012F208(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_0012A6B0(a, op, ctx);
    AtelPushStackInteger(a, ctx, op->message.window);
    return func_0012E140(a, op, ctx);
}

void func_0012F268(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    func_0012EFA0(a, b, c, 0);
}

s32 func_0012F270(Actor *a, AtelOpState *op)
{
    return func_0012A5D8(a, op);
}

s32 func_0012F290(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_0012F208(a, op, ctx);
}

void func_0012F2B0(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    func_0012EFA0(a, b, c, 8);
}

s32 func_0012F2B8(Actor *a, AtelOpState *op)
{
    return func_0012A5D8(a, op);
}

s32 func_0012F2D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_0012F208(a, op, ctx);
}
