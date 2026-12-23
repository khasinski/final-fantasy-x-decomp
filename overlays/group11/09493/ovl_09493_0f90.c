#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xF70];
    float fF70[4];
    u8 padF80[0x4790];
    float f5710;
    u8 pad5714[0x14];
    int w5728;
    int w572C;
    int w5730;
} Ovl09493Work_0f90;

extern int D_01B08D58;
extern int D_01B08E1C;
extern Ovl09493Work_0f90 *D_01B08E28;

extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);

void energy_rain_uw_init_state(void)
{
    Ovl09493Work_0f90 *s0 = D_01B08E28;

    effect_target_get_pos(-1, s0->fF70, 0);
    s0->f5710 = effect_target_get_yaw(-1);
    s0->w572C = MsGetDamageLimit(D_01B08D58, effect_target_get_chr_id(0));
    s0->w5728 = -1;
    s0->w5730 = 0;
    D_01B08E1C = 1;
}
