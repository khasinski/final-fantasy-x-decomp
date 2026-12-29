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

/* Menu transitions leave bit zero alone. */
void TkSetVibrateMask(int on)
{
    ATEL_TRACE(g_AtelTraceVibrateMask, on);
    TkSetVibrateMaskBit(1, on);
    TkSetVibrateMaskBit(2, on);
    TkSetVibrateMaskBit(3, on);
    TkSetVibrateMaskBit(4, on);
    TkSetVibrateMaskBit(5, on);
    TkSetVibrateMaskBit(6, on);
    TkSetVibrateMaskBit(7, on);
}

void AtelRecoverFromMenuCallback(void)
{
    AtelSetMenuExecStatus(0);
    Yn_GuideMapSetDispProg(1);
    AtelClearForcePlaceId();
    TkSetVibrateMask(1);
    AtelSetOverlayStatus(ATEL_OVERLAY_MENU_DONE);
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
    /* A direct call here becomes a tail jump. */
    EE_PROTO(void (*)(int), AtelSetOverlayStatus)(ATEL_OVERLAY_MENU);
}

void AtelSetSaveLocationArea(int area)
{
    TkGetSaveEventAddress()->location.area = area;
}

void AtelSetForcePlaceId(u16 area)
{
    SaveData *save = TkGetSaveEventAddress();

    save->areaOverride = area;
    save->hasAreaOverride = 1;
    ATEL_TRACE(g_AtelTraceForcePlaceId, save->areaOverride);
}

void AtelClearForcePlaceId(void)
{
    TkGetSaveEventAddress()->hasAreaOverride = 0;
    ATEL_TRACE(g_AtelTraceClearPlaceId);
}

u16 AtelGetPlaceId(void)
{
    SaveData *save = TkGetSaveEventAddress();

    if (save->hasAreaOverride) {
        return save->areaOverride;
    }
    return save->location.area;
}

/* The first string offset gives the size of the offset table. Each
 * area has two 16-bit offsets, one for each spelling. */
u8 *AtelGetSaveDicName(int area, int language)
{
    int hiragana = AtelGetSaveConfigHiragana() != 0;
#ifdef FFX_MSG_EARLY
    /* Early releases pass no language argument in a0. */
    u16 *offsets = EE_PROTO(u16 *(*)(void), MacroDic_SaveDicSection)(HOST_ONLY(0));
#else
    u16 *offsets = MacroDic_SaveDicSection(language);
#endif
    u8 *dictionary = (u8 *)offsets;

    if (area >= (*offsets >> 2)) {
        ATEL_TRACE(g_AtelTraceInvalidSaveDic);
        area = 0;
    }
    offsets += area * 2 + hiragana;
    return dictionary + *offsets;
}

u8 AtelGetBattleSceneGroup(void)
{
    return TkGetSaveEventAddress()->control10.bytes[0];
}

void AtelSetBattleSceneGroup(int group)
{
    TkGetSaveEventAddress()->control10.bytes[0] = group;
}

/* A script supplies a single area ID or a count and a table of IDs. */
void AtelSetSaveDicIndex(int index)
{
    enum { AREA_DICTIONARY = 0x8000 };
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ScrBlobQ *script = g_AtelCurCtrlWork->script;
    u16 area;

    if (script != 0) {
        area = script->saveArea;
        if (area & AREA_DICTIONARY) {
            /* Keep count and area in a0. A separate count fills the branch delay slot. */
            area &= ~AREA_DICTIONARY;
            if (index >= area) {
                index = 0;
            }
            area = ((u16 *)((u8 *)script + script->data28.dictionaryOffset))[index];
        }
        AtelSetSaveLocationArea(area);
    } else {
        AtelSetSaveLocationArea(0);
    }
    AtelSetCurrentCtrl(old);
}

int AtelGetEventActorLinkWork(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    Actor *a = AtelGetBasicWork(id);

    AtelSetCurrentCtrl(old);
    return a->eventLinkFlags;
}

void AtelSetEventActorLinkWork(int id, u8 flags)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    AtelGetBasicWork(id)->eventLinkFlags = flags;
    AtelSetCurrentCtrl(old);
}

int AtelGetEventActorTotal(void)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int count = AtelGetCurrentActorTotal();
    AtelSetCurrentCtrl(old);
    return count;
}

int AtelGetEventActorType(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int type = AtelGetActorType(id);
    AtelSetCurrentCtrl(old);
    return type;
}

Chr *AtelGetEventCharHandleFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    Chr *chr = AtelGetCharHandle(AtelGetBasicWork(id));
    AtelSetCurrentCtrl(old);
    return chr;
}

int AtelGetEventElemHandleFromID(int id, int slot)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int handle = AtelGetElemHandle(AtelGetBasicWork(id), slot);

    AtelSetCurrentCtrl(old);
    return handle;
}

int AtelGetEventElemStatus(int id, int bit)
{
    EvGameState *saved = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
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

    saved = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    actor = AtelGetBasicWork(id);
    if (on != 0) {
        flags = actor->attachmentMask | (1 << bit);
    } else {
        flags = actor->attachmentMask & ~(1 << bit);
    }
    actor->attachmentMask = flags;
    AtelSetCurrentCtrl(saved);
}

void AtelSetEventElemHandleFromID(int id, int slot, int handle)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    AtelSetElemHandle(AtelGetBasicWork(id), slot, handle);
    AtelSetCurrentCtrl(old);
}

s32 AtelGetEventElemPosFromID(s32 id, s32 slot) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    s32 elementId = AtelGetBasicWork(id)->attachments.bindings.parts.elementIds[slot];
    AtelSetCurrentCtrl(old);
    return elementId;
}

void AtelSetEventElemPosFromID(int id, int index, int value)
{
    EvGameState *saved;
    Actor *actor;
    saved = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    actor = AtelGetBasicWork(id);
    actor->attachments.bindings.parts.elementIds[index] = value;
    AtelSetCurrentCtrl(saved);
}

u16 AtelGetEventElemCharIDFromID(s32 id, s32 slot) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    u16 modelId = AtelGetBasicWork(id)->attachments.modelIds[slot];
    AtelSetCurrentCtrl(old);
    return modelId;
}

void AtelSetEventElemCharIDFromID(int id, int slot, int modelId)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    AtelGetBasicWork(id)->attachments.modelIds[slot] = modelId;
    AtelSetCurrentCtrl(old);
}

int AtelGetEventBindIdFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int bindingType = AtelGetBasicWork(id)->bindingType;

    AtelSetCurrentCtrl(old);
    return bindingType;
}

int AtelGetEventCharIDFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int bindingId = AtelGetBasicWork(id)->bindingId;

    AtelSetCurrentCtrl(old);
    return bindingId;
}

void AtelSetEventCharHandleFromID(int id, Chr *c)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    Actor *a = AtelGetBasicWork(id);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        a->character = c;
    }
    AtelSetCurrentCtrl(old);
}
