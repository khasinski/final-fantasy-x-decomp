#include "scene.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_egd_blur_class; /* EgdBlur */

typedef struct {
    EgdBlurNode *node;
    u8 alpha;
    float zoom;
    u16 inFrames;
    u16 totalFrames;
    u16 outFrames;
    u8 freeAtEnd;
} EgdBlurStart;

typedef struct {
    EgdBlurNode *node;
    EgoNode *parent;
} EgdBlurInit;

void EgdBlur_start_fade(EgdBlurStart *start)
{
    EgdBlurNode *blur = start->node;
    u8 flags = blur->flags | EGD_BLUR_ACTIVE;
    u16 inFrames;
    u16 outFrames;

    blur->alpha = start->alpha;
    inFrames = start->inFrames;
    blur->inLeft = inFrames;
    blur->zoom = start->zoom;
    outFrames = start->outFrames;
    blur->inFrames = (float)(s16)inFrames;
    blur->outLeft = outFrames;
    blur->holdLeft = start->totalFrames - (inFrames + outFrames);
    blur->flags = flags;
    blur->outFrames = (float)(s16)outFrames;
    if (start->freeAtEnd != 0) {
        blur->flags = flags | EGD_BLUR_FREE_AT_END;
    }
}

void EgdBlur_init(EgdBlurInit *init)
{
    EgoAttachNode(&init->node->node, init->parent, &g_egd_blur_class);
}
