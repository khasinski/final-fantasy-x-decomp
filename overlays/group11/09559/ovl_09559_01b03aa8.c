/* Overlay 09559: rank 69 track selector and dispatcher (0x01B03AA8..0x01B03B9C). */
#include "scene_camera.h"

extern char D_01B0B4D0[];
extern char D_01B0B678[];

void effect_camera_track_step_lerp(CameraTrack *, float *);
void effect_camera_track_step_vel(CameraTrack *, float *);
void effect_camera_track_step_table(CameraTrack *, float *);
void func_01B03D08(CameraTrack *, float *);
void effect_camera_track_step_orbit(CameraTrack *, float *);
void effect_camera_track_step_orbit_eased(CameraTrack *, float *);
int func_002EF240(const char *, ...);
void func_01B01768(int, const char *, int);

CameraTrack *func_01B03AA8(SceneCamera *a0, int a1) {
    return (a1 == 0) ? &a0->eyeTrack : &a0->refTrack;
}

void func_01B03AB8(CameraTrack *a0, float *a1) {
    switch (a0->mode) {
        case 0:
            break;
        case 1:
            effect_camera_track_step_lerp(a0, a1);
            break;
        case 2:
            effect_camera_track_step_vel(a0, a1);
            break;
        case 3:
            effect_camera_track_step_table(a0, a1);
            break;
        case 4:
            func_01B03D08(a0, a1);
            break;
        case 5:
            effect_camera_track_step_orbit(a0, a1);
            break;
        case 6:
            effect_camera_track_step_orbit_eased(a0, a1);
            break;
        default:
            func_002EF240(D_01B0B678, a0->mode);
            func_01B01768(14, D_01B0B4D0, 0x59C);
            break;
    }
}
