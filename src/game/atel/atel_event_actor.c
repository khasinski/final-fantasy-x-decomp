/* tu_079 0x148660-0x148f40: low; ~Atel (config/tu_map.tsv) */
/* Access to the actors of the event script for the battle code: most functions switch to controller 0, read or change
 * one actor (model, weapon and armor parts, binding) and switch back. The battle bridge uses it to hand models over
 * between event and battle. The rest prepares the event for the menu and resumes it afterwards, and keeps the current
 * place name (area id, override, name text) that save files and the menu show. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceVibrateMask[];
extern const char g_AtelTraceMenuEnter[];
extern const char g_AtelTraceForcePlaceId[];
extern const char g_AtelTraceClearPlaceId[];
extern const char g_AtelTraceInvalidSaveDic[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void TkSetVibrateMask(int v)
{
    ATEL_TRACE(g_AtelTraceVibrateMask, v);
    TkSetVibrateMaskBit(1, v);
    TkSetVibrateMaskBit(2, v);
    TkSetVibrateMaskBit(3, v);
    TkSetVibrateMaskBit(4, v);
    TkSetVibrateMaskBit(5, v);
    TkSetVibrateMaskBit(6, v);
    TkSetVibrateMaskBit(7, v);
}

void AtelRecoverFromMenuCallback(void)
{
    AtelSetMenuExecStatus(0);
    Yn_GuideMapSetDispProg(1);
    AtelClearForcePlaceId();
    TkSetVibrateMask(1);
    AtelSetOverlayStatus(6);
}

void AtelEnterMenuCallback(int unusedMode)
{
    Yn_GuideMapSetDispProg(0);
    TkSetVibrateMask(0);
    ATEL_TRACE(g_AtelTraceMenuEnter);
    MsEventEffectFree();
    AtelSetMenuExecStatus(1);
    Atel_ResetMsgWindowBank(1);
    TkMenuInitDummyControler();
    EE_PROTO(void (*)(int), AtelSetOverlayStatus)(3); /* a plain call at the end becomes a jump */
}

void AtelSetSaveLocationArea(int v)
{
    TkGetSaveEventAddress()->location.area = v;
}

void AtelSetForcePlaceId(u16 v)
{
    SaveData *r = TkGetSaveEventAddress();

    r->areaOverride = v;
    r->hasAreaOverride = 1;
    ATEL_TRACE(g_AtelTraceForcePlaceId, r->areaOverride);
}

void AtelClearForcePlaceId(void)
{
    TkGetSaveEventAddress()->hasAreaOverride = 0;
    ATEL_TRACE(g_AtelTraceClearPlaceId);
}

u16 AtelGetPlaceId(void)
{
    SaveData *r = TkGetSaveEventAddress();

    if (r->hasAreaOverride) {
        return r->areaOverride;
    }
    return r->location.area;
}

u8 *AtelGetSaveDicName(int idx, int b)
{
    int lang = AtelGetSaveConfigHiragana() != 0;
#ifdef FFX_MSG_EARLY
    u16 *p = EE_PROTO(u16 *(*)(void), MacroDic_SaveDicSection)(HOST_ONLY(0));
#else
    u16 *p = MacroDic_SaveDicSection(b);
#endif
    u8 *tbl = (u8 *)p;

    if (idx >= (*p >> 2)) {
        ATEL_TRACE(g_AtelTraceInvalidSaveDic);
        idx = 0;
    }
    p += idx * 2 + lang;
    return tbl + *p;
}

u8 AtelGetBattleSceneGroup(void)
{
    return TkGetSaveEventAddress()->control10.bytes[0];
}

void AtelSetBattleSceneGroup(int v)
{
    TkGetSaveEventAddress()->control10.bytes[0] = v;
}

void AtelSetSaveDicIndex(int idx)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ScrBlobQ *p = g_AtelCurCtrlWork->script;
    u16 v;

    if (p != 0) {
        v = p->h1E;
        if (v & 0x8000) {
            v &= 0x7FFF;
            if (idx >= v) {
                idx = 0;
            }
            v = ((u16 *)((u8 *)p + p->data28.dictionaryOffset))[idx];
        }
        AtelSetSaveLocationArea(v);
    } else {
        AtelSetSaveLocationArea(0);
    }
    AtelSetCurrentCtrl(old);
}

int AtelGetEventActorLinkWork(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    Actor *a = AtelGetBasicWork(id);

    AtelSetCurrentCtrl(old);
    return a->eventLinkFlags;
}

void AtelSetEventActorLinkWork(int id, u8 v)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);

    AtelGetBasicWork(id)->eventLinkFlags = v;
    AtelSetCurrentCtrl(old);
}

int AtelGetEventActorTotal(void)
{
    EvGameState *v1;
    int v2;

    v1 = AtelChangeCurrentCtrl(0);
    v2 = AtelGetCurrentActorTotal();
    AtelSetCurrentCtrl(v1);
    return v2;
}

int AtelGetEventActorType(int a)
{
    EvGameState *v1;
    int v2;

    v1 = AtelChangeCurrentCtrl(0);
    v2 = AtelGetActorType(a);
    AtelSetCurrentCtrl(v1);
    return v2;
}

Chr *AtelGetEventCharHandleFromID(int id)
{
    EvGameState *v1;
    Chr *chr;

    v1 = AtelChangeCurrentCtrl(0);
    chr = AtelGetCharHandle(AtelGetBasicWork(id));
    AtelSetCurrentCtrl(v1);
    return chr;
}

int AtelGetEventElemHandleFromID(int id, int i)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int r = AtelGetElemHandle(AtelGetBasicWork(id), i);

    AtelSetCurrentCtrl(old);
    return r;
}

int AtelGetEventElemStatus(int id, int bit)
{
    EvGameState *saved = AtelChangeCurrentCtrl(0);
    int status = AtelGetBasicWork(id)->attachmentMask & (1 << bit);

    AtelSetCurrentCtrl(saved);
    if (status == 0) {
        return 0;
    }
    return 1;
}

void AtelSetEventElemStatus(int id, int bit, int on)
{
    Actor *actor;
    EvGameState *saved;
    int flags;

    saved = AtelChangeCurrentCtrl(0);
    actor = AtelGetBasicWork(id);
    if (on != 0) {
        flags = actor->attachmentMask | (1 << bit);
    } else {
        flags = actor->attachmentMask & ~(1 << bit);
    }
    actor->attachmentMask = flags;
    AtelSetCurrentCtrl(saved);
}

void AtelSetEventElemHandleFromID(int a, int b, int c)
{
    EvGameState *v1;

    v1 = AtelChangeCurrentCtrl(0);
    AtelSetElemHandle(AtelGetBasicWork(a), b, c);
    AtelSetCurrentCtrl(v1);
}

s32 AtelGetEventElemPosFromID(s32 arg0, s32 arg1) {
    s32 temp_17;
    EvGameState *temp_17_2;

    temp_17_2 = AtelChangeCurrentCtrl(0);
    temp_17 = AtelGetBasicWork(arg0)->attachments.bindings.parts.elementIds[arg1];
    AtelSetCurrentCtrl(temp_17_2);
    return temp_17;
}

void AtelSetEventElemPosFromID(int id, int index, int value)
{
    EvGameState *saved;
    Actor *actor;
    saved = AtelChangeCurrentCtrl(0);
    actor = AtelGetBasicWork(id);
    actor->attachments.bindings.parts.elementIds[index] = value;
    AtelSetCurrentCtrl(saved);
}

u16 AtelGetEventElemCharIDFromID(s32 arg0, s32 arg1) {
    EvGameState *temp_17_2;
    u16 temp_17;

    temp_17_2 = AtelChangeCurrentCtrl(0);
    temp_17 = AtelGetBasicWork(arg0)->attachments.modelIds[arg1];
    AtelSetCurrentCtrl(temp_17_2);
    return temp_17;
}

void AtelSetEventElemCharIDFromID(int id, int idx, int val)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);

    AtelGetBasicWork(id)->attachments.modelIds[idx] = val;
    AtelSetCurrentCtrl(old);
}

int AtelGetEventBindIdFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int v = AtelGetBasicWork(id)->bindingType;

    AtelSetCurrentCtrl(old);
    return v;
}

int AtelGetEventCharIDFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int v = AtelGetBasicWork(id)->bindingId;

    AtelSetCurrentCtrl(old);
    return v;
}

void AtelSetEventCharHandleFromID(int id, Chr *c)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    Actor *a = AtelGetBasicWork(id);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        a->character = c;
    }
    AtelSetCurrentCtrl(old);
}
