#include "shared/target/effect_targets.h"

/* F3 TU rank 161. */

void effect_copy_screen_camera_mtx(void *screen, void *camera)
{
    MsCopyScreenMatrix(screen);
    MsCopyCameraMatrix(camera);
}
