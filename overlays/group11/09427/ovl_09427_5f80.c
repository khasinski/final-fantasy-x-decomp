/* Shared 09427-cluster script ops 5f80..600c (140 B span / 136 B code, 3 funcs). */

#include "common.h"

#include "../../types/Cmd2_09427.h"

extern void effect_target_set_hide_effect(int, int);
extern void fn_op_1cc8(int);
extern void effect_set_opponents_visible(int);

void *effect_script_op_target_hide_model(void *ctx, Cmd2_09427 *cmd)
{
    effect_target_set_hide_effect(cmd->a, cmd->b);
    return cmd + 1;
}

void *effect_script_op_targets_visible(void *ctx, Cmd2_09427 *cmd)
{
    fn_op_1cc8(cmd->b);
    return cmd + 1;
}

void *effect_script_op_opponents_visible(void *ctx, Cmd2_09427 *cmd)
{
    effect_set_opponents_visible(cmd->b);
    return cmd + 1;
}
