/* tu_197 0x1ce8e0-0x1d00d8: low; ~Ms (config/tu_map.tsv) */
/* Common battle effects, those that need no overlay of their own. It loads the resident effect data file and starts
 * effects from it: status effects, Reflect, critical hit, steal, casting, guard, death, and the elements of a weapon.
 * MsStatusEffectCheck compares the statuses of a character with the running effects, switches effects on or off, and
 * sets the status color of the model. A small first part serves the overlays with target flags and cameras. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_core_ext.h"

enum {
    EFFECT_CAMERA_COUNT = 8,
    STATUS_EFFECT_CAPACITY = 24,
    COMMON_EFFECT_GROUP = 0xD,
    COMMON_EFFECT_TEXTURES = 6,
    COMMON_EFFECT_DATA = 7,
    COMMON_EFFECT_BYTES = 0x50FF0,
    GAME_OVER_WHITE = 671,
    GAME_OVER_WHITE_INTL = 713
};

/* Entries in the resident effect resource. Flying actors use the water variants. */
enum {
    CAST_PLAYER = 0x1E, CAST_PLAYER_WATER = 0x1F,
    CAST_SUMMON = 0x20, CAST_SUMMON_WATER = 0x21,
    CAST_OVERDRIVE = 0x34, CAST_OVERDRIVE_WATER = 0x35,
    CAST_MONSTER = 0x37, CAST_MONSTER_WATER = 0x38
};
enum { SE_CAST = 0x19, SE_CAST_SUMMON = 0x1A, SE_CAST_OVERDRIVE = 0x3E };

#ifdef FFX_TARGET_SEP28
extern char g_MsEtEffectSizeFmt[], g_MsStatusEffectReflectFmt[], g_MsEternalEffectFmt[];
extern char g_MsMagicEffectStartFmt[], g_MsMagicEffectEndFmt[];
#endif

s32 MsEffectGetLastMagicNum(void) {
    return g_BtlLastMagic2;
}

int MsEffectGetLastMagicNum2(int effectKey) {
    /* A union value generates shifts instead of the original stack byte load. */
    const u8 *bytes = (const u8 *)&effectKey;
    int r = -1;
    if (bytes[offsetof(BattleEffectKey, kind)] == EFFECT_KIND_MAGIC) {
        r = g_BtlLastMagic2;
    }
    return r;
}

s8 MsEffectGetTargetFlag(u8 id) {
    return MsGetChr(id)->effectTargetFlag;
}

int MsGetSummonerNum(int id) {
    return MsGetChr((u8)id)->params.summonerId;
}

s8 MsGetAnimaChainOff(void) {
    return g_BtlAnimaChainOff;
}

void MsEffectCameraClearHandles(void) {
    int i;
    for (i = EFFECT_CAMERA_COUNT - 1; i >= 0; i--) {
        btl.effectCameras[i] = 0;
    }
}

void MsEffectCameraEnd(int skipCommandEnd) {
    int i;
    for (i = 0; i < EFFECT_CAMERA_COUNT; i++) {
        if (btl.effectCameras[i] != 0) {
            MsCameraFree(btl.effectCameras[i]);
            btl.effectCameras[i] = 0;
        }
    }
    if (skipCommandEnd == 0) {
        if (btl.battlePhase != 0) {
            if (btl.commandEndPending != 0) {
                btl.commandEndPending = 0;
                MsAtelRequestCamera(0, 0, 0x1C, 0xFFFF, 1, 1, 0, 0);
            }
        }
    }
}

int MsEffectCameraGet(int owner, u32 camera, int kind) {
    int handle = 0;
    if (camera < EFFECT_CAMERA_COUNT) {
        GameState *g = &btl;
        handle = g->effectCameras[camera];
        if (handle == 0) {
            handle = MsCameraGet(owner, camera, kind);
            g->effectCameras[camera] = handle;
        }
    }
    return handle;
}

void MsEffectSepClearAll(void) {
    op_oef2_sep_free_all(0xFFFF);
}

/* The white Game Over overlay supplies its own exit callback. */
void MsEffectForceFree(int effectId) {
#ifdef FFX_TARGET_INTL
    if (effectId != GAME_OVER_WHITE && effectId != GAME_OVER_WHITE_INTL) {
#else
    if (effectId != GAME_OVER_WHITE) {
#endif
        op_ovl_effect_forced_free();
    } else {
        FlushCache(0);
        EE_PROTO(int (*)(int), FlushCache)(2);
        ((BattleEffectOverlay *)BATTLE_EFFECT_OVERLAY_ADDR)->callbacks20[0].withEffectId(g_MsEventEffectId);
    }
}

/* A single target is kept even without the effect flag. */
int MsEffectCheckTarget(int mask) {
    int n = 0;
    int bits = 0;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            n++;
            if (MsGetChr(i)->effectTargetFlag != 0) {
                bits |= 1 << i;
            }
        }
    }
    return (n <= 1) ? mask : bits;
}

int MsEtEffectNumber(BattleStatusEffect *p, int n) {
    while (p->effectId != 0 || p->alternateId != 0 || p->slot != 0) {
        if (p->effectId != 0xFF) {
            p->slot = n;
            n++;
            if (n > STATUS_EFFECT_CAPACITY) {
                MsBattleError(g_MsEtEffectIdErrMsg);
            }
        }
        p++;
    }
    return n;
}

void MsEtEffectInit(void) {
    int r = MsEtEffectNumber(g_StatusTable, 0);
    r = MsEtEffectNumber(g_BtlEffectTables.timed, r);
    MsEtEffectNumber(g_StatusTable2, r);
}

void MsEtEffectReadInit(void) {
    g_MsEtEffectBuf = 0;
}

void MsEtEffectReadTex(void) {
    int size;
    void *buf;
    GetCD()->selectGroup(COMMON_EFFECT_GROUP);
    size = GetCD()->fileSize(COMMON_EFFECT_TEXTURES);
    Sg_MemSetAlign(0x40);
    buf = user_malloc(size, MEM_OWNER_MASA, g_MsEtEffectTexMemLabel, -1);
    GetCD()->readFile(COMMON_EFFECT_TEXTURES, buf, 0, 0);
    GetCD()->sync(0);
    op_et_battle_tex_load(buf);
    user_free(buf, MEM_OWNER_MASA);
}

void MsEtEffectRead(void)
{
    int size;
    GetCD()->selectGroup(COMMON_EFFECT_GROUP);
    size = GetCD()->fileSize(COMMON_EFFECT_DATA);
    if (size > COMMON_EFFECT_BYTES) {
        MsBattleError(g_MsEtEffectMemOverErrMsg);
    }
    Sg_MemSetAlign(0x40);
    g_MsEtEffectBuf = user_malloc(COMMON_EFFECT_BYTES, MEM_OWNER_MASA, g_MsEtEffectDataMemLabel, -1);
    GetCD()->readFile(COMMON_EFFECT_DATA, g_MsEtEffectBuf, 0, 0);
    GetCD()->sync(0);
    op_et_battle_init(g_MsEtEffectBuf);
#ifdef FFX_TARGET_SEP28
    printf(g_MsEtEffectSizeFmt, size, COMMON_EFFECT_BYTES);
#endif
}

void MsEtEffectSet(void) {
    op_et_battle_effect_init();
    g_BtlEffectData = g_MsEtEffectBuf;
}

void MsEtEffectStop(void) {
    if (g_MsEtEffectBuf != 0) {
        op_et_battle_effect_free();
    }
}

void MsEtEffectFree(void) {
    if (g_MsEtEffectBuf != 0) {
        op_et_battle_effect_free();
        user_free(g_MsEtEffectBuf, MEM_OWNER_MASA);
        g_MsEtEffectBuf = 0;
        g_BtlEffectData = 0;
    }
}

#ifdef FFX_TARGET_SEP28
extern char g_MsStatusEffectStartFmt[], g_MsStatusEffectEndFmt[];
#endif

void MsStatusEffect(int id, BtlChr *c, BattleStatusEffect *e, int on, s32 *w) {
    if (e->effectId != 0xFF) {
        u8 k = e->slot;
        u8 flags = e->flags;
        u32 eff = w[k];
        if (on != 0) {
            if (eff == 0) {
                u8 b;
#ifdef FFX_TARGET_JP
                GameState *game;
#endif
                eff = MsGetEffID(c->statusEffectSerial, EFFECT_KIND_STATUS, id);
                c->statusEffectSerial++;
                if (btl.underwater != 0) {
                    b = e->alternateId;
                } else {
                    b = e->effectId;
                }
#ifdef FFX_TARGET_SEP28
                if (btl.debugTrace != 0) {
                    printf(g_MsStatusEffectStartFmt, id, eff, b, k, e);
                }
#endif
#ifdef FFX_TARGET_JP
                game = &btl;
#endif
                if ((flags & BTL_SKIP_EFFECT) == 0) {
#ifdef FFX_TARGET_JP
                    op_et_eff(game->battleEffect, 0, b, eff);
#else
                    op_et_eff(btl.battleEffect, 0, b, eff);
#endif
                    w[k] = eff;
                }
            }
        } else {
            if (eff != 0) {
#ifdef FFX_TARGET_SEP28
                printf(g_MsStatusEffectEndFmt, id, eff, k, flags, e);
#endif
                op_et_eff_off_signal(eff);
                w[k] = 0;
            }
        }
    }
}

int MsStatusEffectReflect(int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    if (c->reflectEffectKey == 0) {
        r = MsGetEffID(c->reflectEffectSerial, EFFECT_KIND_REFLECT, id);
#ifdef FFX_TARGET_SEP28
        printf(g_MsStatusEffectReflectFmt, id, r);
#endif
        c->reflectEffectSerial++;
        op_et_eff(g_BtlEffectData, 0, 0xF, r);
        c->reflectEffectKey = r;
    }
    return r;
}

u32 MsEtEffectEncount(int effectId, u32 soundId) {
    GameState *g = &btl;
    u32 r = 0;
    if (g->encountEffectKey == 0) {
        MsRegSEplay2(0xFF, soundId);
        r = MsGetEffID(g->encountEffectSerial, EFFECT_KIND_ENCOUNTER, 0);
        g->encountEffectSerial++;
        op_et_encount_effect_on(effectId, r);
        g->encountEffectKey = r;
    }
    return r;
}

u32 MsEtCriticalEffect(int id, int unused) {
    BtlChr *c = MsGetChr(id);
    u32 r = MsGetEffID(c->sharedEffectSerial, EFFECT_KIND_CRITICAL, id);
    c->sharedEffectSerial++;
    op_et_eff(g_BtlEffectData, 0, 0x36, r);
    return r;
}

void MsStatusEffectCheck(int id) {
    BtlChr *c = MsGetChr(id);
    u8 *b;
    Chr *chr;
    int i;
    int v;

#ifndef FFX_BTL_LEGACY
    if (c->condition.bytes.escaped == 0)
#endif
    {
        for (i = 0; i < BTL_TIMED_FIRST; i++) {
            MsStatusEffect(id, c, &g_StatusTable[i], (c->params.statusFlags >> i) & 1, c->statusEffects);
        }
        b = c->params.statusTurns;
        for (i = 0; i < BTL_TIMED_COUNT; i++) {
            MsStatusEffect(id, c, &g_BtlEffectTables.timed[i], b[i], c->statusEffects);
        }
        for (i = 0; i < 16; i++) {
            MsStatusEffect(id, c, &g_StatusTable2[i], (c->params.statusFlags2 >> i) & 1, c->statusEffects);
        }
    }
    v = MsGetColorStatus(id);
    c->params.statusColor = v;
    chr = c->chr;
    if (v != c->params.shownStatusColor && chr != 0) {
        op_et_astatus_effect_change(chr, v);
    }
    c->params.shownStatusColor = v;
}

/* Each matching flag queues a separate visual on the target. No producer
 * of bit 0x1000 has been identified in the damage calculation. */
s32 MsSetHitFlagEffect(int unusedSource, s32 target, s32 hitFlags)
{
    s32 count = 0;
    if (hitFlags != 0) {
        if (hitFlags & BTL_HIT_SHELL) {
            count = 1;
            MsSetChrEffectNext(target, 0, 0xD);
        }
        if (hitFlags & BTL_HIT_PROTECT) {
            count++;
            MsSetChrEffectNext(target, 0, 0xE);
        }
        if (hitFlags & BTL_HIT_DEFEND) {
            count++;
            MsSetChrEffectNext(target, 0, 0x15);
        }
        if (hitFlags & BTL_HIT_SENTINEL) {
            count++;
            MsSetChrEffectNext(target, 0, 0x4B);
        }
        if (hitFlags & BTL_HIT_IMMUNE_SLEEP) {
            count++;
            MsSetChrEffectNext(target, 0, 2);
        }
        if (hitFlags & BTL_HIT_IMMUNE_SILENCE) {
            count++;
            MsSetChrEffectNext(target, 0, 3);
        }
        if (hitFlags & BTL_HIT_IMMUNE_DARKNESS) {
            count++;
            MsSetChrEffectNext(target, 0, 4);
        }
        if (hitFlags & 0x1000) {
            count++;
            MsSetChrEffectNext(target, 0, 5);
        }
        if (hitFlags & BTL_HIT_IMMUNE_ZOMBIE) {
            count++;
            MsSetChrEffectNext(target, 0, 6);
        }
        if (hitFlags & BTL_HIT_IMMUNE_STONE) {
            count++;
            MsSetChrEffectNext(target, 0, 7);
        }
        if (hitFlags & BTL_HIT_SHIELD) {
            count++;
            MsSetChrEffectNext(target, 0, 0x49);
        }
    }
    return count;
}

int MsStatusEffectClear(int id) {
    BtlChr *c = MsGetChr(id);
    int n = 0;
    int i;
    s32 *p = c->statusEffects;
    for (i = STATUS_EFFECT_CAPACITY - 1; i >= 0; i--, p++) {
        if (*p != 0) {
            n++;
            op_et_eff_off_signal(*p);
            *p = 0;
        }
    }
    return n;
}

int MsSetChrEffect8(int actorId, int table, int entry, int unused) {
    if (MsSetChrEffect(actorId, table, EFFECT_KIND_HIT, entry, 1) != 0) {
        MsGetChr(actorId)->hitEffectCount++;
        return 1;
    }
    return 0;
}

int MsSetCommonEffect7(int id, int table, int entry) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->sharedEffectSerial, EFFECT_KIND_NORMAL, id);
    c->sharedEffectSerial = c->sharedEffectSerial + 1;
    if (op_et_eff(g_BtlEffectData, table, entry, v) > 0) {
        c->normalEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetCommonEffect8(int id, int table, int entry) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->sharedEffectSerial, EFFECT_KIND_HIT, id);
    c->sharedEffectSerial = c->sharedEffectSerial + 1;
    if (op_et_eff(g_BtlEffectData, table, entry, v) > 0) {
        c->hitEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetChrEffectNext(int id, int table, int entry) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    u32 v = MsGetEffID(c->nextEffectSerial, EFFECT_KIND_NEXT, id);
    c->nextEffectSerial = c->nextEffectSerial + 1;
    if (op_et_eff(btl.battleEffect, table, entry, v) > 0) {
        btl.nextEffectCount++;
        r = 1;
    }
    return r;
}

int MsSetStealEffect(int actorId, int hitCount) {
    return MsSetChrEffectNext(actorId, 0, hitCount == 0 ? 9 : 10);
}

#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_SEP28)
int MsSetStealGillEffect(int actorId, int hitCount) {
    return MsSetChrEffectNext(actorId, 0, hitCount == 0 ? 0x4C : 0x4D);
}
#endif

/* Character effects have a dedicated serial. Other categories share a
 * counter, even when they use the same character's effect resource. */
s32 MsSetChrEffect(s32 actorId, s32 table, s32 kind, s32 entry, s32 checkResourceFlag) {
    BtlChr *actor;
    struct Oef2Hdr *resource;
    u16 serial;
    u32 effectKey;
    s32 result;

    if (actorId != BTL_NO_ACTOR) {
        actor = MsGetChr(actorId);
        if (kind == EFFECT_KIND_CHARACTER) {
            serial = actor->chrEffectSerial;
            actor->chrEffectSerial = serial + 1;
        } else {
            serial = actor->sharedEffectSerial;
            actor->sharedEffectSerial = serial + 1;
        }
        effectKey = MsGetEffID(serial, kind, actorId);
        resource = 0;
#ifdef FFX_TARGET_SEP28
        if (checkResourceFlag == 0 || (s8)btl.noChrEffectResource == 0) {
#else
        if ((checkResourceFlag == 0) || (g_BtlNoChrEffectResource == 0)) {
#endif
            resource = actor->effectResource;
        }
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsEternalEffectFmt, effectKey, resource, actorId, table, entry, actor->effectResource);
        }
#endif
        result = op_et_eff(resource, table, entry, effectKey);
        if (result > 0) {
            return effectKey;
        }
    }
    return 0;
}

int MsPauseChrEffect(int id, int on) {
    BtlChr *c = MsGetChr(id);
    Chr *chr = c->chr;

    if (c->effectResource != 0) {
        if (chr == 0) {
            return 0;
        }
        if (on) {
            op_et_bindeff_draw_on(chr);
        } else {
            op_et_bindeff_draw_off(chr);
        }
        return 1;
    }
    return 0;
}

int MsPauseChrEffectAll(int on) {
    int sum = 0;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        sum += MsPauseChrEffect(i, on);
    }
    return sum;
}

void MsEtBindEff2(Chr *key) {
    op_et_bindeff2(key);
}

u8 MsCheckStat(int i) {
    return g_StatusTable[i].flags;
}

u8 MsCheckStatCount(int i) {
    return g_BtlEffectTables.timed[i].flags;
}

u8 MsCheckStat2(int i) {
    return g_StatusTable2[i].flags;
}

int MsCheckWrongStatus(BattleActionData *p) {
    BattleStatusEffect *e = g_StatusTable;
    int i;
    u8 *b1;
    int v1, v2;

    if (((p->attackFlags >> BTL_ATTACK_HEALS) & 1) == 0) {
        if ((p->damageFlags & (BTL_DAMAGE_HP | BTL_DAMAGE_MP | BTL_DAMAGE_CTB)) != 0) {
            return -1;
        }
        b1 = p->status.rate;
        for (i = 0; i < BTL_TIMED_FIRST; i++, e++) {
            v1 = b1[i];
            if (v1 > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
        e = g_BtlEffectTables.timed;
        b1 = p->status.rate + BTL_TIMED_FIRST;
        for (i = 0; i < BTL_TIMED_COUNT; i++, e++) {
            v1 = b1[i];
            v2 = p->status.turns[i];
            if (v1 > 0 && v2 > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
        e = g_StatusTable2;
        for (i = 0; i < 16; i++, e++) {
            if (((p->statusMask >> i) & 1) > 0 && (e->flags & BTL_STATUS_GROUP_80)) {
                return -1;
            }
        }
    }
    return 0;
}

void MsMagicEffectSet(int id, BtlChr *c) {
    int ground, water;
    if (MsGetRamChrMonster(id)) {
        ground = CAST_MONSTER;
        water = CAST_MONSTER_WATER;
    } else {
        ground = CAST_PLAYER;
        water = CAST_PLAYER_WATER;
    }
    c->magicEffectGround = ground;
    c->magicEffectWater = water;
}

s32 MsMagicEffectStart(s32 id, s32 summon) {
    BtlChr *caster;
    BtlChr *summoner;
    u32 effectKey;
    u32 soundId;
    u8 entry;

    if (id != BTL_NO_ACTOR) {
        caster = MsGetChr(id);
        if (caster->prayerEffectId == 0) {
            if (caster->castEffectOn != 0) {
                if (summon == 0) {
                    if ((btl.underwater != 0) || (caster->flying != 0)) {
                        entry = CAST_OVERDRIVE_WATER;
                        if (caster->params.usingOverdrive == 0) {
                            entry = caster->magicEffectWater;
                        }
                    } else {
                        entry = CAST_OVERDRIVE;
                        if (caster->params.usingOverdrive == 0) {
                            entry = caster->magicEffectGround;
                        }
                    }
                } else {
                    if ((btl.underwater != 0) || (caster->flying != 0)) {
                        entry = CAST_SUMMON_WATER;
                    } else {
                        entry = CAST_SUMMON;
                    }
                }
                if (entry != 0) {
                    soundId = 0;
                    summoner = 0;
                    switch (entry) {
                    case CAST_OVERDRIVE:
                    case CAST_OVERDRIVE_WATER:
                        soundId = SE_CAST_OVERDRIVE;
                        break;
                    case CAST_SUMMON:
                    case CAST_SUMMON_WATER:
                        soundId = SE_CAST_SUMMON;
                        summoner = MsGetChr(btl.summoner);
                        break;
                    case CAST_PLAYER:
                    case CAST_PLAYER_WATER:
                        soundId = SE_CAST;
                        break;
                    case CAST_MONSTER:
                    case CAST_MONSTER_WATER:
                        soundId = SE_CAST;
                        break;
                    }
                    MsRegSEplay(id, soundId);
                    effectKey = MsGetEffID(caster->magicStartEffectSerial, EFFECT_KIND_CAST, id);
                    caster->magicSound = soundId;
                    caster->magicStartEffectSerial += 1;
                    if (summoner != 0) {
                        summoner->magicSound = soundId;
                    }
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMagicEffectStartFmt, effectKey, id, entry, btl.battleEffect, soundId);
#endif
                    op_et_eff(btl.battleEffect, 0, entry, effectKey);
                    caster->prayerEffectId = effectKey;
                }
            }
        }
        return -1;
    }
    return 0;
}

int MsMagicEffectEnd(int id) {
    BtlChr *c;
    if (id == BTL_NO_ACTOR) {
        return 0;
    }
    c = MsGetChr(id);
    if (c->actionKind == 8) {
        MsMagicEffectEnd(0x10);
        MsMagicEffectEnd(0x11);
    }
    if (c->prayerEffectId != 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_MsMagicEffectEndFmt, c->prayerEffectId);
#endif
        op_et_prayeff_send_read_through(c->prayerEffectId);
        c->prayerEffectId = 0;
        return -1;
    }
    return 0;
}

int MsSetWeaponEffectAttribute(int id, BtlChr *c) {
    int count = 0;
    int i;

#ifndef FFX_BTL_LEGACY
    if (c->condition.bytes.escaped == 0)
#endif
    {
        int attr = c->params.attackElements;
        for (i = 0; i < 4; i++) {
            int on = 0;
            int eff_type = 0;
            switch (i) {
            case 0:
                on = attr & BTL_ELEM_FIRE;
                eff_type = 0x3C;
                break;
            case 1:
                on = (attr >> 1) & 1;
                eff_type = 0x3D;
                break;
            case 2:
                on = (attr >> 2) & 1;
                eff_type = 0x3E;
                break;
            case 3:
                on = (attr >> 3) & 1;
                eff_type = 0x3F;
                break;
            }
            if (on != 0 && c->weaponEffects[i] == 0) {
                u32 eff = MsGetEffID(c->weaponEffectSerial, EFFECT_KIND_WEAPON, id);
                c->weaponEffectSerial++;
                if (op_et_eff(btl.battleEffect, 0, eff_type, eff) > 0) {
                    c->weaponEffects[i] = eff;
                    count++;
                }
            }
        }
    }
    return count;
}

int MsResetWeaponEffectAttribute(int unused, BtlChr *c) {
    int n = 0;
    int i;
    s32 *p = c->weaponEffects;
    for (i = 3; i >= 0; i--, p++) {
        if (*p != 0) {
            n++;
            op_et_eff_off_signal(*p);
            *p = 0;
        }
    }
    return n;
}

int MsGetColorStatus(int id) {
    BtlChr *c = MsGetChr((u8)id);
    int f = (c->params.statusFlags >> BTL_ST_ZOMBIE) & 1;
    if (c->condition.bytes.stone != 0) {
        f |= 2;
    }
    if ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) {
        f |= 4;
    }
    if (c->params.statusTurns[BTL_HASTE] != 0) {
        f |= 8;
    }
    if (c->params.statusTurns[BTL_SLOW] != 0) {
        f |= 0x10;
    }
    if ((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1) {
        f |= 0x20;
    }
    return f;
}

void MsEffectSendSignal(int id, int signal) {
    void *p = MsGetChrHandle(id);
    if (p != 0) {
        op_et_bindeff_send_common_signal(p, signal);
    }
}

int MsEffectSetGuard(int id) {
    if (MsBtlChrNumCheck(id) != 0) {
        int a = -1;
        int b;
        BtlChr *c = MsGetChr(id);
        b = -1;
        if ((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) {
            a = 0x77;
            b = 0x48;
        }
        if ((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) {
            a = 0x77;
            b = 0x4A;
        }
        if (a >= 0) {
            MsRegSEplay(id, a);
        }
        if (b >= 0) {
            MsSetCommonEffect8(id, 0, b);
        }
    }
    return 0;
}

int MsDeathEffectStart(int id, int kind) {
    if (id != BTL_NO_ACTOR) {
        int eff = 0;
        int type = EFFECT_KIND_DEATH;
        BtlChr *c = MsGetChr(id);
        int se;

        if (c->params.deathCause == 3) {
            kind = 1;
        }
        se = 0;
        switch (kind) {
        case 0:
        case 1:
        case 6:
            break;
        case 2:
            eff = 0x29;
            se = 0x4C;
            break;
        case 3:
            eff = 0x2A;
            se = 0x1C;
            break;
        case 4:
            eff = 0x2B;
            se = 0x1B;
            break;
        case 5:
            eff = 0x2C;
            se = 0x49;
            break;
        case 8:
            eff = 0x2C;
            break;
        case 7:
            c->stoneEffectDone = 0;
            eff = 0x39;
            se = 0x58;
            type = EFFECT_KIND_STONE;
            break;
        }
        if (se != 0) {
            MsRegSEplay(id, se);
        }
        if (eff != 0) {
            u32 eff_id = MsGetEffID(c->sharedEffectSerial, type, id);
            c->deathEffectActive = 1;
            c->sharedEffectSerial++;
            op_et_eff(btl.battleEffect, 0, eff, eff_id);
            return 1;
        }
    }
    return 0;
}

void MsDeathSEfadeAll(int frames) {
    MsRegSEfade(0, 0x1C, frames);
    MsRegSEfade(0, 0x1B, frames);
}

#ifndef FFX_PARTIAL_EE
/* MsEtEffectNumber assigns slots at startup, skipping effect ID 0xff.
 * Each list ends with a zero record. The two IDs select the regular and
 * underwater effects respectively. */
BattleStatusEffect g_StatusTable[12 + 1] PAL_DATA("btl_status") = {
    [BTL_ST_DEATH]        = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_ZOMBIE]       = { 0x2d, 0x2d, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_STONE]        = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_POISON]       = { 0x17, 0x17, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_POWER_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_MAGIC_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_ARMOR_BREAK]  = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_MENTAL_BREAK] = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_CONFUSE]      = { 0x1d, 0x1d, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 },
    [BTL_ST_BERSERK]      = { 0x1b, 0x1b, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_PROVOKE]      = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [BTL_ST_THREATEN]     = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
    [12]                  = { 0 },
};

BattleEffectTables g_BtlEffectTables PAL_DATA("btl_effects") = {
    .timed = {
        [BTL_SLEEP]     = { 0x18, 0x18, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_20 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SILENCE]   = { 0x19, 0x19, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_DARKNESS]  = { 0x1a, 0x1a, 0, BTL_STATUS_GROUP_80 | BTL_STATUS_GROUP_40 |
                                          BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SHELL]     = { 0x0d, 0x0d, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_PROTECT]   = { 0x0e, 0x0e, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_REFLECT]   = { 0x0f, 0x0f, 0, BTL_SKIP_EFFECT | BTL_TICK_TURN },
        [BTL_NUL_TIDE]  = { 0x13, 0x13, 0, 0 },
        [BTL_NUL_BLAZE] = { 0x11, 0x11, 0, 0 },
        [BTL_NUL_SHOCK] = { 0x12, 0x12, 0, 0 },
        [BTL_NUL_FROST] = { 0x10, 0x10, 0, 0 },
        [BTL_REGEN]     = { 0x0c, 0x0c, 0, BTL_UPDATE_ROUND_EFFECT | BTL_TICK_ROUND },
        [BTL_HASTE]     = { 0xff, 0xff, 0, BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_SLOW]      = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 | BTL_UPDATE_TURN_EFFECT | BTL_TICK_TURN },
        [BTL_TIMED_COUNT] = { 0 },
    },
    /* Also addressed as g_StatusTable2. */
    .permanent = {
        [BTL_ST2_SCAN]            = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_POWER]   = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_MANA]    = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_SPEED]   = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_MOVE]    = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_DISTILL_ABILITY] = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_SHIELD]          = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_BOOST]           = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_EJECT]           = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [BTL_ST2_AUTO_LIFE]       = { 0x26, 0x26, 0, 0 },
        [BTL_ST2_CURSE]           = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [BTL_ST2_DEFEND]          = { 0x15, 0x15, 0, BTL_SKIP_EFFECT },
        [BTL_ST2_GUARD]           = { 0xff, 0xff, 0, 0 },
        [BTL_ST2_SENTINEL]        = { 0x16, 0x16, 0, BTL_SKIP_EFFECT },
        [BTL_ST2_DOOM]            = { 0xff, 0xff, 0, BTL_STATUS_GROUP_80 },
        [15]                      = { 0xff, 0xff, 0, 0 },
        [16]                      = { 0 },
    },
    /* Actor IDs 8..17, indexed by MsGetSummonMagicEffect. */
    .summons = {
        /* first        repeat        dismiss       death */
        { { 0x094, 1 }, { 0x253, 1 }, { 0x135, 0 }, { 0x117, 0 } },
        { { 0x130, 1 }, { 0x254, 1 }, { 0x134, 0 }, { 0x0a1, 0 } },
        { { 0x046, 1 }, { 0x255, 1 }, { 0x09f, 0 }, { 0x0a0, 0 } },
        { { 0x0a2, 1 }, { 0x256, 1 }, { 0x0a6, 0 }, { 0x0a7, 0 } },
        { { 0x0a8, 1 }, { 0x257, 1 }, { 0x143, 0 }, { 0x144, 0 } },
        { { 0x098, 1 }, { 0x259, 1 }, { 0x136, 0 }, { 0x12e, 0 } },
        { { 0x1ae, 1 }, { 0x258, 1 }, { 0x1b3, 0 }, { 0x1b4, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
        { { 0x1ff, 1 }, { 0x25a, 1 }, { 0x234, 0 }, { 0x204, 0 } },
    },
};
#endif
