#include "p8_types.h"

/* Forwarder (family F9, TU rank 973, file09206). */

void effect_camera_update_all(void);

void effect_camera_update_all_cb(P8Task *task)
{
    effect_camera_update_all();
}
