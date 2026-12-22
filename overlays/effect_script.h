#ifndef FFX_EFFECT_SCRIPT_H
#define FFX_EFFECT_SCRIPT_H

#include "common.h"

/* Scripts that run the scenes of 80 battle effects (docs/EFFECT_SCRIPT.md).
 * They are not the ATEL scripts of BattleEffectScript.
 * Each opcode starts with a four-byte header. Further words depend on the opcode. */
typedef union EffectScriptWord EffectScriptWord;
typedef struct EffectScript EffectScript;
typedef void (*EffectScriptCallback)(EffectScript *);
typedef EffectScriptWord *(*EffectScriptOpcode)(EffectScript *, EffectScriptWord *);

enum {
    EFFECT_SCRIPT_STOPPED = 0,
    EFFECT_SCRIPT_RUNNING = 1,
    EFFECT_SCRIPT_WAIT_FRAMES = 2,
    EFFECT_SCRIPT_WAIT_CALLBACK = 3
};

union EffectScriptWord {
    struct {
        u16 opcode;
        u16 arg;
    } cmd;
    u16 half[2];
    s16 signedHalf[2];
    u32 value;
    s32 fixed;
    s32 number;
    float *values;
    EffectScriptWord *address;
    void (*callback)(void);
    int (*predicate)(void);
    EffectScriptCallback vmCallback;
    struct P8PObj *particle;
};

struct EffectScript {
    EffectScriptWord *pc;
    EffectScriptWord *loop_pc[4];
    EffectScriptWord *call_pc[4];
    EffectScriptCallback onWait;  /* 0x24, state 3 only */
    EffectScriptCallback onTick;  /* 0x28, after either wait, even on the resume tick */
    EffectScriptWord reg[8];
    u16 loop_cnt[4];
    u16 wait;
    u8 state;
    u8 loop_sp;
    u8 call_sp;
};

#endif
