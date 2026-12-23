#include "common.h"

typedef struct {
    u8 pad00[0xF70];
    float fF70[4];
    u8 padF80[0x2400];
    float f3380;
    int w3384;
    int w3388;
} Ovl09476Work_0d08;

extern int D_01B0063C;
extern int D_01B0885C;
extern Ovl09476Work_0d08 *D_01B08868;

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

    if (D_01B0063C == 1) {
        s2 = 0;
    } else {
        s2 = 1;
    }
    s1 = D_01B08868;

    effect_target_get_pos(-1, sp00, 0);
    effect_target_get_pos(0, sp10, 0);
    vec3_dir_to_pitch_yaw(sp20, sp00, sp10);
    effect_target_get_pos(-1, s1->fF70, 0);
    s1->f3380 = effect_target_get_yaw(-1);
    s1->w3384 = s2;
    s1->w3388 = 0;
    D_01B0885C = 1;
}
