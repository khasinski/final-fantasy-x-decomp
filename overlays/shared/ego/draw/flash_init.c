#include "shared/color/color_transition.h"
#include "shared/ego/node/attach.h"

/* The constructor writes a halfword at 0x5E. The visitor reads only the mode byte. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EffectColor current, target, delta;
    float phase, step;
    s32 remaining;
    u16 flags, drawMode;
} EgoFlash;

#if defined(__R5900__)
typedef char EgoFlashLayout[
    offsetof(EgoFlash, drawMode) == offsetof(ColorTransition, drawMode) &&
    sizeof(EgoFlash) == sizeof(ColorTransition) ? 1 : -1];
#endif

extern EgoClass g_ego_flash_class; /* EgoFlash */

void EgoFlash_init(ColorTransitionInit *arg)
{
    void *obj = arg->transition;
    EgoFlash *flash = obj;

    EgoAttachNode(&flash->node, arg->parent, &g_ego_flash_class);
    flash->phase = 0.0f;
    flash->step = 0.0f;
    flash->remaining = 0;
    flash->flags = 0;
    flash->drawMode = 72;
}
