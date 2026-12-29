#ifndef FFX_EFFECT_SCRIPT_COMMANDS_H
#define FFX_EFFECT_SCRIPT_COMMANDS_H

#include "effect_script.h"
#include "shared/camera/effect_camera.h"
#include "shared/battle/effect_types.h"

/* The operands of the 53 instructions (docs/EFFECT_SCRIPT.md). A handler returns the address after its own record.
 * The operand types and many of the names come from Sham Hatwitch's effect_script_records.h (MIT).
 * Fixed-point operands are multiples of 1/4096. */
#define EFFECT_SCRIPT_FIXED(value) ((float)(value) * (1.0f / 4096.0f))

typedef struct {
    u16 opcode;
    u16 value;
} EffectScriptShort;

typedef struct {
    u16 opcode;
    s16 target;
} EffectScriptTarget;

typedef struct {
    u16 opcode;
    s16 target;
    s32 value;
} EffectScriptTargetValue;

typedef struct {
    u16 opcode;
    u16 index;
    s32 value;
} EffectScriptIndexValue;

typedef struct {
    u16 opcode;
    u16 unused;
    void *address;
} EffectScriptJump;

typedef struct {
    u16 opcode;
    u16 unused;
    int (*condition)(void);
    void *address;
} EffectScriptBranch;

typedef struct {
    u16 opcode;
    u16 unused;
    union {
        void (*call)(void);
        EffectScriptCallback script; /* WAIT_NATIVE and ON_TICK */
    } function;
} EffectScriptNative;

typedef struct {
    u16 opcode;
    s16 target;
    void *sequence;
    void *commands;
} EffectScriptMotion;

typedef struct {
    u16 opcode;
    u16 unused;
    void *resource; /* OEF2 */
    u16 first;
    u16 last;
} EffectScriptTextures;

typedef struct {
    u16 opcode;
    u16 unused;
    void *manager;
    P8PObj *particle;
} EffectScriptParticleFree;

typedef struct {
    u16 opcode;
    u16 paused;
    P8PObj *particle;
} EffectScriptParticlePause;

typedef struct {
    u16 opcode;
    u16 camera;
    float *value;
} EffectScriptCameraValue;

typedef struct {
    u16 opcode;
    u16 camera;
    s32 vector; /* 0 moves the position, anything else the target */
    float *keys;
    s32 count;
    s32 framesPerKey;
} EffectScriptCameraTrack;

typedef struct {
    u16 opcode;
    u16 camera;
    s32 vector;
    float *keys;
    float *curve; /* five weights */
    s32 count;
    s32 framesPerKey;
} EffectScriptCameraTrackEased;

typedef struct {
    u16 opcode;
    u16 camera;
    float *keys;
    s32 count;
    s32 framesPerKey;
} EffectScriptCameraRamp;

typedef struct {
    u16 opcode;
    u16 camera;
    s32 positionAmplitude;
    s32 targetAmplitude;
    u16 positionSamples;
    u16 targetSamples;
} EffectScriptCameraShake;

typedef struct {
    u16 opcode;
    s16 target;
    s32 red, green, blue;
    s32 frames;
} EffectScriptShade;

typedef struct {
    u16 opcode;
    s16 target;
    s32 alpha;
    s32 frames;
} EffectScriptAlpha;

typedef struct {
    u16 opcode;
    s16 sound;
    void *resource; /* OEF2 */
    s16 pan;
    s16 volumeScale; /* 256 is full volume */
} EffectScriptSound;

typedef struct {
    u16 opcode;
    s16 sound;
    void *resource; /* OEF2 */
    s32 stream;
} EffectScriptSoundStream;

typedef struct {
    u16 opcode;
    s16 entry; /* of table 9 */
    void *resource; /* OEF2 */
    s32 vibration;
} EffectScriptVibration;

#endif
