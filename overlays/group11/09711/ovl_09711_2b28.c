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
    int pad0_h;
    int pad0_t;
    int pad1_h;
    int pad1_t;
    int btn_b;
    SceneCamera *c;
    float rot_step;
    float mov_step;
    int i;

    pad0_h = scene_pad_get_held(0);
    pad0_t = scene_pad_get_trigger(0);
    pad1_h = scene_pad_get_held(1);
    pad1_t = scene_pad_get_trigger(1);

    op_num(g_msg_ka_camera_info);
    op_num(g_msg_now_cam, effect_camera_get_active_index());

    if (pad1_t & 0x10) {
        if (effect_camera_get_active_index() == 0) {
            effect_camera_set_active(1);
        } else {
            effect_camera_set_active(0);
        }
    }
    btn_b = pad1_t & 0x2;
    if (btn_b) {
        if (g_camera_marker_enabled == 1) {
            g_camera_marker_enabled = 0;
        } else {
            g_camera_marker_enabled = 1;
        }
    }
    c = scene_camera_get_slot(-1);
    if (pad0_t & 0x10) {
        c->targetSelect = (c->targetSelect + 1) & 1;
    }
    if (c->targetSelect == 0) {
        op_num(g_msg_mode_cam);
    } else {
        op_num(g_msg_mode_ref);
    }
    if (pad0_h & 0x40) {
        rot_step = 0.034906585f;
        mov_step = 4.0f;
    } else {
        rot_step = 0.00087266468f;
        mov_step = 0.1f;
    }
    if (pad1_h & 0x2000) {
        wrap_angle(&c->roll, rot_step);
    } else if (pad1_h & 0x8000) {
        wrap_angle(&c->roll, -rot_step);
    }
    if (pad1_t & 0x40) {
        c->roll = 0.0f;
    }
    delta[0] = 0.0f;
    delta[3] = 1.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    if (!(pad0_h & 0x4)) {
        if (!(pad0_h & 0x1)) {
            float *tgt = (c->targetSelect == 0) ? c->eye : c->ref;
            if (pad0_h & 0x2000) {
                delta[0] = -mov_step;
            } else if (pad0_h & 0x8000) {
                delta[0] = mov_step;
            }
            if (c->targetSelect == 1) {
                delta[0] = -delta[0];
            }
            if (pad0_h & 0x8) {
                delta[2] = mov_step;
            } else if (pad0_h & 0x2) {
                delta[2] = -mov_step;
            }
            if (pad0_h & 0x1000) {
                tgt[1] -= mov_step;
            } else if (pad0_h & 0x4000) {
                tgt[1] += mov_step;
            }
            if (c->targetSelect == 0) {
                sceVu0UnitMatrix(mtx);
                sceVu0RotMatrixY(mtx, mtx, c->yaw);
                sceVu0ApplyMatrix(delta, mtx, delta);
            }
            tgt[0] += delta[0];
            tgt[1] += delta[1];
            tgt[2] += delta[2];
            vec3_dir_to_pitch_yaw(ang, c->eye, c->ref);
            c->pitch = ang[0];
            c->yaw = ang[1];
        } else {
            if (pad0_h & 0x2000) {
                wrap_angle(&c->yaw, rot_step);
            } else if (pad0_h & 0x8000) {
                wrap_angle(&c->yaw, -rot_step);
            }
            if (pad0_h & 0x1000) {
                wrap_angle(&c->pitch, -rot_step);
            } else if (pad0_h & 0x4000) {
                wrap_angle(&c->pitch, rot_step);
            }
            delta[2] = -c->dist;
            if (pad0_h & 0x8) {
                delta[2] += mov_step;
            } else if (pad0_h & 0x2) {
                delta[2] -= mov_step;
            }
            sceVu0UnitMatrix(mtx);
            sceVu0RotMatrixX(mtx, mtx, c->pitch);
            sceVu0RotMatrixY(mtx, mtx, c->yaw);
            mtx[12] = c->eye[0];
            mtx[13] = c->eye[1];
            mtx[14] = c->eye[2];
            sceVu0ApplyMatrix(c->ref, mtx, delta);
        }
    }
    if (pad1_h & 0x1000) {
        c->screenDepth += 10.0f;
    } else if (pad1_h & 0x4000) {
        c->screenDepth -= 10.0f;
    }
    if (pad1_t & 0x80) {
        printf(g_msg_tick, c->frame);
        printf(g_msg_dump_ang, (double)c->pitch, (double)c->yaw, (double)c->roll);
        printf(g_msg_dump_pos, (double)c->eye[0], (double)c->eye[1], (double)c->eye[2]);
        printf(g_msg_dump_lok, (double)c->ref[0], (double)c->ref[1], (double)c->ref[2]);
        printf(g_msg_dump_len_projection, (double)c->dist, (double)c->screenDepth);
    } else if (pad1_t & 0x8) {
        if (g_camera_edit_last_key >= 0) {
            g_camera_edit_last_key--;
        }
    } else if (!btn_b && (pad1_t & 0x1)) {
        if (g_camera_edit_last_key >= 0) {
            effect_camera_track_set_table(c, 0, g_camera_edit_eye_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_track_set_table(c, 1, g_camera_edit_ref_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_roll_set_table(c, g_camera_edit_roll_keys, g_camera_edit_last_key + 1, 32);
            effect_camera_depth_set_table(c, g_camera_edit_depth_keys, g_camera_edit_last_key + 1, 32);
        }
    }
    sceVu0SubVector(delta, c->ref, c->eye);
    c->dist = (float)sqrt((double)(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]));
    op_num(g_msg_ang, (double)c->pitch, (double)c->yaw, (double)c->roll);
    op_num(g_msg_pos, (double)c->eye[0], (double)c->eye[1], (double)c->eye[2]);
    op_num(g_msg_lok, (double)c->ref[0], (double)c->ref[1], (double)c->ref[2]);
    op_num(g_msg_len_projection, (double)c->dist, (double)c->screenDepth);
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
        Vec3 *p = &g_camera_edit_eye_keys[i];
        op_num(g_msg_key_cam, (double)p->x, (double)p->y, (double)p->z, (double)g_camera_edit_roll_keys[i]);
        p = &g_camera_edit_ref_keys[i];
        op_num(g_msg_key_lok, (double)p->x, (double)p->y, (double)p->z, (double)g_camera_edit_depth_keys[i]);
    }
    op_num(g_msg_ka_camera_info_end);
}
