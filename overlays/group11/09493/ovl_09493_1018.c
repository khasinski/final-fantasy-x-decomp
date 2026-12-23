#include "vu0.h"
#include "p8_types.h"
#include "common.h"
#include "externs.h"


typedef struct {
    u8 pad00[0x980];
    P8PObj sub;
    u8 padAB0[0x260];
    u8 fD10[0x30];
    u_long128 vD40;
    u8 padD50[0x200];
    float fF50[4];
    u_long128 vF60;
    u_long128 vF70;
    u8 padF80[0x46D0];
    u8 f5650[0xC0];
    float f5710;
} Ovl09493Work_1018;

extern u8 g_launch_sound_cmds[];
extern Ovl09493Work_1018 *g_scene_work;

extern void effect_target_set_org_mtx(int, void *);
extern int particle_mgr_start(void *, void *, int, int, float, int, int);

void energy_rain_uw_launch_start(void)
{
    Ovl09493Work_1018 *s0 = g_scene_work;
    P8PObj *s1 = &s0->sub;
    u_long128 *src;

    particle_mgr_start(g_particle_mgr, s1, 8, 0, 0.15f, 0, 0);
    src = &s0->vF70;
    {
        u_long128 *dst = &s1->trans.q;
        MMI_COPY_VEC_A3(dst, src);
    }
    {
        float y = s1->trans.v.y - 2.0f;
        s1->rot.v.y = s0->f5710;
        s1->trans.v.y = y;
    }
    effect_sound_seq_init(s0->f5650, g_effect_oef2_data, g_launch_sound_cmds);
    s1->attachment = s0->f5650;
    s0->fF50[0] = 0.0f;
    s0->fF50[2] = 0.0f;
    s0->fF50[3] = 0.0f;
    s0->fF50[1] = s0->f5710;
    effect_target_make_scale_rot_mtx(-1, s0->fD10, s0->fF50);
    {
        u_long128 *dst = &s0->vD40;
        MMI_COPY_VEC_A3(dst, src);
    }
    {
        u_long128 *dst = &s0->vF60;
        MMI_COPY_VEC_A3(dst, src);
    }
    effect_target_set_org_mtx(-1, s0->fD10);
}
