/* Shared 09427-cluster script ops 6198..6260 (200 B span / 196 B code, 3 funcs). */

#include "common.h"

typedef struct {
    u16 op;
    u16 id;
    int a;
    int b;
    int c;
    int d;
} Cmd5;

typedef struct {
    u16 op;
    u16 id;
    int a;
    int b;
    int c;
} Cmd4;

extern void *effect_camera_get_slot(int);
extern void effect_camera_track_set_orbit(void *, int, int, int, int);
extern void effect_camera_roll_set_table(void *, int, int, int);
extern void effect_camera_depth_set_table(void *, int, int, int);

void *effect_script_op_camera_track_orbit(void *ctx, Cmd5 *cmd)
{
    effect_camera_track_set_orbit(effect_camera_get_slot(cmd->id), cmd->a, cmd->b, cmd->c, cmd->d);
    return cmd + 1;
}

void *effect_script_op_camera_roll_table(void *ctx, Cmd4 *cmd)
{
    effect_camera_roll_set_table(effect_camera_get_slot(cmd->id), cmd->a, cmd->b, cmd->c);
    return cmd + 1;
}

void *effect_script_op_camera_depth_table(void *ctx, Cmd4 *cmd)
{
    effect_camera_depth_set_table(effect_camera_get_slot(cmd->id), cmd->a, cmd->b, cmd->c);
    return cmd + 1;
}
