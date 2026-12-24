/* 09524 camera/effect setup (268 B). */

#include "ovl_vec.h"
#include "light_mgr.h"

extern LightMgr g_light_mgr;

void baaj_spark_multi_light_cb(void)
{
    Vec4 pitch_yaw;
    Vec4 color;
    float zero = 0.0f;
    LightMgr *l = &g_light_mgr;
    float *vp;
    float two;

    {
        float f = -2.3911011f;
        LightMgr *lights = l;
        pitch_yaw.x = zero;
        pitch_yaw.y = f;
        effect_light_mgr_set_dir(lights, 1, &pitch_yaw.x, 1);
    }

    pitch_yaw.x = zero;
    pitch_yaw.y = 1.7453293f;
    effect_light_mgr_set_dir(l, 2, &pitch_yaw.x, 1);

    two = 2.0f;
    {
        LightFade *s = &l->color[1];
        vp = &color.x;
        {
            LightMgr *lights = l;
            l->color[1].cur[0] = two;
            {
                float *color_ptr = vp;
                s->cur[1] = two;
                {
                    int light_idx = 1;
                    s->cur[2] = two;
                    {
                        int frames = 5;
                        l->color[2].cur[0] = two;
                        s = &l->color[2];
                        s->cur[1] = two;
                        s->cur[2] = two;
                        l->color[3].cur[0] = zero;
                        s = &l->color[3];
                        s->cur[1] = zero;
                        s->cur[2] = zero;
                        color.x = zero;
                        color.y = zero;
                        color.z = zero;
                        effect_light_mgr_set_color(lights, light_idx, color_ptr, frames);
                    }
                }
            }
        }
        effect_light_mgr_set_color(l, 2, vp, 5);
        effect_light_mgr_set_color(l, 3, vp, 5);
    }
}
