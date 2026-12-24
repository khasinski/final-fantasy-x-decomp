#include "common.h"

typedef struct {
    u8 pad00[0xF70];
    float fF70[4];
    u8 padF80[0x2400];
    float f3380;
    int w3384;
    int w3388;
} Ovl09476Work_0d08;

extern int g_target_count;
extern int g_caster_motion_seq_done;
extern Ovl09476Work_0d08 *g_scene;

extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

void wakizashi_init_state(void)
{
    float sp00[4];
    float sp10[4];
    float sp20[4];
    int s2;
    Ovl09476Work_0d08 *s1;

    if (g_target_count == 1) {
        s2 = 0;
    } else {
        s2 = 1;
    }
    s1 = g_scene;

    effect_target_get_pos(-1, sp00, 0);
    effect_target_get_pos(0, sp10, 0);
    vec3_dir_to_pitch_yaw(sp20, sp00, sp10);
    effect_target_get_pos(-1, s1->fF70, 0);
    s1->f3380 = effect_target_get_yaw(-1);
    s1->w3384 = s2;
    s1->w3388 = 0;
    g_caster_motion_seq_done = 1;
}
