/* Overlay 09559: rank 88 ramp/curve update helpers (0x01B04288..0x01B045B0). */
#include "scene_camera.h"

#include "ovl_resident.h"
extern char g_kacam_file_name[];
extern char g_msg_illegal_proj_camera_sts[];

void effect_debug_error_screen(int, const char *, int);
float curve_blend_5pt(float, float, float, float, float, float);
float float_table_sample_smooth(float, float *, int, int);

void effect_camera_depth_step_table(CameraDepth *depth, float *out);
void effect_camera_depth_step_table_eased(CameraDepth *depth, float *out);

void effect_camera_depth_step_checked(CameraDepth *depth, float *out) {
    switch (depth->mode) {
        case 0:
            break;
        case 1:
            *out = depth->phase;
            depth->phase += depth->step;
            break;
        case 2:
            effect_camera_depth_step_table(depth, out);
            break;
        case 3:
            effect_camera_depth_step_table_eased(depth, out);
            break;
        default:
            printf(g_msg_illegal_proj_camera_sts, depth->mode);
            effect_debug_error_screen(14, g_kacam_file_name, 0x723);
            break;
    }
}

void effect_camera_depth_step_table(CameraDepth *depth, float *out) {
    float *p = depth->values;
    if (--depth->remaining != 0) {
        depth->phase += depth->step;
        *out = float_table_sample_smooth(depth->phase, p, depth->count, 1);
    } else {
        depth->mode = 0;
        p += depth->count - 1;
        *out = *p;
    }
}

void effect_camera_depth_step_table_eased(CameraDepth *depth, float *out) {
    float *p = depth->values;
    if (--depth->remaining != 0) {
        float *q;
        float t;
        depth->phase += depth->step;
        q = depth->curve;
        t = curve_blend_5pt(q[0], q[1], q[2], q[3], q[4], depth->phase);
        if (t >= (float)depth->count) {
            t = (float)depth->count - 1e-6;
        }
        *out = float_table_sample_smooth(t, p, depth->count, 1);
    } else {
        depth->mode = 0;
        p += depth->count - 1;
        *out = *p;
    }
}

void effect_camera_shake_apply(SceneCamera *camera) {
    CameraShake *r = &camera->shake;
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < r->eyeSamples; j++) {
            camera->eye[i] += op_random(r->eyeAmplitude);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < r->refSamples; j++) {
            camera->ref[i] += op_random(r->refAmplitude);
        }
    }
}
