/* Overlay 09559: rank 88 ramp/curve update helpers (0x01B04288..0x01B045B0). */
#include "shared/camera/scene_camera.h"

#include "shared/battle/resident_api.h"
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
    float *values = depth->values;
    if (--depth->remaining != 0) {
        depth->phase += depth->step;
        *out = float_table_sample_smooth(depth->phase, values, depth->count, 1);
    } else {
        depth->mode = 0;
        values += depth->count - 1;
        *out = *values;
    }
}

void effect_camera_depth_step_table_eased(CameraDepth *depth, float *out) {
    float *values = depth->values;
    if (--depth->remaining != 0) {
        float *curve;
        float position;
        depth->phase += depth->step;
        curve = depth->curve;
        position = curve_blend_5pt(curve[0], curve[1], curve[2], curve[3], curve[4], depth->phase);
        if (position >= (float)depth->count) {
            position = (float)depth->count - 1e-6;
        }
        *out = float_table_sample_smooth(position, values, depth->count, 1);
    } else {
        depth->mode = 0;
        values += depth->count - 1;
        *out = *values;
    }
}

void effect_camera_shake_apply(SceneCamera *camera) {
    CameraShake *shake = &camera->shake;
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < shake->eyeSamples; j++) {
            camera->eye[i] += op_random(shake->eyeAmplitude);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < shake->refSamples; j++) {
            camera->ref[i] += op_random(shake->refAmplitude);
        }
    }
}
