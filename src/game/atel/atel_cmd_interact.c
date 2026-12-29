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
#include "ffx/inventory_ids.h"

enum { MODEL_WEAPON, MODEL_ARMOR };
enum { ANALOG_INPUTS = 14, LOVE_EVENT_WORDS = 20 };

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
    int standby = SndSyncMusicStandby(0);
    int poll = standby | SndIsReadStatus_thunk();

    if (poll != 0) {
        poll = 0;
    } else {
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return poll;
}

int Native_0105_MusicWaitLoaded_Result(void)
{
    return SndSyncMusicStandby(0);
}

int Native_0106_Snd3dSetVar(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    /* DEBT(CAST): AtelVarRef adds a saved register and 16 bytes of stack. */
    sptr params = AtelPopStackInteger(a, ctx);
    int sep = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);
    Snd3dWork *sound;

    params = (sptr)AtelGetRealVarAdrs(a, params);
    sound = AtelGetSnd3dWork(slot);
    sound->sep = sep;
    sound->param = (Snd3dParam *)params;
    return 1;
}

int Native_0107_Snd3dSetActorSource(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int actorId = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);
    Snd3dWork *sound = AtelGetSnd3dWork(slot);

    if (sound->param) {
        sound->param->flags |= ATEL_SOUND_ACTOR;
        sound->source.actorId = actorId;
    }
    return 1;
}

int Native_0108_Snd3dSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float x, y, z;
    int setEnd, slot;
    Snd3dWork *sound;

    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    setEnd = AtelPopStackInteger(a, ctx);
    slot = AtelPopStackInteger(a, ctx);
    sound = AtelGetSnd3dWork(slot);

    if (sound->param != 0) {
        sound->param->flags &= ~ATEL_SOUND_ACTOR;
        if (setEnd) {
            sound->source.pos.end[0] = x;
            sound->source.pos.end[1] = y;
            sound->source.pos.end[2] = z;
        } else {
            sound->source.pos.start[0] = x;
            sound->source.pos.start[1] = y;
            sound->source.pos.start[2] = z;
        }
    }
    return 1;
}

int Native_010a_Snd3dStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int slot = AtelPopStackInteger(a, ctx);
    Snd3dWork *sound = AtelGetSnd3dWork(slot);

    if (sound->sep) {
        SndSepStop(sound->sep);
        AtelClearSnd3dWork(slot);
    }
    return 1;
}

s32 Native_0109_Snd3dCalc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);
    Snd3dWork *sound = AtelGetSnd3dWork(slot);

    if (sound->sep != 0) {
        AtelCalcSound(sound, 1);
    }
    return 1;
}

s32 Native_010d_ImportantSetIndexed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 index = AtelPopStackInteger(a, ctx);

    /* The range starts with the primers but extends beyond the alphabet. */
    if (index < SLOT_EMPTY) {
        TkMsImportantSet(index + ITEM_PRIMER_FIRST);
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
    int initialValue = AtelPopStackInteger(a, ctx);
    int cancelDigit = AtelPopStackInteger(a, ctx);
    int initialDigit = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(id);

    window->initialDigit = initialDigit;
    window->cancelDigit = cancelDigit;
    window->initialValue = initialValue;
    return id;
}

s32 Native_0110_MsgGetInputValue(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int window = AtelPopStackInteger(a, ctx);

    return TOGetMessageInputValue(window);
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

int Native_0114_SetWaterOverride(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *game = AtelGetCurCtrlWork();
    int water = AtelPopStackInteger(a, ctx);
    int override = AtelPopStackInteger(a, ctx);
    int inWater = 0;
    int overrideWater = 1;

    if (water) {
        inWater = 1;
    }
    game->flags.init.inWater = inWater;
    if (!override) {
        overrideWater = 0;
    }
    game->flags.init.overrideWater = overrideWater;
    return overrideWater;
}

int Native_0115_BgSepSetWaterKickEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *flags = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~ATEL_CTRL_WATER_KICK) | (on << ATEL_CTRL_WATER_KICK_SHIFT);
    return on;
}

s32 Native_0116_WorkerQueueOneCycle(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    worker->flags34.b.queuedCycles = 1;
    return workerId;
}

s32 Native_0118_WorkerQueueTwoCycles(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    worker->flags34.b.queuedCycles = 2;
    return workerId;
}

s32 Native_0117_WorkerQueueCyclePropagate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    worker->flags34.b.propagateCycle = 1;
    worker->flags34.b.queuedCycles = 1;
    return workerId;
}

s32 Native_0119_ChrGetEquipModel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int requested = AtelPopStackInteger(a, ctx);
    int slot;

    if (requested >= MODEL_WEAPON) {
        if (requested > MODEL_ARMOR) {
            slot = MODEL_ARMOR;
        } else {
            slot = requested;
        }
    } else {
        slot = MODEL_WEAPON;
    }
    return AtelGetElemId(a->boundPcId, slot);
}

int Native_01ba_ChrGetEquipModel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int requested = AtelPopStackInteger(a, ctx);
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);
    int slot;

    if (requested >= MODEL_WEAPON) {
        slot = requested;
        if (slot > MODEL_ARMOR) {
            slot = MODEL_ARMOR;
        }
    } else {
        slot = MODEL_WEAPON;
    }
    if (worker->boundPcId < ATEL_PC_COUNT) {
        return AtelGetElemId(worker->boundPcId, slot);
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
    /* DEBT(CAST): AtelVarRef exchanges texture and size between s2 and s3. */
    texture = (sptr)AtelGetRealVarAdrs(a, texture);
    AtelSetupShape(AtelGetRealVarAdrs(a, buffer), size, (struct OpTim2 *)texture);
    return 1;
}

int Native_011b_SpriteShow(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int shapeVar = AtelPopStackInteger(a, ctx);
    int sprite = AtelPopStackInteger(a, ctx);

    AtelRegistShape(sprite, AtelGetRealVarAdrs(a, shapeVar));
    return sprite;
}

s32 Native_011c_SpriteHide(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 sprite = AtelPopStackInteger(a, ctx);

    Atel_ClearSprite(sprite);
    return sprite;
}

s32 Native_011d_SpriteSetAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 alpha = AtelPopStackInteger(a, ctx);
    s32 sprite = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteAlpha(sprite, alpha);
    return sprite;
}

int Native_0129_SpriteSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    /* Script order is red, blue, green. The renderer takes RGB. */
    int green = AtelPopStackInteger(a, ctx);
    int blue = AtelPopStackInteger(a, ctx);
    int red = AtelPopStackInteger(a, ctx);
    int sprite = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteColor(sprite, red, green, blue);
    return sprite;
}

s32 Native_012a_SpriteSetFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 flag = AtelPopStackInteger(a, ctx);
    s32 sprite = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteFlag(sprite, flag);
    return sprite;
}

s32 Native_011e_SpriteSetBrightness(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 brightness = AtelPopStackInteger(a, ctx);
    s32 sprite = AtelPopStackInteger(a, ctx);

    AtelSetShapeBrightness(sprite, brightness);
    return sprite;
}

int Native_011f_SpriteSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    int sprite = AtelPopStackInteger(a, ctx);

    Atel_SetSpritePos(sprite, x, y);
    return sprite;
}

int Native_0120_SpriteSetScale(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int sprite = AtelPopStackInteger(a, ctx);

    Atel_SetSpriteScale(sprite, x, y);
    return sprite;
}

int Native_0121_PadGetBoundAnalog(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int button = AtelPopStackInteger(a, ctx);

    if (button < 0) {
        button = 0;
    }
    if (button >= ANALOG_INPUTS) {
        button = ANALOG_INPUTS - 1;
    }
    return TkGetControlerAnalog(0, 0, TkGetControlerBindAnalogIndex(0, 0, button));
}

int Native_0122_PadGetAnalog(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int input = AtelPopStackInteger(a, ctx);

    if (input < 0) {
        input = 0;
    }
    return TkGetControlerAnalog(0, 0, input < ANALOG_INPUTS ? input : ANALOG_INPUTS - 1);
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
    float radius = AtelPopStackFloat(a, ctx);
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);
    ActorState *self = AtelGetPosWorkAdrs(a);
    ActorState *other = AtelGetPosWorkAdrs(worker);

    return Math_InRadius(radius, self->x - other->x, self->y - other->y, self->z - other->z);
}

int Native_0127_WorkerInTouchRange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackFloat(a, ctx, AtelGetPosWorkAdrs(a)->contactRadius);
    return Native_0128_WorkerInRadius(a, op, ctx);
}

int Native_012b_SetInteractLoveParamEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *flags = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~ATEL_CTRL_INTERACT_LOVE) | (on << ATEL_CTRL_INTERACT_LOVE_SHIFT);
    return on;
}

int Native_012c_SetInteractLoveParamGain(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *ev = AtelGetCurCtrlWork();
    int femaleGain = AtelPopStackInteger(a, ctx);

    ev->maleLoveGain = AtelPopStackInteger(a, ctx);
    ev->femaleLoveGain = femaleGain;
    return 1;
}

static inline int ClampLoveParamIndex(int pcId)
{
    int index;

    if (pcId >= 0) {
        if (pcId >= ATEL_PC_COUNT) {
            index = ATEL_PC_COUNT - 1;
        } else {
            index = pcId;
        }
    } else {
        index = 0;
    }
    return index;
}

int Native_012d_GetLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);
    SaveData *save = TkGetSaveEventAddress();

    return save->loveParams[ClampLoveParamIndex(pcId)];
}

int Native_012e_AddLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int amount = AtelPopStackInteger(a, ctx);
    int pcId = AtelPopStackInteger(a, ctx);
    SaveData *save = TkGetSaveEventAddress();
    int index = ClampLoveParamIndex(pcId);

    amount += save->loveParams[index];
    save->loveParams[index] = amount;
    return amount;
}

int Native_012f_SubLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int amount = AtelPopStackInteger(a, ctx);
    int pcId = AtelPopStackInteger(a, ctx);
    SaveData *save = TkGetSaveEventAddress();
    int index = ClampLoveParamIndex(pcId);

    amount = save->loveParams[index] - amount;
    if (amount < 0) {
        amount = 0;
    }
    save->loveParams[index] = amount;
    return amount;
}

int Native_0130_SetLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int amount = AtelPopStackInteger(a, ctx);
    int pcId = AtelPopStackInteger(a, ctx);
    SaveData *save;

    pcId = ClampLoveParamIndex(pcId);
    save = TkGetSaveEventAddress();

    if (amount < 0) {
        amount = 0;
    }
    save->loveParams[pcId] = amount;
    return pcId;
}

int Native_0131_ClearEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *save = TkGetSaveEventAddress();
    u32 eventId = AtelPopStackInteger(a, ctx);
    int bit = eventId & 0x1F;
    u32 word = eventId >> 5;

    if (word < LOVE_EVENT_WORDS) {
        save->loveEventBits[word] &= ~(1U << bit);
    }
    return 1;
}

int Native_0239_SetEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *save = TkGetSaveEventAddress();
    u32 eventId = AtelPopStackInteger(a, ctx);
    int bit = eventId & 0x1F;
    u32 word = eventId >> 5;

    if (word < LOVE_EVENT_WORDS) {
        save->loveEventBits[word] |= 1U << bit;
    }
    return 1;
}

int Native_0238_GetEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *save = TkGetSaveEventAddress();
    u32 eventId = AtelPopStackInteger(a, ctx);
    int bit = eventId & 0x1F;
    u32 word = eventId >> 5;
    u32 mask = 0;

    if (word < LOVE_EVENT_WORDS) {
        mask = save->loveEventBits[word] & (1U << bit);
    }
    return mask != 0;
}

s32 Native_0135_GetGil(void)
{
    return MsGetGIL();
}

/* MsPayGIL returns -1 on failure. Comparing against a local preserves the
 * signed slt in both handlers, where result >= 0 generates nor and srl. */
s32 Native_0136_GiveGil(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 amount = AtelPopStackInteger(a, ctx);
    s32 result = MsPayGIL(-amount);
    s32 failure = -1;

    return failure < result;
}

s32 Native_0137_PayGil(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 result;
    s32 failure;
    s32 amount = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTracePayGil, MsGetGIL(), amount);
    result = MsPayGIL(amount);
    ATEL_TRACE(g_AtelTracePayGilResult, MsGetGIL(), result);
    failure = -1;
    return failure < result;
}

s32 Native_0138_SetGil(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int amount = AtelPopStackInteger(a, ctx);

    MsSetGIL(amount);
    return MsGetGIL();
}

/* Repack the shorthand number prompt into the standard window operations. */
void Atel_MsgNumberInputStart(Actor *a, void *op, ScriptCtx *ctx, s32 flags)
{
    s32 openFlags;
    s32 cancelDigit;
    s32 initialValue;
    s32 x, y, alignment;
    s32 message;
    s32 window;
    s32 initialDigit;

    openFlags = flags;
    alignment = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    x = AtelPopStackInteger(a, ctx);
    cancelDigit = AtelPopStackInteger(a, ctx);
    initialDigit = AtelPopStackInteger(a, ctx);
    initialValue = AtelPopStackInteger(a, ctx);
    message = AtelPopStackInteger(a, ctx);
    window = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, x);
    AtelPushStackInteger(a, ctx, y);
    AtelPushStackInteger(a, ctx, alignment);
    Native_0065_MsgSetPos(a, op, ctx);
    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, 0);
    Native_0066_MsgSetStyle(a, op, ctx);
    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, message);
    Native_0064_MsgSetText(a, op, ctx);
    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, 0);
    Native_009d_MsgSetFlags(a, op, ctx);

    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, initialDigit);
    AtelPushStackInteger(a, ctx, cancelDigit);
    AtelPushStackInteger(a, ctx, initialValue);
    Native_010f_MsgSetNumberInput(a, op, ctx);
    AtelPushStackInteger(a, ctx, window);
    AtelPushStackInteger(a, ctx, openFlags | ATEL_MSG_INPUT | ATEL_MSG_CHOICE);
    Native_006a_MsgOpen(a, op, ctx);
    AtelPushStackInteger(a, ctx, window);
    Native_007d_MsgSelect(a, op, ctx);
}

s32 Atel_MsgNumberInputResult(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Native_007d_MsgSelect_Result(a, op, ctx);
    AtelPushStackInteger(a, ctx, op->message.window);
    return Native_0110_MsgGetInputValue(a, op, ctx);
}

void Native_0139_MsgNumberInput(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_MsgNumberInputStart(a, op, ctx, 0);
}

s32 Native_0139_MsgNumberInput_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_0139_MsgNumberInput_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Atel_MsgNumberInputResult(a, op, ctx);
}

void Native_013a_MsgNumberInputEx(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_MsgNumberInputStart(a, op, ctx, ATEL_MSG_RECT);
}

s32 Native_013a_MsgNumberInputEx_Poll(Actor *a, AtelOpState *op)
{
    return Native_007d_MsgSelect_Poll(a, op);
}

s32 Native_013a_MsgNumberInputEx_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Atel_MsgNumberInputResult(a, op, ctx);
}
