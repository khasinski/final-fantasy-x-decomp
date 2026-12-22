/* Shared 09427-cluster track selector & mode dispatcher (116 B, 2 funcs). */

#include "common.h"

typedef struct {
    u8 pad00[0x3C];
    int mode;
} TrackObj;

extern void effect_camera_track_step_lerp(void *, void *);
extern void effect_camera_track_step_vel(void *, void *);
extern void effect_camera_track_step_table(void *, void *);
extern void effect_camera_track_step_table_eased(void *, void *);
extern void effect_camera_track_step_orbit(void *, void *);
extern void effect_camera_track_step_orbit_eased(void *, void *);

void *effect_camera_get_track(u8 *p, int sel)
{
    return p + (sel == 0 ? 112 : 176);
}

void effect_camera_track_step(TrackObj *p, void *out)
{
    switch (p->mode) {
    case 0:
        break;
    case 1:
        effect_camera_track_step_lerp(p, out);
        break;
    case 2:
        effect_camera_track_step_vel(p, out);
        break;
    case 3:
        effect_camera_track_step_table(p, out);
        break;
    case 4:
        effect_camera_track_step_table_eased(p, out);
        break;
    case 5:
        effect_camera_track_step_orbit(p, out);
        break;
    case 6:
        effect_camera_track_step_orbit_eased(p, out);
        break;
    }
}
