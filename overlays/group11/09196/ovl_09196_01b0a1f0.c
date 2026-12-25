#include "ego_screen_blur.h"
#include "p6_attach.h"

void EgdBlur_init_zero_flag(EgdBlurInit *a)
{
    EgoAttachNode(&a->blur->node, a->parent, &g_egd_blur_class);
    a->blur->bufferOffset = 0;
}
