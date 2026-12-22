/* Shared 09427-cluster script op 5e58 (52 B, 1 func). */

#include "common.h"

typedef struct {
    s16 op;
    s16 a;
    int b;
    int c;
} Cmd3_09427_5e58;

extern void effect_motion_seq_init_sys(int, int, int);

void *effect_script_op_motion_start_model(void *ctx, Cmd3_09427_5e58 *cmd)
{
    effect_motion_seq_init_sys(cmd->a, cmd->b, cmd->c);
    return cmd + 1;
}
