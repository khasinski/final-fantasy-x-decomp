#include "ambient_light.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/target/effect_targets.h"

extern EgoClass g_ego_bg_amb_class; /* EgoBgAmb */
extern void EgoNode_attach(EgoBgAmb **);

void EgoBgAmb_init(EgoBgAmb **command)
{
    EgoBgAmb *effect;
    int packed[4] __attribute__((aligned(16)));

    (*command)->node.klass = &g_ego_bg_amb_class;
    effect = *command;
    EgoNode_attach(command);
    OVL_SET_128(effect->current, effect->target, packed);
    yiSetColorOffset(packed);
    yiRenderEnable(4);
    effect->smooth = 1;
}
