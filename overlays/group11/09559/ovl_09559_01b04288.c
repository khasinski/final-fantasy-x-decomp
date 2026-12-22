/* Overlay 09559: rank 88 ramp/curve update helpers (0x01B04288..0x01B045B0). */
#include "scene_camera.h"

#include "ovl_resident.h"
extern char D_01B0B4D0[];
extern char D_01B0B6F0[];

void effect_debug_error_screen(int, const char *, int);
float curve_blend_5pt(float, float, float, float, float, float);
float float_table_sample_smooth(float, float *, int, int);

void effect_camera_depth_step_table(CameraDepth *a0, float *a1);
void effect_camera_depth_step_table_eased(CameraDepth *a0, float *a1);

void effect_camera_depth_step_checked(CameraDepth *a0, float *a1) {
    switch (a0->mode) {
        case 0:
            break;
        case 1:
            *a1 = a0->phase;
            a0->phase += a0->step;
            break;
        case 2:
            effect_camera_depth_step_table(a0, a1);
            break;
        case 3:
            effect_camera_depth_step_table_eased(a0, a1);
            break;
        default:
            func_002EF240(D_01B0B6F0, a0->mode);
            effect_debug_error_screen(14, D_01B0B4D0, 0x723);
            break;
    }
}

void effect_camera_depth_step_table(CameraDepth *a0, float *a1) {
    float *p = a0->values;
    if (--a0->remaining != 0) {
        a0->phase += a0->step;
        *a1 = float_table_sample_smooth(a0->phase, p, a0->count, 1);
    } else {
        a0->mode = 0;
        p += a0->count - 1;
        *a1 = *p;
    }
}

void effect_camera_depth_step_table_eased(CameraDepth *a0, float *a1) {
    float *p = a0->values;
    if (--a0->remaining != 0) {
        float *q;
        float t;
        a0->phase += a0->step;
        q = a0->curve;
        t = curve_blend_5pt(q[0], q[1], q[2], q[3], q[4], a0->phase);
        if (t >= (float)a0->count) {
            t = (float)a0->count - 1e-6;
        }
        *a1 = float_table_sample_smooth(t, p, a0->count, 1);
    } else {
        a0->mode = 0;
        p += a0->count - 1;
        *a1 = *p;
    }
}

void effect_camera_shake_apply(SceneCamera *a0) {
    CameraShake *r = &a0->shake;
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < r->eyeSamples; j++) {
            a0->eye[i] += op_random(r->eyeAmplitude);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < r->refSamples; j++) {
            a0->ref[i] += op_random(r->refAmplitude);
        }
    }
}
