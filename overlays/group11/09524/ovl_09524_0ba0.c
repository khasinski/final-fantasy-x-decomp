/* 09524 camera/effect setup (268 B). */

#include "ovl_vec.h"
#include "light_mgr.h"

extern LightMgr g_light_mgr;

void baaj_spark_multi_light_cb(void)
{
    Vec4 v0;
    Vec4 v1;
    float zero = 0.0f;
    LightMgr *l = &g_light_mgr;
    float *vp;
    float two;

    {
        float f = -2.3911011f;
        LightMgr *a0_ = l;
        v0.x = zero;
        v0.y = f;
        effect_light_mgr_set_dir(a0_, 1, &v0.x, 1);
    }

    v0.x = zero;
    v0.y = 1.7453293f;
    effect_light_mgr_set_dir(l, 2, &v0.x, 1);

    two = 2.0f;
    {
        LightFade *s = &l->color[1];
        vp = &v1.x;
        {
            LightMgr *a0_ = l;
            l->color[1].cur[0] = two;
            {
                float *a2_ = vp;
                s->cur[1] = two;
                {
                    int a1_ = 1;
                    s->cur[2] = two;
                    {
                        int a3_ = 5;
                        l->color[2].cur[0] = two;
                        s = &l->color[2];
                        s->cur[1] = two;
                        s->cur[2] = two;
                        l->color[3].cur[0] = zero;
                        s = &l->color[3];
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
