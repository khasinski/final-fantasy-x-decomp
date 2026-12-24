#include "p6_attach.h"
#include "anima_summon.h"

typedef struct EgdBlurInit {
    EgdBlur *blur;
    EgoNode *parent;
} EgdBlurInit;

extern EgoClass g_egd_blur_class;

void EgdBlur_init_zero_flag(EgdBlurInit *init)
{
    EgoAttachNode(&init->blur->node, init->parent, &g_egd_blur_class);
    init->blur->flags = 0;
}
