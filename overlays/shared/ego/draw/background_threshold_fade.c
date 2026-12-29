#include "shared/light/model_light_fade.h"

/* -O0 unit (s8 frame pointer). Family F13, the one TU rank 28 function without VU0 inline asm. */

void EgoBgVal_start_fade(LightFadeSetup *ref);

void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *ref)
{
    EgoBgVal_start_fade(&ref->fade);
    ref->fade.object->flags = ref->fade.object->flags | 4;
    ref->fade.object->endThreshold = ref->endThreshold;
}
