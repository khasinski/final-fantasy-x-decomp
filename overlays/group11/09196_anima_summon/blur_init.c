#include "shared/ego/camera/screen_blur.h"
#include "shared/ego/node/attach.h"

void EgdBlur_init_zero_flag(EgdBlurInit *a)
{
    EgoAttachNode(&a->blur->node, a->parent, &g_egd_blur_class);
    a->blur->bufferOffset = 0;
}
