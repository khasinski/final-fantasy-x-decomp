/* One function shared by containers 09563, 09711; the includer declares the types and externs. */
#include "shared/math/vector_ops.h"

void scene_camera_update_slot(SceneCamera *camera)
{
    float eye[4] __attribute__((aligned(16)));
    float ref[4] __attribute__((aligned(16)));
    int cam;

    if (Sg_GetCurExecFrames() != 0) {
        u8 mode;
        effect_camera_track_step_checked(&camera->refTrack, camera->ref);
        effect_camera_track_step_checked(&camera->eyeTrack, camera->eye);
        effect_camera_roll_step_checked(&camera->rollTrack, &camera->roll);
        effect_camera_depth_step_checked(&camera->depthTrack, &camera->screenDepth);
        mode = camera->mode;
        if (mode != 0) {
            if (mode == 1) {
                effect_camera_shake_apply(camera);
            } else {
                printf(g_msg_camera_bad_mode, mode);
                effect_debug_error_screen(14, g_kacam_file_name, 305);
            }
        }
    }
    if (camera->active == 1) {
        if (camera->useMatrix == 0) {
            copy_vec(eye, camera->eye);
            copy_vec(ref, camera->ref);
        } else {
            sceVu0ApplyMatrix(eye, camera->transform, camera->eye);
            sceVu0ApplyMatrix(ref, camera->transform, camera->ref);
        }
        cam = g_effect_camera_id;
        MsCameraSetRect(cam, 1, eye);
        MsCameraSetRect(cam, 0, ref);
        MsCameraSetRoll(cam, camera->roll);
        MsCameraSetScrDpt(cam, camera->screenDepth);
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
