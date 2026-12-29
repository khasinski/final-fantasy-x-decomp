#include "effect_script_commands.h"

void effect_motion_seq_init_sys(int target, void *sequence, void *commands);

void *effect_script_op_motion_start_model(EffectScript *vm, EffectScriptMotion *cmd)
{
    effect_motion_seq_init_sys(cmd->target, cmd->sequence, cmd->commands);
    return cmd + 1;
}
