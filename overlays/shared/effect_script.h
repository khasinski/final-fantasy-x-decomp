#ifndef FFX_EFFECT_SCRIPT_H
#define FFX_EFFECT_SCRIPT_H

#include "common.h"

/* Scripts that run the scenes of 80 battle effects (docs/EFFECT_SCRIPT.md).
 * They are not the ATEL scripts of BattleEffectScript.
 * Each opcode starts with a four-byte header. Further words depend on the opcode. */
typedef union EffectScriptWord EffectScriptWord;
typedef struct EffectScript EffectScript;
typedef void (*EffectScriptCallback)(EffectScript *);
/* Takes the instruction as one of the records of effect_script_commands.h and returns the next instruction */
typedef void *(*EffectScriptOpcode)(EffectScript *, void *);

#define EFFECT_SCRIPT_FOREVER 0xFFFF /* wait or loop count that never runs down */

enum {
    EFFECT_SCRIPT_STOPPED = 0,
    EFFECT_SCRIPT_RUNNING = 1,
    EFFECT_SCRIPT_WAIT_FRAMES = 2,
    EFFECT_SCRIPT_WAIT_CALLBACK = 3
};

/* One word of a script, or a register */
union EffectScriptWord {
    u16 opcode;
    s32 number;
    void *address;
};

struct EffectScript {
    EffectScriptWord *pc;
    void *loop_pc[4];
    void *call_pc[4];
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
