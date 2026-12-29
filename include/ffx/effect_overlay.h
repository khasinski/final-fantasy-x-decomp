#ifndef FFX_EFFECT_OVERLAY_H
#define FFX_EFFECT_OVERLAY_H

#include "common.h"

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
    sizeof(BattleEffectOverlay) == 0x40 ? 1 : -1];
#endif

#endif
