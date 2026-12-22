/* Overlay 09559: rank 64 control track/ramp configuration helpers (0x01B02928..0x01B02D10). */
#include "scene_camera.h"

CameraTrack *effect_camera_get_track(SceneCamera *, int);
float angle_unwrap_signed(float, float);

void effect_camera_track_set_table(SceneCamera *a0, int a1, CameraPoint *a2, int a3, int a4) {
    CameraTrack *t = effect_camera_get_track(a0, a1);
    t->points = a2;
    t->remaining = a4;
    t->count = a3;
    t->mode = 3;
    t->phase = 0.0f;
    t->step = 1.0f / ((float)a4 / (float)a3);
}

void effect_camera_track_set_table_eased(SceneCamera *a0, int a1, CameraPoint *a2, float *a3, int a4, int a5) {
    CameraTrack *t = effect_camera_get_track(a0, a1);
    t->points = a2;
    t->curve = a3;
    t->step = 1.0f / (float)a5;
    t->remaining = a5;
    t->count = a4;
    t->mode = 4;
    t->phase = 0.0f;
}

void effect_camera_track_set_orbit(SceneCamera *a0, int a1, CameraPoint *a2, int a3, int a4) {
    CameraTrack *t = effect_camera_get_track(a0, a1);
    if (a1 == 0) {
        t->otherEndpoint = a0->ref;
    } else {
        t->otherEndpoint = a0->eye;
    }
    t->points = a2;
    t->count = a3;
    t->mode = 5;
    t->remaining = a4 * a3;
    t->phase = 0.0f;
    t->step = 1.0f / (float)a4;
}

void effect_camera_track_set_orbit_eased(SceneCamera *a0, int a1, CameraPoint *a2, float *a3, int a4, int a5) {
    CameraTrack *t = effect_camera_get_track(a0, a1);
    if (a1 == 0) {
        t->otherEndpoint = a0->ref;
    } else {
        t->otherEndpoint = a0->eye;
    }
    t->points = a2;
    t->curve = a3;
    t->count = a4;
    t->mode = 6;
    t->remaining = a5 * a4;
    t->phase = 0.0f;
    t->step = 1.0f / (float)(a5 * a4);
}

void effect_camera_roll_set_lerp(SceneCamera *a0, float a1, float a2, int a3) {
    CameraRoll *s = &a0->rollTrack;
    s->phase = angle_unwrap_signed(a1, a2);
    s->step = a1;
    s->end = a2;
    s->count = a3;
    s->remaining = a3;
    s->mode = 1;
}

void effect_camera_roll_set_table(SceneCamera *a0, float *a1, int a2, int a3) {
    CameraRoll *s = &a0->rollTrack;
    s->values = a1;
    s->mode = 2;
    s->count = a2;
    s->remaining = a3 * a2;
    s->phase = 0.0f;
    s->step = 1.0f / (float)a3;
}

void effect_camera_depth_set_lerp(SceneCamera *a0, float a1, float a2, int a3) {
    CameraDepth *r = &a0->depthTrack;
    r->mode = 1;
    r->remaining = a3;
    r->phase = a1;
    r->count = 0;
    r->step = (a2 - a1) / (float)a3;
}

void effect_camera_depth_set_table(SceneCamera *a0, float *a1, int a2, int a3) {
    CameraDepth *r = &a0->depthTrack;
    r->values = a1;
    r->mode = 2;
    r->count = a2;
    r->remaining = a3 * a2;
    r->phase = 0.0f;
    r->step = 1.0f / (float)a3;
}

void effect_camera_depth_set_table_eased(SceneCamera *a0, float *a1, float *a2, int a3, int a4) {
    CameraDepth *r = &a0->depthTrack;
    r->values = a1;
    r->mode = 3;
    r->curve = a2;
    r->remaining = a4 * a3;
    r->count = a3;
    r->phase = 0.0f;
    r->step = 1.0f / (float)a4;
}
