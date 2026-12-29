#include "shared/target/effect_targets.h"

/* F3 TU rank 161. */

void effect_copy_screen_camera_mtx(void *a0, void *a1)
{
    MsCopyScreenMatrix(a0);
    MsCopyCameraMatrix(a1);
}
