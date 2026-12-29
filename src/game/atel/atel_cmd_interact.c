/* tu_058 0x12dd60-0x12f2f8: low; unk_12DD60 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. The main groups: 3D sounds at a
 * point or at an actor (played by atel_snd3d.c), 2D sprites made from event textures, the affection values and event
 * bits in the save data, and gil. The last functions open a message window in which the player enters a number, and
 * return that number. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTracePayGil[];
extern const char g_AtelTracePayGilResult[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void Native_0105_MusicWaitLoaded(void) {
}

int Native_0105_MusicWaitLoaded_Poll(void)
{
    int a = SndSyncMusicStandby(0);
    int r = a | SndIsReadStatus_thunk();

    if (r != 0) {
        r = 0;
    } else {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return r;
}

int Native_0105_MusicWaitLoaded_Result(void)
{
    return SndSyncMusicStandby(0);
}

int Native_0106_Snd3dSetVar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    sptr o = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int k = AtelPopStackInteger(a, ctx);
    Snd3dWork *r;

    o = (sptr)AtelGetRealVarAdrs(a, o); /* DEBT(CAST): the operand variable also holds its resolved address, 14 off with two variables */
    r = AtelGetSnd3dWork(k);
    r->sep = v;
    r->param = (Snd3dParam *)o;
    return 1;
}

int Native_0107_Snd3dSetActorSource(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    Snd3dWork *e = AtelGetSnd3dWork(AtelPopStackInteger(a, ctx));

    if (e->param) {
        e->param->flags |= ATEL_SOUND_ACTOR;
        e->source.actorId = n;
    }
    return 1;
}

int Native_0108_Snd3dSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_010a_Snd3dStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    Snd3dWork *e = AtelGetSnd3dWork(n);

    if (e->sep) {
        SndSepStop(e->sep);
        AtelClearSnd3dWork(n);
    }
    return 1;
}

s32 Native_0109_Snd3dCalc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Snd3dWork *p = AtelGetSnd3dWork(AtelPopStackInteger(a, ctx));

    if (p->sep != 0) {
        AtelCalcSound(p, 1);
    }
    return 1;
}

s32 Native_010d_ImportantSetIndexed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 v = AtelPopStackInteger(a, ctx);

    if (v < 0xFF) {
        TkMsImportantSet(v + 0xA004);
        return 1;
    }
    return 0;
}

s32 Native_010e_GetAlbhedFlg(void)
{
    return TOGetAlbhedFlg();
}

int Native_010f_MsgSetNumberInput(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

s32 Native_0110_MsgGetInputValue(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return TOGetMessageInputValue(AtelPopStackInteger(a, ctx));
}

s32 Native_0111_PartyPushMembers(void)
{
    return AtelPushMember();
}

s32 Native_0112_PartyPopMembers(void)
{
    return AtelPopMember();
}

s32 Native_0113_PartyHasBackup(void)
{
    return AtelIsPartyBackupValid();
}

int Native_0114_CtrlSetByte2Bits(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int t = 0;
    int r = 1;

    if (x) {
        t = 1;
    }
    g->flags.init.inWater = t;
    if (!y) {
        r = 0;
    }
    g->flags.init.overrideWater = r;
    return r;
}

int Native_0115_BgSepSetWaterKickEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x80000) | (on << 19);
    return on;
}

s32 Native_0116_WorkerQueueOneCycle(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.b.queuedCycles = 1;
    return v;
}

s32 Native_0118_WorkerQueueTwoCycles(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.b.queuedCycles = 2;
    return v;
}

s32 Native_0117_WorkerQueueCyclePropagate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);
    Actor *e = AtelGetBasicWork(v);

    e->flags34.b.propagateCycle = 1;
    e->flags34.b.queuedCycles = 1;
    return v;
}

s32 Native_0119_ChrGetEquipModel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int Native_01ba_ChrGetEquipModel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_011a_LoadEventTexList(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    sptr texture;
    int size;
    int buffer;

    texture = AtelPopStackInteger(a, ctx);
    size = AtelPopStackInteger(a, ctx);
    buffer = AtelPopStackInteger(a, ctx);
    texture = (sptr)AtelGetRealVarAdrs(a, texture); /* DEBT(CAST): the operand variable also holds its resolved address, 6 off with two variables */
    AtelSetupShape(AtelGetRealVarAdrs(a, buffer), size, (struct OpTim2 *)texture);
    return 1;
}

int Native_011b_SpriteShow(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int m = AtelPopStackInteger(a, ctx);

    AtelRegistShape(m, AtelGetRealVarAdrs(a, n));
    return m;
}

s32 Native_011c_SpriteHide(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    Atel_ClearSprite(v);
    return v;
}

s32 Native_011d_SpriteSetAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteAlpha(second, first);
    return second;
}

int Native_0129_SpriteSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteColor(v, b, d, c);
    return v;
}

s32 Native_012a_SpriteSetFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteFlag(second, first);
    return second;
}

s32 Native_011e_SpriteSetBrightness(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);
    s32 second = AtelPopStackInteger(a, ctx);

    AtelSetShapeBrightness(second, first);
    return second;
}

int Native_011f_SpriteSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpritePos(v, b, c);
    return v;
}

int Native_0120_SpriteSetScale(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteScale(v, x, y);
    return v;
}

int Native_0121_PadGetBindFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);

    if (n < 0) {
        n = 0;
    }
    if (n > 13) {
        n = 13;
    }
    return TkGetControlerAnalog(0, 0, TkGetControlerBindAnalogIndex(0, 0, n));
}

int Native_0122_PadGetAnalog(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    if (v < 0) {
        v = 0;
    }
    return TkGetControlerAnalog(0, 0, v < 14 ? v : 13);
}

s32 Native_0123_Echo(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx);
}

s32 Native_0124_Echo(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return AtelPopStackInteger(a, ctx);
}

int Native_0128_WorkerInRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float f = AtelPopStackFloat(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    ActorState *s = AtelGetPosWorkAdrs(a);
    ActorState *t = AtelGetPosWorkAdrs(o);

    return Math_InRadius(f, s->x - t->x, s->y - t->y, s->z - t->z);
}

int Native_0127_WorkerInTouchRange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackFloat(a, ctx, AtelGetPosWorkAdrs(a)->contactRadius);
    return Native_0128_WorkerInRadius(a, op, ctx);
}

int Native_012b_SetInteractLoveParamEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x400000) | (on << 22);
    return on;
}

int Native_012c_SetInteractLoveParamGain(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *ev = AtelGetCurCtrlWork();
    int x = AtelPopStackInteger(a, ctx);

    ev->maleLoveGain = AtelPopStackInteger(a, ctx);
    ev->femaleLoveGain = x;
    return 1;
}

int Native_012d_GetLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int Native_012e_AddLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_012f_SubLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_0130_SetLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_0131_ClearEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_0239_SetEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_0238_GetEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

s32 Native_0135_GetGil(void)
{
    return MsGetGIL();
}

s32 Native_0136_GiveGil(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 _r;
    s32 _m1;
    _r = MsPayGIL(-AtelPopStackInteger(arg0, arg2));
    _m1 = -1;
    return _m1 < _r;
}

s32 Native_0137_PayGil(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 _r;
    s32 _m1;
    s32 amount = AtelPopStackInteger(arg0, arg2);

    ATEL_TRACE(g_AtelTracePayGil, MsGetGIL(), amount);
    _r = MsPayGIL(amount);
    ATEL_TRACE(g_AtelTracePayGilResult, MsGetGIL(), _r);
    _m1 = -1;
    return _m1 < _r;
}

s32 Native_0138_SetGil(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    MsSetGIL(AtelPopStackInteger(a, ctx));
    return MsGetGIL();
}

void Atel_MsgNumberInputStart(Actor *a, void *b, ScriptCtx *c, s32 d)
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
    AtelPushStackInteger(a, c, saved2);
    Native_010f_MsgSetNumberInput(a, b, c);
    AtelPushStackInteger(a, c, value4);
    AtelPushStackInteger(a, c, saved0 | 0x42);
    Native_006a_MsgOpen(a, b, c);
    AtelPushStackInteger(a, c, value4);
    Native_007d_MsgSelect(a, b, c);
}

s32 Atel_MsgNumberInputResult(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Native_007d_MsgSelect_Result(a, op, ctx);
    AtelPushStackInteger(a, ctx, op->message.window);
    return Native_0110_MsgGetInputValue(a, op, ctx);
}

void Native_0139_MsgNumberInput(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_MsgNumberInputStart(a, b, c, 0);
}

s32 Native_0139_MsgNumberInput_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_0139_MsgNumberInput_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Atel_MsgNumberInputResult(a, op, ctx);
}

void Native_013a_MsgNumberInputEx(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_MsgNumberInputStart(a, b, c, 8);
}

s32 Native_013a_MsgNumberInputEx_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_013a_MsgNumberInputEx_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Atel_MsgNumberInputResult(a, op, ctx);
}
