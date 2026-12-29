/* One function shared by containers 09563, 09711; the includer declares the types and externs. */
#include "shared/math/vector_ops.h"

void scene_camera_update_slot(SceneCamera *s)
{
    float eye[4] __attribute__((aligned(16)));
    float ref[4] __attribute__((aligned(16)));
    int cam;

    if (Sg_GetCurExecFrames() != 0) {
        u8 mode;
        effect_camera_track_step_checked(&s->refTrack, s->ref);
        effect_camera_track_step_checked(&s->eyeTrack, s->eye);
        effect_camera_roll_step_checked(&s->rollTrack, &s->roll);
        effect_camera_depth_step_checked(&s->depthTrack, &s->screenDepth);
        mode = s->mode;
        if (mode != 0) {
            if (mode == 1) {
                effect_camera_shake_apply(s);
            } else {
                printf(g_msg_camera_bad_mode, mode);
                effect_debug_error_screen(14, g_kacam_file_name, 305);
            }
        }
    }
    if (s->active == 1) {
        if (s->useMatrix == 0) {
            copy_vec(eye, s->eye);
            copy_vec(ref, s->ref);
        } else {
            sceVu0ApplyMatrix(eye, s->transform, s->eye);
            sceVu0ApplyMatrix(ref, s->transform, s->ref);
        }
        cam = g_effect_camera_id;
        MsCameraSetRect(cam, 1, eye);
        MsCameraSetRect(cam, 0, ref);
        MsCameraSetRoll(cam, s->roll);
        MsCameraSetScrDpt(cam, s->screenDepth);
        ref[0] = 0.0f;
        ref[1] = 0.0f;
        ref[2] = 0.0f;
        ref[3] = 1.0f;
        effect_get_map_center(ref);
        Cam_GetPos(g_effect_camera_id, 1, &eye[0], &eye[1], &eye[2]);
        eye[3] = 1.0f;
        eye[1] = 0.0f;
        op_num(g_msg_field_len, (double)vec3_distance(ref, eye));
    }
}
