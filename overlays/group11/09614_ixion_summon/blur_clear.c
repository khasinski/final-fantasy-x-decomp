#include "shared/ego/node/attach.h"
#include "shared/ego/camera/screen_blur.h"

void EgdBlur_init_zero_flag(EgdBlurInit *init)
{
    EgoAttachNode(&init->blur->node, init->parent, &g_egd_blur_class);
    init->blur->bufferOffset = 0;
}
