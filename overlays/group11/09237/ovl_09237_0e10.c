/* Battle-effect overlay 09237: 0x01B00E10..0x01B010EC */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

#define MIPS_MFC1_NV(v, f) __asm__("mfc1 %0, %1" : "=r"(v) : "f"(f))

extern int g_cloud_life_frames;
extern int g_cloud_path_frames;
extern int g_cloud_decel_start_frame;
extern float g_cloud_small_half_wave_frames;
extern float g_cloud_big_wave_start_frame;
extern float g_cloud_brake_accel[4];
extern float g_cloud_side_accel_range;
extern float g_cloud_side_accel_min;
extern float g_caster_mtx[16];
extern float eff_sin_t[];

void bad_breath_cloud_puff_wave_tick(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float tmp[4];
    float x;
    float y;
    float d;
    float e;
    float a;
    register float g __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float dy;
    int i;
    int n;

    a = (float)t->frame[t->sp].arg1;
    e = g_cloud_side_accel_range * a / 255.0f;
    g = g_cloud_side_accel_min;
    i = t->frame[t->sp].count;
    g = g + e;
    OVL_SCALE_XYZ_A3(tmp, g_caster_mtx, g);

    if (i == 0) {
        o->acc[0] = tmp[0];
        o->acc[1] = tmp[1];
        o->acc[2] = tmp[2];
        o->acc[3] = 0;
    }
    if (i == g_cloud_decel_start_frame) {
        o->acc[0] = g_cloud_brake_accel[0] + tmp[0];
        o->acc[1] = g_cloud_brake_accel[1] + tmp[1];
        o->acc[2] = g_cloud_brake_accel[2] + tmp[2];
        o->acc[3] = 0;
    }
    if (i == g_cloud_life_frames - 10) {
        o->rgba_vel[3] = -0.09f;
    }
    if (i < g_cloud_decel_start_frame) {
        x = (float)i;
    } else {
        x = (float)(i - g_cloud_decel_start_frame) * 0.5f + (float)g_cloud_decel_start_frame;
    }
    d = g_cloud_small_half_wave_frames;
    if (x < d) {
        n = (int)(x * 32768.0f / d);
        y = -eff_sin_t[(n & 0xFFFF) >> 4] * 3.0f;
    } else if (x < g_cloud_big_wave_start_frame) {
        n = (int)((x - d) * 32768.0f / d);
        y = eff_sin_t[(n & 0xFFFF) >> 4] * 3.0f;
    } else {
        n = (int)((x - g_cloud_big_wave_start_frame) * 32768.0f / ((float)g_cloud_path_frames - g_cloud_big_wave_start_frame));
        y = -eff_sin_t[(n & 0xFFFF) >> 4] * 15.0f;
    }
    g = *(float *)&t->frame[t->sp].arg2;
    *(float *)&t->frame[t->sp].arg2 = y;
    x = g;
    VU0_COPY_VEC_VF31(p, o->pos);
    dy = y - x;
    p[1] += dy;
    o->pos[0] = p[0];
    o->pos[2] = p[2];
    o->pos[1] = p[1];
    o->pos[3] = 0;
    i++;
    {
        int lim = g_cloud_life_frames;
        if (i >= lim) {
            t->flags |= 4;
        } else {
            t->frame[t->sp].count = i;
        }
    }
}
