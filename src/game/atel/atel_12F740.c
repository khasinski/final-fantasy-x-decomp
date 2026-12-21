/* tu_060 0x12f740-0x135510: low; unk_12F740 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_expansion.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/globals.h"

int func_0012F740(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    a->flags34.b.b31 = on;
    return on;
}

u8 *func_0012F788(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int k = AtelPopStackInteger(a, ctx) * 2;
    int id = AtelPopStackInteger(a, ctx);
    u16 *t = (u16 *)MacroDic_Section(id, func_00138240());

    if (func_0013A398()) {
        k++;
    }
    return (u8 *)t + t[k];
}


int func_0012F808(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    tab = (u16 *)MacroDic_Section(id, func_00138240());
    func_002F032C(dst, D_0056A400);
    for (i = 0; i < count; i++) {
        int k = *arrVar.integer++ * 2;
        int bit;
        char *s;

        if (func_0013A398()) {
            k++;
        }
        s = (char *)tab + tab[k];
        bit = (mask >> i) & 1;
        if (bit != prev) {
            if (bit != 0) {
                func_002F032C(dst, D_0056A3E0);
            } else {
                func_002F032C(dst, D_0056A3E8);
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
            func_002F032C(dst, D_0056A3F0);
        }
    }
    func_002F032C(dst, D_0056A3F8);
    return n_on << 8;
}

int func_0012FA00(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

s32 func_0012FA90(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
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
    func_00139E98(duration, 0);
    return duration;
}

s32 func_0012FB10(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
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
    func_00139E98(duration, 0x7F);
    return duration;
}

s32 func_0012FB90(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetPos(AtelPopStackInteger(a, ctx), first);
    return 1;
}

s32 func_0012FBF0(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    Yn_GuideMapSetSize(v);
    return v;
}

u32 func_0012FC28(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    u32 v = AtelPopStackInteger(a, ctx);

    if (v != 0) {
        v |= 0x80000000;
    }
    a->guideMapFlagsOverride = v;
    return v;
}

int func_0012FC70(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_0012FCE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();

    ctrl->flags.init.b23 = on;
    return on;
}

int func_0012FD30(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEncountBattleEndStatus(v, b, c);
    return v;
}

s32 func_0012FDB0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx) != 0;

    if (a->boundPcId != ATEL_PC_NONE) {
        SndSetFoot3dStatus(a->boundPcId, v);
    }
    return v;
}

int func_0012FE08(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int m = AtelPopStackInteger(a, ctx);

    if (n) {
        n = 1;
    }
    SndSetFoot3dStatus(m, n);
    return n;
}

s32 func_0012FE70(void)
{
    return func_00138520();
}

float func_0012FE90(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_0012FF58(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float c = AtelPopStackFloat(a, ctx);
    float b = AtelPopStackFloat(a, ctx);
    float t = AtelPopStackFloat(a, ctx);

    if (Math_MinAbs(Math_WrapAngle(b - c), t) < t) {
        return 1;
    }
    return 0;
}

s32 func_0012FFF0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 1);
    return 1;
}

s32 func_00130018(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 func_00130048(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(a->boundPcId, 0);
    return 0;
}

s32 func_00130070(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFoot3dStatus(AtelPopStackInteger(a, ctx), 0);
    return 0;
}

s32 func_001300A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetFootStatus(a->boundPcId, 1);
    return 1;
}

s32 func_001300D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetFootStatus(a->boundPcId, 0);
    return 1;
}

s32 func_00130110(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFootStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 func_00130140(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetFootStatus(AtelPopStackInteger(a, ctx), 0);
    return 1;
}

s32 func_00130170(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetKinuStatus(a->boundPcId, 1);
    return 1;
}

s32 func_001301A8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    if (a->boundPcId == ATEL_PC_NONE) {
        return 0;
    }
    SndSetKinuStatus(a->boundPcId, 0);
    return 1;
}

s32 func_001301E0(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetKinuStatus(AtelPopStackInteger(a, ctx), 1);
    return 1;
}

s32 func_00130210(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    SndSetKinuStatus(AtelPopStackInteger(a, ctx), 0);
    return 1;
}

s32 func_00130240(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001300A0(a, op, ctx);
    func_00130170(a, op, ctx);
    return 1;
}

int func_00130290(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    func_00130110(a, op, ctx);
    AtelPushStackInteger(a, ctx, v);
    func_001301E0(a, op, ctx);
    return 1;
}

s32 func_00130320(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_001300D8(a, op, ctx);
    func_001301A8(a, op, ctx);
    return 1;
}

int func_00130370(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    func_00130140(a, op, ctx);
    AtelPushStackInteger(a, ctx, v);
    func_00130210(a, op, ctx);
    return 1;
}

void func_00130400(Actor *a, AtelOpState *st, ScriptCtx *ctx)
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
    func_001DD578(box_id);
    func_00206860(win, 0, 0);
    func_00206860(win, 1, 1);
    text = TkBtlEndGetText(0x401D);
    if (btlgetdata.itemCount != 0) {
        TkMsGetRomItem(btlgetdata.itemIds[0], &reward.name.bytes);
        func_00206888(win, 1, (int)btlgetdata.quantities[0]);
        if (btlgetdata.quantities[0] == 1) {
            text = TkBtlEndGetText(0x4018);
        } else {
            text = TkBtlEndGetText(0x4019);
        }
        MsSaveItemUse(btlgetdata.itemIds[0], btlgetdata.quantities[0]);
    }
    if (btlgetdata.hasKeyItem != 0) {
        reward.name.address = (s32)MsImportantName(btlgetdata.keyItemId);
        text = TkBtlEndGetText(0x4017);
        TkMsImportantSet(btlgetdata.keyItemId);
    }
    if (btlgetdata.equipmentCount != 0) {
        wpn = btlgetdata.equipmentIds[0];
        text = TkBtlEndGetText(0x4016);
        if (MsAddEquipment(MsGetSaveWeapon(wpn, &reward.name.address)) != 0) {
            reward.equipmentFull = 0;
        } else {
            reward.equipmentFull = 1;
        }
    }
    if (btlgetdata.gil != 0) {
        func_00206888(win, 1, btlgetdata.gil);
        text = TkBtlEndGetText(0x401A);
        MsPayGIL(-btlgetdata.gil);
    }
    func_00206888(win, 0, reward.name.address);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0x100);
    AtelPushStackInteger(a, ctx, 0xD0);
    AtelPushStackInteger(a, ctx, 4);
    func_00129F60(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_00129FF8(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, (s32)text);
    func_00129E88(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_0012A058(a, st, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_0012A238(a, st, ctx);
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

int func_00130768(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r = 0;
    int bits = func_0012A7E0(a, op);

    switch (op->reward.phase) {
    case 0:
        if (bits & 1) {
            op->reward.phase = 1;
        }
        break;
    case 1:
        if (op->reward.inventoryFull != 0) {
            SaveDataIsScreenClosed(0x10001);
        }
        op->reward.phase = 2;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

int func_00130810(void)
{
    EvGameState *ev = AtelGetCurCtrlWork();

    ev->flags.w &= ~0x4000000;
    Atel_UcResume();
    return 1;
}

int func_00130848(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx) != 0;

    TkSndSetFootKickStay(v);
    return v;
}

s32 func_00130880(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    TkMsImportantSet(v);
    return v;
}

s32 func_001308B8(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    func_00124528(v);
    return v;
}

int func_001308F0(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    return MsImportantGet(AtelPopStackInteger(a, ctx));
}

s32 func_00130918(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    func_002D85E0(v);
    return v;
}

s32 func_00130950(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    func_002D85E8(AtelPopStackInteger(a, ctx), first);
    return 1;
}

s32 func_001309B0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 first = AtelPopStackInteger(a, ctx);

    SndMusicVolumeDirect(AtelPopStackInteger(a, ctx), first);
    return first;
}

int func_00130A10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int r = AtelGetMusicNumber();

    if (r >= 0) {
        SndMusicVolumeDirect(r, v);
    }
    return r;
}

int func_00130A60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndMusicVolumeTranslate(AtelPopStackInteger(a, ctx), y, x);
    return x;
}

int func_00130AD8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = AtelGetMusicNumber();

    if (id >= 0) {
        SndMusicVolumeTranslate(id, y, x);
    }
    return id;
}

int func_00130B48(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);

    r->itemMap.x = x;
    r->itemMap.y = y;
    return 1;
}

int func_00130BB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int v = AtelPopStackInteger(a, ctx);

    r->resume.entry = v;
    r->resume.eventId = func_0013A238();
    TkBackupEventJump(r);
    return v;
}

int func_00130C20(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveData *r = TkGetSaveEventAddress();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    r->resume.entry = x;
    r->resume.eventId = y;
    TkBackupEventJump(r);
    return x;
}

int func_00130C98(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    PartySlot *p = MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx));

    p->recoveryBattles = 0;
    if ((u32)p->hp > (u32)p->maxHp) {
        return p->hp;
    }
    p->hp = p->maxHp;
    return p->maxHp;
}

int func_00130CE8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    PartySlot *p = MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx));

    if ((u32)p->mp > (u32)p->maxMp) {
        return p->mp;
    }
    p->mp = p->maxMp;
    return p->hp;
}

int func_00130D30(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorFlags *f = &a->flags34.b;
    int on = AtelPopStackInteger(a, ctx) != 0;

    f->b22 = on;
    if (on) {
        f->b31 = 1;
    }
    return on;
}

int func_00130D90(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetEffectFlag(AtelPopStackInteger(a, ctx));
}

void func_00130DB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int func_00130DE8(Actor *a, AtelOpState *op) {
    return AtelGetEffectFlag(op->args.v0) ? 5 : 0;
}

int func_00130E18(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetEffectFlag(v);
    return v;
}

int func_00130E50(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelClearEffectFlag(v);
    return v;
}

int func_00130E88(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(v);
    SndMusicMultiStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int func_00130ED0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    SndMusicMultiStart(v);
    AtelRegistMusicNumber(v);
    return 1;
}

int func_00130F10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00130F98(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00130FE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00131058(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_001310E0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_00131188(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00131220(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

void func_001312B0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_0014D890(AtelPopStackInteger(a, ctx));
}

int func_001312D0(void) {
    return 1;
}

int func_001312D8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_00138A58(v);
    return v;
}

int func_00131310(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_00138A78(v);
    return v;
}

int func_00131348(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    CALL_SndSePitchDirect(z, y, x);
    return 1;
}

int func_001313C0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int w = AtelPopStackInteger(a, ctx);

    CALL_SndSePitchTranslate(w, z, y, x);
    return 1;
}

int func_00131458(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(v);
    SndVagStreamVolumeDirect(v);
    return 0;
}

int func_00131498(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetVoicePan(x);
    SndVagStreamVolumeTranslate(y, x);
    return 0;
}

int func_00131500(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(v);
    SndVagStreamPanDirect(v);
    return 0;
}

int func_00131540(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelSetVagStreamVolume(x);
    SndVagStreamPanTranslate(y, x);
    return 0;
}

void func_001315A8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    EvGameState *g = AtelGetCurCtrlWork();

    g->interactionRadiusBonus = AtelPopStackFloat(a, ctx);
}

int func_001315F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_0014ABD0(v);
    return v;
}

int func_00131630(void) {
    return func_00138BE8() ? 0 : 5;
}

int func_00131658(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    switch (a->bindingType) {
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelBindFp(a, v, a->bindingId);
    }
    return 1;
}

int func_001316B0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    if (a->bindingType != ATEL_BIND_DOBJ) {
        return 0;
    }
    yiAttachAnimDObj(z, y, x);
    return 1;
}

int func_00131738(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, y);
        AtelPushStackInteger(a, ctx, x);
        return func_001316B0(a, op, ctx);
    }
    return 0;
}

int func_001317F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    yiDisposeAnimDObj(y, x);
    return 1;
}

int func_00131858(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_DOBJ) {
        AtelPushStackInteger(a, ctx, a->bindingId);
        AtelPushStackInteger(a, ctx, v);
        return func_001317F8(a, op, ctx);
    }
    return 0;
}

int func_001318F0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    if (a->character != 0) {
        func_001747B0(z, (int)a->character, x);
    }
    return 1;
}

int func_00131960(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->bindingId);
    AtelPushStackInteger(a, ctx, y);
    AtelPushStackInteger(a, ctx, x);
    return func_001318F0(a, op, ctx);
}

int func_00131A08(void) {
    SaveMenu *menu = MsGetSaveMenu();
    int r = 0;

    if ((menu->options.flags >> 8) & 1) {
        r = (menu->options.flags >> 9) & 1;
    }
    return r;
}

int func_00131A48(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Atel_CtrlRunning(AtelPopStackInteger(a, ctx));
}

int func_00131A70(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return func_00131A48(a, op, ctx);
}

int func_00131AC8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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
    func_001747D0(id, &v);
    return 1;
}

int func_00131B80(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return func_00131AC8(a, op, ctx);
}

int func_00131BD8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    return func_00131AC8(a, op, ctx);
}

int func_00131C40(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, 0);
    return func_00131AC8(a, op, ctx);
}

int func_00131CB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    yiTexSwapSetFrame(y, x);
    return 1;
}

int func_00131D18(void) {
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

void func_00131E60(Actor *a, AtelOpState *st, ScriptCtx *ctx)
{
    s32 buf[2];
    u16 wpn = 0;
    s32 f = 0;

    func_001DD578(AtelPopStackInteger(a, ctx));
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

int func_00131F48(Actor *a, AtelOpState *op) {
    int r = 0;
    u16 st = op->reward.phase;

    if (op->reward.inventoryFull == 0) {
        r = 5;
    } else {
        switch (st) {
        case 0:
            SaveDataIsScreenClosed(0x10001);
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

int func_00131FB8(Actor *a, AtelOpState *op) {
    if (op->reward.inventoryFull != 0) {
        MsBtlGetInit();
    }
    return 1;
}

int func_00131FE8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->kills;
}

int func_00132010(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->battles;
}

int func_00132038(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetSavePlayerPtr(AtelPopStackInteger(a, ctx))->knockouts;
}

int func_00132060(void) {
    return MsGetSaveBattleCount();
}

int func_00132080(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetMonsterCapture(AtelPopStackInteger(a, ctx));
}

int func_001320A8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AddMonsterCapture(AtelPopStackInteger(a, ctx), 1);
}

int func_001320D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AddMonsterCapture(AtelPopStackInteger(a, ctx), -1);
}

int func_001320F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(y, x);
}

int func_00132150(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    Atel_SetMovieTexture(y, x);
    return y;
}

int func_001321B0(void) {
    func_0014E160();
    return 1;
}

int func_001321D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_001BFE30(AtelPopStackInteger(a, ctx));
}

int func_001321F8(void) {
    return func_002D67D8() != 0;
}

int func_00132218(void) {
    return func_0014DE28();
}

int func_00132238(void) {
    return MsEquipmentHasUnmarked() != 0;
}

int func_00132258(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int r = 0;
    int v = AtelPopStackInteger(a, ctx);

    if (MsEquipmentHasUnmarked()) {
        MsChangeWeaponWakka(v);
        r = 1;
    }
    return r;
}

int func_001322A8(void) {
    return MsEquipmentMarkFirst(1);
}

int func_001322C8(void) {
    return MsEquipmentMarkFirst(0);
}

int func_001322E8(void) {
    return func_002D5E48(0);
}

int func_00132308(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelSetForcePlaceId(AtelPopStackInteger(a, ctx));
    return 1;
}

int func_00132330(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_0014AD58(AtelPopStackInteger(a, ctx));
    return 1;
}

int func_00132358(void) {
    return func_0014AD88();
}

int func_00132378(void) {
    func_0014ADB8();
    return 1;
}

int func_00132398(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00132410(void) {
    func_0014E068();
    return 1;
}

int func_00132430(void) {
    func_0014E028();
    return 1;
}

int func_00132450(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_0014DCB8(v);
    return v;
}

int func_00132488(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    func_0014DC70(v);
    return v;
}

int func_001324C0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_00132488(a, op, ctx);
}

void func_001324E0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

extern s32 D_0058CF00;
extern s32 D_0058CF04;
extern s32 D_0058CF08;
extern s32 D_0058CF0C;
extern s32 D_0058CF40;


extern s32 D_0030B170[4];
extern McTblGetDir D_0030B280;
extern char D_00326F58[];

int func_00132588(Actor *a, AtelOpState *op)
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
        if (func_002D8AC8(1, 0, 0) != 0) {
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
        D_0058CF00 = 0;
        D_0058CF04 = 0;
        D_0058CF08 = 0;
        if (TkMcGetInfo(func_002D9040(), &D_0058CF00, &D_0058CF04, &D_0058CF08) != 0) {
            op->card.phase = 1;
            break;
        }
        op->card.phase = 4;
        /* fallthrough */
    case 4: {
        int st = func_002D8AC8(1, 0, &res4);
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
            if (D_0058CF00 != 2) {
                op->card.result = 0;
            }
            state = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case -1:
            if (op->card.firstAttempt == 0) {
                op->card.result = 5;
                if (D_0058CF00 != 2) {
                    op->card.result = 0;
                }
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            /* fallthrough */
        case 0:
            op->card.firstAttempt = 0;
            if (D_0058CF08 == 0) {
                if (op->card.mode == 1) {
                    if (D_0058CF00 != 2) {
                        op->card.result = 0;
                    } else {
                        op->card.result = 4;
                    }
                } else {
                    if (D_0058CF00 != 2) {
                        op->card.result = 0;
                    } else {
                        op->card.result = 2;
                    }
                }
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (D_0058CF00 != 2) {
                op->card.result = 0;
                state = 0x12;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (op->card.mode == 1 && D_0058CF04 >= TkCdSizeKBCached()) {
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
            D_0030B170[i] = 0;
        }
        func_002D9208(D_0030B180, D_00326F58);
        if (TkMcGetDir(D_0030B180, 0, 1, &D_0030B280) == 0) {
            op->card.phase = 6;
            state = 6;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    }
    case 7:
        if (TkMcGetDir(D_0030B180, 1, 1, &D_0030B280) == 0) {
            op->card.phase = 6;
            state = 6;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    case 6: {
        int st = func_002D8AC8(1, 0, &res6);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
            break;
        }
        if (res6 == 1) {
            int idx = TkParseLast2Digits(D_0030B280.name);
            D_0030B170[idx / 32] |= 1 << idx;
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
        if (!((D_0030B170[idx / 32] >> idx) & 1)) {
            op->card.slot = idx + 1;
            state = 8;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        func_002D9198(D_0030B180, D_00326F58, idx);
        if (TkMcGetDir(D_0030B180, 0, 1, &D_0030B280) == 0) {
            op->card.phase = 9;
            state = 9;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        op->card.phase = 2;
        break;
    }
    case 9: {
        int st = func_002D8AC8(1, 0, &res9);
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
            if (D_0030B280.size == sizeof(SaveFile)) {
                if (op->card.mode == 1) {
                    op->card.result = 4;
                    state = 0x12;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                op->card.phase = 0xA;
                state = 0xA;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (op->card.mode == 1 && D_0058CF04 + (int)((u32)(D_0030B280.size + 0x3FF) >> 10) >= 0x1A) {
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
        if (TkMcOpen(D_0030B180, 1) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xB;
        state = 0xB;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xB: {
        int st = func_002D8AC8(1, 0, &D_0058CF0C);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (D_0058CF0C < 0) {
            op->card.phase = 8;
            op->card.slot++;
        }
        op->card.phase = 0xC;
        state = 0xC;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0xC:
        if (func_002D8BB8(D_0058CF0C, 0x3D50, 0) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xD;
        state = 0xD;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xD: {
        int st = func_002D8AC8(1, 0, &res13);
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
        if (func_002D8CD0(D_0058CF0C, &D_0058CF40, sizeof(D_0058CF40)) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0xF;
        state = 0xF;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0xF: {
        int st = func_002D8AC8(1, 0, &res15);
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
        if (func_002D8FA0(D_0058CF0C) != 0) {
            op->card.phase = 2;
            break;
        }
        op->card.phase = 0x11;
        state = 0x11;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x11: {
        int st = func_002D8AC8(1, 0, &res17);
        if (st == 0) {
            break;
        }
        if (st < 0) {
            op->card.phase = 2;
        }
        if (res17 == 0) {
            op->card.slot++;
            op->card.dictionary |= D_0058CF40;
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

int func_00132CB8(Actor *a, AtelOpState *op)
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

int func_00132D70(void) {
    return func_00124530();
}

int func_00132D90(void) {
    return TkCdSizeKBCached();
}

int func_00132DB0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    t->flags38.raw |= 4;
    return 1;
}

int func_00132DE8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return func_00132DB0(a, op, ctx);
}

int func_00132E40(void) {
    return SndGetNowPlayMusic();
}

int func_00132E60(void) {
    return AtelGetMusicNumber();
}

int func_00132E80(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            op_et_bindeff(a->character);
            op_et_bindeff_draw_on(a->character);
            a->flags38.raw |= 0x10;
        }
    }
    return 1;
}

int func_00132EE0(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            op_et_bindeff_draw_off(a->character);
            a->flags38.raw &= ~0x10;
        }
    }
    return 1;
}

int func_00132F38(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 0);
        }
    }
    return 1;
}

int func_00132F78(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            func_00138970(a, 0);
        }
    }
    return 1;
}

int func_00132FB8(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 1);
        }
    }
    return 1;
}

int func_00132FF8(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            func_00138970(a, 1);
        }
    }
    return 1;
}

int func_00133038(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            AtelBindEff2On(a, 2);
        }
    }
    return 1;
}

int func_00133078(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            func_00138970(a, 2);
        }
    }
    return 1;
}

int func_001330B8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    if (t->bindingType == ATEL_BIND_CHARACTER) {
        t->flags38.raw |= 8;
    }
    return 1;
}

int func_00133100(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, a->id);
    return func_001330B8(a, op, ctx);
}

void func_00133158(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int func_00133188(Actor *a, AtelOpState *op) {
    if (D_00576479 == 0) {
        return 5;
    }
    if (D_005661F4 != 0) {
        return 5;
    }
    op->args.v0 -= 1;
    return op->args.v0 < 1;
}

int func_001331C0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    SaveData *p = TkGetSaveEventAddress();
    int v = AtelPopStackInteger(a, ctx);
    char *s;
    int r;

    if (func_00138240()) {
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

int func_00133248(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    func_002D8778(v);
    return v;
}

int func_00133280(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00133328(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_001333D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    vt->f88(y, x);
    return 1;
}

int func_00133448(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_001334F0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SysVt *vt = GetCD();
    int v = AtelPopStackInteger(a, ctx);

    vt->f8C(v);
    return v;
}

s32 func_00133550(Actor *actor, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00133660(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int e = AtelPopStackInteger(a, ctx);
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);

    Vibrate_StartLevel(3, b, c, d, e);
    return 1;
}

int func_001336F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkStopVibrate(v);
    return v;
}

int func_00133730(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 3);
    return func_001336F8(a, op, ctx);
}

int func_00133788(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 2);
    return func_001336F8(a, op, ctx);
}

int func_001337E0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 1);
    return func_001336F8(a, op, ctx);
}

void func_00133838(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int func_00133868(Actor *a, AtelOpState *op) {
    return TkGetVibrateOn(op->args.v0) ? 0 : 5;
}

void func_00133898(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 3);
    func_00133838(a, op, ctx);
}

int func_001338E8(Actor *a, AtelOpState *op) {
    return func_00133868(a, op);
}

int func_00133908(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_00144D48(AtelGetRealVarAdrs(a, AtelPopStackInteger(a, ctx)));
    return 1;
}

int func_00133948(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    AtelRumbleBank *w = AtelGetCurCtrlWork()->rumbleBank;

    if (w != 0) {
        TkSetVibrateStream(y, x, w);
    }
    return 1;
}

void func_001339B8(Actor *actor, void *op, ScriptCtx *ctx)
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

u8 *func_00133A50(int x) {
    return MsMenuGetText(3, x, MsGetSaveConfigHiragana());
}

int func_00133A88(void) {
    char buf[256];
    char *s = (char *)func_00133A50(0x202C);

    if (func_00138240() == 0) {
        func_0014D610((u8 *)s, buf);
        s = buf;
    }
    func_002F072C(MsGetSaveChrName(6), s);
    return 1;
}

int func_00133AE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            Ch_EffectSetEffectLevel(a->character, v);
            return 1;
        }
    }
    return 0;
}

int func_00133B38(Actor *a) {
    if (a->bindingType == ATEL_BIND_CHARACTER) {
        if (a->character != 0) {
            return Ch_EffectGetEffectLevel(a->character);
        }
    }
    return 0;
}

void func_00133B78(void) {
    func_00173150();
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

void func_00133B98(void) {
    func_00173190();
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

void func_00133BB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    float fy = y; /* DEBT(FAKE): y/z are moved to the argument registers before id */
    float fz = z;

    __asm__("" : "+f"(fz) : "f"(fy)); /* DEBT(ORDER): prepare y and z before id. */
    func_001731C0(id, x, fy, fz);
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

int func_00133C48(void) {
    func_00173240();
    return 1;
}

void func_00133C68(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    func_001731E8(z, y, x);
    __asm__(""); /* DEBT(ORDER): keep the call before the handler epilogue. */
}

int func_00133CE0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f0 = AtelPopStackFloat(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    func_00173208(id, f1, f0);
    return id;
}

int func_00133D60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndMusicReplayPointClear(y);
    SndMusicPhraseStart(y, x);
    AtelRegistMusicNumber(y);
    return 1;
}

int func_00133DD0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SndSepClear(AtelPopStackInteger(a, ctx));
    return 1;
}

float func_00133DF8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);

    AtelSetHalfTurnAngle(f);
    return f;
}

float func_00133E30(void) {
    return AtelGetHalfTurnAngle();
}

int func_00133E50(void) {
    int mask = 0;
    int i;

    for (i = 8; i < 16; i++) {
        if (MsGetSavePlyJoin(i)) {
            mask |= 1 << i;
        }
    }
    return mask;
}

int func_00133EB0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    func_002F032C(dstVar.text, D_0056A400);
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
                func_002F032C(dstVar.text, D_0056A3F0);
            }
            switch (st) {
            case 1:
                func_002F032C(dstVar.text, D_0056A3E8);
                break;
            case 2:
                tmp[0] = 0x10;
                tmp[1] = cnt + '0';
                tmp[2] = 0;
                func_002F032C(dstVar.text, D_0056A3E0);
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

int func_00134040(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_001340D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    TkMenuSetDummyControlerFlag(v);
    return v;
}

int func_00134108(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkMenuSetDummyControlerPending(1 << v);
    return v;
}

void func_00134140(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int m = 1 << v;

    op->args.v1 = func_00265EE0();
    op->args.v0 = m;
}

int func_00134188(Actor *a, AtelOpState *op) {
    int h = op->args.v0;
    int r;

    op->args.v1 -= 1;
    r = op->args.v1 > 0 ? 0 : 5;
    TkMenuSetDummyControlerPending(h);
    return r;
}

int func_001341C8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    func_001387D0(z, y, x);
    return 0;
}

int func_00134240(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, v);
    Native_00cb_PartyRemove(a, op, ctx);
    CALL_MsSetSavePlyBit4(v, 0);
    return 1;
}

int func_001342C0(void) {
    return func_00220F10();
}

int func_001342E0(void) {
    return func_00220F20();
}

int func_00134300(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(y, x, 1);
}

void func_00134360(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    func_00206860(win, 0, 0);
    func_00206860(win, 1, 0);
    func_00206888(win, 0, TOGetSaveChrName(chr));
    func_00206888(win, 1, TkMn2GetCommandName(cmd));
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0x100);
    AtelPushStackInteger(a, ctx, 0xD0);
    AtelPushStackInteger(a, ctx, 4);
    func_00129F60(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_00129FF8(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    AtelPushStackInteger(a, ctx, (s32)mes);
    func_00129E88(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_0012A058(a, op, ctx);
    AtelPushStackInteger(a, ctx, win);
    AtelPushStackInteger(a, ctx, 0);
    func_0012A238(a, op, ctx);
    op->learn.command = cmd;
    op->learn.character = chr;
    op->learn.phase = 0;
    op->learn.window = win;
    op->learn.wait = 1;
    Atel_UcResume();
    eff = AtelGetMesWinWork(win);
    eff->flags |= 0x10;
}

int func_001345D0(Actor *a, AtelOpState *op) {
    int bits = func_0012A7E0(a, op);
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

int func_00134660(Actor *a, AtelOpState *op) {
    int h = op->learn.character;
    int k = op->learn.command;
    GameFlags *f = &AtelGetCurCtrlWork()->flags;

    f->b.b26 = 0;
    Atel_UcResume();
    return MsSetSaveCommandWithPrefix(h, k, 1);
}

int func_001346B8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetSaveCommandWithPrefix(y, x, 0);
}

int func_00134718(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsGetSaveCommand(y, x);
}

int func_00134770(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);

    AtelGetBasicWork(id)->flags38.raw |= 0x100;
    AtelPushStackInteger(a, ctx, id);
    return func_00132DB0(a, op, ctx);
}

int func_001347F0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->flags38.raw |= 0x100;
    return func_00132DE8(a, op, ctx);
}

int func_00134818(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_0014AEF8(v);
    return v;
}

int func_00134850(void) {
    return func_0014AF20();
}

int func_00134870(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v;

    AtelSetForceBattleMapId(AtelPopStackInteger(a, ctx));
    v = Atel_GetBattleMapId(func_0013A278());
    Enc_ResetAll(v);
    return v;
}

int func_001348C0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(v, 1);
    return v;
}

int func_001348F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetHelpEventFlag(AtelPopStackInteger(a, ctx));
}

int func_00134920(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_001349A0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetHelpEventFlag(v, 0);
    return v;
}

int func_001349D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    float f = AtelPopStackFloat(a, ctx);
    int on = AtelPopStackInteger(a, ctx) != 0;

    g->f208 = f;
    g->flags.b.b16 = on;
    return on;
}

int func_00134A60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    if (t->bindingType == ATEL_BIND_CHARACTER) {
        if (t->character != 0) {
            return Ch_OptposGetElement(t->character, x, 0);
        }
    }
    return 0;
}

int func_00134AE8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelPushStackInteger(a, ctx, a->id);
    AtelPushStackInteger(a, ctx, v);
    return func_00134A60(a, op, ctx);
}

int func_00134B68(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    return func_00227FD8(n, x > 0 ? x : 1);
}

int func_00134BF0(void) {
    MsBtlGetInit();
    return 1;
}

int func_00134C10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return MsGetMonsterCapture(AtelPopStackInteger(a, ctx));
}

int func_00134C38(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return AddMonsterCapture(y, x);
}

int func_00134C90(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return func_0014F228(0, y, x, 0);
}

int func_00134CF0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return func_0014F228(1, y, x, 0);
}

int func_00134D50(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0014F228(2, 0, AtelPopStackInteger(a, ctx), 0);
}

int func_00134D80(void) {
    s32 buf[2];
    u16 *p;
    int i;
    int r = 0;

    p = MsGetSaveWeaponList(0, 0, 0, &buf[0]);
    for (i = 0; i < buf[0]; i++, p++) {
        int id = *p;

        if ((MsGetSaveWeapon(id, &buf[1])->flags >> 3) & 1) {
            MsEquipSaveWeapon(0, 0, id);
            r = 1;
            TkMsSetSaveParamAll();
        }
    }
    return r;
}

int func_00134E40(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetLoveParamDisable(v, 0);
    return v;
}

int func_00134E78(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00134F10(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    u32 *flags = &MsGetSaveMenu()->options.mask;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~0x10) | (on << 4);
    TkSetControlerActuatorMode();
    return on;
}

int func_00134F80(void) {
    SaveMenu *menu = MsGetSaveMenu();

    return (menu->options.flags >> 4) & 1;
}

int func_00134FA8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetShopRatio(v);
    return v;
}

int Native_0226_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx) != 0;

    pppFpSetDisp(v);
    return v;
}

int func_00135018(Actor *a) {
    a->flags38.raw |= 0x200;
    return 1;
}

int func_00135030(Actor *a) {
    a->flags38.raw |= 0x400;
    return 1;
}

void func_00135048(Actor *a, AtelOpState *op) {
    op->args.v0 = 0;
    op->args.v1 = 10;
}

s32 func_00135058(s32 arg0, AtelOpState *arg1) {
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
        var_3 = (func_00265ED0() == 0) ? 0 : 5;
        break;
    }
    arg1->args.v0 = var_17;
    arg1->args.v1 = var_16;
    return var_3;
}
int func_001350D8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    func_002415C8(y, x);
    return 1;
}

void Native_022d_WaitPadButton(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    op->args.v0 = AtelPopStackInteger(a, ctx);
}

int Native_022d_WaitPadButton_Poll(Actor *a, AtelOpState *op) {
    int mask = op->args.v0;

    return (func_002D26C8(0, 0, func_0013AB18()) & mask) ? 5 : 0;
}

int Native_022e_SetMcfpInWater(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int w = AtelPopStackInteger(a, ctx);

    AtelSetMCFPInWater(w, z, y, x);
    return 1;
}

int func_00135240(Actor *a) {
    a->flags38.raw |= 0x800;
    return 1;
}

int Native_0231_WorkerSetFlag38Bit11(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelGetBasicWork(AtelPopStackInteger(a, ctx))->flags38.raw |= 0x800;
    return 1;
}

int Native_0233_SetMainFrameRatio(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    TkMn2SetMainFrameRatioDiff(v);
    return v;
}

int func_001352C8(void) {
    AtelFlushAlbhedDic();
    return 1;
}

int func_001352E8(void) {
    return func_0014B240();
}

char *func_00135308(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    if (func_00138240()) {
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
    func_002F032C(dstVar.text, D_0056A400);
    for (i = 0; i < cnt; i++) {
        char *s = *srcVar.strings;
        int on = (mask >> i) & 1;

        srcVar.strings++;
        if (on != cur) {
            if (on) {
                func_002F032C(dstVar.text, D_0056A3E0);
            } else {
                func_002F032C(dstVar.text, D_0056A3E8);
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
            func_002F032C(dstVar.text, D_0056A3F0);
        }
    }
    func_002F032C(dstVar.text, D_0056A3F8);
    func_002F072C(dstVar.text + func_002F0840(dstVar.text) + 1, dstVar.text);
    return n << 8;
}
