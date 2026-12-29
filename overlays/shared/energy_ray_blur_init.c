#include "ego_attach.h"
#include "ego_screen_blur.h"

void EgdBlur_init(EgdBlurInit *init)
{
    EgoAttachNode(&init->blur->node, init->parent, &g_egd_blur_class);
}
