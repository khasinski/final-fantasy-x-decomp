/* tu_060 0x12f740-0x135510: low; unk_12F740 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_expansion.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/globals.h"

int Native_013e_WorkerSetRunInBattleEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.runInBattleEnd = on;
    return on;
}

u8 *Native_013f_MacroDicText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int k = AtelPopStackInteger(a, ctx) * 2;
    int id = AtelPopStackInteger(a, ctx);
    u16 *t = MacroDic_Section(id, TkGetSaveConfigEnglish());

    if (AtelGetSaveConfigHiragana()) {
        k++;
    }
    return (u8 *)t + t[k];
}


int Native_0140_MsgBuildChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    char buf[16];
    int mask;
    int prev;
    int dst_var;
    char *dst;
    AtelVarRef arrVar;
    int count;
    int id;
    u16 *tab;
    int i;
    int n_on = 0;

    dst_var = AtelPopStackInteger(a, ctx);
    prev = -1;
    arrVar.id = AtelPopStackInteger(a, ctx);
    mask = AtelPopStackInteger(a, ctx);
    count = AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    id = AtelPopStackInteger(a, ctx);
    dst = AtelGetRealVarAdrs(a, dst_var);
    arrVar.integer = AtelGetRealVarAdrs(a, arrVar.id);
    dst[0] = 0;
    tab = MacroDic_Section(id, TkGetSaveConfigEnglish());
    func_002F032C(dst, g_AtelChoiceTextPrefixCode);
    for (i = 0; i < count; i++) {
        int k = *arrVar.integer++ * 2;
        int bit;
        char *s;

        if (AtelGetSaveConfigHiragana()) {
            k++;
        }
        s = (char *)tab + tab[k];
        bit = (mask >> i) & 1;
        if (bit != prev) {
            if (bit != 0) {
                func_002F032C(dst, g_AtelChoiceEnabledColorCode);
            } else {
                func_002F032C(dst, g_AtelChoiceDisabledColorCode);
            }
        }
        prev = bit;
        if (bit != 0) {
            buf[0] = 0x10;
            buf[1] = n_on + 0x30;
            buf[2] = 0;
            func_002F032C(dst, buf);
            n_on++;
        }
        func_002F032C(dst, s);
        if (i < count - 1) {
            func_002F032C(dst, g_AtelChoiceNewlineCode);
        }
    }
    func_002F032C(dst, g_AtelChoiceEndColorCode);
    return n_on << 8;
}

int Native_0142_BitIndex(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    int mask = AtelPopStackInteger(a, ctx);
    int j = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if ((mask >> i) & 1) {
            if (j == n) {
                return i;
            }
            j++;
        }
    }
    return 0;
}

s32 Native_0143_BgSepFadeOut(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    float step;
    s32 duration;

    duration = AtelPopStackInteger(arg0, arg2);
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

s32 Native_0144_BgSepFadeIn(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    float step;
    s32 duration;

    duration = AtelPopStackInteger(arg0, arg2);
    if (duration == 0)
    {
        step = 1.0f;
    }
    else
    {
        step = 1.0f / ((float) duration * 0.5f);
    }
    AtelSetSnd3dVolumeDiffRatio(step);
    AtelBGSepFade(duration, 0x7F);
    return duration;
}

s32 Native_0145_MinimapSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetPos(AtelPopStackInteger(a, ctx), first);
    return 1;
}

s32 Native_0146_MinimapSetSize(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetSize(v);
    return v;
}

u32 Native_0147_MinimapSetOwnMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 v = AtelPopStackInteger(a, ctx);

    if (v != 0) {
        v |= 0x80000000;
    }
    a->guideMapFlagsOverride = v;
    return v;
}

int Native_0148_MinimapSetMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(id);

    if (v) {
        v |= 0x80000000;
    }
    o->guideMapFlagsOverride = v;
    return v;
}

int Native_0149_MinimapSetCtrlTopMarker(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();

    ctrl->flags.init.b23 = on;
    return on;
}

int Native_014a_SetBattleEndStatus(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEncountBattleEndStatus(v, b, c);
    return v;
}

s32 Native_014b_SndSetFoot3d(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx) != 0;

    if (a->boundPcId != ATEL_PC_NONE) {
        SndSetFoot3dStatus(a->boundPcId, v);
    }
    return v;
}

int Native_014c_SndSetFoot3dSlot(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int m = AtelPopStackInteger(a, ctx);

    if (n) {
        n = 1;
    }
    SndSetFoot3dStatus(m, n);
    return n;
}

s32 Native_014d_GetMaxLoveParamIndex(void)
{
    return AtelGetMaxLoveParamIndex();
}

float Native_014e_GetAngleFromCenter(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int y;
    int x;
    int r;
    float ang;

    y = AtelPopStackInteger(a, ctx);
    x = AtelPopStackInteger(a, ctx);
    r = AtelPopStackInteger(a, ctx);
    y -= 0x80;
    x -= 0x80;
    if (x * x + y * y < r * r) {
        return 0.0f;
    }
    ang = CIatan2((float)y, (float)x);
    if (ang == 0.0f) {
        ang = 0.000001f;
    }
    return ang;
}

int Native_014f_AngleDiffWithin(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float c = AtelPopStackFloat(a, ctx);
    float b = AtelPopStackFloat(a, ctx);
    float t = AtelPopStackFloat(a, ctx);

    if (Math_MinAbs(Math_WrapAngle(b - c), t) < t) {
        return 1;
    }
    return 0;
}

s32 Native_0150_SndFoot3dOn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 1);
    return 1;
}

s32 Native_0151_FootstepHookEnable(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 Native_0152_SndFoot3dOff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 0);
    return 0;
}

s32 Native_0153_SndFoot3dOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(AtelPopStackInteger(a, ctx), 0);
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
    SndSetFootStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 Native_0157_SndFootOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFootStatus(AtelPopStackInteger(a, ctx), 0);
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
    SndSetKinuStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 Native_0165_SndKinuOffSlot(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetKinuStatus(AtelPopStackInteger(a, ctx), 0);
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
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    Native_0155_SndFootOnSlot(a, op, ctx);
    AtelPushStackInteger(a, ctx, v);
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
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    Native_0157_SndFootOffSlot(a, op, ctx);
    AtelPushStackInteger(a, ctx, v);
    Native_0165_SndKinuOffSlot(a, op, ctx);
    return 1;
}

void Native_015b_GiveEventReward(Actor *a, AtelOpState *st, ScriptCtx *ctx)
{
    struct { ExcelTextBase name; int equipmentFull; } reward;
    u16 wpn;
    s32 box_id;
    s32 win;
    u8 *text;

    EvGameState *ctrl;

    wpn = 0;
    SndSepPlaySimple(0x80000026);
    ctrl = AtelGetCurCtrlWork();
    reward.equipmentFull = 0;
    ctrl->flags.w |= 0x04000000;
    box_id = AtelPopStackInteger(a, ctx);
    win = AtelPopStackInteger(a, ctx);
    MsFieldItemGet(box_id);
    TOSetMacroCommandBaseType(win, 0, 0);
    TOSetMacroCommandBaseType(win, 1, 1);
    text = TkBtlEndGetText(0x401D);
    if (btlgetdata.itemCount != 0) {
        TkMsGetRomItem(btlgetdata.itemIds[0], &reward.name.bytes);
        TOSetMacroCommandNumber(win, 1, (int)btlgetdata.quantities[0]);
        if (btlgetdata.quantities[0] == 1) {
            text = TkBtlEndGetText(0x4018);
        } else {
            text = TkBtlEndGetText(0x4019);
        }
        MsSaveItemUse(btlgetdata.itemIds[0], btlgetdata.quantities[0]);
    }
    if (btlgetdata.hasKeyItem != 0) {
        reward.name.bytes = MsImportantName(btlgetdata.keyItemId);
        text = TkBtlEndGetText(0x4017);
        TkMsImportantSet(btlgetdata.keyItemId);
    }
    if (btlgetdata.equipmentCount != 0) {
        wpn = btlgetdata.equipmentIds[0];
        text = TkBtlEndGetText(0x4016);
        if (MsAddEquipment(MsGetSaveWeapon(wpn, &reward.name.bytes)) != 0) {
            reward.equipmentFull = 0;
        } else {
            reward.equipmentFull = 1;
        }
    }
    if (btlgetdata.gil != 0) {
        TOSetMacroCommandNumber(win, 1, btlgetdata.gil);
        text = TkBtlEndGetText(0x401A);
        MsPayGIL(-btlgetdata.gil);
    }
    TOSetMacroCommandNumber(win, 0, (sptr)reward.name.bytes);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0x100);
    AtelPushStackInteger(a, ctx, 0xD0);
    AtelPushStackInteger(a, ctx, 4);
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
    st->reward.equipment = wpn;
    st->reward.wait = 1;
    st->reward.window = win;
    {
        /* DEBT(FAKE): barrier keeps reward.equipmentFull load after st->reward.window store. */
        s32 f;
        __asm__("");
        f = reward.equipmentFull;
        st->reward.phase = 0;
        st->reward.inventoryFull = f;
        if (f == 0) {
            MsBtlGetInit();
        }
    }
    Atel_UcResume();
    AtelGetMesWinWork(win)->flags |= 0x10;
}

int Native_015b_GiveEventReward_Poll(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r = 0;
    int bits = Native_0084_MsgWaitEx_Poll(a, op);

    switch (op->reward.phase) {
    case 0:
        if (bits & 1) {
            op->reward.phase = 1;
        }
        break;
    case 1:
        if (op->reward.inventoryFull != 0) {
            Sg_MenuSetReserve(0x10001);
        }
        op->reward.phase = 2;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

int Native_015b_GiveEventReward_Result(void)
{
    EvGameState *ev = AtelGetCurCtrlWork();

    ev->flags.w &= ~0x4000000;
    Atel_UcResume();
    return 1;
}

int Native_015c_SetFootKickStay(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx) != 0;

    TkSndSetFootKickStay(v);
    return v;
}

s32 Native_015f_ImportantSet(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    TkMsImportantSet(v);
    return v;
}

s32 Native_0161_ImportantReset(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    TkMsImportantClear(v);
    return v;
}

int Native_0160_ImportantGet(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return MsImportantGet(AtelPopStackInteger(a, ctx));
}

s32 Native_0168_MusicPlayFast(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    SndMusicPlayFast(v);
    return v;
}

s32 Native_0169_MusicSetMute(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    SndMusicMuteSet(AtelPopStackInteger(a, ctx), first);
    return 1;
}

s32 Native_016a_MusicVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    SndMusicVolumeDirect(AtelPopStackInteger(a, ctx), first);
    return first;
}

int Native_017f_CurMusicVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int r = AtelGetMusicNumber();

    if (r >= 0) {
        SndMusicVolumeDirect(r, v);
    }
    return r;
}

int Native_016b_MusicVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndMusicVolumeTranslate(AtelPopStackInteger(a, ctx), y, x);
    return x;
}

int Native_0180_CurMusicVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = AtelGetMusicNumber();

    if (id >= 0) {
        SndMusicVolumeTranslate(id, y, x);
    }
    return id;
}

int Native_016e_SetMapMarkerPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);

    r->itemMap.x = x;
    r->itemMap.y = y;
    return 1;
}

int Native_016f_BackupEventJump(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int v = AtelPopStackInteger(a, ctx);

    r->resume.entry = v;
    r->resume.eventId = AtelGetNowEventJumpId();
    TkBackupEventJump(r);
    return v;
}

int Native_0170_BackupEventJump(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    r->resume.entry = x;
    r->resume.eventId = y;
    TkBackupEventJump(r);
    return x;
}

int Native_0171_CharRestoreHp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    PartySlot *p = MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx));

    p->recoveryBattles = 0;
    if ((u32)p->hp > (u32)p->maxHp) {
        return p->hp;
    }
    p->hp = p->maxHp;
    return p->maxHp;
}

int Native_0172_CharRestoreMp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    PartySlot *p = MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx));

    if ((u32)p->mp > (u32)p->maxMp) {
        return p->mp;
    }
    p->mp = p->maxMp;
    return p->hp;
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
    return AtelGetEffectFlag(AtelPopStackInteger(a, ctx));
}

void Native_0179_WaitEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_0179_WaitEffectFlag_Poll(Actor *a, AtelOpState *op) {
    return AtelGetEffectFlag(op->args.v0) ? 5 : 0;
}

int Native_017a_SetEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEffectFlag(v);
    return v;
}

int Native_017b_ClearEffectFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelClearEffectFlag(v);
    return v;
}

int Native_017c_MusicMultiStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(v);
    SndMusicMultiStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int Native_017d_MusicMultiStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicMultiStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int Native_017e_MusicCrossStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (SndGetNowPlayMusic() >= 0) {
        SndMusicCrossStart(y, x);
    } else {
        SndMusicReplayPointClear(y);
        SndMusicStart(y);
    }
    AtelRegistMusicNumber(y);
    return 1;
}

int Native_0184_MusicTempoDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int n;

    if (v >= -0x80) {
        if (v > 0x7F) {
            n = 0x7F;
        } else {
            n = v;
        }
    } else {
        n = -0x80;
    }
    SndMusicTempoDirect(n);
    return 1;
}

int Native_0185_MusicTempoTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);
    int n;

    if (v >= -0x80) {
        if (v > 0x7F) {
            n = 0x7F;
        } else {
            n = v;
        }
    } else {
        n = -0x80;
    }
    SndMusicTempoTranslate(id, n);
    return 1;
}

int Native_0186_MusicPitchDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (x < 0) {
        x = 0;
    }
    if (y < -0x80) {
        y = -0x80;
    }
    if (x > 0xFF) {
        x = 0xFF;
    }
    if (y > 0x7F) {
        y = 0x7F;
    }
    SndMusicPitchDirect(y, x);
    return 1;
}

int Native_0187_MusicPitchTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    if (x < 0) {
        x = 0;
    }
    if (y < -0x80) {
        y = -0x80;
    }
    if (x > 0xFF) {
        x = 0xFF;
    }
    if (y > 0x7F) {
        y = 0x7F;
    }
    SndMusicPitchTranslate(v, y, x);
    return v;
}

int Native_0188_MusicFadeOut(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id;

    if (v <= 0) {
        id = AtelGetMusicNumber();
        SndMusicStop(id);
        SndMusicClear(id);
        AtelRegistMusicNumber(-1);
    } else if (AtelGetMusicNumber() >= 0) {
        SndMusicVolumeFadeOut(AtelGetMusicNumber(), v);
        AtelRegistMusicNumber(-1);
    }
    return v;
}

int Native_01f8_MusicFadeOutTrack(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id;

    if (x <= 0) {
        id = AtelGetMusicNumber();
        SndMusicStop(id);
        SndMusicClear(id);
    } else if (y >= 0) {
        SndMusicVolumeFadeOut(y, x);
    }
    return x;
}

void Native_0189_SetMapIdPage(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelSetMapIdPage(AtelPopStackInteger(a, ctx));
}

int Native_0189_SetMapIdPage_Poll(void) {
    return 1;
}

int Native_018a_SetEffectFlags2Bit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEffectFlags2Bit(v);
    return v;
}

int Native_018b_ClearEffectFlags2Bit(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelClearEffectFlags2Bit(v);
    return v;
}

int Native_018c_SfxPitchDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    SndSePitchDirect(z, y, x);
    return 1;
}

int Native_018d_SfxPitchTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int w = AtelPopStackInteger(a, ctx);

    SndSePitchTranslate(w, z, y, x);
    return 1;
}

int Native_018e_VoiceVolumeDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(v);
    SndVagStreamVolumeDirect(v);
    return 0;
}

int Native_018f_VoiceVolumeTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(x);
    SndVagStreamVolumeTranslate(y, x);
    return 0;
}

int Native_0190_VoicePanDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(v);
    SndVagStreamPanDirect(v);
    return 0;
}

int Native_0191_VoicePanTranslate(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(x);
    SndVagStreamPanTranslate(y, x);
    return 0;
}

void Native_0192_SetInteractionRadiusBonus(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *g = AtelGetCurCtrlWork();

    g->interactionRadiusBonus = AtelPopStackFloat(a, ctx);
}

int Native_0194_SetAlternatePortrait(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetAlternatePortrait(v);
    return v;
}

int Native_0195_WaitEffectStateZero_Poll(void) {
    return AtelGetEffectState() ? 0 : 5;
}

int Native_0196_FpBindAttached(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    switch (a->bindingType) {
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelBindFp(a, v, a->bindingId);
    }
    return 1;
}

int Native_0198_AttachAnimDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    if (a->bindingType != ATEL_BIND_DOBJ) {
        return 0;
    }
    yiAttachAnimDObj(z, y, x);
    return 1;
}

int Native_0199_AttachAnimOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, y);
        AtelPushStackInteger(a, ctx, x);
        return Native_0198_AttachAnimDobj(a, op, ctx);
    }
    return 0;
}

int Native_01c9_DisposeAnimDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    yiDisposeAnimDObj(y, x);
    return 1;
}

int Native_01c8_DisposeAnimOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, v);
        return Native_01c9_DisposeAnimDobj(a, op, ctx);
    }
    return 0;
}

int Native_019a_AttachChrDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    if (a->character != 0) {
        yiAttachChrDObj(z, (sptr)a->character, x);
    }
    return 1;
}

int Native_019b_AttachChrOwnDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->bindingId);
    AtelPushStackInteger(a, ctx, y);
    AtelPushStackInteger(a, ctx, x);
    return Native_019a_AttachChrDobj(a, op, ctx);
}

int Native_019c_GetSubTitleIfVoiceOn(void) {
    SaveMenu *menu = MsGetSaveMenu();
    int r = 0;

    if ((menu->options.flags >> 8) & 1) {
        r = (menu->options.flags >> 9) & 1;
    }
    return r;
}

int Native_019f_IsCtrlRunning(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Atel_CtrlRunning(AtelPopStackInteger(a, ctx));
}

int Native_019e_IsCtrl0Running(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return Native_019f_IsCtrlRunning(a, op, ctx);
}

int Native_01a1_DobjSetMimeParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Vec4 v;
    float f0 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    float f3 = AtelPopStackFloat(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    v.x = f3;
    v.y = f2;
    v.z = f1;
    v.w = f0;
    yiSetMIMeParamDObj(id, &v);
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
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    yiTexSwapSetFrame(y, x);
    return 1;
}

int Native_01a6_PartyFillSlots(void) {
    int party[3];
    int mask = 0;
    int i;
    int j;

    MsGetSavePartyMember(&party[0], &party[1], &party[2]);
    for (i = 0; i < 8; i++) {
        if (MsGetSavePlyJoin(i) == 1) {
            mask |= 1 << i;
        }
    }
    for (i = 0; i < 3; i++) {
        if (party[i] != 0xFF) {
            mask &= ~(1 << party[i]);
        }
    }
    j = 0;
    for (i = 0; i < 3; i++) {
        if (party[i] == 0xFF) {
            if (mask == 0) {
                goto out; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            for (; ; j++) {
                if ((mask >> j) & 1) {
                    party[i] = j;
                    mask &= ~(1 << j);
                    j++;
                    break;
                }
            }
        }
    }
out:
    MsSetSavePartyMember(party[0], party[1], party[2]);
    return 1;
}

void Native_01a7_BtlGet(Actor *a, AtelOpState *st, ScriptCtx *ctx)
{
    u8 *buf[2];
    u16 wpn = 0;
    s32 f = 0;

    MsFieldItemGet(AtelPopStackInteger(a, ctx));
    if (btlgetdata.itemCount != 0) {
        MsSaveItemUse(btlgetdata.itemIds[0], btlgetdata.quantities[0]);
    }
    if (btlgetdata.hasKeyItem != 0) {
        TkMsImportantSet(btlgetdata.keyItemId);
    }
    if (btlgetdata.equipmentCount != 0) {
        wpn = btlgetdata.equipmentIds[0];
        /* DEBT(FAKE): reusing f for the result keeps the branchy 0/1 assignment */
        f = MsAddEquipment(MsGetSaveWeapon(wpn, &buf[0]));
        if (f != 0) {
            f = 0;
        } else {
            f = 1;
        }
    }
    if (btlgetdata.gil != 0) {
        MsPayGIL(-btlgetdata.gil);
    }
    st->reward.equipment = wpn;
    st->reward.phase = 0;
    st->reward.inventoryFull = f;
    if (f == 0) {
        MsBtlGetInit();
    }
}

int Native_01a7_BtlGet_Poll(Actor *a, AtelOpState *op) {
    int r = 0;
    u16 st = op->reward.phase;

    if (op->reward.inventoryFull == 0) {
        r = 5;
    } else {
        switch (st) {
        case 0:
            Sg_MenuSetReserve(0x10001);
            st = 1;
            break;
        case 1:
            r = 1;
            break;
        }
    }
    op->reward.phase = st;
    return r;
}

int Native_01a7_BtlGet_Result(Actor *a, AtelOpState *op) {
    if (op->reward.inventoryFull != 0) {
        MsBtlGetInit();
    }
    return 1;
}

int Native_01a8_GetChrKills(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->kills;
}

int Native_01a9_GetChrBattles(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->battles;
}

int Native_01aa_GetChrKnockouts(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->knockouts;
}

int Native_01ab_GetBattleCount(void) {
    return MsGetSaveBattleCount();
}

int Native_01ac_GetMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetMonsterCapture(AtelPopStackInteger(a, ctx));
}

int Native_01ad_AddMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AddMonsterCapture(AtelPopStackInteger(a, ctx), 1);
}

int Native_01ae_RemoveMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AddMonsterCapture(AtelPopStackInteger(a, ctx), -1);
}

int Native_01af_AddMonsterCaptureN(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(y, x);
}

int Native_01b0_MovieSetTexture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    Atel_SetMovieTexture(y, x);
    return y;
}

int Native_01b1_MovieRelease(void) {
    AtelReleaseMovie();
    return 1;
}

int Native_01b2_GetItemCount(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSaveItemNum(AtelPopStackInteger(a, ctx));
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
    int r = 0;
    int v = AtelPopStackInteger(a, ctx);

    if (MsEquipmentHasUnmarked()) {
        MsChangeWeaponWakka(v);
        r = 1;
    }
    return r;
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
    AtelSetForcePlaceId(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_01bd_SetWaterBattleEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelSetWaterBattleEffect(AtelPopStackInteger(a, ctx));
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
    int v = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    int n;

    if (i >= 0) {
        if (i > 3) {
            n = 3;
        } else {
            n = i;
        }
    } else {
        n = 0;
    }
    AtelSetEffectParam(n, v);
    return v;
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
    int v = AtelPopStackInteger(a, ctx);

    AtelSetBattleEnd(v);
    return v;
}

int Native_01c4_SetDispatchBattleEndSignals(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    AtelSetDispatchBattleEndSignals(v);
    return v;
}

int Native_0227_SetDispatchBattleEndSignals(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_01c4_SetDispatchBattleEndSignals(a, op, ctx);
}

void Native_01c5_AlBhedDictionary(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *g = AtelGetCurCtrlWork();
    int x;
    int y;

    g->f210.w &= ~0x10;
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    op->card.port = y;
    op->card.mode = x;
    op->card.phase = 0;
    op->card.dictionary = 0;
    op->card.slot = 0;
    op->card.found = 0;
    op->card.result = 2;
    op->card.firstAttempt = 1;
    op->card.retries = 4;
    TkMcSetExecPort(y);
}

extern s32 g_AtelCardType;
extern s32 g_AtelCardFreeKB;
extern s32 g_AtelCardFormatted;
extern s32 g_AtelCardFileHandle;
extern s32 g_AtelCardDictionaryBuf;


extern s32 g_AtelCardSlotUsedMask[4];
extern McTblGetDir g_AtelCardDirEntry;
extern char g_MenuSaveFilePath[];

int Native_01c5_AlBhedDictionary_Poll(Actor *a, AtelOpState *op)
{
    s32 res4;
    s32 res6;
    s32 res9;
    s32 res13;
    s32 res15;
    s32 res17;
    int ret = 0;
    int state = op->card.phase;

again:
    switch (state) {
    case 0:
        op->card.phase = 1;
        /* fallthrough */
    case 1:
        if (MenuSave_McSync(1, 0, 0) != 0) {
            op->card.phase = 3;
            state = 3;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 2:
        op->card.retries = 4;
        op->card.phase = 3;
        /* fallthrough */
    case 3:
        g_AtelCardType = 0;
        g_AtelCardFreeKB = 0;
        g_AtelCardFormatted = 0;
        if (TkMcGetInfo(TkMcGetExecPort(), &g_AtelCardType, &g_AtelCardFreeKB, &g_AtelCardFormatted) != 0) {
            op->card.phase = 1;
            break;
        }
        op->card.phase = 4;
        /* fallthrough */
    case 4: {
        int st = MenuSave_McSync(1, 0, &res4);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            if ((s8)(--op->card.retries) < 0) {
                if (op->card.slot != 0) {
                    op->card.result = 5;
                } else {
                    op->card.result = 0;
                }
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            op->card.phase = 2;
        }
        switch (res4) {
        case -2:
            if (op->card.mode == 1) {
                op->card.result = 4;
            } else {
                op->card.result = 2;
            }
            if (g_AtelCardType != 2) {
                op->card.result = 0;
            }
            state = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case -1:
            if (op->card.firstAttempt == 0) {
                op->card.result = 5;
                if (g_AtelCardType != 2) {
                    op->card.result = 0;
                }
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            /* fallthrough */
        case 0:
            op->card.firstAttempt = 0;
            if (g_AtelCardFormatted == 0) {
                if (op->card.mode == 1) {
                    if (g_AtelCardType != 2) {
                        op->card.result = 0;
                    } else {
                        op->card.result = 4;
                    }
                } else {
                    if (g_AtelCardType != 2) {
                        op->card.result = 0;
                    } else {
                        op->card.result = 2;
                    }
                }
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (g_AtelCardType != 2) {
                op->card.result = 0;
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (op->card.mode == 1 && g_AtelCardFreeKB >= TkCdSizeKBCached()) {
                op->card.result = 4;
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            op->card.slot = 0;
            op->card.phase = 5;
            state = 5;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        default:
            if (op->card.slot != 0) {
                op->card.result = 5;
            } else {
                op->card.result = 0;
            }
            state = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    case 5: {
        int i;
        for (i = 0; i < 4; i++) {
            g_AtelCardSlotUsedMask[i] = 0;
        }
        TkMcMakePath(g_AtelCardPathBuf, g_MenuSaveFilePath);
        if (TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = 6;
            state = 6;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    }
    case 7:
        if (TkMcGetDir(g_AtelCardPathBuf, 1, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = 6;
            state = 6;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    case 6: {
        int st = MenuSave_McSync(1, 0, &res6);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
            break;
        }
        if (res6 == 1) {
            int idx = TkParseLast2Digits(g_AtelCardDirEntry.name);
            g_AtelCardSlotUsedMask[idx / 32] |= 1 << idx;
            op->card.phase = 7;
            state = 7;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (res6 != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 8;
        state = 8;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 8: {
        int idx;
        if (op->card.slot >= 0x63) {
            op->card.result = 6;
            state = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        idx = op->card.slot;
        if (!((g_AtelCardSlotUsedMask[idx / 32] >> idx) & 1)) {
            op->card.slot = idx + 1;
            state = 8;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        TkMcMakeFilePath(g_AtelCardPathBuf, g_MenuSaveFilePath, idx);
        if (TkMcGetDir(g_AtelCardPathBuf, 0, 1, &g_AtelCardDirEntry) == 0) {
            op->card.phase = 9;
            state = 9;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    }
    case 9: {
        int st = MenuSave_McSync(1, 0, &res9);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (res9 == 0) {
            op->card.phase = 8;
            op->card.slot++;
            break;
        }
        if (res9 == 1) {
            if (g_AtelCardDirEntry.size == sizeof(SaveFile)) {
                if (op->card.mode == 1) {
                    op->card.result = 4;
                    state = 0x12;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                op->card.phase = 0xA;
                state = 0xA;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (op->card.mode == 1 && g_AtelCardFreeKB + (int)((u32)(g_AtelCardDirEntry.size + 0x3FF) >> 10) >= 0x1A) {
                op->card.result = 4;
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            op->card.phase = 8;
            op->card.slot++;
            break;
        }
        if (res9 != -4) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 8;
        op->card.slot++;
        break;
    }
    case 0xA:
        if (TkMcOpen(g_AtelCardPathBuf, 1) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xB;
        state = 0xB;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xB: {
        int st = MenuSave_McSync(1, 0, &g_AtelCardFileHandle);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (g_AtelCardFileHandle < 0) {
            op->card.phase = 8;
            op->card.slot++;
        }
        op->card.phase = 0xC;
        state = 0xC;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0xC:
        if (TkMcSeek(g_AtelCardFileHandle, 0x3D50, 0) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xD;
        state = 0xD;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xD: {
        int st = MenuSave_McSync(1, 0, &res13);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (res13 != 0x3D50) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xE;
        state = 0xE;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0xE:
        if (TkMcRead(g_AtelCardFileHandle, &g_AtelCardDictionaryBuf, sizeof(g_AtelCardDictionaryBuf)) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xF;
        state = 0xF;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xF: {
        int st = MenuSave_McSync(1, 0, &res15);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
            break;
        }
        if (res15 != 4) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0x10;
        state = 0x10;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0x10:
        if (TkMcClose(g_AtelCardFileHandle) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0x11;
        state = 0x11;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x11: {
        int st = MenuSave_McSync(1, 0, &res17);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (res17 == 0) {
            op->card.slot++;
            op->card.dictionary |= g_AtelCardDictionaryBuf;
            op->card.found = 1;
            op->card.phase = 8;
            break;
        }
        op->card.phase = 2;
        break;
    }
    case 0x12:
        ret = 5;
        break;
    }
done:
    return ret;
}

int Native_01c5_AlBhedDictionary_Result(Actor *a, AtelOpState *op)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int r = op->card.result;

    if (op->card.mode == 1) {
        switch (r) {
        case 6:
            r = 3;
            break;
        case 4:
            r = 4;
            break;
        case 0:
        case 2:
        case 5:
            r = 0;
            break;
        }
    } else if (r == 6) {
        AtelRegistAlbhedDic(op->card.found, op->card.dictionary);
        if (op->card.found == 0) {
            r = 2;
        }
    }
    g->f210.w |= 0x10;
    return r;
}

int Native_01c6_TakeFirstCallFlag(void) {
    return TkTakeFirstCallFlag();
}

int Native_01c7_GetCdSizeKb(void) {
    return TkCdSizeKBCached();
}

int Native_01cb_SetKeepBattlePos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    t->flags38.raw |= 4;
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
            op_et_bindeff_draw_on(a->character);
            a->flags38.raw |= 0x10;
        }
    }
    return 1;
}

int Native_01cf_BindEffDrawOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            op_et_bindeff_draw_off(a->character);
            a->flags38.raw &= ~0x10;
        }
    }
    return 1;
}

int Native_0205_BindEffWalkOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 0);
        }
    }
    return 1;
}

int Native_0206_BindEffWalkOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, 0);
        }
    }
    return 1;
}

int Native_0207_BindEffBreathOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 1);
        }
    }
    return 1;
}

int Native_0208_BindEffBreathOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, 1);
        }
    }
    return 1;
}

int Native_0209_BindEffWaterOn(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 2);
        }
    }
    return 1;
}

int Native_020a_BindEffWaterOff(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2OffSome(a, 2);
        }
    }
    return 1;
}

int Native_01df_SetKeepBattleMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    if (t->bindingType == ATEL_BIND_CHARACTER) {
        t->flags38.raw |= 8;
    }
    return 1;
}

int Native_01d0_SetOwnKeepBattleMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return Native_01df_SetKeepBattleMotion(a, op, ctx);
}

void Native_01d1_WaitFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_01d1_WaitFrames_Poll(Actor *a, AtelOpState *op) {
    if (g_FFXPcFlag == 0) {
        return 5;
    }
    if (D_005661F4 != 0) {
        return 5;
    }
    op->args.v0 -= 1;
    return op->args.v0 < 1;
}

int Native_01d2_MsgTextMatchesSave(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *p = TkGetSaveEventAddress();
    int v = AtelPopStackInteger(a, ctx);
    char *s;
    int r;

    if (TkGetSaveConfigEnglish()) {
        s = Msg_Text1(v);
    } else {
        s = Msg_TextAlt(v);
    }
    r = func_002F05E8(s, p->textEC);
    if (r != 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

int Native_01d3_SetReverbPlaySwitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    SndSetReverbPlaySwitch(v);
    return v;
}

int Native_01d4_ChrSetEnClip(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);

    if (x != 0) {
        x = 1;
    }
    if (a->attachments.bindings.parts.characters[i] != 0) {
        if ((a->attachmentMask >> i) & 1) {
            Ch_EnClip(a->attachments.bindings.parts.characters[i], x);
        }
    }
    a->attachments.clipFlags[i].enabled = x;
    return x;
}

int Native_022f_ChrSetVu1Clipmode(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);

    if (x != 0) {
        x = 1;
    }
    if (a->attachments.bindings.parts.characters[i] != 0) {
        if ((a->attachmentMask >> i) & 1) {
            Ch_Vu1SetClipmode(a->attachments.bindings.parts.characters[i], x);
        }
    }
    a->attachments.clipFlags[i].mode = x;
    return x;
}

int Native_01d5_CdQueueModuleRead(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    vt->f88(y, x);
    return 1;
}

int Native_01d6_VoiceGetStreamPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();
    int v = AtelPopStackInteger(a, ctx);
    s32 buf[2];
    u32 t;

    Atel_GetVoiceStreamParams(v, &buf[0], &buf[1]);
    t = SndStreamDVDPos(v);
    if (t == 0xFFFFFFFF) {
        v = 0;
    } else {
        v = Atel_StreamSeek(0, &buf[1], &buf[0], v, t);
        vt->f8C(v);
    }
    return v;
}

int Native_01d7_CdQueueSector(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();
    int v = AtelPopStackInteger(a, ctx);

    vt->f8C(v);
    return v;
}

s32 Native_01d8_VibrateStartLevel(Actor *actor, AtelOpState *op, ScriptCtx *ctx) {
    s32 channel;
    s32 duration;
    s32 start;
    /* DEBT(REG): retain the target strength in s3 across the remaining stack pops. */
    register s32 target __asm__("$19");
    s32 slot;
    s32 slotIndex;
    s32 channelIndex;
    s32 startStrength;
    s32 targetStrength;

    duration = AtelPopStackInteger(actor, ctx);
    target = AtelPopStackInteger(actor, ctx);
    start = AtelPopStackInteger(actor, ctx);
    channel = AtelPopStackInteger(actor, ctx);
    slot = AtelPopStackInteger(actor, ctx);
    if (slot >= 0) {
        slotIndex = (slot >= 8) ? 7 : slot;
    } else {
        slotIndex = 0;
    }
    if (channel >= 0) {
        channelIndex = (channel >= 2) ? 1 : channel;
    } else {
        channelIndex = 0;
    }
    if (start >= 0) {
        startStrength = (start >= 0x80) ? 0x7F : start;
    } else {
        startStrength = 0;
    }
    if (target >= 0) {
        targetStrength = (target >= 0x80) ? 0x7F : target;
    } else {
        targetStrength = 0;
    }
    Vibrate_StartLevel(slotIndex, channelIndex, startStrength, targetStrength, duration);
    return 1;
}

int Native_01da_VibrateStartLevel3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int e = AtelPopStackInteger(a, ctx);
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);

    Vibrate_StartLevel(3, b, c, d, e);
    return 1;
}

int Native_01db_VibrateStop(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkStopVibrate(v);
    return v;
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

void Native_01dd_VibrateWait3Arg(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_01dd_VibrateWait3Arg_Poll(Actor *a, AtelOpState *op) {
    return TkGetVibrateOn(op->args.v0) ? 0 : 5;
}

void Native_01de_VibrateWait3(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 3);
    Native_01dd_VibrateWait3Arg(a, op, ctx);
}

int Native_01de_VibrateWait3_Poll(Actor *a, AtelOpState *op) {
    return Native_01dd_VibrateWait3Arg_Poll(a, op);
}

int Native_01ea_VibrateSetStreamExt(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelSetVibrateStreamExt(AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)));
    return 1;
}

int Native_01ec_VibrateSetStream(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    AtelRumbleBank *w = AtelGetCurCtrlWork()->rumbleBank;

    if (w != 0) {
        TkSetVibrateStream(y, x, w);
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

int func_00133A10(Actor *actor, void *op, ScriptCtx *ctx)
{
    int value = AtelPopStackInteger(actor,ctx);
    AtelRumbleBank *bank = TkGetCommonVibrate();
    TkSetVibrateStream(1, value, bank);
    return 1;
}

u8 *AtelGetSaveMes(int x) {
    return MsMenuGetText(3, x, MsGetSaveConfigHiragana());
}

int Native_01d9_SetChr6Name(void) {
    char buf[256];
    char *s = (char *)AtelGetSaveMes(0x202C);

    if (TkGetSaveConfigEnglish() == 0) {
        Atel_NameToLang1((u8 *)s, buf);
        s = buf;
    }
    func_002F072C(MsGetSaveChrName(6), s);
    return 1;
}

int Native_01e0_ChrSetEffectLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            Ch_EffectSetEffectLevel(a->character, v);
            return 1;
        }
    }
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

void Native_01e2_EnableHamonEffect(void) {
    yiScreff_enable();
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

void Native_01e3_DisableHamonEffect(void) {
    yiScreff_disable();
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

void Native_01e4_SetHamonWave(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    float fy = y; /* DEBT(FAKE): y/z are moved to the argument registers before id */
    float fz = z;

    __asm__("" : "+f"(fz) : "f"(fy)); /* DEBT(ORDER): prepare y and z before id. */
    yiScreff_setWave(id, x, fy, fz);
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

int Native_021e_InitHamonParam(void) {
    yiScreff_initParam();
    return 1;
}

void Native_01e5_SetHamonColor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    yiScreff_setColor(z, y, x);
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

int Native_01e6_SetHamonFadeLine(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    yiScreff_setFadeLine(id, f1, f0);
    return id;
}

int Native_01e7_MusicPhraseStart(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(y);
    SndMusicPhraseStart(y, x);
    AtelRegistMusicNumber(y);
    return 1;
}

int Native_01e8_SepClear(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndSepClear(AtelPopStackInteger(a, ctx));
    return 1;
}

float Native_01f0_SetHalfTurnAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);

    AtelSetHalfTurnAngle(f);
    return f;
}

float Native_01f1_GetHalfTurnAngle(void) {
    return AtelGetHalfTurnAngle();
}

int Native_01f2_GetSummonJoinMask(void) {
    int mask = 0;
    int i;

    for (i = 8; i < 16; i++) {
        if (MsGetSavePlyJoin(i)) {
            mask |= 1 << i;
        }
    }
    return mask;
}

int Native_01f3_SummonChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    char tmp[32];
    int n = 0;
    int cnt = 0;
    int i;
    AtelVarRef dstVar;
    int mask1;
    int mask2;
    int mask;

    dstVar.id = AtelPopStackInteger(a, ctx);
    mask1 = AtelPopStackInteger(a, ctx);
    mask2 = AtelPopStackInteger(a, ctx);
    mask = mask1 | mask2;

    dstVar.text = AtelGetRealVarAdrs(a, dstVar.id);
    *dstVar.text = 0;
    func_002F032C(dstVar.text, g_AtelChoiceTextPrefixCode);
    for (i = 8; i < 16; i++) {
        int st = 0;

        if ((mask >> i) & 1) {
            if ((mask2 >> i) & 1) {
                st = 2;
            } else {
                st = 1;
            }
        }
        if (st != 0) {
            if (n != 0) {
                func_002F032C(dstVar.text, g_AtelChoiceNewlineCode);
            }
            switch (st) {
            case 1:
                func_002F032C(dstVar.text, g_AtelChoiceDisabledColorCode);
                break;
            case 2:
                tmp[0] = 0x10;
                tmp[1] = cnt + '0';
                tmp[2] = 0;
                func_002F032C(dstVar.text, g_AtelChoiceEnabledColorCode);
                cnt++;
                func_002F032C(dstVar.text, tmp);
                break;
            }
            n++;
            func_002F032C(dstVar.text, AtelGetSummonNameforFinalBattleSelector(i));
        }
    }
    return cnt << 8;
}

int Native_01f4_MaskNthBitHigh(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mask = AtelPopStackInteger(a, ctx);
    int want = AtelPopStackInteger(a, ctx);
    int n = 0;
    int i;

    for (i = 8; i < 16; i++) {
        if ((mask >> i) & 1) {
            if (want == n) {
                return i;
            }
            n++;
        }
    }
    return -1;
}

int Native_01f5_MenuSetDummyControlerFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    TkMenuSetDummyControlerFlag(v);
    return v;
}

int Native_01f6_SetDummyCtrlPending(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkMenuSetDummyControlerPending(1 << v);
    return v;
}

void Native_0232_PulseDummyCtrlPending(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int m = 1 << v;

    op->args.v1 = AbmapGetDummyCtrlPulsePolls();
    op->args.v0 = m;
}

int Native_0232_PulseDummyCtrlPending_Poll(Actor *a, AtelOpState *op) {
    int h = op->args.v0;
    int r;

    op->args.v1 -= 1;
    r = op->args.v1 > 0 ? 0 : 5;
    TkMenuSetDummyControlerPending(h);
    return r;
}

int Native_01f7_BtlEndMovieFadeout(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    AtelRegistBattleEndMovieFadeout(z, y, x);
    return 0;
}

int Native_01f9_PartyRemoveClearBit4(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    Native_00cb_PartyRemove(a, op, ctx);
    MsSetSavePlyBit4(v, 0);
    return 1;
}

int Native_01fb_GetMenuHelpExtMode(void) {
    return TOMenuHelpGetExtMode();
}

int Native_01fa_GetMenuHelpExtArg(void) {
    return TOMenuHelpGetExtArg();
}

int Native_01fc_LearnCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(y, x, 1);
}

void Native_0216_LearnCommandMsg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int cmd = AtelPopStackInteger(a, ctx);
    int chr = AtelPopStackInteger(a, ctx);
    int win = AtelPopStackInteger(a, ctx);
    u8 *mes;
    EvGameState *ev;
    AtelMessageWindow *eff;

    if (MsGetSaveCommand(chr, cmd)) {
        op->learn.phase = 2;
        return;
    }
    SndSepPlaySimple(0x80000026);
    mes = TkBtlEndGetText(0x401E);
    ev = AtelGetCurCtrlWork();
    ev->flags.w |= 0x4000000;
    TOSetMacroCommandBaseType(win, 0, 0);
    TOSetMacroCommandBaseType(win, 1, 0);
    TOSetMacroCommandNumber(win, 0, (sptr)TOGetSaveChrName(chr));
    TOSetMacroCommandNumber(win, 1, (sptr)TkMn2GetCommandName(cmd));
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0x100);
    AtelPushStackInteger(a, ctx, 0xD0);
    AtelPushStackInteger(a, ctx, 4);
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
    op->learn.phase = 0;
    op->learn.window = win;
    op->learn.wait = 1;
    Atel_UcResume();
    eff = AtelGetMesWinWork(win);
    eff->flags |= 0x10;
}

int Native_0216_LearnCommandMsg_Poll(Actor *a, AtelOpState *op) {
    int bits = Native_0084_MsgWaitEx_Poll(a, op);
    int r = 0;

    switch (op->learn.phase) {
    case 0:
        if (bits & 1) {
            op->learn.phase = 1;
        }
        break;
    case 1:
        op->learn.phase = 2;
        break;
    case 2:
        r = 5;
        break;
    }
    return r;
}

int Native_0216_LearnCommandMsg_Result(Actor *a, AtelOpState *op) {
    int h = op->learn.character;
    int k = op->learn.command;
    GameFlags *f = &AtelGetCurCtrlWork()->flags;

    f->b.b26 = 0;
    Atel_UcResume();
    return MsSetSaveCommandWithPrefix(h, k, 1);
}

int Native_01fd_ForgetCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(y, x, 0);
}

int Native_01fe_GetSaveCommand(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsGetSaveCommand(y, x);
}

int Native_020c_SetKeepBattlePosParty(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);

    AtelGetBasicWork(id)->flags38.raw |= 0x100;
    AtelPushStackInteger(a, ctx, id);
    return Native_01cb_SetKeepBattlePos(a, op, ctx);
}

int Native_020b_SetOwnKeepBattlePosParty(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->flags38.raw |= 0x100;
    return Native_01ca_SetOwnKeepBattlePos(a, op, ctx);
}

int Native_020d_SetSphereMonitor(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetSphereMonitor(v);
    return v;
}

int Native_020e_GetSphereMonitor(void) {
    return AtelGetSphereMonitor();
}

int Native_020f_SetForceBattleMap(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v;

    AtelSetForceBattleMapId(AtelPopStackInteger(a, ctx));
    v = Atel_GetBattleMapId(AtelGetNowEventJumpMapNo());
    Enc_ResetAll(v);
    return v;
}

int Native_0210_SetHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(v, 1);
    return v;
}

int Native_023b_GetHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetHelpEventFlag(AtelPopStackInteger(a, ctx));
}

int Native_023c_AllHelpEventFlags(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int base = AtelPopStackInteger(a, ctx);
    int i;

    for (i = 0; i < n; i++) {
        if (!AtelGetHelpEventFlag(base + i)) {
            break;
        }
    }
    return i == n;
}

int Native_0211_ClearHelpEventFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(v, 0);
    return v;
}

int Native_0212_SetCameraWaterLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    float f = AtelPopStackFloat(a, ctx);
    int on = AtelPopStackInteger(a, ctx) != 0;

    g->f208 = f;
    g->flags.b.b16 = on;
    return on;
}

int Native_0214_ChrGetOptposElem(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    if (t->bindingType == ATEL_BIND_CHARACTER) {
        if (t->character != 0) {
            return Ch_OptposGetElement(t->character, x, 0);
        }
    }
    return 0;
}

int Native_0213_ChrGetAttachBone(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->id);
    AtelPushStackInteger(a, ctx, v);
    return Native_0214_ChrGetOptposElem(a, op, ctx);
}

int Native_0215_SetLegendAbility(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int n = AtelPopStackInteger(a, ctx);

    if (n >= 18) {
        return 0;
    }
    if (n < 0) {
        return 0;
    }
    if (x >= 3) {
        x = 2;
    }
    return TkSetLegendAbility(n, x > 0 ? x : 1);
}

int Native_0217_BtlGetInit(void) {
    MsBtlGetInit();
    return 1;
}

int Native_0218_GetMonsterCapture(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetMonsterCapture(AtelPopStackInteger(a, ctx));
}

int Native_0219_AddMonsterCaptureN(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(y, x);
}

int Native_021a_CheckCaptMonster(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AtelCheckCaptMonster(0, y, x, 0);
}

int Native_021b_CheckCaptMonster(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AtelCheckCaptMonster(1, y, x, 0);
}

int Native_021c_CheckCaptMonster(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelCheckCaptMonster(2, 0, AtelPopStackInteger(a, ctx), 0);
}

int Native_021d_PrimerHandOut(void) {
    struct { int count; u8 *name; } buf;
    u16 *p;
    int i;
    int r = 0;

    p = MsGetSaveWeaponList(0, 0, 0, &buf.count);
    for (i = 0; i < buf.count; i++, p++) {
        int id = *p;

        if ((MsGetSaveWeapon(id, &buf.name)->flags >> 3) & 1) {
            MsEquipSaveWeapon(0, 0, id);
            r = 1;
            TkMsSetSaveParamAll();
        }
    }
    return r;
}

int Native_021f_EnableLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetLoveParamDisable(v, 0);
    return v;
}

int Native_0220_DisableLoveParam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetLoveParamDisable(v, 1);
    return v;
}

int func_00134EB0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int i = AtelPopStackInteger(a, ctx);

    return D_0036E998[i];
}

int func_00134EE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int i = AtelPopStackInteger(a, ctx);

    return D_0036F0E0[i];
}

int Native_0223_SetVibrateConfig(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u32 *flags = &MsGetSaveMenu()->options.mask;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~0x10) | (on << 4);
    TkSetControlerActuatorMode();
    return on;
}

int Native_0224_GetVibrateConfig(void) {
    SaveMenu *menu = MsGetSaveMenu();

    return (menu->options.flags >> 4) & 1;
}

int Native_0225_ShopSetRatio(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetShopRatio(v);
    return v;
}

int Native_0226_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    pppFpSetDisp(v);
    return v;
}

int Native_0229_SetBattleEndElem0Off(Actor *a) {
    a->flags38.raw |= 0x200;
    return 1;
}

int Native_022a_SetBattleEndElem1Off(Actor *a) {
    a->flags38.raw |= 0x400;
    return 1;
}

void Native_022b_WaitAbilityMapStart(Actor *a, AtelOpState *op) {
    op->args.v0 = 0;
    op->args.v1 = 10;
}

s32 Native_022b_WaitAbilityMapStart_Poll(s32 arg0, AtelOpState *arg1) {
    s32 var_16;
    s32 var_17;
    s32 var_3;

    var_3 = 0;
    var_17 = arg1->args.v0;
    var_16 = arg1->args.v1;
    switch (var_17) {                               /* irregular */
    case 0:
        if (var_16 != 0) {
            var_16 -= 1;
        } else {
            var_17 = 1;
        }
        break;
    case 1:
        var_3 = (AbmapIsRunning() == 0) ? 0 : 5;
        break;
    }
    arg1->args.v0 = var_17;
    arg1->args.v1 = var_16;
    return var_3;
}
int Native_022c_MenuSetDummyAnalogControler(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    TOMenuSetDummyAnalogControler(y, x);
    return 1;
}

void Native_022d_WaitPadButton(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_022d_WaitPadButton_Poll(Actor *a, AtelOpState *op) {
    int mask = op->args.v0;

    return (TkGetControlerBind(0, 0, AtelGetControler()) & mask) ? 5 : 0;
}

int Native_022e_SetMcfpInWater(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int w = AtelPopStackInteger(a, ctx);

    AtelSetMCFPInWater(w, z, y, x);
    return 1;
}

int Native_0230_SetOwnKeepBattleResHide(Actor *a) {
    a->flags38.raw |= 0x800;
    return 1;
}

int Native_0231_SetKeepBattleResHide(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelGetBasicWork(AtelPopStackInteger(a, ctx))->flags38.raw |= 0x800;
    return 1;
}

int Native_0233_SetMainFrameRatio(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkMn2SetMainFrameRatioDiff(v);
    return v;
}

int Native_0234_FlushAlbhedDic(void) {
    AtelFlushAlbhedDic();
    return 1;
}

int Native_0235_GetAlbhedDicBits(void) {
    return AtelGetAlbhedDicBits();
}

char *Native_0236_MsgGetText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (TkGetSaveConfigEnglish()) {
        return Msg_Text1(v);
    }
    return Msg_Text(v);
}

int Native_0237_BuildChoiceText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char tmp[4];
    int cur = -1;
    int n = 0;
    int i;
    AtelVarRef dstVar;
    AtelVarRef srcVar;
    int mask;
    int cnt;

    dstVar.id = AtelPopStackInteger(a, ctx);
    srcVar.id = AtelPopStackInteger(a, ctx);
    mask = AtelPopStackInteger(a, ctx);
    cnt = AtelPopStackInteger(a, ctx);

    dstVar.text = AtelGetRealVarAdrs(a, dstVar.id);
    srcVar.strings = AtelGetRealVarAdrs(a, srcVar.id);
    *dstVar.text = 0;
    func_002F032C(dstVar.text, g_AtelChoiceTextPrefixCode);
    for (i = 0; i < cnt; i++) {
        char *s = *srcVar.strings;
        int on = (mask >> i) & 1;

        srcVar.strings++;
        if (on != cur) {
            if (on) {
                func_002F032C(dstVar.text, g_AtelChoiceEnabledColorCode);
            } else {
                func_002F032C(dstVar.text, g_AtelChoiceDisabledColorCode);
            }
        }
        cur = on;
        if (on) {
            tmp[0] = 0x10;
            tmp[1] = n + '0';
            tmp[2] = 0;
            func_002F032C(dstVar.text, tmp);
            n++;
        }
        func_002F032C(dstVar.text, s);
        if (i < cnt - 1) {
            func_002F032C(dstVar.text, g_AtelChoiceNewlineCode);
        }
    }
    func_002F032C(dstVar.text, g_AtelChoiceEndColorCode);
    func_002F072C(dstVar.text + func_002F0840(dstVar.text) + 1, dstVar.text);
    return n << 8;
}
