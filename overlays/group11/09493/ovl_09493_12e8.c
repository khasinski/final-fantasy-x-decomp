#include "p8_types.h"
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x4C0];
    P8PObj sub;
    u8 pad5F0[0xBA0];
    u8 f1190[0x4500];
    u8 f5690[0x80];
    float f5710;
} Ovl09493Work_12e8;

extern u8 D_01B00760[];
extern void energy_rain_track_sword_tip(P8PObj *);
extern Ovl09493Work_12e8 *D_01B08E28;

extern void particle_mgr_start(void *, void *, int, int, float, int, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void energy_rain_charge_orb_start(void)
{
    Ovl09493Work_12e8 *s1 = D_01B08E28;
    P8PObj *s0 = &s1->sub;

    particle_mgr_start(D_01B08D60, s0, 4, 0, 0.09f, 0, 0);
    s0->rot.v.y = s1->f5710;
    s0->on_tick = energy_rain_track_sword_tip;
    effect_sound_seq_init(s1->f5690, D_01B0F3A0, D_01B00760);
    s0->attachment = s1->f5690;
    effect_screen_fade_gray_start(s1->f1190, 0x32, 0, 1.0f, 0.5f);
}
