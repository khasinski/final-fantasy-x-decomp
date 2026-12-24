/* 09524 camera/effect setup (268 B). */

#include "common.h"

#include "ovl_vec.h"
typedef struct {
    float cur[4];
    float start[4];
    float end[4];
    int timer;
    int duration;
    u8 pad38[0x8];
} LightSlot9524_09524_0ba0;

typedef struct {
    LightSlot9524_09524_0ba0 dir[3];
    LightSlot9524_09524_0ba0 col[4];
} Light9524_09524_0ba0;

extern Light9524_09524_0ba0 g_light_mgr;
extern void effect_light_mgr_set_dir(Light9524_09524_0ba0 *, int, float *, int);
extern void effect_light_mgr_set_color(Light9524_09524_0ba0 *, int, float *, int);

void baaj_spark_multi_light_cb(void)
{
    Vec4 v0;
    Vec4 v1;
    float zero = 0.0f;
    Light9524_09524_0ba0 *l = &g_light_mgr;
    float *vp;
    float two;

    {
        float f = -2.3911011f;
        Light9524_09524_0ba0 *a0_ = l;
        v0.x = zero;
        v0.y = f;
        effect_light_mgr_set_dir(a0_, 1, &v0.x, 1);
    }

    v0.x = zero;
    v0.y = 1.7453293f;
    effect_light_mgr_set_dir(l, 2, &v0.x, 1);

    two = 2.0f;
    {
        LightSlot9524_09524_0ba0 *s = &l->col[1];
        vp = &v1.x;
        {
            Light9524_09524_0ba0 *a0_ = l;
            l->col[1].cur[0] = two;
            {
                float *a2_ = vp;
                s->cur[1] = two;
                {
                    int a1_ = 1;
                    s->cur[2] = two;
                    {
                        int a3_ = 5;
                        l->col[2].cur[0] = two;
                        s = &l->col[2];
                        s->cur[1] = two;
                        s->cur[2] = two;
                        l->col[3].cur[0] = zero;
                        s = &l->col[3];
                        s->cur[1] = zero;
                        s->cur[2] = zero;
                        v1.x = zero;
                        v1.y = zero;
                        v1.z = zero;
                        effect_light_mgr_set_color(a0_, a1_, a2_, a3_);
                    }
                }
            }
        }
        effect_light_mgr_set_color(l, 2, vp, 5);
        effect_light_mgr_set_color(l, 3, vp, 5);
    }
}
