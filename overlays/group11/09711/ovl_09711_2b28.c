#include "scene_camera.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
extern int g_camera_marker_enabled;
extern char g_msg_ka_camera_info[];
extern char g_msg_now_cam[];
extern char g_msg_mode_cam[];
extern char g_msg_mode_ref[];
extern char g_msg_tick[];
extern char g_msg_dump_ang[];
extern char g_msg_dump_pos[];
extern char g_msg_dump_lok[];
extern char g_msg_dump_len_projection[];
extern char g_msg_ang[];
extern char g_msg_pos[];
extern char g_msg_lok[];
extern char g_msg_len_projection[];
extern char g_msg_key_cam[];
extern char g_msg_key_lok[];
extern char g_msg_ka_camera_info_end[];
extern Vec3 g_camera_edit_eye_keys[];
extern Vec3 g_camera_edit_ref_keys[];
extern float g_camera_edit_roll_keys[];
extern float g_camera_edit_depth_keys[];
extern int g_camera_edit_last_key;

int scene_pad_get_held(int);
int scene_pad_get_trigger(int);
int effect_camera_get_active_index(void);
void effect_camera_set_active(int);
SceneCamera *scene_camera_get_slot(int);
void op_num(const char *, ...);
void vec3_dir_to_pitch_yaw(float *, float *, float *);
void effect_camera_track_set_table(SceneCamera *, int, Vec3 *, int, int);
void effect_camera_roll_set_table(SceneCamera *, float *, int, int);
void effect_camera_depth_set_table(SceneCamera *, float *, int, int);
double fptodp(float);
void effect_get_map_center(float *);
void Cam_GetPos(int, int, float *, float *, float *);
float vec3_distance(float *, float *);

static inline void wrap_angle(float *p, float d)
{
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void scene_camera_debug_print_edit(void)
{
    float mtx[16];
    float delta[4];
    float ang[4];
    float cam_pos[4];
    float map_center[4];
    int held0;
    int trigger0;
    int held1;
    int trigger1;
    int btn_b;
    SceneCamera *camera;
    float rot_step;
    float mov_step;
    int i;

    held0 = scene_pad_get_held(0);
    trigger0 = scene_pad_get_trigger(0);
    held1 = scene_pad_get_held(1);
    trigger1 = scene_pad_get_trigger(1);

    op_num(g_msg_ka_camera_info);
    op_num(g_msg_now_cam, effect_camera_get_active_index());

    if (trigger1 & 0x10) {
        if (effect_camera_get_active_index() == 0) {
            effect_camera_set_active(1);
        } else {
            effect_camera_set_active(0);
        }
    }
    btn_b = trigger1 & 0x2;
    if (btn_b) {
        if (g_camera_marker_enabled == 1) {
            g_camera_marker_enabled = 0;
        } else {
            g_camera_marker_enabled = 1;
        }
    }
    camera = scene_camera_get_slot(-1);
    if (trigger0 & 0x10) {
        camera->targetSelect = (camera->targetSelect + 1) & 1;
    }
    if (camera->targetSelect == 0) {
        op_num(g_msg_mode_cam);
    } else {
        op_num(g_msg_mode_ref);
    }
    if (held0 & 0x40) {
        rot_step = 0.034906585f;
        mov_step = 4.0f;
    } else {
        rot_step = 0.00087266468f;
        mov_step = 0.1f;
    }
    if (held1 & 0x2000) {
        wrap_angle(&camera->roll, rot_step);
    } else if (held1 & 0x8000) {
        wrap_angle(&camera->roll, -rot_step);
    }
    if (trigger1 & 0x40) {
        camera->roll = 0.0f;
    }
    delta[0] = 0.0f;
    delta[3] = 1.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    if (!(held0 & 0x4)) {
        if (!(held0 & 0x1)) {
            float *tgt = (camera->targetSelect == 0) ? camera->eye : camera->ref;
            if (held0 & 0x2000) {
                delta[0] = -mov_step;
            } else if (held0 & 0x8000) {
                delta[0] = mov_step;
            }
            if (camera->targetSelect == 1) {
                delta[0] = -delta[0];
            }
            if (held0 & 0x8) {
                delta[2] = mov_step;
            } else if (held0 & 0x2) {
                delta[2] = -mov_step;
            }
            if (held0 & 0x1000) {
                tgt[1] -= mov_step;
            } else if (held0 & 0x4000) {
                tgt[1] += mov_step;
            }
            if (camera->targetSelect == 0) {
                sceVu0UnitMatrix(mtx);
                sceVu0RotMatrixY(mtx, mtx, camera->yaw);
                sceVu0ApplyMatrix(delta, mtx, delta);
            }
            tgt[0] += delta[0];
            tgt[1] += delta[1];
            tgt[2] += delta[2];
            vec3_dir_to_pitch_yaw(ang, camera->eye, camera->ref);
            camera->pitch = ang[0];
            camera->yaw = ang[1];
        } else {
            if (held0 & 0x2000) {
                wrap_angle(&camera->yaw, rot_step);
            } else if (held0 & 0x8000) {
                wrap_angle(&camera->yaw, -rot_step);
            }
            if (held0 & 0x1000) {
                wrap_angle(&camera->pitch, -rot_step);
            } else if (held0 & 0x4000) {
                wrap_angle(&camera->pitch, rot_step);
            }
            delta[2] = -camera->dist;
            if (held0 & 0x8) {
                delta[2] += mov_step;
            } else if (held0 & 0x2) {
                delta[2] -= mov_step;
            }
            sceVu0UnitMatrix(mtx);
            sceVu0RotMatrixX(mtx, mtx, camera->pitch);
            sceVu0RotMatrixY(mtx, mtx, camera->yaw);
            mtx[12] = camera->eye[0];
            mtx[13] = camera->eye[1];
            mtx[14] = camera->eye[2];
            sceVu0ApplyMatrix(camera->ref, mtx, delta);
        }
    }
    if (held1 & 0x1000) {
        camera->screenDepth += 10.0f;
    } else if (held1 & 0x4000) {
        camera->screenDepth -= 10.0f;
    }
    if (trigger1 & 0x80) {
        printf(g_msg_tick, camera->frame);
        printf(g_msg_dump_ang, (double)camera->pitch, (double)camera->yaw, (double)camera->roll);
        printf(g_msg_dump_pos, (double)camera->eye[0], (double)camera->eye[1], (double)camera->eye[2]);
        printf(g_msg_dump_lok, (double)camera->ref[0], (double)camera->ref[1], (double)camera->ref[2]);
        printf(g_msg_dump_len_projection, (double)camera->dist, (double)camera->screenDepth);
    } else if (trigger1 & 0x8) {
        if (g_camera_edit_last_key >= 0) {
            g_camera_edit_last_key--;
        }
    } else if (!btn_b && (trigger1 & 0x1)) {
        if (g_camera_edit_last_key >= 0) {
            effect_camera_track_set_table(camera, 0, g_camera_edit_eye_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_track_set_table(camera, 1, g_camera_edit_ref_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_roll_set_table(camera, g_camera_edit_roll_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_depth_set_table(camera, g_camera_edit_depth_keys, g_camera_edit_last_key + 1, 32);
        }
    }
    sceVu0SubVector(delta, camera->ref, camera->eye);
    camera->dist = (float)sqrt((double)(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]));
    op_num(g_msg_ang, (double)camera->pitch, (double)camera->yaw, (double)camera->roll);
    op_num(g_msg_pos, (double)camera->eye[0], (double)camera->eye[1], (double)camera->eye[2]);
    op_num(g_msg_lok, (double)camera->ref[0], (double)camera->ref[1], (double)camera->ref[2]);
    op_num(g_msg_len_projection, (double)camera->dist, (double)camera->screenDepth);
    map_center[0] = 0.0f;
    map_center[1] = 0.0f;
    map_center[2] = 0.0f;
    map_center[3] = 1.0f;
    effect_get_map_center(map_center);
    Cam_GetPos(g_effect_camera_id, 1, &cam_pos[0], &cam_pos[1], &cam_pos[2]);
    cam_pos[3] = 1.0f;
    cam_pos[1] = 0.0f;
    op_num(g_msg_field_len, (double)vec3_distance(map_center, cam_pos));
    for (i = 0; i <= g_camera_edit_last_key; i++) {
        Vec3 *key = &g_camera_edit_eye_keys[i];
        op_num(g_msg_key_cam, (double)key->x, (double)key->y, (double)key->z, (double)g_camera_edit_roll_keys[i]);
        key = &g_camera_edit_ref_keys[i];
        op_num(g_msg_key_lok, (double)key->x, (double)key->y, (double)key->z, (double)g_camera_edit_depth_keys[i]);
    }
    op_num(g_msg_ka_camera_info_end);
}
