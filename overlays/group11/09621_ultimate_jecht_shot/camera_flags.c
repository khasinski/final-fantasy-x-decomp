#include "shared/ego/camera/camera_types.h"

typedef struct {
    EgoCam *cam;
    u32 bit;
    u32 set;
} EgoCamFlag;

void EgoCam_set_flag(EgoCamFlag *arg)
{
    EgoCam *cam = arg->cam;

    if (arg->set != 0) {
        cam->flags |= 1 << arg->bit;
    } else {
        cam->flags &= ~(1 << arg->bit);
    }
}
