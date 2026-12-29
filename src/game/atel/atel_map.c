/* tu_069 0x138588-0x13a5d8: low; ~Atel (config/tu_map.tsv) */
/* Small services of the event script system (Atel) that the script natives and the event setup call. The main groups
 * read the optional expansion block of a script binary (map, music, foot sounds, sound table), clear, start and fade
 * the sound effects of an event, and load maps or jump to another event with an optional fade. It also keeps the play
 * time counter, the love values and the pointer to the current script controller. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceEndMovieFade[];
extern const char g_AtelTraceFadeQueuedSep[];
extern const char g_AtelTraceEff2Bind[];
extern const char g_AtelTraceEff2DrawOn[];
extern const char g_AtelTraceEff2WalkOn[];
extern const char g_AtelTraceEff2BreathOn[];
extern const char g_AtelTraceEff2WalkOff[];
extern const char g_AtelTraceEff2BreathOff[];
extern const char g_AtelTraceEff2DrawOff[];
extern const char g_AtelTraceEff2Off[];
extern const char g_AtelTraceClearSepGroups[];
extern const char g_AtelTraceClearSepGroup[];
extern const char g_AtelTraceSetSepGroup[];
extern const char g_AtelTraceAddChrCount[];
extern const char g_AtelTraceBindTotal[];
extern const char g_AtelTraceBindChar[];
extern const char g_AtelTraceSepClearMask[];
extern const char g_AtelTraceSepClearAll[];
extern const char g_AtelTraceSepRegistDone[];
extern const char g_AtelTraceBGSepTotal[];
extern const char g_AtelTraceBGSepMatch[];
extern const char g_AtelTraceBGSepPlay[];
extern const char g_AtelTraceBGSepFade[];
extern const char g_AtelTraceBGSepNoFade[];
extern const char g_AtelTraceBGSepContinue[];
extern const char g_AtelTraceBGSepTrans[];
extern const char g_AtelTraceEventJump[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelClearLoveParamDisable(void) {
    g_AtelLoveParamDisable = 0;
}

u32 AtelGetLoveParamDisable(void) {
    return g_AtelLoveParamDisable;
}

void AtelSetLoveParamDisable(int bit, int on) {
    if (bit < ATEL_PC_COUNT) {
        if (on) {
            g_AtelLoveParamDisable |= 1 << bit;
        } else {
            g_AtelLoveParamDisable &= ~(1 << bit);
        }
    }
}

enum { BIND_WORDS = (int)(sizeof(g_AtelBindMask) / sizeof(g_AtelBindMask[0])) };

/* A set bit means any of the sixteen banks has a binding at this index. */
void AtelUpdateBindMaskUnion(void) {
    int i;

    g_AtelBindMaskUnion = 0;
    for (i = 0; i < BIND_WORDS; i++) {
        g_AtelBindMaskUnion |= g_AtelBindMask[i];
    }
}

u32 AtelGetBindMaskStatus(void) {
    return g_AtelBindMaskUnion;
}

void Atel_SetBindMask(int id)
{
    if (id < BIND_WORDS * 32) {
        g_AtelBindMask[id / 32] |= 1U << (id % 32);
        AtelUpdateBindMaskUnion();
    }
}

void Atel_ClearBindMask(int id)
{
    if (id < BIND_WORDS * 32) {
        g_AtelBindMask[id / 32] &= ~(1U << (id % 32));
        AtelUpdateBindMaskUnion();
    }
}

void AtelAllClearBindMask(void) {
    int i;

    for (i = BIND_WORDS - 1; i >= 0; i--) {
        g_AtelBindMask[i] = 0;
    }
    AtelUpdateBindMaskUnion();
}

int AtelSumMenuLinkDummies(void) {
    int n = g_TkMenuSummonLinkDummy;

    n += g_TkMenuEquipLinkDummy;
    n += g_TkMenuLoadLinkDummy;
    n += g_TkMenuLimitLinkDummy;
    n += g_TkMenuStatusLinkDummy;
    n += g_TkMenuKaizouLinkDummy;
    n += g_TkMenuNameEntryLinkDummy;
    n += g_TkMenuConfigLinkDummy;
    n += g_TkMenuWShopLinkDummy;
    n += g_TkMenuIShopLinkDummy;
    n += g_TkMenuTutoLinkDummy;
    return n;
}

char *AtelGetVersion(void) {
    return g_AtelVersionString;
}

void AtelRegistBattleEndMovieFadeout(int time, int frames, int wait) {
    g_AtelBattleEndMovieFadeoutTime = time;
    g_AtelBattleEndMovieFadeoutFrames = frames;
    g_AtelBattleEndMovieFadeoutWait = wait;
    ATEL_TRACE(g_AtelTraceEndMovieFade, time, frames, wait);
}

void AtelClearSepQueue(void) {
    g_AtelSepQueueCount = 0;
}

void AtelPushSepQueue(int id, int frames) {
    int i = g_AtelSepQueueCount;

    g_AtelSepQueueIds[i] = id;
    g_AtelSepQueueFades[i] = frames;
    g_AtelSepQueueCount = i + 1;
}

void Atel_FadeOutQueuedSeps(void) {
    int i;

    for (i = 0; i < g_AtelSepQueueCount; i++) {
        ATEL_TRACE(g_AtelTraceFadeQueuedSep, g_AtelSepQueueIds[i], g_AtelSepQueueFades[i]);
        SndSepVolumeFadeOut(g_AtelSepQueueIds[i], g_AtelSepQueueFades[i]);
    }
    AtelClearSepQueue();
}

void AtelBindEff2On(Actor *a, int mode) {
    op_et_bindeff2(a->character);
    ATEL_TRACE(g_AtelTraceEff2Bind, a->id, a->character);
    op_et_bindeff2_draw_on(a->character);
    ATEL_TRACE(g_AtelTraceEff2DrawOn, a->id, a->character);
    switch (mode) {
    case ATEL_EFFECT_WALK:
        op_et_bindeff2_walk_on(a->character);
        ATEL_TRACE(g_AtelTraceEff2WalkOn, a->id, a->character);
        a->flags38.raw |= ATEL_BIND_WALK;
        break;
    case ATEL_EFFECT_BREATH:
        op_et_bindeff2_breath_on(a->character);
        ATEL_TRACE(g_AtelTraceEff2BreathOn, a->id, a->character);
        a->flags38.raw |= ATEL_BIND_BREATH;
        break;
    case ATEL_EFFECT_WATER:
        op_et_bindeff2_water_on(a->character);
        ATEL_TRACE(g_AtelTraceEff2BreathOn, a->id, a->character);
        a->flags38.raw |= ATEL_BIND_WATER;
        break;
    }
}

void AtelBindEff2OffSome(Actor *a, int mode) {
    switch (mode) {
    case ATEL_EFFECT_WALK:
        op_et_bindeff2_walk_off(a->character);
        ATEL_TRACE(g_AtelTraceEff2WalkOff, a->id, a->character);
        a->flags38.raw &= ~ATEL_BIND_WALK;
        break;
    case ATEL_EFFECT_BREATH:
        op_et_bindeff2_breath_off(a->character);
        ATEL_TRACE(g_AtelTraceEff2BreathOff, a->id, a->character);
        a->flags38.raw &= ~ATEL_BIND_BREATH;
        break;
    case ATEL_EFFECT_WATER:
        op_et_bindeff2_water_off(a->character);
        ATEL_TRACE(g_AtelTraceEff2BreathOff, a->id, a->character);
        a->flags38.raw &= ~ATEL_BIND_WATER;
        break;
    }
    if ((a->flags38.bits.bindWalk | a->flags38.bits.bindBreath | a->flags38.bits.bindWater) == 0) {
        op_et_bindeff2_draw_off(a->character);
        ATEL_TRACE(g_AtelTraceEff2DrawOff, a->id, a->character);
        op_et_bindeff2_off(a->character);
        ATEL_TRACE(g_AtelTraceEff2Off, a->id, a->character);
    }
}

void AtelAllClearEffectFlags2(void) {
    g_AtelEffectFlags2 = 0;
}

void AtelSetEffectFlags2Bit(int bit) {
    g_AtelEffectFlags2 |= 1 << bit;
}

void AtelClearEffectFlags2Bit(int bit) {
    g_AtelEffectFlags2 &= ~(1 << bit);
}

u32 AtelGetEffectFlags(void) {
    return g_AtelEffectFlags2;
}

void Atel_PlayTimeUpdate(void)
{
    enum { MAX_PLAY_SECONDS = 1000 * 60 * 60 - 1 };
    SaveData *r = TkGetSaveEventAddress();
    u32 limit;
    int seconds;

    g_AtelPlayTimeFrames++;
#ifdef FFX_ATEL_FIXED_60
    limit = 60;
#else
    limit = FFXGetVideoMode() ? 50 : 60;
#endif
    if (g_AtelPlayTimeFrames >= limit) {
        seconds = r->playSeconds;
        if (seconds < 0) {
            r->playSeconds = 0;
        } else if (seconds < MAX_PLAY_SECONDS) {
            seconds++;
            r->playSeconds = seconds;
        } else {
            r->playSeconds = MAX_PLAY_SECONDS;
        }
        g_AtelPlayTimeFrames = 0;
    }
}

void AtelRegistEventHooks(AtelEventHook a, AtelEventHook b) {
    g_AtelEventHookA = a;
    g_AtelEventHookB = b;
}

void AtelCallEventHookA(void) {
    if (g_AtelEventHookA != 0) {
        g_AtelEventHookA();
    }
}

void AtelCallEventHookB(void) {
    if (g_AtelEventHookB != 0) {
        g_AtelEventHookB();
    }
}

int MsBattleCheck_thunk(void) {
    return MsBattleCheck();
}

int AtelGetInWater(void) {
    return g_AtelInWater;
}

void AtelSetInWater(int inWater) {
    g_AtelInWater = inWater;
}

int AtelGetEffectState(void) {
    return g_AtelEffectState;
}

void AtelSetEffectState(int state) {
    g_AtelEffectState = state;
}

void AtelClearSepGroupMask(void) {
    ATEL_TRACE(g_AtelTraceClearSepGroups);
    g_AtelSepGroupMask = 0;
}

void AtelClearSepGroup(int bit) {
    ATEL_TRACE(g_AtelTraceClearSepGroup, bit);
    g_AtelSepGroupMask &= ~(1 << bit);
}

void AtelSetSepGroup(int bit) {
    ATEL_TRACE(g_AtelTraceSetSepGroup, bit);
    g_AtelSepGroupMask |= 1 << bit;
}

int AtelGetSepGroupMask(void) {
    return g_AtelSepGroupMask | 1;
}

int AtelGetMenuExecStatus(void) {
    return g_AtelMenuExecStatus;
}

void AtelSetMenuExecStatus(int status) {
    g_AtelMenuExecStatus = status;
}

float AtelGetPolarMoveSpeedScale(void) {
    return 1.0f;
}

int Atel_SetSaveEventBit(int bit) {
    SaveData *r = TkGetSaveEventAddress();
    int i = bit / 32;

    bit -= i * 32;
    if (i >= 2) {
        return 0;
    }
    r->scriptFlags[i] |= 1U << bit;
    return 1;
}

int AtelGetSaveEventBit(int bit) {
    int *w = TkGetSaveEventAddress()->scriptFlags;

    /* EE srav already masks the shift. An explicit mask adds an andi. */
    return (w[bit / 32] >> (bit HOST_ONLY(& 31))) & 1;
}

AtelExpansion *AtelGetBinHdrExpand(ScrBlobQ *p) {
    int off = p->expansionOffset;

    return off ? (AtelExpansion *)((char *)p + off) : 0;
}

AtelExpansionExtra *AtelGetBinHdrExpandExtra(ScrBlobQ *p) {
    AtelExpansionExtra *r = 0;
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->extraOffset != 0) {
            r = (AtelExpansionExtra *)((char *)p + q->extraOffset);
        }
    }
    return r;
}

int AtelGetBinHdrExpandAddChr(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int count = 0;

    if (q != 0) {
        count = q->addChr;
    }
    ATEL_TRACE(g_AtelTraceAddChrCount, count);
    return count;
}

int AtelGetBinHdrExpandMusic(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int music = 0;

    if (q != 0) {
        music = q->music;
    }
    return music;
}

AtelSoundRecord *AtelGetBinHdrFootWork(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q == 0) {
        return 0;
    }
    return q->footWorkOffset ? (AtelSoundRecord *)((char *)p + q->footWorkOffset) : 0;
}

int AtelGetBinHdrExpandSpFlags(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    int flags = 0;

    if (q != 0) {
        flags = q->spFlags;
    }
    return flags;
}

int AtelGetBinHdrSepCount(ScrBlobQ *p) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->sepOffset ? ((AtelSepTable *)((char *)p + f->sepOffset))->count : 0) : 0;
}

int AtelGetBinHdrSepId(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->sepOffset ? ((AtelSepTable *)((char *)p + f->sepOffset))->entries[i].id : 0) : 0;
}

int AtelGetBinHdrSepFlags(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->sepOffset ? ((AtelSepTable *)((char *)p + f->sepOffset))->entries[i].flags : 0) : 0;
}

char *Atel_GetBinHdrExpandName(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->nameOffset != 0) {
            return (char *)p + q->nameOffset;
        }
    }
    return g_AtelBinHdrExpandName;
}

float AtelGetBinHdrExpandGuideAng(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        return q->guideRotation;
    }
    return 0.0f;
}

float AtelGetBinHdrGuideRotation(ScrBlobQ *p, int i) {
    AtelExpansionExtra *r = AtelGetBinHdrExpandExtra(p);

    if (r == 0) {
        return AtelGetBinHdrExpandGuideAng(p);
    }
    return r->guideRotations[i];
}

char *AtelGetBinHdrExpandSoundEvent(ScrBlobQ *p) {
    AtelExpansionExtra *r = AtelGetBinHdrExpandExtra(p);
    char *soundEvent = 0;

    if (r != 0) {
        soundEvent = (char *)p + r->soundEventOffset;
    }
    return soundEvent;
}

int AtelGetBinHdrGuideActorCount(ScrBlobQ *p) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->count : 0) : 0;
}

int AtelGetBinHdrGuideActorId(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->entries[i].actorId : 0) : 0;
}

int AtelGetBinHdrGuideActorFlags(ScrBlobQ *p, int i) {
    AtelExpansion *f = AtelGetBinHdrExpand(p);

    return f ? (f->guideActorsOffset ? ((AtelGuideActors *)((char *)p + f->guideActorsOffset))->entries[i].flags : 0) : 0;
}

AtelFootTable *AtelGetBinHdrExpandSoundFoot(ScrBlobQ *p, int kind, int i) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    AtelFootTable *r = 0;

    if (q != 0) {
        switch (kind) {
        case 0:
            kind = q->footOffset0;
            break;
        case 1:
            kind = q->footOffset1;
            break;
        case 2:
            kind = q->footOffset2;
            break;
        case 3:
            kind = q->footOffset3;
            break;
        }
        if (kind != 0) {
            u16 *t = (u16 *)((char *)p + kind);
            u16 *e = t + i;
            int h = *e;

            r = (AtelFootTable *)((char *)t + h);
            if (h == 0) {
                r = 0;
            }
        }
    }
    return r;
}

AtelSoundTable *AtelGetBinHdrSoundTable(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);
    AtelSoundTable *r = 0;

    if (q != 0) {
        if (q->soundTableOffset != 0) {
            r = (AtelSoundTable *)((char *)p + q->soundTableOffset);
        }
    }
    return r;
}

int AtelGetBinHdrSoundCount(ScrBlobQ *p) {
    AtelSoundTable *x = AtelGetBinHdrSoundTable(p);
    int count = 0;

    if (x != 0) {
        count = x->count;
    }
    return count;
}

typedef struct AtelKeyEntry {
    u16 key, key2;
    int value;
} AtelKeyEntry;

typedef struct AtelKeyTable {
    int count;
    AtelKeyEntry entries[1];
} AtelKeyTable;

/* The original compares the first key against both cached keys. */
int AtelGetMotionRequestResult(AtelKeyTable *t, int key, int key2) {
    if (key == g_AtelMotionRequestKeyA && key == g_AtelMotionRequestKeyB) {
        return g_AtelMotionRequestResult;
    }
    return -1;
}

AtelKeyTable *AtelGetBinHdrExtraKeyTable(ScrBlobQ *p) {
    AtelExpansionExtra *s = AtelGetBinHdrExpandExtra(p);
    AtelKeyTable *r = 0;

    if (s != 0) {
        if (s->keyTableOffset != 0) {
            r = (AtelKeyTable *)((char *)p + s->keyTableOffset);
        }
    }
    return r;
}

void AtelScanExtraKeyTable(int unused, int key, int key2) {
    AtelKeyTable *tbl;
    AtelKeyEntry *e;
    EvGameState *old;
    int i;
    int j;
    int n;

    if (MsBattleCheck_thunk() == 0) {
        tbl = 0;
        old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
        if (g_AtelCurCtrlWork->script != 0) {
            tbl = AtelGetBinHdrExtraKeyTable(g_AtelCurCtrlWork->script);
        }
        if (tbl != 0) {
            i = AtelGetMotionRequestResult(tbl, key, key2);
            n = tbl->count;
            while (i >= 0) {
                j = i + 1;
                if (j >= n) {
                    i = -1;
                } else {
                    e = &tbl->entries[j];
                    i = -1;
                    if (e->key == key && e->key2 == key2) {
                        i = j;
                    }
                }
            }
        }
        AtelSetCurrentCtrl(old);
    }
}

char *AtelGetBinHdrExpandList(ScrBlobQ *p) {
    AtelExpansion *q = AtelGetBinHdrExpand(p);

    if (q != 0) {
        if (q->listOffset != 0) {
            return (char *)p + q->listOffset;
        }
    }
    return g_AtelBinHdrExpandListEmpty;
}

u16 *AtelGetEventExpandList(int dump) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    u16 *tbl;
    int n;

    if (g_AtelCurCtrlWork->script != 0) {
        tbl = (u16 *)AtelGetBinHdrExpandList(g_AtelCurCtrlWork->script);
    } else {
        tbl = (u16 *)g_AtelBinHdrExpandListEmpty;
    }
    AtelSetCurrentCtrl(old);
    if (dump != 0) {
        u16 *entry = tbl;
        int i;

        n = *entry++;
        ATEL_TRACE(g_AtelTraceBindTotal, n);
        for (i = 0; i < n; i++) {
            ATEL_TRACE(g_AtelTraceBindChar, *entry++);
        }
    }
    return tbl;
}

void AtelEventRemoveGuideMap(void) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_GUIDE_MAP) {
        g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_GUIDE_MAP;
        Yn_GuideMapRemoveStub();
    }
    AtelSetCurrentCtrl(old);
}

void AtelSetGuideMapFlag(void) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    if ((g_AtelCurCtrlWork->flags.w & ATEL_CTRL_GUIDE_MAP) == 0) {
        g_AtelCurCtrlWork->flags.w |= ATEL_CTRL_GUIDE_MAP;
        Yn_GuideMapSetupStub();
    }
    AtelSetCurrentCtrl(old);
}

void AtelEventSetupGuideMap(void) {
    AtelSetGuideMapFlag();
    Yn_GuideMapSetMode(0);
}

/* The event bit is shared by all characters. Only the first eligible
 * interaction in this event can change a character's affection. */
void Atel_AddLoveParam(int id, int interaction) {
    SaveData *r;
    int add;
    int eventId;
    int i;
    int bit;

    if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_INTERACT_LOVE) {
        if (interaction != ATEL_EVENT_INTERACT) {
            return;
        }
        if (AtelIsBind(id) == 0) {
            return;
        }
        r = TkGetSaveEventAddress();
        id = AtelGetBasicWork(id)->boundPcId;
        if ((u32)id >= ATEL_PC_COUNT) {
            return;
        }
        /* Signed shifts preserve the two original srav instructions. */
        if (((s32)AtelGetLoveParamDisable() >> id) & 1) {
            return;
        }
        add = 0;
        if (MsGetSaveChrFemale(id) == 1) {
            add = g_AtelCurCtrlWork->femaleLoveGain;
        }
        if (MsGetSaveChrMan(id) == 1) {
            add = g_AtelCurCtrlWork->maleLoveGain;
        }
        eventId = AtelGetNowEventJumpId();
        bit = eventId % 32;
        i = eventId / 32;
        if (i < (int)(sizeof(r->loveEventBits) / sizeof(r->loveEventBits[0]))) {
            if (((s32)r->loveEventBits[i] >> bit) & 1) {
                return;
            }
            r->loveEventBits[i] |= 1U << bit;
            r->loveParams[id] += add;
            g_AtelCurCtrlWork->lastLoveParamId = id;
        }
    }
}

/* Both cache paths issue the same request. Combining them removes
 * eight instructions from the EE dispatch. */
void AtelStartMapRead(int mapId, int noCache, int battle) {
    if (mapId > 0) {
        if (battle != 0) {
            if (noCache != 0) {
                yiBattleMapRead(mapId, 0);
            } else {
                yiBattleMapRead(mapId, 0);
            }
        } else {
            if (noCache != 0) {
                yiFieldMapRead(mapId, 0);
            } else {
                yiFieldMapRead(mapId, 0);
            }
        }
    }
}

void AtelMapLoad(int mapId) {
    TkSetEventJumpMapNo(mapId, 0);
    AtelStartMapRead(mapId, 0, 0);
}

void AtelMapLoadBtl(int mapId) {
    TkSetEventJumpMapNo(mapId, 0);
    AtelStartMapRead(mapId, 0, 1);
}

void AtelMapLoadNoCache(int mapId) {
    TkSetEventJumpMapNo(mapId, 0);
    AtelStartMapRead(mapId, 1, 0);
}

extern int Atel_AddSepLoad(int, int);
extern void AtelClearSepLoadCount(void);
extern void SndSepClearMask(int, int, int, int, int, int, int, int);

/* Leaving an event preserves a different set of tracks than entering
 * battle. The driver receives only the first eight retained SEP IDs. */
void Atel_LoadEventSeps(ScrBlobQ *unused, int leavingEvent, int group) {
    int keep[16];
    int i;
    EvGameState *old;
    ScrBlobQ *script;
    int count;
    int n;

    for (i = 15; i >= 0; i--) {
        keep[i] = -1;
    }
    n = 0;
    old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    script = g_AtelCurCtrlWork->script;
    count = AtelGetBinHdrSepCount(script);
    AtelClearSepLoadCount();
    for (i = 0; i < count; i++) {
        int id = AtelGetBinHdrSepId(script, i);
        int skip = 1;
        int flags = AtelGetBinHdrSepFlags(script, i);
        if (leavingEvent != 0) {
            if (group >= 0 && ((AtelGetSepGroupMask() >> group) & 1)) {
                if ((flags >> (group + SEP_GROUP_SHIFT)) & 1) {
                    skip = 1;
                } else {
                    skip = 0;
                }
            } else if (flags & SEP_KEEP_ON_REMOVE) {
                skip = Atel_AddSepLoad(id, flags);
            } else {
                skip = 1;
            }
        } else {
            if (flags & SEP_BACKGROUND) {
                if (!(flags & SEP_RESTART)) {
                    skip = Atel_AddSepLoad(id, flags);
                }
            } else if (flags & SEP_EXTRA_TRACK) {
                skip = Atel_AddSepLoad(id, flags);
            }
        }
        /* The sign bit distinguishes SEB handles, which the mask omits. */
        if (skip != 1 && !(id & 0x80000000U)) {
            keep[n] = id;
            if (n <= 14) {
                n++;
            }
        }
    }
    if (group >= 0) {
        AtelClearSepGroup(group);
    }
    AtelSetCurrentCtrl(old);
    if (keep[0] != -1) {
        ATEL_TRACE(g_AtelTraceSepClearMask);
        SndSepClearMask(keep[0], keep[1], keep[2], keep[3], keep[4], keep[5], keep[6], keep[7]);
    } else {
        ATEL_TRACE(g_AtelTraceSepClearAll);
        SndSepClearAll();
    }
    ATEL_TRACE(g_AtelTraceSepRegistDone);
    AtelClearSepGroupMask();
}

void AtelLoadEventSepsAllGroups(ScrBlobQ *p, int leavingEvent) {
    Atel_LoadEventSeps(p, leavingEvent, -1);
}

void AtelEventSetUpFoot3d(ScrBlobQ *p) {
    SndEventSetFoot3dCtrlp(AtelGetBinHdrFootWork(p));
}

void AtelEventSetUpSep(ScrBlobQ *script, AtelSepHeader *header, int keepHeader) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    if (keepHeader == 1) {
        g_AtelCurCtrlWork->sepHeader = header;
    }
    Atel_TransSepGroup(script, header, keepHeader, -1, 0);
    SndSyncTrans(1);
    AtelSetCurrentCtrl(old);
    AtelSetSnd3dVolumeTotalRatio(0.0f);
    AtelSetSnd3dVolumeDiffRatio(0.016666668f);
}

void AtelEventRemoveSep(int leavingEvent) {
    EvGameState *old;

    SndStopStream();
    old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    if (g_AtelCurCtrlWork->script != 0) {
        AtelLoadEventSepsAllGroups(g_AtelCurCtrlWork->script, leavingEvent);
        AtelSetCurrentCtrl(old);
    }
}

int AtelScaleSepVolume(int volume) {
    if (TkGetSaveEventAddress()->effectMode != 0) {
        volume = volume / 2;
    }
    return volume;
}

extern s32 g_AtelSepLoadCount;

void AtelEventKickBGSep(ScrBlobQ *p, int newEvent)
{
    int n = AtelGetBinHdrSepCount(p);
    int i;

    ATEL_TRACE(g_AtelTraceBGSepTotal, n);
    if (newEvent != 0) {
        Atel_FadeOutQueuedSeps();
    }
    for (i = 0; i < n; i++) {
        int id = AtelGetBinHdrSepId(p, i);
        int bits = AtelGetBinHdrSepFlags(p, i);
        int play;

        if (!(bits & SEP_BACKGROUND)) {
            continue;
        }
        if (newEvent != 0) {
            if (bits & SEP_WATER_ONLY) {
                play = 0;
            } else {
                play = 1;
            }
        } else {
            if (bits & SEP_RESTART) {
                play = 1;
            } else {
                play = 0;
            }
        }
        if (bits & (SEP_ON_SURFACE | SEP_ON_DIVE)) {
            play = 0;
        }
        if (play != 0) {
            int vol;
            int playVol;
            int j;

            if (bits & SEP_MUTED_MASK) {
                vol = 0;
            } else {
                vol = AtelScaleSepVolume(SEP_VOLUME_MAX);
            }
            playVol = (bits & (SEP_FADE_IN | SEP_FADE_IN_FAST | SEP_FADE_IN_SLOW)) ? 0 : vol;
            for (j = 0; j < g_AtelSepLoadCount; j++) {
                if (g_AtelSepLoads[j].flags & SEP_RETAINED) {
#ifdef FFX_TARGET_SEP28
                    int different;

                    {
                        /* DEBT(REG): without the pin the add, load and comparison swap v0/v1. */
                        register int kept EE_ONLY(__asm__("$2")) = g_AtelSepLoads[j].id;
                        different = id != kept;
                    }
                    if (different) {
#else
                    if (id != g_AtelSepLoads[j].id) {
#endif
                        play = 1;
                    } else {
                        ATEL_TRACE(g_AtelTraceBGSepMatch, id, id);
                        play = 0;
                        break;
                    }
                }
            }
            if (play != 0) {
                int fade;

                ATEL_TRACE(g_AtelTraceBGSepPlay, id, playVol);
                SndSepPlay(id, SEP_PAN_CENTER, playVol);
                fade = 0;
                if (bits & SEP_FADE_IN) {
                    fade = SEP_FADE_NORMAL;
                }
                if (bits & SEP_FADE_IN_FAST) {
                    fade = SEP_FADE_SHORT;
                }
                if (bits & SEP_FADE_IN_SLOW) {
                    fade = SEP_FADE_LONG;
                }
                if (fade != 0) {
                    ATEL_TRACE(g_AtelTraceBGSepFade, id, fade, vol);
                    SndSepVolumeTranslate(id, fade, vol);
                } else {
                    ATEL_TRACE(g_AtelTraceBGSepNoFade);
                }
            } else {
                ATEL_TRACE(g_AtelTraceBGSepContinue, id);
            }
        }
    }
}

void Atel_TranslateBGSeps(int frames, int volume, int includeExtra) {
    SaveData *r = TkGetSaveEventAddress();
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_ACTIVE) {
        int i = 0;
        ScrBlobQ *p = g_AtelCurCtrlWork->script;
        int n = AtelGetBinHdrSepCount(p);

        for (; i < n; i++) {
            int id = AtelGetBinHdrSepId(p, i);
            int flags = AtelGetBinHdrSepFlags(p, i);

            if ((flags & SEP_MUTED_MASK) == 0) {
                int mask = flags & SEP_BACKGROUND;

                if (includeExtra != 0) {
                    mask = flags & (SEP_BACKGROUND | SEP_EXTRA_TRACK);
                }
                if (mask != 0) {
                    int vol;

                    if (flags & SEP_WATER_ONLY) {
                        if (r->effectMode != 0) {
                            vol = (flags & SEP_KEEP_VOLUME) ? volume : AtelScaleSepVolume(volume);
                        } else {
                            vol = 0;
                        }
                    } else {
                        vol = AtelScaleSepVolume(volume);
                    }
                    ATEL_TRACE(g_AtelTraceBGSepTrans, id, frames, vol);
                    SndSepVolumeTranslate(id, frames, vol);
                }
            }
        }
    }
    AtelSetCurrentCtrl(old);
}

void AtelBGSepFade(int frames, int volume) {
    Atel_TranslateBGSeps(frames, volume, 0);
}

void AtelClearCtrlSepHeader(int id) {
    EvGameState *old = AtelChangeCurrentCtrl(id);

    g_AtelCurCtrlWork->sepHeader = 0;
    AtelSetCurrentCtrl(old);
}

/* The camera supplies the default map. Later layouts can replace
 * it with a language-specific map from the expansion. */
int AtelGetMapIndex(ScrBlobQ *p, int i) {
    /* Reuse the offset register for the map ID. Splitting them moves
     * the camera lookup out of the branch delay slot. */
    int mapIndex = p->cameraOffset;
#ifdef FFX_TARGET_JP
    if (mapIndex == 0) {
        return -1;
    }
    return ((CamInfo *)((char *)p + mapIndex))[i].mapIndex;
#else
    AtelExpansionExtra *s;

    if (mapIndex == 0) {
        printf(g_AtelMapIndexNoneFmt);
        return -1;
    }
    mapIndex = ((CamInfo *)((char *)p + mapIndex))[i].mapIndex;
    s = AtelGetBinHdrExpandExtra(p);
    if (s != 0) {
        if (s->localizedMapsOffset != 0) {
            int lang = FFXGetLang();

#ifndef FFX_MSG_EARLY
#ifdef FFX_MSG_US
            if (FFXGetLang() == ATEL_LANG_JP && TkGetSaveConfigEnglish() != 0) {
#else
            if (TkGetSaveConfigEnglish() != 0) {
#endif
                lang = ATEL_LANG_US;
            }
#endif
            if (lang >= 16) {
                lang = ATEL_LANG_JP;
            }
            if (lang < 0) {
                lang = ATEL_LANG_JP;
            }
            mapIndex = ((int *)((char *)p + s->localizedMapsOffset))[lang];
            printf(g_AtelMapIndexCountryFmt, mapIndex, lang);
        } else {
            printf(g_AtelMapIndexDefaultFmt, mapIndex);
        }
    } else {
        printf(g_AtelMapIndexDefaultFmt, mapIndex);
    }
    return mapIndex;
#endif
}

int AtelGetMapFileCdPos(int mapIndex) {
    return (mapIndex << 1) | 1;
}

int AtelGetTexFileCdPos(int mapIndex) {
    return mapIndex << 1;
}

void AtelSetMapFadeFrames(int frames) {
    TkGetSaveEventAddress()->control10.bytes[2] = frames;
}

void AtelSetMapFadeType(int type) {
    TkGetSaveEventAddress()->control10.bytes[1] = type;
}

int AtelGetMapFadeFrames(void) {
    return TkGetSaveEventAddress()->control10.bytes[2];
}

int AtelGetMapFadeType(void) {
    return TkGetSaveEventAddress()->control10.bytes[1];
}

void AtelSetEventJump2(int eventId, int entry, int fade) {
    int frames;

    ATEL_TRACE(g_AtelTraceEventJump);
    if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_EVENT_JUMP) {
        AtelUcOff();
        TkSetEventJump(eventId, entry);
        AtelCallEventHookA();
        MsBattleExeClear();
        g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_EVENT_JUMP;
        g_AtelCurCtrlWork->eventFlags.w |= ATEL_JUMP_PENDING;
        AtelSetSnd3dVolumeDiffRatio(-0.06666667f);
        if (fade != 0) {
            frames = AtelGetMapFadeFrames();
            TkSetFadeOut(frames);
            switch (AtelGetMapFadeType()) {
            case ATEL_FADE_BLACK:
                Sg_FadeOut(frames);
                break;
            case ATEL_FADE_WHITE:
                Sg_FadeOutW(frames);
                break;
            }
        } else {
            TkSetFadeOut(0);
        }
    }
}

void AtelSetEventJumpNoFade(int eventId, int entry) {
    AtelSetEventJump2(eventId, entry, 0);
}

int AtelGetLastEventJumpId(void) {
    return TkGetLastEventJumpId();
}

int AtelGetLastEventJumpMapNo(void) {
    return TkGetLastEventJumpMapNo();
}

int AtelGetLastEventJumpMapIdNo(void) {
    return TkGetLastEventJumpMapIdNo();
}

int AtelGetLastEventJumpIndex(void) {
    return TkGetLastEventJumpIndex();
}

int AtelGetNowEventJumpId(void) {
    return TkGetNowEventJumpId();
}

int AtelGetNowEventJumpIndex(void) {
    return TkGetNowEventJumpIndex();
}

int AtelGetNowEventJumpMapNo(void) {
    return TkGetNowEventJumpMapNo();
}

int AtelGetNowEventJumpMapIdNo(void) {
    return TkGetNowEventJumpMapIdNo();
}

void AtelSetEventJumpMapNoKeepMapIdNo(int mapNo) {
    TkSetEventJumpMapNo(mapNo, TkGetNowEventJumpMapIdNo());
}

CamInfo *AtelGetBinHdrCamInfo(ScrBlobQ *p, int k) {
    int base = p->cameraOffset;
    int end = p->cameraEnd;
    CamInfo *r;

    if (k < 0) {
        k = AtelGetNowEventJumpIndex();
    }
    k = k * (int)sizeof(CamInfo);
    if (base != 0) {
        k += base;
        if (!(k < end)) {
            k = base;
        }
        r = (CamInfo *)((char *)p + k);
    } else {
        r = (CamInfo *)g_AtelBinHdrCamInfoDefault;
    }
    return r;
}

CamInfo *AtelGetActorCamInfo(Actor *a) {
    return AtelGetBinHdrCamInfo(a->blob, -1);
}

CamInfo *AtelGetCameraInfo(Actor *a, int id) {
    return AtelGetBinHdrCamInfo(a->blob, id);
}

int AtelGetSaveConfigHiragana(void) {
    return MsGetSaveConfigHiragana();
}

void AtelSetSystemEntry(Actor *a, int operand, int event, int entry) {
    AtelSystemEntries *entries = AtelGetRealVarAdrs(a, operand);

    if (a->systemEntries == 0) {
        AtelSystemEntries *defaults = AtelGetSystemEntriesByType(a->hdr->type);
        int j;

        for (j = 0; j < ATEL_SYSTEM_EVENT_COUNT; j++) {
            entries->entry[j] = defaults->entry[j];
        }
    }
    a->systemEntries = entries;
    if (event >= ATEL_SYSTEM_EVENT_COUNT) {
        event = ATEL_SYSTEM_EVENT_COUNT - 1;
    }
    {
        u16 *table = entries->entry;
        table[event] = entry;
    }
}

int *AtelGetCameraWorkAdrs(Actor *a) {
    return &a->cameraHandle;
}

int *AtelGetCameraWorkAdrsFromID(int id) {
    return &AtelGetBasicWork(id)->cameraHandle;
}

int AtelGetWorkerExecState(int id) {
    Actor *a = AtelGetBasicWork(id);
    int state = (a->flags34.u >> ATEL_ACTOR_EXEC_STATE_SHIFT) & 7;
    int result;

    /* The EE code retains the lower bound even for a three-bit state. */
    if (state >= 0) {
        if (state > ATEL_EXEC_LIMIT) {
            result = ATEL_EXEC_LIMIT;
        } else {
            result = state;
        }
    } else {
        result = 0;
    }
    return result;
}

int AtelStrLen(const u8 *s) {
    int n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}

void AtelStrCat(u8 *d, const u8 *s) {
    u8 c = *s++;

    while (*d++ != 0) {
    }
    d--;
    for (;;) {
        *d++ = c;
        if (c == 0) {
            break;
        }
        c = *s++;
    }
}

void AtelStrCpy(u8 *d, const u8 *s) {
    d[0] = 0;
    AtelStrCat(d, s);
}

EvGameState *AtelGetCurCtrlWork(void) {
    return g_AtelCurCtrlWork;
}

EvGameState *AtelGetCtrlWork(int i) {
    return &g_AtelCtrlWorks[i];
}

EvGameState *AtelSetCurrentCtrl(EvGameState *ctrl) {
    EvGameState *old = g_AtelCurCtrlWork;

    g_AtelCurCtrlWork = ctrl;
    return old;
}

EvGameState *AtelChangeCurrentCtrl(int controllerId) {
    return AtelSetCurrentCtrl(AtelGetCtrlWork(controllerId));
}

#ifndef FFX_PARTIAL_EE
/* AtelGetBinHdrCamInfo returns a single blank camera record when
 * the event has no camera data. The header exposes it as bytes. */
char g_AtelBinHdrCamInfoDefault[sizeof(CamInfo)] PAL_DATA("atel_default_camera") = { 0 };
#endif
