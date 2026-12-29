/* Shared 09427-cluster track selector & mode dispatcher (116 B, 2 funcs). */

#include "effect_camera.h"

extern void effect_camera_track_step_lerp(EffectTrack *, EffectVec *);
extern void effect_camera_track_step_vel(EffectTrack *, EffectVec *);
extern void effect_camera_track_step_table(EffectTrack *, EffectVec *);
extern void effect_camera_track_step_table_eased(EffectTrack *, EffectVec *);
extern void effect_camera_track_step_orbit(EffectTrack *, EffectVec *);
extern void effect_camera_track_step_orbit_eased(EffectTrack *, EffectVec *);

EffectTrack *effect_camera_get_track(EffectCamera *camera, int sel)
{
    return sel == 0 ? &camera->track[0] : &camera->track[1];
}

void effect_camera_track_step(EffectTrack *track, EffectVec *out)
{
    switch (track->type) {
    case 0:
        break;
    case 1:
        effect_camera_track_step_lerp(track, out);
        break;
    case 2:
        effect_camera_track_step_vel(track, out);
        break;
    case 3:
        effect_camera_track_step_table(track, out);
        break;
    case 4:
        effect_camera_track_step_table_eased(track, out);
        break;
    case 5:
        effect_camera_track_step_orbit(track, out);
        break;
    case 6:
        effect_camera_track_step_orbit_eased(track, out);
        break;
    }
}
