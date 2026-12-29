/* tu_060 0x12f740-0x135510: low; unk_12F740 (config/tu_map.tsv) */
/* The largest block of Atel script functions of table 0, which the script interpreter calls by opcode. It covers
 * minimap, foot sounds, music and voice, map objects, movies, rumble, captured monsters, learned commands and
 * settings for the end of a battle. Longer ones give a field reward (item, key item, equipment, gil) with its
 * message, build choice texts, and read the Al Bhed primer letters from all saves on a memory card. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_expansion.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/globals.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_screens.h"

/* Message operands shared by the reward and learned-command windows. */
enum {
    FIELD_TEXT_EQUIPMENT = 0x4016, FIELD_TEXT_KEY_ITEM = 0x4017,
    FIELD_TEXT_ONE_ITEM = 0x4018, FIELD_TEXT_MANY_ITEMS = 0x4019,
    FIELD_TEXT_GIL = 0x401a, FIELD_TEXT_EMPTY = 0x401d,
    FIELD_TEXT_LEARNED = 0x401e, FIELD_TEXT_RIKKU = 0x202c
};
enum { FIELD_MSG_CENTER = 4, FIELD_CHOICE_CODE = 0x10, FIELD_CHOICE_COUNT_SHIFT = 8 };
enum { REWARD_WAIT_MESSAGE, REWARD_AFTER_MESSAGE, REWARD_DONE };
enum { EQUIPMENT_CHECK_SPACE, EQUIPMENT_DONE };
enum { EQUIPMENT_OVERFLOW_MENU = 0x10001 };
#define FIELD_REWARD_SOUND 0x80000026
#define MINIMAP_OVERRIDE 0x80000000U

enum { STICK_CENTER = 0x80, SOUND_MAX_VOLUME = 0x7f };
enum { SOUND_SIGNED_MIN = -128, SOUND_SIGNED_MAX = 127, PITCH_LOW_MAX = 255 };

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceSaveIndex[];
extern const char g_AtelTraceCrossPlay[];
extern const char g_AtelTraceNoPlayMusic[];
extern const char g_AtelTracePlayMusic[];
extern const char g_AtelTraceMusicFadeOut[];
extern const char g_AtelTraceBindDivider[];
extern const char g_AtelTraceBindError[];
extern const char g_AtelTraceAttach[];
extern const char g_AtelTraceClearItem[];
extern const char g_AtelTraceChangeWakka[];
extern const char g_AtelTraceNoWakka[];
extern const char g_AtelTraceCardMode[];
extern const char g_AtelTraceCardUnregistered[];
extern const char g_AtelTraceCardUnformatted[];
extern const char g_AtelTraceCardCacheEntry[];
extern const char g_AtelTraceCardNoEntry[];
extern const char g_AtelTraceCardCheck[];
extern const char g_AtelTraceCardNoFile[];
extern const char g_AtelTraceCardFileExists[];
extern const char g_AtelTraceCardErrorFile[];
extern const char g_AtelTraceCardError[];
extern const char g_AtelTraceCardNoDir[];
extern const char g_AtelTraceCardOpenError[];
extern const char g_AtelTraceCardOpen[];
extern const char g_AtelTraceCardNotFound[];
extern const char g_AtelTraceKeepBattlePos[];
extern const char g_AtelTraceBindEffect[];
extern const char g_AtelTraceBindEffectOn[];
extern const char g_AtelTraceBindEffectOff[];
extern const char g_AtelTraceNoResetMotion[];
extern const char g_AtelTraceSeekModule[];
extern const char g_AtelTraceSeekVoice[];
extern const char g_AtelTraceSeekSector[];
extern const char g_AtelTraceEffectLevel[];
extern const char g_AtelTraceEffectError[];
extern const char g_AtelTraceHamonOn[];
extern const char g_AtelTraceHamonOff[];
extern const char g_AtelTraceHamonWave[];
extern const char g_AtelTraceHamonInit[];
extern const char g_AtelTraceHamonColor[];
extern const char g_AtelTraceHamonLimit[];
extern const char g_AtelTraceHalfTurn[];
extern const char g_AtelTraceSummonMask[];
extern const char g_AtelTraceSummonId[];
extern const char g_AtelTraceSummonInvalid[];
extern const char g_AtelTraceAlreadyLearned[];
extern const char g_AtelTraceLearnCommand[];
extern const char g_AtelTraceChangeBattleField[];
extern const char g_AtelTraceClearOtakaraItems[];
extern const char g_AtelTraceEquipWakka[];
extern const char g_AtelTraceMatchesSave[];
extern const char g_AtelTraceSummonCurrentMask[];
extern const char g_AtelTraceSummonTotalMask[];
extern const char g_AtelTraceSummonMaskBit[];
extern const char g_AtelTraceSummonState[];
extern const char g_AtelTraceChoiceData[];
extern const char g_AtelTraceChoiceList[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_013e_WorkerSetRunInBattleEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.runInBattleEnd = on;
    return on;
}

#ifdef FFX_MSG_EARLY
#define ATEL_MACRO_SECTION(id) EE_PROTO(u16 *(*)(int), MacroDic_Section)(id HOST_ONLY(, 0))
#else
#define ATEL_MACRO_SECTION(id) MacroDic_Section(id, TkGetSaveConfigEnglish())
#endif

u8 *Native_013f_MacroDicText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int section = AtelPopStackInteger(a, ctx);
    u16 *offsets = ATEL_MACRO_SECTION(section);

    /* Each entry has a second text offset for hiragana. */
    entry *= 2;
    if (AtelGetSaveConfigHiragana()) {
        entry++;
    }
    return (u8 *)offsets + offsets[entry];
}


/* Only enabled rows get a selector. AtelSetUpMesWin reads their count
 * from the high byte of the message options. */
int Native_0140_MsgBuildChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    char selector[16];
    int enabledMask;
    int previous;
    int dstVar;
    char *dst;
    AtelVarRef entries;
    int count;
    int section;
    u16 *offsets;
    int i;
    int choices = 0;

    dstVar = AtelPopStackInteger(a, ctx);
    previous = -1;
    entries.id = AtelPopStackInteger(a, ctx);
    enabledMask = AtelPopStackInteger(a, ctx);
    count = AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx); /* unused second argument */
    section = AtelPopStackInteger(a, ctx);
    dst = AtelGetRealVarAdrs(a, dstVar);
    entries.integer = AtelGetRealVarAdrs(a, entries.id);
    dst[0] = 0;
    offsets = ATEL_MACRO_SECTION(section);
    strcat(dst, g_AtelChoiceTextPrefixCode);
    for (i = 0; i < count; i++) {
        int entry = *entries.integer++ * 2;
        int enabled;
        char *label;

        if (AtelGetSaveConfigHiragana()) {
            entry++;
        }
        label = (char *)offsets + offsets[entry];
        enabled = (enabledMask >> i) & 1;
        if (enabled != previous) {
            if (enabled != 0) {
                strcat(dst, g_AtelChoiceEnabledColorCode);
            } else {
                strcat(dst, g_AtelChoiceDisabledColorCode);
            }
        }
        previous = enabled;
        if (enabled != 0) {
            selector[0] = FIELD_CHOICE_CODE;
            selector[1] = choices + '0';
            selector[2] = 0;
            strcat(dst, selector);
            choices++;
        }
        strcat(dst, label);
        if (i < count - 1) {
            strcat(dst, g_AtelChoiceNewlineCode);
        }
    }
    strcat(dst, g_AtelChoiceEndColorCode);
    return choices << FIELD_CHOICE_COUNT_SHIFT;
}

int Native_0142_BitIndex(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int ordinal = AtelPopStackInteger(a, ctx);
    int mask = AtelPopStackInteger(a, ctx);
    int found = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if ((mask >> i) & 1) {
            if (found == ordinal) {
                return i;
            }
            found++;
        }
    }
    return 0;
}

s32 Native_0143_BgSepFadeOut(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float step;
    s32 duration;

    duration = AtelPopStackInteger(a, ctx);
    if (duration == 0)
    {
        step = -1.0f;
    }
    else
    {
        step = -1.0f / ((float) duration * 0.5f);
    }
    AtelSetSnd3dVolumeDiffRatio(step);
    AtelBGSepFade(duration, 0);
    return duration;
}

s32 Native_0144_BgSepFadeIn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float step;
    s32 duration;

    duration = AtelPopStackInteger(a, ctx);
    if (duration == 0)
    {
        step = 1.0f;
    }
    else
    {
        step = 1.0f / ((float) duration * 0.5f);
    }
    AtelSetSnd3dVolumeDiffRatio(step);
    AtelBGSepFade(duration, SOUND_MAX_VOLUME);
    return duration;
}

s32 Native_0145_MinimapSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 y = AtelPopStackInteger(a, ctx);
    s32 x = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetPos(x, y);
    return 1;
}

s32 Native_0146_MinimapSetSize(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 size = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetSize(size);
    return size;
}

u32 Native_0147_MinimapSetOwnMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 marker = AtelPopStackInteger(a, ctx);

    if (marker != 0) {
        marker |= MINIMAP_OVERRIDE;
    }
    a->guideMapFlagsOverride = marker;
    return marker;
}

int Native_0148_MinimapSetMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int workerId = AtelPopStackInteger(a, ctx);
    int marker = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    if (marker) {
        marker |= MINIMAP_OVERRIDE;
    }
    worker->guideMapFlagsOverride = marker;
    return marker;
}

int Native_0149_MinimapSetCtrlTopMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();

    ctrl->flags.init.minimapCtrlTop = on;
    return on;
}

int Native_014a_SetBattleEndStatus(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int target = AtelPopStackInteger(a, ctx);
    int resource = AtelPopStackInteger(a, ctx);
    int status = AtelPopStackInteger(a, ctx);

    AtelSetEncountBattleEndStatus(status, resource, target);
    return status;
}

s32 Native_014b_SndSetFoot3d(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 enabled = AtelPopStackInteger(a, ctx) != 0;

    if (a->boundPcId != ATEL_PC_NONE) {
        SndSetFoot3dStatus(a->boundPcId, enabled);
    }
    return enabled;
}

int Native_014c_SndSetFoot3dSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);

    if (enabled) {
        enabled = 1;
    }
    SndSetFoot3dStatus(slot, enabled);
    return enabled;
}

s32 Native_014d_GetMaxLoveParamIndex(void)
{
    return AtelGetMaxLoveParamIndex();
}

float Native_014e_GetAngleFromCenter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int y;
    int x;
    int deadZone;
    float ang;

    y = AtelPopStackInteger(a, ctx);
    x = AtelPopStackInteger(a, ctx);
    deadZone = AtelPopStackInteger(a, ctx);
    y -= STICK_CENTER;
    x -= STICK_CENTER;
    if (x * x + y * y < deadZone * deadZone) {
        return 0.0f;
    }
    ang = CIatan2((float)y, (float)x);
    if (ang == 0.0f) {
        ang = 0.000001f; /* Reserve zero for positions inside the dead zone. */
    }
    return ang;
}

int Native_014f_AngleDiffWithin(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float target = AtelPopStackFloat(a, ctx);
    float angle = AtelPopStackFloat(a, ctx);
    float tolerance = AtelPopStackFloat(a, ctx);

    if (Math_MinAbs(Math_WrapAngle(angle - target), tolerance) < tolerance) {
        return 1;
    }
    return 0;
}

s32 Native_0150_SndFoot3dOn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 1);
    return 1;
}

s32 Native_0151_SndFoot3dOnSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetFoot3dStatus(slot, 1);
    return 1;
}

s32 Native_0152_SndFoot3dOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 0);
    return 0;
}

s32 Native_0153_SndFoot3dOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetFoot3dStatus(slot, 0);
    return 0;
}

s32 Native_0154_SndFootOn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetFootStatus(a->boundPcId, 1);
    return 1;
}

s32 Native_0156_SndFootOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetFootStatus(a->boundPcId, 0);
    return 1;
}

s32 Native_0155_SndFootOnSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetFootStatus(slot, 1);
    return 1;
}

s32 Native_0157_SndFootOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetFootStatus(slot, 0);
    return 1;
}

s32 Native_0162_SndKinuOn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetKinuStatus(a->boundPcId, 1);
    return 1;
}

s32 Native_0164_SndKinuOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetKinuStatus(a->boundPcId, 0);
    return 1;
}

s32 Native_0163_SndKinuOnSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetKinuStatus(slot, 1);
    return 1;
}

s32 Native_0165_SndKinuOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);

    SndSetKinuStatus(slot, 0);
    return 1;
}

s32 Native_01ff_FootSoundOn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Native_0154_SndFootOn(a, op, ctx);
    Native_0162_SndKinuOn(a, op, ctx);
    return 1;
}

int Native_0200_FootSoundOnChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int pcId = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, pcId);
    Native_0155_SndFootOnSlot(a, op, ctx);
    AtelPushStackInteger(a, ctx, pcId);
    Native_0163_SndKinuOnSlot(a, op, ctx);
    return 1;
}

s32 Native_0201_FootSoundOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Native_0156_SndFootOff(a, op, ctx);
    Native_0164_SndKinuOff(a, op, ctx);
    return 1;
}

int Native_0202_FootSoundOffChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int pcId = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, pcId);
    Native_0157_SndFootOffSlot(a, op, ctx);
    AtelPushStackInteger(a, ctx, pcId);
    Native_0165_SndKinuOffSlot(a, op, ctx);
    return 1;
}

/* Keep the reward data for the swap menu only if the new equipment did not fit. */
void Native_015b_GiveEventReward(Actor *a, AtelOpState *st, ScriptCtx *ctx)
{
    u8 *name;
    int full;
    u16 equipment;
    s32 rewardId;
    s32 win;
    u8 *text;
    EvGameState *ctrl;

    full = 0;
    equipment = 0;
    SndSepPlaySimple(FIELD_REWARD_SOUND);
    ctrl = AtelGetCurCtrlWork();
    ctrl->flags.w |= ATEL_CTRL_REWARD_MESSAGE;
    rewardId = AtelPopStackInteger(a, ctx);
    win = AtelPopStackInteger(a, ctx);
    MsFieldItemGet(rewardId);
    TOSetMacroCommandBaseType(win, 0, 0);
    TOSetMacroCommandBaseType(win, 1, 1);
    text = TkBtlEndGetText(FIELD_TEXT_EMPTY);
    if (btlgetdata.itemCount != 0) {
        TkMsGetRomItem(btlgetdata.itemIds[0], &name);
        TOSetMacroCommandNumber(win, 1, btlgetdata.quantities[0]);
        if (btlgetdata.quantities[0] == 1) {
            text = TkBtlEndGetText(FIELD_TEXT_ONE_ITEM);
        } else {
            text = TkBtlEndGetText(FIELD_TEXT_MANY_ITEMS);
        }
        MsSaveItemUse(btlgetdata.itemIds[0], btlgetdata.quantities[0]);
    }
    if (btlgetdata.hasKeyItem != 0) {
        name = MsImportantName(btlgetdata.keyItemId);
        text = TkBtlEndGetText(FIELD_TEXT_KEY_ITEM);
        TkMsImportantSet(btlgetdata.keyItemId);
    }
    if (btlgetdata.equipmentCount != 0) {
        equipment = btlgetdata.equipmentIds[0];
        text = TkBtlEndGetText(FIELD_TEXT_EQUIPMENT);
        /* one variable for the result and the flag, as in the original; a separate test gives sltiu instead of the branch (31 off) */
        full = MsAddEquipment(MsGetSaveWeapon(equipment, &name));
        if (full != 0) {
            full = 0;
        } else {
            full = 1;
        }
    }
    if (btlgetdata.gil != 0) {
        TOSetMacroCommandNumber(win, 1, btlgetdata.gil);
        text = TkBtlEndGetText(FIELD_TEXT_GIL);
        MsPayGIL(-btlgetdata.gil);
    }
    TOSetMacroCommandNumber(win, 0, (sptr)name);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, MENU_SCREEN_W / 2);
    AtelPushStackInteger(a, ctx, MENU_SCREEN_H / 2);
    AtelPushStackInteger(a, ctx, FIELD_MSG_CENTER);
    Native_0065_MsgSetPos(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_0066_MsgSetStyle(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, (sptr)text);
    Native_015a_MsgSetTextRaw(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_009d_MsgSetFlags(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_006a_MsgOpen(a, st, ctx);
    st->reward.window = win;
    st->reward.equipment = equipment;
    st->reward.inventoryFull = full;
    st->reward.phase = REWARD_WAIT_MESSAGE;
    st->reward.wait = 1;
    if (full == 0) {
        MsBtlGetInit();
    }
    Atel_UcResume();
    AtelGetMesWinWork(win)->flags |= ATEL_MSG_WAIT;
}

int Native_015b_GiveEventReward_Poll(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int poll = 0;
    int messagePoll = Native_0084_MsgWaitEx_Poll(a, op);

    switch (op->reward.phase) {
    case REWARD_WAIT_MESSAGE:
        if (messagePoll & ATEL_POLL_DONE) {
            op->reward.phase = REWARD_AFTER_MESSAGE;
        }
        break;
    case REWARD_AFTER_MESSAGE:
        if (op->reward.inventoryFull != 0) {
            Sg_MenuSetReserve(EQUIPMENT_OVERFLOW_MENU);
        }
        op->reward.phase = REWARD_DONE;
        break;
    case REWARD_DONE:
        poll = ATEL_POLL_DONE;
        break;
    }
    return poll;
}

int Native_015b_GiveEventReward_Result(void)
{
    EvGameState *ev = AtelGetCurCtrlWork();

    ev->flags.w &= ~ATEL_CTRL_REWARD_MESSAGE;
    Atel_UcResume();
    return 1;
}

int Native_015c_SetFootKickStay(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    TkSndSetFootKickStay(enabled);
    return enabled;
}

s32 Native_015f_ImportantSet(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 itemId = AtelPopStackInteger(a, ctx);

    TkMsImportantSet(itemId);
    return itemId;
}

s32 Native_0161_ImportantReset(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 itemId = AtelPopStackInteger(a, ctx);

    TkMsImportantClear(itemId);
    return itemId;
}

int Native_0160_ImportantGet(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int itemId = AtelPopStackInteger(a, ctx);

    return MsImportantGet(itemId);
}

s32 Native_0168_MusicPlayFast(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 track = AtelPopStackInteger(a, ctx);

    SndMusicPlayFast(track);
    return track;
}

s32 Native_0169_MusicSetMute(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 mute = AtelPopStackInteger(a, ctx);
    s32 track = AtelPopStackInteger(a, ctx);

    SndMusicMuteSet(track, mute);
    return 1;
}

s32 Native_016a_MusicVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 volume = AtelPopStackInteger(a, ctx);
    s32 track = AtelPopStackInteger(a, ctx);

    SndMusicVolumeDirect(track, volume);
    return volume;
}

int Native_017f_CurMusicVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);
    int track = AtelGetMusicNumber();

    if (track >= 0) {
        SndMusicVolumeDirect(track, volume);
    }
    return track;
}

int Native_016b_MusicVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);
    int track = AtelPopStackInteger(a, ctx);

    SndMusicVolumeTranslate(track, duration, volume);
    return volume;
}

int Native_0180_CurMusicVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);
    int track = AtelGetMusicNumber();

    if (track >= 0) {
        SndMusicVolumeTranslate(track, duration, volume);
    }
    return track;
}

int Native_016e_SetMapMarkerPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *save = TkGetSaveEventAddress();
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);

    save->itemMap.x = x;
    save->itemMap.y = y;
    return 1;
}

int Native_016f_BackupEventJump(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *save = TkGetSaveEventAddress();
    int entry = AtelPopStackInteger(a, ctx);

    save->resume.entry = entry;
    save->resume.eventId = AtelGetNowEventJumpId();
    ATEL_TRACE(g_AtelTraceSaveIndex, AtelGetNowEventJumpId(), entry);
    TkBackupEventJump(save);
    return entry;
}

int Native_0170_BackupEventJump(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *save = TkGetSaveEventAddress();
    int entry = AtelPopStackInteger(a, ctx);
    int eventId = AtelPopStackInteger(a, ctx);

    save->resume.entry = entry;
    save->resume.eventId = eventId;
    ATEL_TRACE(g_AtelTraceSaveIndex, eventId, entry);
    TkBackupEventJump(save);
    return entry;
}

int Native_0171_CharRestoreHp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int character = AtelPopStackInteger(a, ctx);
    PartySlot *p = MsGetSavePlayerPtr(character);

    p->recoveryBattles = 0;
    if ((u32)p->hp > (u32)p->maxHp) {
        return p->hp;
    }
    p->hp = p->maxHp;
    return p->maxHp;
}

int Native_0172_CharRestoreMp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int character = AtelPopStackInteger(a, ctx);
    PartySlot *p = MsGetSavePlayerPtr(character);

    if ((u32)p->mp > (u32)p->maxMp) {
        return p->mp;
    }
    p->mp = p->maxMp;
    return p->hp; /* The script gets HP after restoring MP. */
}

int Native_0177_WorkerSetRunInBattle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorFlags *f = &a->flags34.b;
    int on = AtelPopStackInteger(a, ctx) != 0;

    f->runInBattle = on;
    if (on) {
        f->runInBattleEnd = 1;
    }
    return on;
}

int Native_0178_GetEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    return AtelGetEffectFlag(bit);
}

void Native_0179_WaitEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    op->args.v0 = bit;
}

int Native_0179_WaitEffectFlag_Poll(Actor *a, AtelOpState *op) {
    return AtelGetEffectFlag(op->args.v0) ? ATEL_POLL_DONE | ATEL_POLL_CONTINUE : 0;
}

int Native_017a_SetEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    AtelSetEffectFlag(bit);
    return bit;
}

int Native_017b_ClearEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    AtelClearEffectFlag(bit);
    return bit;
}

int Native_017c_MusicMultiStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(track);
    SndMusicMultiStart(track);
    AtelRegistMusicNumber(track);
    return 1;
}

int Native_017d_MusicMultiStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int track = AtelPopStackInteger(a, ctx);

    SndMusicMultiStart(track);
    AtelRegistMusicNumber(track);
    return 1;
}

int Native_017e_MusicCrossStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int duration = AtelPopStackInteger(a, ctx);
    int track = AtelPopStackInteger(a, ctx);

    if (SndGetNowPlayMusic() >= 0) {
        ATEL_TRACE(g_AtelTraceCrossPlay, track);
        SndMusicCrossStart(track, duration);
    } else {
        ATEL_TRACE(g_AtelTraceNoPlayMusic);
        ATEL_TRACE(g_AtelTracePlayMusic, track);
        SndMusicReplayPointClear(track);
        SndMusicStart(track);
    }
    AtelRegistMusicNumber(track);
    return 1;
}

static inline int ClampTempo(int requested) {
    int tempo;

    if (requested >= SOUND_SIGNED_MIN) {
        if (requested > SOUND_SIGNED_MAX) {
            tempo = SOUND_SIGNED_MAX;
        } else {
            tempo = requested;
        }
    } else {
        tempo = SOUND_SIGNED_MIN;
    }
    return tempo;
}

int Native_0184_MusicTempoDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int tempo = AtelPopStackInteger(a, ctx);

    SndMusicTempoDirect(ClampTempo(tempo));
    return 1;
}

int Native_0185_MusicTempoTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int tempo = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);

    SndMusicTempoTranslate(duration, ClampTempo(tempo));
    return 1;
}

/* iMusicPitchDirect and iMusicPitchTranslate pack a signed high byte
 * and an unsigned low byte into a single 16-bit pitch. */
int Native_0186_MusicPitchDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int low = AtelPopStackInteger(a, ctx);
    int high = AtelPopStackInteger(a, ctx);

    if (low < 0) {
        low = 0;
    }
    if (high < SOUND_SIGNED_MIN) {
        high = SOUND_SIGNED_MIN;
    }
    if (low > PITCH_LOW_MAX) {
        low = PITCH_LOW_MAX;
    }
    if (high > SOUND_SIGNED_MAX) {
        high = SOUND_SIGNED_MAX;
    }
    SndMusicPitchDirect(high, low);
    return 1;
}

int Native_0187_MusicPitchTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int low = AtelPopStackInteger(a, ctx);
    int high = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);

    if (low < 0) {
        low = 0;
    }
    if (high < SOUND_SIGNED_MIN) {
        high = SOUND_SIGNED_MIN;
    }
    if (low > PITCH_LOW_MAX) {
        low = PITCH_LOW_MAX;
    }
    if (high > SOUND_SIGNED_MAX) {
        high = SOUND_SIGNED_MAX;
    }
    SndMusicPitchTranslate(duration, high, low);
    return duration;
}

int Native_0188_MusicFadeOut(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int duration = AtelPopStackInteger(a, ctx);
    int track;

    ATEL_TRACE(g_AtelTraceMusicFadeOut, AtelGetMusicNumber(), duration);
    if (duration <= 0) {
        track = AtelGetMusicNumber();
        SndMusicStop(track);
        SndMusicClear(track);
        AtelRegistMusicNumber(ATEL_MUSIC_NONE);
    } else if (AtelGetMusicNumber() >= 0) {
        SndMusicVolumeFadeOut(AtelGetMusicNumber(), duration);
        AtelRegistMusicNumber(ATEL_MUSIC_NONE);
    }
    return duration;
}

int Native_01f8_MusicFadeOutTrack(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int duration = AtelPopStackInteger(a, ctx);
    int track = AtelPopStackInteger(a, ctx);
    int current;

    ATEL_TRACE(g_AtelTraceMusicFadeOut, track, duration);
    if (duration <= 0) {
        current = AtelGetMusicNumber();
        SndMusicStop(current);
        SndMusicClear(current);
    } else if (track >= 0) {
        SndMusicVolumeFadeOut(track, duration);
    }
    return duration;
}

void Native_0189_SetMapIdPage(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int page = AtelPopStackInteger(a, ctx);

    AtelSetMapIdPage(page);
}

int Native_0189_SetMapIdPage_Poll(void) {
    return ATEL_POLL_DONE;
}

int Native_018a_SetEffectFlags2Bit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    AtelSetEffectFlags2Bit(bit);
    return bit;
}

int Native_018b_ClearEffectFlags2Bit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int bit = AtelPopStackInteger(a, ctx);

    AtelClearEffectFlags2Bit(bit);
    return bit;
}

int Native_018c_SfxPitchDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int low = AtelPopStackInteger(a, ctx);
    int high = AtelPopStackInteger(a, ctx);
    int sound = AtelPopStackInteger(a, ctx);

    SndSePitchDirect(sound, high, low);
    return 1;
}

int Native_018d_SfxPitchTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int low = AtelPopStackInteger(a, ctx);
    int high = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);
    int sound = AtelPopStackInteger(a, ctx);

    SndSePitchTranslate(sound, duration, high, low);
    return 1;
}

int Native_018e_VoiceVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(volume);
    SndVagStreamVolumeDirect(volume);
    return 0;
}

int Native_018f_VoiceVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int volume = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(volume);
    SndVagStreamVolumeTranslate(duration, volume);
    return 0;
}

int Native_0190_VoicePanDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pan = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(pan);
    SndVagStreamPanDirect(pan);
    return 0;
}

int Native_0191_VoicePanTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pan = AtelPopStackInteger(a, ctx);
    int duration = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(pan);
    SndVagStreamPanTranslate(duration, pan);
    return 0;
}

void Native_0192_SetInteractionRadiusBonus(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *g = AtelGetCurCtrlWork();

    g->interactionRadiusBonus = AtelPopStackFloat(a, ctx);
}

int Native_0194_SetAlternatePortrait(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int portrait = AtelPopStackInteger(a, ctx);

    AtelSetAlternatePortrait(portrait);
    return portrait;
}

int Native_0195_WaitEffectStateZero_Poll(void) {
    return AtelGetEffectState() ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

int Native_0196_FpBindAttached(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int effectId = AtelPopStackInteger(a, ctx);

    switch (a->bindingType) {
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelBindFp(a, effectId, a->bindingId);
#ifdef FFX_TARGET_SEP28
        break;
    default:
        printf(g_AtelTraceBindDivider);
        printf(g_AtelTraceBindError);
        printf(g_AtelTraceBindDivider);
#endif
    }
    return 1;
}

int Native_0198_AttachAnimDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int loop = AtelPopStackInteger(a, ctx);
    int animation = AtelPopStackInteger(a, ctx);
    int objectId = AtelPopStackInteger(a, ctx);

    if (a->bindingType != ATEL_BIND_DOBJ) {
        return 0;
    }
    yiAttachAnimDObj(objectId, animation, loop);
    return 1;
}

int Native_0199_AttachAnimOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int loop = AtelPopStackInteger(a, ctx);
    int animation = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, animation);
        AtelPushStackInteger(a, ctx, loop);
        return Native_0198_AttachAnimDobj(a, op, ctx);
    }
    return 0;
}

int Native_01c9_DisposeAnimDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int animation = AtelPopStackInteger(a, ctx);
    int objectId = AtelPopStackInteger(a, ctx);

    yiDisposeAnimDObj(objectId, animation);
    return 1;
}

int Native_01c8_DisposeAnimOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int animation = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, animation);
        return Native_01c9_DisposeAnimDobj(a, op, ctx);
    }
    return 0;
}

int Native_019a_AttachChrDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int element = AtelPopStackInteger(a, ctx);
    int unused = AtelPopStackInteger(a, ctx);
    int objectId = AtelPopStackInteger(a, ctx);

    /* The binding always follows the invoking actor's character. */
    if (a->character != 0) {
        ATEL_TRACE(g_AtelTraceAttach);
        yiAttachChrDObj(objectId, (sptr)a->character, element);
    }
    return 1;
}

int Native_019b_AttachChrOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int element = AtelPopStackInteger(a, ctx);
    int unused = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->bindingId);
    AtelPushStackInteger(a, ctx, unused);
    AtelPushStackInteger(a, ctx, element);
    return Native_019a_AttachChrDobj(a, op, ctx);
}

int Native_019c_GetSubTitleIfVoiceOn(void) {
    SaveMenu *menu = MsGetSaveMenu();
    int subtitles = 0;

    if ((menu->options.flags >> SAVE_OPTION_VOICE) & 1) {
        subtitles = (menu->options.flags >> SAVE_OPTION_SUBTITLE) & 1;
    }
    return subtitles;
}

int Native_019f_IsCtrlRunning(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int controller = AtelPopStackInteger(a, ctx);

    return Atel_CtrlRunning(controller);
}

int Native_019e_IsCtrl0Running(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, ATEL_EVENT_CTRL);
    return Native_019f_IsCtrlRunning(a, op, ctx);
}

int Native_01a1_DobjSetMimeParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Vec4 params;
    float w = AtelPopStackFloat(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int objectId = AtelPopStackInteger(a, ctx);

    params.x = x;
    params.y = y;
    params.z = z;
    params.w = w;
    yiSetMIMeParamDObj(objectId, &params);
    return 1;
}

int Native_01a2_DobjSetMimeParam3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return Native_01a1_DobjSetMimeParam(a, op, ctx);
}

int Native_01a3_DobjSetMimeParam2(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    return Native_01a1_DobjSetMimeParam(a, op, ctx);
}

int Native_01a4_DobjSetMimeParam1(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    return Native_01a1_DobjSetMimeParam(a, op, ctx);
}

int Native_01a5_TexSwapSetFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frame = AtelPopStackInteger(a, ctx);
    int swapId = AtelPopStackInteger(a, ctx);

    yiTexSwapSetFrame(swapId, frame);
    return 1;
}

/* Fill empty party slots in character ID order, skipping active members. */
int Native_01a6_PartyFillSlots(void) {
    int party[ATEL_PARTY_SIZE];
    int available = 0;
    int i;
    int candidate;

    MsGetSavePartyMember(&party[0], &party[1], &party[2]);
    for (i = 0; i < ATEL_PC_COUNT; i++) {
        if (MsGetSavePlyJoin(i) == 1) {
            available |= 1 << i;
        }
    }
    for (i = 0; i < ATEL_PARTY_SIZE; i++) {
        if (party[i] != SLOT_EMPTY) {
            available &= ~(1 << party[i]);
        }
    }
    candidate = 0;
    i = 0;
    do {
        if (party[i] == SLOT_EMPTY) {
            if (available == 0) {
                break;
            }
            for (;; candidate++) {
                if ((available >> candidate) & 1) {
                    party[i] = candidate;
                    available &= ~(1 << candidate);
                    candidate++;
                    break;
                }
            }
        }
        i++;
    } while (i < ATEL_PARTY_SIZE);
    MsSetSavePartyMember(party[0], party[1], party[2]);
    return 1;
}

void Native_01a7_BtlGet(Actor *a, AtelOpState *st, ScriptCtx *ctx)
{
    u8 *equipmentNames[2];
    u16 equipment = 0;
    s32 full = 0;
    int rewardId = AtelPopStackInteger(a, ctx);

    MsFieldItemGet(rewardId);
    if (btlgetdata.itemCount != 0) {
        MsSaveItemUse(btlgetdata.itemIds[0], btlgetdata.quantities[0]);
    }
    if (btlgetdata.hasKeyItem != 0) {
        TkMsImportantSet(btlgetdata.keyItemId);
    }
    if (btlgetdata.equipmentCount != 0) {
        equipment = btlgetdata.equipmentIds[0];
        /* one variable for the result and the flag, as in the original; a separate test gives sltiu instead of the branch (35 off) */
        full = MsAddEquipment(MsGetSaveWeapon(equipment, &equipmentNames[0]));
        if (full != 0) {
            full = 0;
        } else {
            full = 1;
        }
    }
    if (btlgetdata.gil != 0) {
        MsPayGIL(-btlgetdata.gil);
    }
    st->reward.equipment = equipment;
    st->reward.phase = EQUIPMENT_CHECK_SPACE;
    st->reward.inventoryFull = full;
    if (full == 0) {
        ATEL_TRACE(g_AtelTraceClearItem);
        MsBtlGetInit();
    }
}

int Native_01a7_BtlGet_Poll(Actor *a, AtelOpState *op) {
    int poll = 0;
    u16 phase = op->reward.phase;

    if (op->reward.inventoryFull == 0) {
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    } else {
        switch (phase) {
        case EQUIPMENT_CHECK_SPACE:
            Sg_MenuSetReserve(EQUIPMENT_OVERFLOW_MENU);
            phase = EQUIPMENT_DONE;
            break;
        case EQUIPMENT_DONE:
            poll = ATEL_POLL_DONE;
            break;
        }
    }
    op->reward.phase = phase;
    return poll;
}

int Native_01a7_BtlGet_Result(Actor *a, AtelOpState *op) {
    if (op->reward.inventoryFull != 0) {
        ATEL_TRACE(g_AtelTraceClearItem);
        MsBtlGetInit();
    }
    return 1;
}

int Native_01a8_GetChrKills(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int character = AtelPopStackInteger(a, ctx);

    return MsGetSavePlayerPtr(character)->kills;
}

int Native_01a9_GetChrBattles(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int character = AtelPopStackInteger(a, ctx);

    return MsGetSavePlayerPtr(character)->battles;
}

int Native_01aa_GetChrKnockouts(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int character = AtelPopStackInteger(a, ctx);

    return MsGetSavePlayerPtr(character)->knockouts;
}

int Native_01ab_GetBattleCount(void) {
    return MsGetSaveBattleCount();
}

int Native_01ac_GetMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int monster = AtelPopStackInteger(a, ctx);

    return MsGetMonsterCapture(monster);
}

int Native_01ad_AddMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int monster = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(monster, 1);
}

int Native_01ae_RemoveMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int monster = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(monster, -1);
}

int Native_01af_AddMonsterCaptureN(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int count = AtelPopStackInteger(a, ctx);
    int monster = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(monster, count);
}

int Native_01b0_MovieSetTexture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flags = AtelPopStackInteger(a, ctx);
    int movie = AtelPopStackInteger(a, ctx);

    Atel_SetMovieTexture(movie, flags);
    return movie;
}

int Native_01b1_MovieRelease(void) {
    AtelReleaseMovie();
    return 1;
}

int Native_01b2_GetItemCount(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int itemId = AtelPopStackInteger(a, ctx);

    return MsGetSaveItemNum(itemId);
}

int Native_01b4_IsShoutVoiceRead(void) {
    return TkSndIsReadVagVoice() != 0;
}

int Native_01b5_TextureVideoPlay(void) {
    return AtelMovieStartPlay();
}

int Native_01b6_EquipHasUnmarked(void) {
    return MsEquipmentHasUnmarked() != 0;
}

int Native_01b7_ChangeWeaponWakka(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int changed = 0;
    int rewardId = AtelPopStackInteger(a, ctx);

    if (MsEquipmentHasUnmarked()) {
        MsChangeWeaponWakka(rewardId);
        ATEL_TRACE(g_AtelTraceChangeWakka, rewardId);
        changed = 1;
    } else {
        ATEL_TRACE(g_AtelTraceNoWakka);
    }
    return changed;
}

int Native_01b8_EquipMarkFirst(void) {
    return MsEquipmentMarkFirst(1);
}

int Native_01b9_EquipUnmarkFirst(void) {
    return MsEquipmentMarkFirst(0);
}

int Native_01bb_GetMusicPlayState(void) {
    return SndMusicPlayStatus(0);
}

int Native_01bc_SetForcePlaceId(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int placeId = AtelPopStackInteger(a, ctx);

    AtelSetForcePlaceId(placeId);
    return 1;
}

int Native_01bd_SetWaterBattleEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int effect = AtelPopStackInteger(a, ctx);

    AtelSetWaterBattleEffect(effect);
    return 1;
}

int Native_01be_GetWaterBattleEffect(void) {
    return AtelGetWaterBattleEffect();
}

int Native_01bf_SetNotAuronPatchFlag(void) {
    AtelSetNotAuronPatchFlag();
    return 1;
}

int Native_01c0_SetEffectParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    enum { EFFECT_PARAMS = 4 };
    int value = AtelPopStackInteger(a, ctx);
    int requested = AtelPopStackInteger(a, ctx);
    int index;

    if (requested >= 0) {
        if (requested >= EFFECT_PARAMS) {
            index = EFFECT_PARAMS - 1;
        } else {
            index = requested;
        }
    } else {
        index = 0;
    }
    AtelSetEffectParam(index, value);
    return value;
}

int Native_01c1_MovieStopKeepBuffers(void) {
    AtelMovieStopKeepBuffers();
    return 1;
}

int Native_01c2_MovieLoad(void) {
    AtelMovieReload();
    return 1;
}

int Native_01c3_SetBattleEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int status = AtelPopStackInteger(a, ctx);

    AtelSetBattleEnd(status);
    return status;
}

int Native_01c4_SetDispatchBattleEndSignals(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    AtelSetDispatchBattleEndSignals(enabled);
    return enabled;
}

int Native_0227_SetDispatchBattleEndSignals(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_01c4_SetDispatchBattleEndSignals(a, op, ctx);
}

enum DictionaryPhase {
    DICT_START, DICT_WAIT_IDLE, DICT_RETRY, DICT_GET_INFO, DICT_WAIT_INFO,
    DICT_FIRST_DIR, DICT_WAIT_DIR, DICT_NEXT_DIR, DICT_FIND_FILE, DICT_WAIT_FILE,
    DICT_OPEN, DICT_WAIT_OPEN, DICT_SEEK, DICT_WAIT_SEEK, DICT_READ, DICT_WAIT_READ,
    DICT_CLOSE, DICT_WAIT_CLOSE, DICT_FINISH
};
enum DictionaryResult {
    DICT_NO_CARD = 0, DICT_NOT_FOUND = 2, DICT_NO_SPACE = 3,
    DICT_CAN_SAVE = 4, DICT_INTERRUPTED = 5, DICT_SCAN_COMPLETE = 6
};
enum {
    DICT_CHECK_SPACE = 1, DICT_RETRIES = 4, DICT_SLOT_WORDS = 4,
    SAVE_FILE_COUNT = 99, SAVE_CARD_PS2 = 2, SAVE_OPEN_READ = 1, SAVE_REQUIRED_KB = 26
};
enum { CARD_CHANGED = -1, CARD_UNFORMATTED = -2, CARD_NO_ENTRY = -4 };

/* The same command either checks space for a save or merges the Al Bhed
 * letters from every save on one card. Suppress pause and reset during I/O. */
void Native_01c5_AlBhedDictionary(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *game = AtelGetCurCtrlWork();
    int mode;
    int port;

    game->f210.w &= ~ATEL_INPUT_READY;
    mode = AtelPopStackInteger(a, ctx);
    port = AtelPopStackInteger(a, ctx);
    ATEL_TRACE(g_AtelTraceCardMode, mode);
    op->card.port = port;
    op->card.mode = mode;
    op->card.phase = DICT_START;
    op->card.dictionary = 0;
    op->card.slot = 0;
    op->card.found = 0;
    op->card.result = DICT_NOT_FOUND;
    op->card.firstAttempt = 1;
    op->card.retries = DICT_RETRIES;
    TkMcSetExecPort(port);
}

extern s32 g_AtelCardType;
extern s32 g_AtelCardFreeKB;
extern s32 g_AtelCardFormatted;
extern s32 g_AtelCardFileHandle;
extern s32 g_AtelCardDictionaryBuf;


extern s32 g_AtelCardSlotUsedMask[DICT_SLOT_WORDS];
extern McTblGetDir g_AtelCardDirEntry;
extern char g_MenuSaveFilePath[];

/* A pending request yields with its wait phase saved in op. Completed
 * stages can run the next step immediately, including skipping empty slots. */
static inline int AlBhedDictionary_Step(AtelOpState *op, int phase, int poll)
{
    s32 infoResult;
    s32 dirEntries;
    s32 files;
    s32 position;
    s32 bytesRead;
    s32 closeResult;

    switch (phase) {
    case DICT_START:
        op->card.phase = DICT_WAIT_IDLE;
        /* fallthrough */
    case DICT_WAIT_IDLE:
        if (MenuSave_McSync(1, 0, 0) != 0) {
            op->card.phase = DICT_GET_INFO;
            return AlBhedDictionary_Step(op, DICT_GET_INFO, poll);
        }
        break;
    case DICT_RETRY:
        op->card.retries = DICT_RETRIES;
        op->card.phase = DICT_GET_INFO;
        /* fallthrough */
    case DICT_GET_INFO:
        g_AtelCardType = 0;
        g_AtelCardFreeKB = 0;
        g_AtelCardFormatted = 0;
        if (TkMcGetInfo(TkMcGetExecPort(), &g_AtelCardType, &g_AtelCardFreeKB, &g_AtelCardFormatted) != 0) {
            op->card.phase = DICT_WAIT_IDLE;
            break;
        }
        op->card.phase = DICT_WAIT_INFO;
        /* fallthrough */
    case DICT_WAIT_INFO: {
        int sync = MenuSave_McSync(1, 0, &infoResult);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            if ((s8)(--op->card.retries) < 0) {
                if (op->card.slot != 0) {
                    op->card.result = DICT_INTERRUPTED;
                } else {
                    op->card.result = DICT_NO_CARD;
                }
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            op->card.phase = DICT_RETRY;
        }
        switch (infoResult) {
        case CARD_UNFORMATTED:
            if (op->card.mode == DICT_CHECK_SPACE) {
                op->card.result = DICT_CAN_SAVE;
            } else {
                ATEL_TRACE(g_AtelTraceCardUnregistered);
                op->card.result = DICT_NOT_FOUND;
            }
            if (g_AtelCardType != SAVE_CARD_PS2) {
                op->card.result = DICT_NO_CARD;
            }
            return AlBhedDictionary_Step(op, DICT_FINISH, poll);
        case CARD_CHANGED:
            if (op->card.firstAttempt == 0) {
                op->card.result = DICT_INTERRUPTED;
                if (g_AtelCardType != SAVE_CARD_PS2) {
                    op->card.result = DICT_NO_CARD;
                }
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            /* fallthrough */
        case 0:
            op->card.firstAttempt = 0;
            if (g_AtelCardFormatted == 0) {
                if (op->card.mode == DICT_CHECK_SPACE) {
                    if (g_AtelCardType != SAVE_CARD_PS2) {
                        op->card.result = DICT_NO_CARD;
                    } else {
                        op->card.result = DICT_CAN_SAVE;
                    }
                } else {
                    ATEL_TRACE(g_AtelTraceCardUnformatted);
                    if (g_AtelCardType != SAVE_CARD_PS2) {
                        op->card.result = DICT_NO_CARD;
                    } else {
                        op->card.result = DICT_NOT_FOUND;
                    }
                }
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            if (g_AtelCardType != SAVE_CARD_PS2) {
                op->card.result = DICT_NO_CARD;
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            if (op->card.mode == DICT_CHECK_SPACE && g_AtelCardFreeKB >= TkCdSizeKBCached()) {
                op->card.result = DICT_CAN_SAVE;
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            op->card.slot = 0;
            op->card.phase = DICT_FIRST_DIR;
            return AlBhedDictionary_Step(op, DICT_FIRST_DIR, poll);
        default:
            if (op->card.slot != 0) {
                op->card.result = DICT_INTERRUPTED;
            } else {
                op->card.result = DICT_NO_CARD;
            }
            return AlBhedDictionary_Step(op, DICT_FINISH, poll);
        }
    }
    case DICT_FIRST_DIR: {
        int i;
        for (i = 0; i < DICT_SLOT_WORDS; i++) {
            g_AtelCardSlotUsedMask[i] = 0;
        }
        TkMcMakePath(g_AtelCardPathBuf, g_MenuSaveFilePath);
        if (TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = DICT_WAIT_DIR;
            return AlBhedDictionary_Step(op, DICT_WAIT_DIR, poll);
        }
        op->card.phase = DICT_RETRY;
        break;
    }
    case DICT_NEXT_DIR:
        if (TkMcGetDir(g_AtelCardPathBuf, 1, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = DICT_WAIT_DIR;
            return AlBhedDictionary_Step(op, DICT_WAIT_DIR, poll);
        }
        op->card.phase = DICT_RETRY;
        break;
    case DICT_WAIT_DIR: {
        int sync = MenuSave_McSync(1, 0, &dirEntries);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
            break;
        }
        if (dirEntries == 1) {
            int slot = TkParseLast2Digits(g_AtelCardDirEntry.name);
            ATEL_TRACE(g_AtelTraceCardCacheEntry, slot);
            /* EE variable shifts already use the low five bits, like the
             * same slot scan in tk_save.c. Explicit masks add two andi. */
            g_AtelCardSlotUsedMask[slot / 32] |= 1U << (slot HOST_ONLY(& 31));
            op->card.phase = DICT_NEXT_DIR;
            return AlBhedDictionary_Step(op, DICT_NEXT_DIR, poll);
        }
        if (dirEntries == 0) {
            op->card.phase = DICT_FIND_FILE;
            return AlBhedDictionary_Step(op, DICT_FIND_FILE, poll);
        }
        ATEL_TRACE(g_AtelTraceCardNoEntry);
        op->card.phase = DICT_RETRY;
        break;
    }
    case DICT_FIND_FILE: {
        int slot;
        if (op->card.slot >= SAVE_FILE_COUNT) {
            op->card.result = DICT_SCAN_COMPLETE;
            return AlBhedDictionary_Step(op, DICT_FINISH, poll);
        }
        slot = op->card.slot;
        if (!((g_AtelCardSlotUsedMask[slot / 32] >> (slot HOST_ONLY(& 31))) & 1)) {
            op->card.slot = slot + 1;
            return AlBhedDictionary_Step(op, DICT_FIND_FILE, poll);
        }
        TkMcMakeFilePath(g_AtelCardPathBuf, g_MenuSaveFilePath, slot);
        ATEL_TRACE(g_AtelTraceCardCheck, g_AtelCardPathBuf);
        if (TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = DICT_WAIT_FILE;
            return AlBhedDictionary_Step(op, DICT_WAIT_FILE, poll);
        }
        op->card.phase = DICT_RETRY;
        break;
    }
    case DICT_WAIT_FILE: {
        int sync = MenuSave_McSync(1, 0, &files);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
        }
        if (files == 0) {
            ATEL_TRACE(g_AtelTraceCardNoFile);
            op->card.phase = DICT_FIND_FILE;
            op->card.slot++;
            break;
        }
        if (files == 1) {
            ATEL_TRACE(g_AtelTraceCardFileExists);
            if (g_AtelCardDirEntry.size == sizeof(SaveFile)) {
                if (op->card.mode == DICT_CHECK_SPACE) {
                    op->card.result = DICT_CAN_SAVE;
                    return AlBhedDictionary_Step(op, DICT_FINISH, poll);
                }
                op->card.phase = DICT_OPEN;
                return AlBhedDictionary_Step(op, DICT_OPEN, poll);
            }
            /* Overwriting a malformed file reclaims its rounded-up size. */
            if (op->card.mode == DICT_CHECK_SPACE &&
                g_AtelCardFreeKB + (int)((g_AtelCardDirEntry.size + 1023) >> 10) >= SAVE_REQUIRED_KB) {
                op->card.result = DICT_CAN_SAVE;
                return AlBhedDictionary_Step(op, DICT_FINISH, poll);
            }
            ATEL_TRACE(g_AtelTraceCardErrorFile);
            op->card.phase = DICT_FIND_FILE;
            op->card.slot++;
            break;
        }
        if (files == CARD_NO_ENTRY) {
            ATEL_TRACE(g_AtelTraceCardNoDir);
            op->card.phase = DICT_FIND_FILE;
            op->card.slot++;
            break;
        }
        ATEL_TRACE(g_AtelTraceCardError);
        op->card.phase = DICT_RETRY;
        break;
    }
    case DICT_OPEN:
        if (TkMcOpen(g_AtelCardPathBuf, SAVE_OPEN_READ) == 0) {
            ATEL_TRACE(g_AtelTraceCardOpen, g_AtelCardPathBuf);
            op->card.phase = DICT_WAIT_OPEN;
            return AlBhedDictionary_Step(op, DICT_WAIT_OPEN, poll);
        }
        ATEL_TRACE(g_AtelTraceCardOpenError, g_AtelCardPathBuf);
        op->card.phase = DICT_RETRY;
        break;
    case DICT_WAIT_OPEN: {
        int sync = MenuSave_McSync(1, 0, &g_AtelCardFileHandle);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
        }
        if (g_AtelCardFileHandle < 0) {
            op->card.phase = DICT_FIND_FILE;
            op->card.slot++;
        }
        /* Even a failed open proceeds to the seek in the original handler. */
        op->card.phase = DICT_SEEK;
        return AlBhedDictionary_Step(op, DICT_SEEK, poll);
    }
    case DICT_SEEK:
        if (TkMcSeek(g_AtelCardFileHandle, offsetof(SaveFile, body.menu.alBhedFlags), 0) != 0) {
            op->card.phase = DICT_RETRY;
            break;
        }
        op->card.phase = DICT_WAIT_SEEK;
        return AlBhedDictionary_Step(op, DICT_WAIT_SEEK, poll);
    case DICT_WAIT_SEEK: {
        int sync = MenuSave_McSync(1, 0, &position);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
        }
        if (position != offsetof(SaveFile, body.menu.alBhedFlags)) {
            op->card.phase = DICT_RETRY;
            break;
        }
        op->card.phase = DICT_READ;
        return AlBhedDictionary_Step(op, DICT_READ, poll);
    }
    case DICT_READ:
        if (TkMcRead(g_AtelCardFileHandle, &g_AtelCardDictionaryBuf, sizeof(g_AtelCardDictionaryBuf)) != 0) {
            op->card.phase = DICT_RETRY;
            break;
        }
        op->card.phase = DICT_WAIT_READ;
        return AlBhedDictionary_Step(op, DICT_WAIT_READ, poll);
    case DICT_WAIT_READ: {
        int sync = MenuSave_McSync(1, 0, &bytesRead);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
            break;
        }
        if (bytesRead != sizeof(g_AtelCardDictionaryBuf)) {
            op->card.phase = DICT_RETRY;
            break;
        }
        op->card.phase = DICT_CLOSE;
        return AlBhedDictionary_Step(op, DICT_CLOSE, poll);
    }
    case DICT_CLOSE:
        if (TkMcClose(g_AtelCardFileHandle) != 0) {
            op->card.phase = DICT_RETRY;
            break;
        }
        op->card.phase = DICT_WAIT_CLOSE;
        return AlBhedDictionary_Step(op, DICT_WAIT_CLOSE, poll);
    case DICT_WAIT_CLOSE: {
        int sync = MenuSave_McSync(1, 0, &closeResult);
        if (sync == 0) {
            break;
        }
        if (sync < 0) {
            op->card.phase = DICT_RETRY;
        }
        if (closeResult == 0) {
            op->card.slot++;
            op->card.dictionary |= g_AtelCardDictionaryBuf;
            op->card.found = 1;
            op->card.phase = DICT_FIND_FILE;
            break;
        }
        op->card.phase = DICT_RETRY;
        break;
    }
    case DICT_FINISH:
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        break;
    }
    return poll;
}

int Native_01c5_AlBhedDictionary_Poll(Actor *a, AtelOpState *op)
{
    return AlBhedDictionary_Step(op, op->card.phase, 0);
}

int Native_01c5_AlBhedDictionary_Result(Actor *a, AtelOpState *op)
{
    EvGameState *game = AtelGetCurCtrlWork();
    int result = op->card.result;

    if (op->card.mode == DICT_CHECK_SPACE) {
        switch (result) {
        case DICT_SCAN_COMPLETE:
            result = DICT_NO_SPACE;
            break;
        case DICT_CAN_SAVE:
            result = DICT_CAN_SAVE;
            break;
        case DICT_NO_CARD:
        case DICT_NOT_FOUND:
        case DICT_INTERRUPTED:
            result = DICT_NO_CARD;
            break;
        }
    } else if (result == DICT_SCAN_COMPLETE) {
        AtelRegistAlbhedDic(op->card.found, op->card.dictionary);
        if (op->card.found == 0) {
            ATEL_TRACE(g_AtelTraceCardNotFound);
            result = DICT_NOT_FOUND;
        }
    }
    game->f210.w |= ATEL_INPUT_READY;
    return result;
}

int Native_01c6_TakeFirstCallFlag(void) {
    return TkTakeFirstCallFlag();
}

int Native_01c7_GetCdSizeKb(void) {
    return TkCdSizeKBCached();
}

int Native_01cb_SetKeepBattlePos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    worker->flags38.raw |= ATEL_KEEP_BATTLE_POS;
    ATEL_TRACE(g_AtelTraceKeepBattlePos, worker->id);
    return 1;
}

int Native_01ca_SetOwnKeepBattlePos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_01cb_SetKeepBattlePos(a, op, ctx);
}

int Native_01cc_GetNowPlayMusic(void) {
    return SndGetNowPlayMusic();
}

int Native_01cd_GetMusicNumber(void) {
    return AtelGetMusicNumber();
}

int Native_01ce_BindEffDrawOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            op_et_bindeff(a->character);
            ATEL_TRACE(g_AtelTraceBindEffect, a->id, a->character);
            op_et_bindeff_draw_on(a->character);
            ATEL_TRACE(g_AtelTraceBindEffectOn, a->id, a->character);
            a->flags38.raw |= ATEL_BIND_EFFECT;
        }
    }
    return 1;
}

int Native_01cf_BindEffDrawOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            op_et_bindeff_draw_off(a->character);
            ATEL_TRACE(g_AtelTraceBindEffectOff, a->id, a->character);
            a->flags38.raw &= ~ATEL_BIND_EFFECT;
        }
    }
    return 1;
}

int Native_0205_BindEffWalkOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, ATEL_EFFECT_WALK);
        }
    }
    return 1;
}

int Native_0206_BindEffWalkOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, ATEL_EFFECT_WALK);
        }
    }
    return 1;
}

int Native_0207_BindEffBreathOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, ATEL_EFFECT_BREATH);
        }
    }
    return 1;
}

int Native_0208_BindEffBreathOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, ATEL_EFFECT_BREATH);
        }
    }
    return 1;
}

int Native_0209_BindEffWaterOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, ATEL_EFFECT_WATER);
        }
    }
    return 1;
}

int Native_020a_BindEffWaterOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, ATEL_EFFECT_WATER);
        }
    }
    return 1;
}

int Native_01df_SetKeepBattleMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    if (worker->bindingType == ATEL_BIND_CHARACTER) {
        ATEL_TRACE(g_AtelTraceNoResetMotion, worker->id);
        worker->flags38.raw |= ATEL_KEEP_BATTLE_MOTION;
    }
    return 1;
}

int Native_01d0_SetOwnKeepBattleMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_01df_SetKeepBattleMotion(a, op, ctx);
}

void Native_01d1_WaitFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frames = AtelPopStackInteger(a, ctx);

    op->args.v0 = frames;
}

int Native_01d1_WaitFrames_Poll(Actor *a, AtelOpState *op) {
    if (g_FFXPcFlag == 0) {
        return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    if (g_HddMode != 0) {
        return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    op->args.v0 -= 1;
    return op->args.v0 < 1;
}

int Native_01d2_MsgTextMatchesSave(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *save = TkGetSaveEventAddress();
    int messageId = AtelPopStackInteger(a, ctx);
    char *text;
    int matches;

#ifdef FFX_TARGET_JP
    text = Msg_Text1(messageId);
#elif defined(FFX_MSG_EARLY)
    text = Msg_TextAlt(messageId);
#else
    if (TkGetSaveConfigEnglish()) {
        text = Msg_Text1(messageId);
    } else {
        text = Msg_TextAlt(messageId);
    }
#endif
    matches = strcmp(text, save->textEC);
    if (matches != 0) {
        matches = 0;
    } else {
        matches = 1;
    }
    ATEL_TRACE(g_AtelTraceMatchesSave, matches);
    return matches;
}

int Native_01d3_SetReverbPlaySwitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    SndSetReverbPlaySwitch(enabled);
    return enabled;
}

int Native_01d4_ChrSetEnClip(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);

    if (enabled != 0) {
        enabled = 1;
    }
    if (a->attachments.bindings.parts.characters[slot] != 0) {
        if ((a->attachmentMask >> slot) & 1) {
            Ch_EnClip(a->attachments.bindings.parts.characters[slot], enabled);
        }
    }
    a->attachments.clipFlags[slot].enabled = enabled;
    return enabled;
}

int Native_022f_ChrSetVu1Clipmode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mode = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);

    if (mode != 0) {
        mode = 1;
    }
    if (a->attachments.bindings.parts.characters[slot] != 0) {
        if ((a->attachmentMask >> slot) & 1) {
            Ch_Vu1SetClipmode(a->attachments.bindings.parts.characters[slot], mode);
        }
    }
    a->attachments.clipFlags[slot].mode = mode;
    return mode;
}

int Native_01d5_CdQueueModuleRead(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *cd = GetCD();
    int index = AtelPopStackInteger(a, ctx);
    int module = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceSeekModule, module, index);
    cd->f88(module, index);
    return 1;
}

int Native_01d6_VoiceGetStreamPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *cd = GetCD();
    int voice = AtelPopStackInteger(a, ctx);
    struct { s32 mode, count; } stream;
    u32 position;
    int sector;

    Atel_GetVoiceStreamParams(voice, &stream.mode, &stream.count);
    position = SndStreamDVDPos(voice);
    if (position == 0xFFFFFFFF) {
        sector = 0;
    } else {
        sector = Atel_StreamSeek(0, &stream.count, &stream.mode, voice, position);
        ATEL_TRACE(g_AtelTraceSeekVoice, sector);
        cd->f8C(sector);
    }
    return sector;
}

int Native_01d7_CdQueueSector(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *cd = GetCD();
    int sector = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceSeekSector, sector);
    cd->f8C(sector);
    return sector;
}

enum { RUMBLE_SLOTS = 8, RUMBLE_CHANNELS = 2, RUMBLE_MAX = 127 };

s32 Native_01d8_VibrateStartLevel(Actor *actor, AtelOpState *op, ScriptCtx *ctx) {
    s32 duration = AtelPopStackInteger(actor, ctx);
    s32 target = AtelPopStackInteger(actor, ctx);
    s32 start = AtelPopStackInteger(actor, ctx);
    s32 channel = AtelPopStackInteger(actor, ctx);
    s32 slot = AtelPopStackInteger(actor, ctx);

    slot = slot < 0 ? 0 : slot >= RUMBLE_SLOTS ? RUMBLE_SLOTS - 1 : slot;
    channel = channel < 0 ? 0 : channel >= RUMBLE_CHANNELS ? RUMBLE_CHANNELS - 1 : channel;
    start = start < 0 ? 0 : start > RUMBLE_MAX ? RUMBLE_MAX : start;
    target = target < 0 ? 0 : target > RUMBLE_MAX ? RUMBLE_MAX : target;
    Vibrate_StartLevel(slot, channel, start, target, duration);
    return 1;
}

int Native_01da_VibrateStartLevel3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int duration = AtelPopStackInteger(a, ctx);
    int target = AtelPopStackInteger(a, ctx);
    int start = AtelPopStackInteger(a, ctx);
    int channel = AtelPopStackInteger(a, ctx);

    Vibrate_StartLevel(3, channel, start, target, duration);
    return 1;
}

int Native_01db_VibrateStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int slot = AtelPopStackInteger(a, ctx);

    TkStopVibrate(slot);
    return slot;
}

int Native_01dc_VibrateStop3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 3);
    return Native_01db_VibrateStop(a, op, ctx);
}

int Native_01ef_VibrateStop2(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 2);
    return Native_01db_VibrateStop(a, op, ctx);
}

int Native_01ee_VibrateStop1(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 1);
    return Native_01db_VibrateStop(a, op, ctx);
}

void Native_01dd_VibrateWaitSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int slot = AtelPopStackInteger(a, ctx);

    op->args.v0 = slot;
}

int Native_01dd_VibrateWaitSlot_Poll(Actor *a, AtelOpState *op) {
    return TkGetVibrateOn(op->args.v0) ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

void Native_01de_VibrateWait3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 3);
    Native_01dd_VibrateWaitSlot(a, op, ctx);
}

int Native_01de_VibrateWait3_Poll(Actor *a, AtelOpState *op) {
    return Native_01dd_VibrateWaitSlot_Poll(a, op);
}

int Native_01ea_VibrateSetStreamExt(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int streamVar = AtelPopStackInteger(a, ctx);

    AtelSetVibrateStreamExt(AtelGetRealVarAdrs(a, streamVar));
    return 1;
}

int Native_01ec_VibrateSetStream(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int effect = AtelPopStackInteger(a, ctx);
    int slot = AtelPopStackInteger(a, ctx);
    AtelRumbleBank *bank = AtelGetCurCtrlWork()->rumbleBank;

    if (bank != 0) {
        TkSetVibrateStream(slot, effect, bank);
    }
    return 1;
}

void Native_01ed_DebugHang(Actor *actor, void *op, ScriptCtx *ctx)
{
    for (;;) {
        int value = AtelPopStackInteger(actor,ctx);
        AtelPushStackInteger(actor,ctx,2);
        AtelPushStackInteger(actor,ctx,value);
    }
}

int Native_01eb_VibrateSetStreamCommon(Actor *actor, void *op, ScriptCtx *ctx)
{
    int effect = AtelPopStackInteger(actor, ctx);
    AtelRumbleBank *bank = TkGetCommonVibrate();
    TkSetVibrateStream(1, effect, bank);
    return 1;
}

u8 *AtelGetSaveMes(int textId) {
    return MsMenuGetText(MENU_TEXT_SAVE, textId, MsGetSaveConfigHiragana());
}

int Native_01d9_SetRikkuName(void) {
#ifndef FFX_MSG_EARLY
    char buf[256];
#endif
    char *name = (char *)AtelGetSaveMes(FIELD_TEXT_RIKKU);

#ifndef FFX_MSG_EARLY
#ifdef FFX_MSG_US
    if (FFXGetLang() == 0 && TkGetSaveConfigEnglish() == 0) {
#else
    if (TkGetSaveConfigEnglish() == 0) {
#endif
        Atel_NameToLang1((u8 *)name, buf);
        name = buf;
    }
#endif
    strcpy(MsGetSaveChrName(BTL_RIKKU), name);
    return 1;
}

int Native_01e0_ChrSetEffectLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int level = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            Ch_EffectSetEffectLevel(a->character, level);
            ATEL_TRACE(g_AtelTraceEffectLevel, a->id, level);
            return 1;
        }
    }
    ATEL_TRACE(g_AtelTraceEffectError, a->id);
    return 0;
}

int Native_01e1_ChrGetEffectLevel(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            return Ch_EffectGetEffectLevel(a->character);
        }
    }
    return 0;
}

int Native_01e2_EnableHamonEffect(void) {
    ATEL_TRACE(g_AtelTraceHamonOn);
    return yiScreff_enable();
}

int Native_01e3_DisableHamonEffect(void) {
    ATEL_TRACE(g_AtelTraceHamonOff);
    return yiScreff_disable();
}

int Native_01e4_SetHamonWave(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int alpha = AtelPopStackInteger(a, ctx);
    float amplitude = AtelPopStackFloat(a, ctx);
    float frequency = AtelPopStackFloat(a, ctx);
    float phaseSpeed = AtelPopStackFloat(a, ctx);

    ATEL_TRACE(g_AtelTraceHamonWave, phaseSpeed, frequency, amplitude, alpha);
    return yiScreff_setWave(phaseSpeed, frequency, amplitude, alpha);
}

int Native_021e_InitHamonParam(void) {
    ATEL_TRACE(g_AtelTraceHamonInit);
    yiScreff_initParam();
    return 1;
}

int Native_01e5_SetHamonColor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int b = AtelPopStackInteger(a, ctx);
    int g = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceHamonColor, r, g, b);
    return yiScreff_setColor(r, g, b);
}

int Native_01e6_SetHamonFadeLine(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float dz = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    int type = AtelPopStackInteger(a, ctx);

    yiScreff_setFadeLine(type, y, dz);
    ATEL_TRACE(g_AtelTraceHamonLimit, type, y, dz);
    return type;
}

int Native_01e7_MusicPhraseStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int phrase = AtelPopStackInteger(a, ctx);
    int track = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(track);
    SndMusicPhraseStart(track, phrase);
    AtelRegistMusicNumber(track);
    return 1;
}

int Native_01e8_SepClear(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int sep = AtelPopStackInteger(a, ctx);

    SndSepClear(sep);
    return 1;
}

float Native_01f0_SetHalfTurnAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float angle = AtelPopStackFloat(a, ctx);

    AtelSetHalfTurnAngle(angle);
    ATEL_TRACE(g_AtelTraceHalfTurn, angle);
    return angle;
}

float Native_01f1_GetHalfTurnAngle(void) {
    return AtelGetHalfTurnAngle();
}

/* The final battle selector has one entry for all three Magus Sisters. */
enum { SUMMON_HIDDEN, SUMMON_DISABLED, SUMMON_ENABLED };

int Native_01f2_GetSummonJoinMask(void) {
    int mask = 0;
    int i;

    for (i = BTL_VALEFOR; i <= BTL_MAGUS_FIRST; i++) {
        if (MsGetSavePlyJoin(i)) {
            mask |= 1 << i;
        }
    }
    ATEL_TRACE(g_AtelTraceSummonMask, mask);
    return mask;
}

int Native_01f3_SummonChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
#ifdef FFX_MSG_EARLY
    char tmp[16];
#else
    char tmp[32];
#endif
    int rows = 0;
    int choices = 0;
    int i;
    AtelVarRef dstVar;
    int totalMask;
    int currentMask;
    int visibleMask;

    dstVar.id = AtelPopStackInteger(a, ctx);
    totalMask = AtelPopStackInteger(a, ctx);
    currentMask = AtelPopStackInteger(a, ctx);
    ATEL_TRACE(g_AtelTraceSummonCurrentMask, currentMask);
    ATEL_TRACE(g_AtelTraceSummonTotalMask, totalMask);
    visibleMask = totalMask | currentMask;

    dstVar.text = AtelGetRealVarAdrs(a, dstVar.id);
    *dstVar.text = 0;
    strcat(dstVar.text, g_AtelChoiceTextPrefixCode);
    for (i = BTL_VALEFOR; i <= BTL_MAGUS_FIRST; i++) {
        int state = SUMMON_HIDDEN;

        if ((visibleMask >> i) & 1) {
            state = SUMMON_DISABLED;
            if ((currentMask >> i) & 1) {
                ATEL_TRACE(g_AtelTraceSummonMaskBit, state << i);
                state = SUMMON_ENABLED;
            }
        }
        if (state != SUMMON_HIDDEN) {
            ATEL_TRACE(g_AtelTraceSummonState, i, state);
            if (rows != 0) {
                strcat(dstVar.text, g_AtelChoiceNewlineCode);
            }
            switch (state) {
            case SUMMON_DISABLED:
                strcat(dstVar.text, g_AtelChoiceDisabledColorCode);
                break;
            case SUMMON_ENABLED:
                tmp[0] = FIELD_CHOICE_CODE;
                tmp[1] = choices + '0';
                tmp[2] = 0;
                strcat(dstVar.text, g_AtelChoiceEnabledColorCode);
                choices++;
                strcat(dstVar.text, tmp);
                break;
            }
            rows++;
            strcat(dstVar.text, AtelGetSummonNameforFinalBattleSelector(i));
        }
    }
    return choices << FIELD_CHOICE_COUNT_SHIFT;
}

int Native_01f4_MaskNthBitHigh(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mask = AtelPopStackInteger(a, ctx);
    int ordinal = AtelPopStackInteger(a, ctx);
    int found = 0;
    int i;

    for (i = BTL_VALEFOR; i <= BTL_MAGUS_FIRST; i++) {
        if ((mask >> i) & 1) {
            if (ordinal == found) {
                ATEL_TRACE(g_AtelTraceSummonId, i);
                return i;
            }
            found++;
        }
    }
    ATEL_TRACE(g_AtelTraceSummonInvalid, ordinal, found);
    return -1;
}

int Native_01f5_MenuSetDummyControlerFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    TkMenuSetDummyControlerFlag(enabled);
    return enabled;
}

int Native_01f6_SetDummyCtrlPending(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int button = AtelPopStackInteger(a, ctx);

    TkMenuSetDummyControlerPending(1 << button);
    return button;
}

void Native_0232_PulseDummyCtrlPending(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int button = AtelPopStackInteger(a, ctx);
    int mask = 1 << button;

    op->args.v1 = AbmapGetDummyCtrlPulsePolls();
    op->args.v0 = mask;
}

int Native_0232_PulseDummyCtrlPending_Poll(Actor *a, AtelOpState *op) {
    int mask = op->args.v0;
    int poll;

    op->args.v1 -= 1;
    poll = op->args.v1 > 0 ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    TkMenuSetDummyControlerPending(mask);
    return poll;
}

int Native_01f7_BtlEndMovieFadeout(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int wait = AtelPopStackInteger(a, ctx);
    int frames = AtelPopStackInteger(a, ctx);
    int time = AtelPopStackInteger(a, ctx);

    AtelRegistBattleEndMovieFadeout(time, frames, wait);
    return 0;
}

int Native_01f9_PartyRemoveClearBit4(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, pcId);
    Native_00cb_PartyRemove(a, op, ctx);
    MsSetSavePlyBit4(pcId, 0);
    return 1;
}

int Native_01fb_GetMenuHelpExtMode(void) {
    return TOMenuHelpGetExtMode();
}

int Native_01fa_GetMenuHelpExtArg(void) {
    return TOMenuHelpGetExtArg();
}

int Native_01fc_LearnCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int command = AtelPopStackInteger(a, ctx);
    int character = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(character, command, 1);
}

void Native_0216_LearnCommandMsg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int cmd = AtelPopStackInteger(a, ctx);
    int chr = AtelPopStackInteger(a, ctx);
    int win = AtelPopStackInteger(a, ctx);
    u8 *mes;
    EvGameState *ev;
    AtelMessageWindow *window;

    if (MsGetSaveCommand(chr, cmd)) {
        op->learn.phase = REWARD_DONE;
        ATEL_TRACE(g_AtelTraceAlreadyLearned, chr, cmd, cmd);
        return;
    }
    SndSepPlaySimple(FIELD_REWARD_SOUND);
    mes = TkBtlEndGetText(FIELD_TEXT_LEARNED);
    ev = AtelGetCurCtrlWork();
    ev->flags.w |= ATEL_CTRL_REWARD_MESSAGE;
    TOSetMacroCommandBaseType(win, 0, 0);
    TOSetMacroCommandBaseType(win, 1, 0);
#if defined(FFX_MSG_US) || defined(FFX_TARGET_SEP28)
    TOSetMacroCommandNumber(win, 0, (sptr)MsGetSaveChrName(chr));
#else
    TOSetMacroCommandNumber(win, 0, (sptr)TOGetSaveChrName(chr));
#endif
    TOSetMacroCommandNumber(win, 1, (sptr)TkMn2GetCommandName(cmd));
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, MENU_SCREEN_W / 2);
    AtelPushStackInteger(a, ctx, MENU_SCREEN_H / 2);
    AtelPushStackInteger(a, ctx, FIELD_MSG_CENTER);
    Native_0065_MsgSetPos(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_0066_MsgSetStyle(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, (sptr)mes);
    Native_015a_MsgSetTextRaw(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_009d_MsgSetFlags(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    Native_006a_MsgOpen(a, op, ctx);
    op->learn.command = cmd;
    op->learn.character = chr;
    op->learn.phase = REWARD_WAIT_MESSAGE;
    op->learn.window = win;
    op->learn.wait = 1;
    Atel_UcResume();
    window = AtelGetMesWinWork(win);
    window->flags |= ATEL_MSG_WAIT;
}

int Native_0216_LearnCommandMsg_Poll(Actor *a, AtelOpState *op) {
    int messagePoll = Native_0084_MsgWaitEx_Poll(a, op);
    int poll = 0;

    switch (op->learn.phase) {
    case REWARD_WAIT_MESSAGE:
        if (messagePoll & ATEL_POLL_DONE) {
            op->learn.phase = REWARD_AFTER_MESSAGE;
        }
        break;
    case REWARD_AFTER_MESSAGE:
        op->learn.phase = REWARD_DONE;
        break;
    case REWARD_DONE:
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        break;
    }
    return poll;
}

int Native_0216_LearnCommandMsg_Result(Actor *a, AtelOpState *op) {
    int character = op->learn.character;
    int command = op->learn.command;
    GameFlags *flags;

    ATEL_TRACE(g_AtelTraceLearnCommand, character, command, command);
    flags = &AtelGetCurCtrlWork()->flags;
    flags->init.rewardMessage = 0;
    Atel_UcResume();
    return MsSetSaveCommandWithPrefix(character, command, 1);
}

int Native_01fd_ForgetCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int command = AtelPopStackInteger(a, ctx);
    int character = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(character, command, 0);
}

int Native_01fe_GetSaveCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int command = AtelPopStackInteger(a, ctx);
    int character = AtelPopStackInteger(a, ctx);

    return MsGetSaveCommand(character, command);
}

int Native_020c_SetKeepBattlePosParty(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);

    AtelGetBasicWork(id)->flags38.raw |= ATEL_KEEP_BATTLE_POS_PARTY;
    AtelPushStackInteger(a, ctx, id);
    return Native_01cb_SetKeepBattlePos(a, op, ctx);
}

int Native_020b_SetOwnKeepBattlePosParty(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->flags38.raw |= ATEL_KEEP_BATTLE_POS_PARTY;
    return Native_01ca_SetOwnKeepBattlePos(a, op, ctx);
}

int Native_020d_SetSphereMonitor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int monitor = AtelPopStackInteger(a, ctx);

    AtelSetSphereMonitor(monitor);
    return monitor;
}

int Native_020e_GetSphereMonitor(void) {
    return AtelGetSphereMonitor();
}

int Native_020f_SetForceBattleMap(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int requested = AtelPopStackInteger(a, ctx);
    int battleMap;

    AtelSetForceBattleMapId(requested);
    battleMap = Atel_GetBattleMapId(AtelGetNowEventJumpMapNo());
    Enc_ResetAll(battleMap);
    ATEL_TRACE(g_AtelTraceChangeBattleField, battleMap);
    return battleMap;
}

int Native_0210_SetHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flag = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(flag, 1);
    return flag;
}

int Native_023b_GetHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flag = AtelPopStackInteger(a, ctx);

    return AtelGetHelpEventFlag(flag);
}

int Native_023c_AllHelpEventFlags(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int count = AtelPopStackInteger(a, ctx);
    int base = AtelPopStackInteger(a, ctx);
    int i;

    for (i = 0; i < count; i++) {
        if (!AtelGetHelpEventFlag(base + i)) {
            break;
        }
    }
    return i == count;
}

int Native_0211_ClearHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int flag = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(flag, 0);
    return flag;
}

int Native_0212_SetCameraWaterLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *game = AtelGetCurCtrlWork();
    float level = AtelPopStackFloat(a, ctx);
    int on = AtelPopStackInteger(a, ctx) != 0;

    game->cameraWaterLevel = level;
    game->flags.init.cameraWater = on;
    return on;
}

int Native_0214_ChrGetOptposElem(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int optPos = AtelPopStackInteger(a, ctx);
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    if (worker->bindingType == ATEL_BIND_CHARACTER) {
        if (worker->character != 0) {
            return Ch_OptposGetElement(worker->character, optPos, 0);
        }
    }
    return 0;
}

int Native_0213_ChrGetAttachBone(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int optPos = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->id);
    AtelPushStackInteger(a, ctx, optPos);
    return Native_0214_ChrGetOptposElem(a, op, ctx);
}

int Native_0215_SetLegendAbility(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int level = AtelPopStackInteger(a, ctx);
    int character = AtelPopStackInteger(a, ctx);

    if (character >= BTL_PLAYER_SLOTS) {
        return 0;
    }
    if (character < 0) {
        return 0;
    }
    if (level >= 3) {
        level = 2;
    }
    return TkSetLegendAbility(character, level > 0 ? level : 1);
}

int Native_0217_BtlGetInit(void) {
    ATEL_TRACE(g_AtelTraceClearOtakaraItems);
    MsBtlGetInit();
    return 1;
}

int Native_0218_GetMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int monster = AtelPopStackInteger(a, ctx);

    return MsGetMonsterCapture(monster);
}

int Native_0219_AddMonsterCaptureN(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int count = AtelPopStackInteger(a, ctx);
    int monster = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(monster, count);
}

enum { CAPTURE_GROUP0, CAPTURE_GROUP1, CAPTURE_ALL };

int Native_021a_CountCapturesGroup0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int minimum = AtelPopStackInteger(a, ctx);
    int group = AtelPopStackInteger(a, ctx);

    return AtelCheckCaptMonster(CAPTURE_GROUP0, group, minimum, 0);
}

int Native_021b_CountCapturesGroup1(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int minimum = AtelPopStackInteger(a, ctx);
    int group = AtelPopStackInteger(a, ctx);

    return AtelCheckCaptMonster(CAPTURE_GROUP1, group, minimum, 0);
}

int Native_021c_CountCapturesAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int minimum = AtelPopStackInteger(a, ctx);

    return AtelCheckCaptMonster(CAPTURE_ALL, 0, minimum, 0);
}

/* The September trace identifies the weapon as Wakka's brother's sword. */
int Native_021d_EquipBrotherhood(void) {
    struct { int count; u8 *name; } weapons;
    u16 *ids;
    int i;
    int equipped = 0;

    ids = MsGetSaveWeaponList(BTL_TIDUS, 0, 0, &weapons.count);
    for (i = 0; i < weapons.count; i++, ids++) {
        int id = *ids;

        if ((MsGetSaveWeapon(id, &weapons.name)->flags >> 3) & 1) {
            ATEL_TRACE(g_AtelTraceEquipWakka);
            MsEquipSaveWeapon(BTL_TIDUS, 0, id);
            equipped = 1;
            TkMsSetSaveParamAll();
        }
    }
    return equipped;
}

int Native_021f_EnableLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);

    AtelSetLoveParamDisable(pcId, 0);
    return pcId;
}

int Native_0220_DisableLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int pcId = AtelPopStackInteger(a, ctx);

    AtelSetLoveParamDisable(pcId, 1);
    return pcId;
}

int func_00134EB0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int wordIndex = AtelPopStackInteger(a, ctx);

    return D_0036E998[wordIndex];
}

int func_00134EE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int wordIndex = AtelPopStackInteger(a, ctx);

    return D_0036F0E0[wordIndex];
}

int Native_0223_SetVibrateConfig(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u32 *flags = &MsGetSaveMenu()->options.mask;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~(1U << SAVE_OPTION_VIBRATE)) | (on << SAVE_OPTION_VIBRATE);
    TkSetControlerActuatorMode();
    return on;
}

int Native_0224_GetVibrateConfig(void) {
    SaveMenu *menu = MsGetSaveMenu();

    return (menu->options.flags >> SAVE_OPTION_VIBRATE) & 1;
}

int Native_0225_ShopSetRatio(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int ratio = AtelPopStackInteger(a, ctx);

    AtelSetShopRatio(ratio);
    return ratio;
}

int Native_0226_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int visible = AtelPopStackInteger(a, ctx) != 0;

    pppFpSetDisp(visible);
    return visible;
}

int Native_0229_SetBattleEndElem0Off(Actor *a) {
    a->flags38.raw |= ATEL_BATTLE_END_ELEM_0_OFF;
    return 1;
}

int Native_022a_SetBattleEndElem1Off(Actor *a) {
    a->flags38.raw |= ATEL_BATTLE_END_ELEM_1_OFF;
    return 1;
}

enum { GRID_START_DELAY, GRID_WAIT_RUNNING, GRID_START_POLLS = 10 };

void Native_022b_WaitAbilityMapStart(Actor *a, AtelOpState *op) {
    op->args.v0 = GRID_START_DELAY;
    op->args.v1 = GRID_START_POLLS;
}

s32 Native_022b_WaitAbilityMapStart_Poll(s32 unused, AtelOpState *op) {
    s32 remaining;
    s32 phase;
    s32 poll;

    poll = 0;
    phase = op->args.v0;
    remaining = op->args.v1;
    switch (phase) {
    case GRID_START_DELAY:
        if (remaining != 0) {
            remaining -= 1;
        } else {
            phase = GRID_WAIT_RUNNING;
        }
        break;
    case GRID_WAIT_RUNNING:
        poll = (AbmapIsRunning() == 0) ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        break;
    }
    op->args.v0 = phase;
    op->args.v1 = remaining;
    return poll;
}

int Native_022c_MenuSetDummyAnalogControler(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int value = AtelPopStackInteger(a, ctx);
    int axis = AtelPopStackInteger(a, ctx);

    TOMenuSetDummyAnalogControler(axis, value);
    return 1;
}

void Native_022d_WaitPadButton(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mask = AtelPopStackInteger(a, ctx);

    op->args.v0 = mask;
}

int Native_022d_WaitPadButton_Poll(Actor *a, AtelOpState *op) {
    int mask = op->args.v0;

    return (TkGetControlerBind(0, 0, AtelGetControler()) & mask) ? ATEL_POLL_DONE | ATEL_POLL_CONTINUE : 0;
}

int Native_022e_SetMcfpInWater(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int effect3 = AtelPopStackInteger(a, ctx);
    int effect2 = AtelPopStackInteger(a, ctx);
    int effect1 = AtelPopStackInteger(a, ctx);
    int effect0 = AtelPopStackInteger(a, ctx);

    AtelSetMCFPInWater(effect0, effect1, effect2, effect3);
    return 1;
}

int Native_0230_SetOwnKeepBattleResHide(Actor *a) {
    a->flags38.raw |= ATEL_KEEP_BATTLE_RESOURCE_HIDE;
    return 1;
}

int Native_0231_SetKeepBattleResHide(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    AtelGetBasicWork(workerId)->flags38.raw |= ATEL_KEEP_BATTLE_RESOURCE_HIDE;
    return 1;
}

int Native_0233_SetMainFrameRatio(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int ratioDiff = AtelPopStackInteger(a, ctx);

    TkMn2SetMainFrameRatioDiff(ratioDiff);
    return ratioDiff;
}

int Native_0234_FlushAlbhedDic(void) {
    AtelFlushAlbhedDic();
    return 1;
}

int Native_0235_GetAlbhedDicBits(void) {
    return AtelGetAlbhedDicBits();
}

char *Native_0236_MsgGetText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int messageId = AtelPopStackInteger(a, ctx);

#ifndef FFX_TARGET_JP
    if (TkGetSaveConfigEnglish()) {
        return Msg_Text1(messageId);
    }
#endif
    return Msg_Text(messageId);
}

int Native_0237_BuildChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char selector[4];
    int previous = -1;
    int choices = 0;
    int i;
    AtelVarRef dstVar;
    AtelVarRef srcVar;
    int enabledMask;
    int count;

    dstVar.id = AtelPopStackInteger(a, ctx);
    srcVar.id = AtelPopStackInteger(a, ctx);
    enabledMask = AtelPopStackInteger(a, ctx);
    count = AtelPopStackInteger(a, ctx);

    dstVar.text = AtelGetRealVarAdrs(a, dstVar.id);
    srcVar.strings = AtelGetRealVarAdrs(a, srcVar.id);
    ATEL_TRACE(g_AtelTraceChoiceData, dstVar.text);
    ATEL_TRACE(g_AtelTraceChoiceList, srcVar.strings);
    *dstVar.text = 0;
    strcat(dstVar.text, g_AtelChoiceTextPrefixCode);
    for (i = 0; i < count; i++) {
        char *label = *srcVar.strings;
        int enabled = (enabledMask >> i) & 1;

        srcVar.strings++;
        if (enabled != previous) {
            if (enabled) {
                strcat(dstVar.text, g_AtelChoiceEnabledColorCode);
            } else {
                strcat(dstVar.text, g_AtelChoiceDisabledColorCode);
            }
        }
        previous = enabled;
        if (enabled) {
            selector[0] = FIELD_CHOICE_CODE;
            selector[1] = choices + '0';
            selector[2] = 0;
            strcat(dstVar.text, selector);
            choices++;
        }
        strcat(dstVar.text, label);
        if (i < count - 1) {
            strcat(dstVar.text, g_AtelChoiceNewlineCode);
        }
    }
    strcat(dstVar.text, g_AtelChoiceEndColorCode);
#ifndef FFX_TARGET_JP
    /* Supply the same choices for the alternate text column. */
    strcpy(dstVar.text + strlen(dstVar.text) + 1, dstVar.text);
#endif
    return choices << FIELD_CHOICE_COUNT_SHIFT;
}

#ifndef FFX_PARTIAL_EE
/* ATEL natives 0x221 and 0x222 pop an unchecked word index and return one
 * integer. The lengths here are lower bounds through the last nonzero
 * word of each table. The following zeros stay in the PAL data split.
 * The scripts determine the indices, so the C handlers give no upper bound. */
int D_0036E998[] PAL_DATA("native_0221_values") = {
    [0]   = 0x02590001, [3]   = 0x02590002, [6]   = 0x02590003, [9]   = 0x02590004,
    [12]  = 0x02590005, [15]  = 0x02590006, [18]  = 0x02590007, [21]  = 0x02590008,
    [24]  = 0x02590009, [27]  = 0x0259000a, [30]  = 0x0259000b, [33]  = 0x0259000c,
    [36]  = 0x0259000d, [39]  = 0x0259000e, [42]  = 0x0259000f, [45]  = 0x02590010,
    [48]  = 0x02590011, [51]  = 0x02590012, [54]  = 0x02590013, [57]  = 0x02590014,
    [60]  = 0x02590015, [63]  = 0x02590016, [66]  = 0x02590017, [69]  = 0x02590018,
    [72]  = 0x02590019, [75]  = 0x0259001a, [78]  = 0x0259001b, [81]  = 0x0259001c,
    [84]  = 0x0259001d, [87]  = 0x0259001e, [90]  = 0x0259001f, [93]  = 0x02590020,
    [96]  = 0x02590021, [99]  = 0x02590022, [102] = 0x02590023, [105] = 0x02590024,
    [108] = 0x02590025, [111] = 0x02590026, [114] = 0x02590027, [117] = 0x02590028,
    [120] = 0x0259002c, [123] = 0x0259002d, [126] = 0x0259002e, [129] = 0x0259002f,
    [132] = 0x02590032, [135] = 0x02590034, [137] = 1,
    [138] = 0x02590036, [140] = 1,
    [141] = 0x02590037, [144] = 0x02590038, [147] = 0x02590039, [150] = 0x0259003b,
    [153] = 0x0259003c, [156] = 0x0259003d, [159] = 0x0259003e, [162] = 0x0259003f,
    [165] = 0x02590040, [168] = 0x02590041, [171] = 0x02590042, [174] = 0x02590043,
    [177] = 0x02590046, [180] = 0x02590049, [182] = 1,
    [183] = 0x0259004d, [186] = 0x0259004e, [189] = 0x0259004f, [192] = 0x02590050,
    [195] = 0x02590051, [198] = 0x02590052, [201] = 0x02590053, [204] = 0x02590054,
    [207] = 0x02590055, [210] = 0x02590056, [213] = 0x02590057, [216] = 0x02590058,
    [219] = 0x02590059, [222] = 0x0259005a, [225] = 0x0259005f, [228] = 0x025900b5,
    [231] = 0x025900b6, [234] = 0x025900b8, [237] = 0x025900b9, [240] = 0x025900ba,
    [243] = 0x025900bb, [246] = 0x025900bc, [249] = 0x025900bd, [252] = 0x025900be,
    [255] = 0x025900c1, [258] = 0x025900c2, [261] = 0x025900cf, [264] = 0x025900d0,
    [267] = 0x025900d1, [270] = 0x025900d2, [273] = 0x025900d6, [276] = 0x025900d7,
    [279] = 0x025900d8, [282] = 0x025900d9, [285] = 0x025900da, [288] = 0x025900db,
    [291] = 0x025900dc, [294] = 0x025900df, [297] = 0x025900e0, [300] = 0x025900ef,
    [303] = 0x025900f0, [306] = 0x025900f2, [309] = 0x025900f4,
    [312] = 0x025b004c, [315] = 0x025b004d, [318] = 0x02590069, [321] = 0x025b004f,
    [324] = 0x025b0050, [327] = 0x025b0051, [330] = 0x025b0052, [333] = 0x025b0053,
    [335] = 1,
    [336] = 0x025b005c, [339] = 0x025b005d, [342] = 0x025b005e, [345] = 0x025b005f,
    [348] = 0x025b0060, [351] = 0x025b0061, [354] = 0x025b0062, [357] = 0x025b0063,
    [360] = 0x025c0000, [363] = 0x025c0001, [366] = 0x025c0002, [369] = 0x025c0003,
    [372] = 0x025c0004, [375] = 0x025c0005, [378] = 0x025c0006, [381] = 0x025c0007,
    [384] = 0x025c0008, [387] = 0x025c0009, [390] = 0x025c000a, [393] = 0x025c000b,
    [396] = 0x025c000c, [399] = 0x025c000d, [402] = 0x025c000e, [405] = 0x025c000f,
    [408] = 0x025c0010, [411] = 0x025c0011, [414] = 0x025c0012, [417] = 0x025c0014,
    [420] = 0x025c0015, [423] = 0x025c0016, [426] = 0x025c0017, [429] = 0x025c0018,
    [432] = 0x025c0019, [435] = 0x025c001a, [438] = 0x025c001b, [441] = 0x025c001c,
    [444] = 0x025c001d, [447] = 0x025c001e, [450] = 0x025c001f, [453] = 0x025c0020,
    [456] = 0x025c0021, [459] = 0x025c0022, [462] = 0x025c0013
};
int D_0036F0E0[] PAL_DATA("native_0222_values") = { [0] = 0x02590001 };
#endif

#ifndef FFX_PARTIAL_EE
/* AlBhedDictionary_Step scans one directory entry per request and
 * records occupied save slots in a four-word bitset. */
s32 g_AtelCardSlotUsedMask[DICT_SLOT_WORDS] PAL_DATA("atel_card_used") = { 0 };
McTblGetDir g_AtelCardDirEntry PAL_DATA("atel_card_entry") = { 0 };
#endif
