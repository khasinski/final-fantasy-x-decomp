#include "p8_motion.h"
#include "effect_script.h"
#include "vu0.h"

typedef struct {
    char pad00[0xC4];
    float fC4;
    char padC8[0x8];
    float vD0[4];
    char padE0[4];
    float fE4;
    float fE8;
} Sub17A0;

typedef struct {
    char pad00[0x720];
    Sub17A0 sub;
    char pad80C[0x754];
    float vF60[4];
    char padF70[0x20];
    float vF90[4];
    char padFA0[0x30];
    float vFD0[4];
    char padFE0[0x44C0];
    float f54A0;
    s32 i54A4;
    char pad54A8[8];
    s32 i54B0;
} Work17A0;

extern Work17A0 *g_scene_work;
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_leap_off_motion_cmds[];
extern u8 g_particle_mgr[];
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_target_set_damage_motion(s32, s32);

void energy_rain_vault_step(EffectScript *a0)
{
    Work17A0 *s1 = g_scene_work;
    float *s2;

    if (s1->i54B0 > 0) {
        s1->i54B0--;
    }
    s2 = s1->vF60;
    VU0_ADD_XYZ_INPLACE(s2, s1->vFD0);

    if (s1->i54B0 == 8) {
        effect_motion_seq_init(-1, &g_caster_motion_seq, g_leap_off_motion_cmds);
    }
    if (s1->i54B0 == 1) {
        Sub17A0 *s0 = &s1->sub;
        particle_mgr_start(g_particle_mgr, s0, 6, 0, 0, 0, 0.25f);
        MMI_COPY_VEC_A3(s0->vD0, s1->vF90);
        s0->fC4 = s1->f54A0;
        s0->fE4 = -4.0f;
        s0->fE8 = -6.0f;
        effect_target_set_damage_motion(s1->i54A4, 13);
    }
    if (s1->i54B0 <= 0) {
        MMI_COPY_VEC_A3(s2, s1->vF90);
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}
