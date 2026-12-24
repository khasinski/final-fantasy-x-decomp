#include "ego.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "p7_overlay.h"

typedef struct {
    EgoClass *klass;
    u8 pad04[0x1C];
    float startColor[4];
    float endColor[4];
    u8 pad40[0x18];
    int active;
} EgoBgAmb;

extern EgoClass g_ego_bg_amb_class; /* EgoBgAmb */
extern void EgoNode_attach(EgoBgAmb **);

void EgoBgAmb_init(EgoBgAmb **command)
{
    EgoBgAmb *effect;
    int packed[4] __attribute__((aligned(16)));

    (*command)->klass = &g_ego_bg_amb_class;
    effect = *command;
    EgoNode_attach(command);
    OVL_SET_128(effect->startColor, effect->endColor, packed);
    yiSetColorOffset(packed);
    yiRenderEnable(4);
    effect->active = 1;
}
