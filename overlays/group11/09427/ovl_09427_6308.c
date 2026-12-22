/* Shared 09427-cluster script ops 6308..6430 (296 B span / 288 B code, 6 funcs). */

#include "common.h"
#include "ovl_resident.h"

typedef struct {
    s16 op;
    s16 a;
} Cmd1;

typedef struct {
    u16 op;
    u16 a;
} Cmd1U;

typedef struct {
    s16 op;
    s16 a;
    int b;
} Cmd2_09427_6308;

typedef struct {
    s16 op;
    s16 a;
    int b;
    int c;
} Cmd3_09427_6308;

typedef struct {
    s16 op;
    s16 a;
    int b;
    s16 c;
    s16 d;
} Cmd3H;

extern void effect_target_set_draw_en_effect(int, int);
extern void effect_se_play(int, int, int, int);
extern void effect_sound_stream_cue(int, int, int);
extern void effect_sound_cue_poll(void);
extern void effect_target_set_shadow(int, int);

void *ovl_09427_6308(void *ctx, Cmd2_09427_6308 *cmd)
{
    effect_target_set_draw_en_effect(cmd->a, cmd->b);
    return cmd + 1;
}

void *ovl_09427_6338(void *ctx, Cmd3H *cmd)
{
    effect_se_play(cmd->b, cmd->a, cmd->c, cmd->d);
    return cmd + 1;
}

void *ovl_09427_6370(void *ctx, Cmd3_09427_6308 *cmd)
{
    effect_sound_stream_cue(cmd->b, cmd->a, cmd->c);
    return cmd + 1;
}

void *ovl_09427_63a8(void *ctx, Cmd1 *cmd)
{
    effect_sound_cue_poll();
    return cmd + 1;
}

void *ovl_09427_63d0(void *ctx, Cmd1U *cmd)
{
    Sg_Blur(cmd->a);
    return cmd + 1;
}

void *ovl_09427_6400(void *ctx, Cmd2_09427_6308 *cmd)
{
    effect_target_set_shadow(cmd->a, cmd->b);
    return cmd + 1;
}
