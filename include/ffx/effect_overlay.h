#ifndef FFX_EFFECT_OVERLAY_H
#define FFX_EFFECT_OVERLAY_H

#include "common.h"

/* Group 0x11 files share a single load address in EE main memory. */
enum {
    BATTLE_EFFECT_OVERLAY_ADDR = 0x01B00000,
    BATTLE_EFFECT_GROUP = 0x11,
    BATTLE_EFFECT_ID_LIMIT = 0x400
};

/* BtlChr.effectState. Event overlays use the subset for reading, running
 * and releasing the same buffer, skipping the battle motion steps. */
enum BattleEffectStateId {
    EFFECT_STATE_IDLE = 0,
    EFFECT_STATE_READING = 1,
    EFFECT_STATE_WAIT_MOTION = 2,
    EFFECT_STATE_WAIT_READY = 3,
    EFFECT_STATE_RUNNING = 4,
    EFFECT_STATE_READY = 5,
    EFFECT_STATE_RELEASE = 6,
    EFFECT_STATE_MOTION_RETURN = 7,
    EFFECT_STATE_WEAPON_MOTION = 8,
    EFFECT_STATE_WEAPON_FADE = 9,
    EFFECT_STATE_WEAPON_READ = 10,
    EFFECT_STATE_START = 11,
    EFFECT_STATE_WAIT_LIMIT = 12,
    EFFECT_STATE_LIMIT_FADE = 13,
    EFFECT_STATE_RETRY_READ = 14,
    EFFECT_STATE_ATTACK_WAIT = 15
};

/* BattleEffectKey.kind identifies the owner of the completion callback. */
enum BattleEffectKind {
    EFFECT_KIND_CHARACTER = 1,
    EFFECT_KIND_MAGIC = 2,
    EFFECT_KIND_STATUS = 3,
    EFFECT_KIND_DEATH = 4,
    EFFECT_KIND_CAST = 5,
    EFFECT_KIND_NORMAL = 7,
    EFFECT_KIND_HIT = 8,
    EFFECT_KIND_REFLECT = 9,
    EFFECT_KIND_ENCOUNTER = 10,
    EFFECT_KIND_CRITICAL = 12,
    EFFECT_KIND_WEAPON = 13,
    EFFECT_KIND_NEXT = 14,
    EFFECT_KIND_STONE = 15,
    EFFECT_KIND_EVENT = 0x80
};

/* ATEL event script of the effect, not the EffectScript VM of overlays/shared/script/effect_script.h.
 * 532 group 11 overlays contain three sections with the script at +0x10.
 * Overlay 09252 has a non-null pointer but a different payload layout. */
typedef struct BattleEffectScript {
    u32 sectionCount;
    s32 scriptOffset;
    s32 requestTableOffset;
} BattleEffectScript;

/* Slots at +8, +0x14 and +0x18 include integer-returning and bare return stubs.
 * The resident code does not establish a common call signature. */
typedef union BattleEffectEntry {
    int (*withResult)(void);
    void (*withoutResult)(void);
    void (*withEffectId)(int effectId); /* +0x20, called by MsEffectForceFree */
    struct RcefMainCtx *debugContext;   /* +0x3c, published by rcefMainInit for PC debugging */
} BattleEffectEntry;

/* Names describe the call sites in Sg_Main. Either phase can advance a scene. */
enum BattleEffectPhase {
    EFFECT_BEFORE_CAMERA = 0,
    EFFECT_DRAW_PASS = 1
};

/* Common 0x40-byte EE prefix. Some overlays replace both phase callbacks
 * after loading. Only Opus images continue with OpusPoolCallbacks. */
typedef struct BattleEffectOverlay {
    int (*start)(int effectId);
    int (*release)(int); /* no caller uses the result; opus_ovl_shutdown leaves it unset */
    BattleEffectEntry callback08;
    void (*beforeCamera)(int);
    void (*drawPass)(int);
    BattleEffectEntry callbacks14[2];
    BattleEffectScript *script;
    BattleEffectEntry callbacks20[8]; /* optional vectors at 0x20 through 0x3c */
} BattleEffectOverlay;

#if defined(_R5900) || defined(__R5900__)
typedef char BattleEffectOverlayLayout[
    offsetof(BattleEffectOverlay, beforeCamera) == 0x0C &&
    offsetof(BattleEffectOverlay, drawPass) == 0x10 &&
    offsetof(BattleEffectOverlay, script) == 0x1C &&
    offsetof(BattleEffectOverlay, callbacks20) == 0x20 &&
    offsetof(BattleEffectOverlay, callbacks20[7].debugContext) == 0x3C &&
    sizeof(BattleEffectOverlay) == 0x40 ? 1 : -1];
#endif

#endif
