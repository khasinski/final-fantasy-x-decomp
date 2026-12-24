/* Overlay 09559: rank 64 control track/ramp configuration helpers (0x01B02928..0x01B02D10). */
#include "scene_camera.h"

CameraTrack *effect_camera_get_track(SceneCamera *, int);
float angle_unwrap_signed(float, float);

void effect_camera_track_set_table(SceneCamera *camera, int trackIndex, CameraPoint *pointTable, int pointCount, int frames) {
    CameraTrack *t = effect_camera_get_track(camera, trackIndex);
    t->points = pointTable;
    t->remaining = frames;
    t->count = pointCount;
    t->mode = 3;
    t->phase = 0.0f;
    t->step = 1.0f / ((float)frames / (float)pointCount);
}

void effect_camera_track_set_table_eased(SceneCamera *camera, int trackIndex, CameraPoint *pointTable, float *easeCurve, int pointCount, int frames) {
    CameraTrack *t = effect_camera_get_track(camera, trackIndex);
    t->points = pointTable;
    t->curve = easeCurve;
    t->step = 1.0f / (float)frames;
    t->remaining = frames;
    t->count = pointCount;
    t->mode = 4;
    t->phase = 0.0f;
}

void effect_camera_track_set_orbit(SceneCamera *camera, int trackIndex, CameraPoint *pointTable, int pointCount, int framesPerPoint) {
    CameraTrack *t = effect_camera_get_track(camera, trackIndex);
    if (trackIndex == 0) {
        t->otherEndpoint = camera->ref;
    } else {
        t->otherEndpoint = camera->eye;
    }
    t->points = pointTable;
    t->count = pointCount;
    t->mode = 5;
    t->remaining = framesPerPoint * pointCount;
    t->phase = 0.0f;
    t->step = 1.0f / (float)framesPerPoint;
}

void effect_camera_track_set_orbit_eased(SceneCamera *camera, int trackIndex, CameraPoint *pointTable, float *easeCurve, int pointCount, int framesPerPoint) {
    CameraTrack *t = effect_camera_get_track(camera, trackIndex);
    if (trackIndex == 0) {
        t->otherEndpoint = camera->ref;
    } else {
        t->otherEndpoint = camera->eye;
    }
    t->points = pointTable;
    t->curve = easeCurve;
    t->count = pointCount;
    t->mode = 6;
    t->remaining = framesPerPoint * pointCount;
    t->phase = 0.0f;
    t->step = 1.0f / (float)(framesPerPoint * pointCount);
}

void effect_camera_roll_set_lerp(SceneCamera *camera, float startRoll, float endRoll, int frames) {
    CameraRoll *s = &camera->rollTrack;
    s->phase = angle_unwrap_signed(startRoll, endRoll);
    s->step = startRoll;
    s->end = endRoll;
    s->count = frames;
    s->remaining = frames;
    s->mode = 1;
}

void effect_camera_roll_set_table(SceneCamera *camera, float *rollTable, int valueCount, int framesPerValue) {
    CameraRoll *s = &camera->rollTrack;
    s->values = rollTable;
    s->mode = 2;
    s->count = valueCount;
    s->remaining = framesPerValue * valueCount;
    s->phase = 0.0f;
    s->step = 1.0f / (float)framesPerValue;
}

void effect_camera_depth_set_lerp(SceneCamera *camera, float startDepth, float endDepth, int frames) {
    CameraDepth *r = &camera->depthTrack;
    r->mode = 1;
    r->remaining = frames;
    r->phase = startDepth;
    r->count = 0;
    r->step = (endDepth - startDepth) / (float)frames;
}

void effect_camera_depth_set_table(SceneCamera *camera, float *depthTable, int valueCount, int framesPerValue) {
    CameraDepth *r = &camera->depthTrack;
    r->values = depthTable;
    r->mode = 2;
    r->count = valueCount;
    r->remaining = framesPerValue * valueCount;
    r->phase = 0.0f;
    r->step = 1.0f / (float)framesPerValue;
}

void effect_camera_depth_set_table_eased(SceneCamera *camera, float *depthTable, float *easeCurve, int valueCount, int framesPerValue) {
    CameraDepth *r = &camera->depthTrack;
    r->values = depthTable;
    r->mode = 3;
    r->curve = easeCurve;
    r->remaining = framesPerValue * valueCount;
    r->count = valueCount;
    r->phase = 0.0f;
    r->step = 1.0f / (float)framesPerValue;
}
