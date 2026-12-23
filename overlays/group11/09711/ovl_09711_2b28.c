#include "scene_camera.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
extern int D_01B000E0;
extern char D_01B0AE60[];
extern char D_01B0AE88[];
extern char D_01B0AE98[];
extern char D_01B0AEA8[];
extern char D_01B0AEB8[];
extern char D_01B0AEC8[];
extern char D_01B0AEE0[];
extern char D_01B0AEF8[];
extern char D_01B0AF10[];
extern char D_01B0AF28[];
extern char D_01B0AF38[];
extern char D_01B0AF48[];
extern char D_01B0AF58[];
extern char D_01B0AF70[];
extern char D_01B0AF80[];
extern char D_01B0AF90[];
extern Vec3 D_01B0B8E0[];
extern Vec3 D_01B0BBE0[];
extern float D_01B0BEE0[];
extern float D_01B0BFE0[];
extern int D_01B0C0E0;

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
    float v0[4];
    float v1[4];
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

    op_num(D_01B0AE60);
    op_num(D_01B0AE88, effect_camera_get_active_index());

    if (pad1_t & 0x10) {
        if (effect_camera_get_active_index() == 0) {
            effect_camera_set_active(1);
        } else {
            effect_camera_set_active(0);
        }
    }
    btn_b = pad1_t & 0x2;
    if (btn_b) {
        if (D_01B000E0 == 1) {
            D_01B000E0 = 0;
        } else {
            D_01B000E0 = 1;
        }
    }
    c = scene_camera_get_slot(-1);
    if (pad0_t & 0x10) {
        c->targetSelect = (c->targetSelect + 1) & 1;
    }
    if (c->targetSelect == 0) {
        op_num(D_01B0AE98);
    } else {
        op_num(D_01B0AEA8);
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
        func_002EF240(D_01B0AEB8, c->frame);
        func_002EF240(D_01B0AEC8, (double)c->pitch, (double)c->yaw, (double)c->roll);
        func_002EF240(D_01B0AEE0, (double)c->eye[0], (double)c->eye[1], (double)c->eye[2]);
        func_002EF240(D_01B0AEF8, (double)c->ref[0], (double)c->ref[1], (double)c->ref[2]);
        func_002EF240(D_01B0AF10, (double)c->dist, (double)c->screenDepth);
    } else if (pad1_t & 0x8) {
        if (D_01B0C0E0 >= 0) {
            D_01B0C0E0--;
        }
    } else if (!btn_b && (pad1_t & 0x1)) {
        if (D_01B0C0E0 >= 0) {
            effect_camera_track_set_table(c, 0, D_01B0B8E0, D_01B0C0E0 + 1, 32);
            effect_camera_track_set_table(c, 1, D_01B0BBE0, D_01B0C0E0 + 1, 32);
            effect_camera_roll_set_table(c, D_01B0BEE0, D_01B0C0E0 + 1, 32);
            effect_camera_depth_set_table(c, D_01B0BFE0, D_01B0C0E0 + 1, 32);
        }
    }
    sceVu0SubVector(delta, c->ref, c->eye);
    fptodp(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
    c->dist = (float)func_002E9290((double)(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]));
    op_num(D_01B0AF28, (double)c->pitch, (double)c->yaw, (double)c->roll);
    op_num(D_01B0AF38, (double)c->eye[0], (double)c->eye[1], (double)c->eye[2]);
    op_num(D_01B0AF48, (double)c->ref[0], (double)c->ref[1], (double)c->ref[2]);
    op_num(D_01B0AF58, (double)c->dist, (double)c->screenDepth);
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = 0.0f;
    v1[3] = 1.0f;
    effect_get_map_center(v1);
    Cam_GetPos(D_01B0B41C, 1, &v0[0], &v0[1], &v0[2]);
    v0[3] = 1.0f;
    v0[1] = 0.0f;
    op_num(D_01B0AE20, (double)vec3_distance(v1, v0));
    for (i = 0; i <= D_01B0C0E0; i++) {
        Vec3 *p = &D_01B0B8E0[i];
        op_num(D_01B0AF70, (double)p->x, (double)p->y, (double)p->z, (double)D_01B0BEE0[i]);
        p = &D_01B0BBE0[i];
        op_num(D_01B0AF80, (double)p->x, (double)p->y, (double)p->z, (double)D_01B0BFE0[i]);
    }
    op_num(D_01B0AF90);
}
