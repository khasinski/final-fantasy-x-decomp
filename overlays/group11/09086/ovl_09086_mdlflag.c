#include "model_light_fade.h"

/* -O0 unit (s8 frame pointer). Family F13, the one TU rank 28 function without VU0 inline asm. */

void func_01B0EA18(LightFadeSetup *ref);

void func_01B0EAF8(LightFadeWithThreshold *ref)
{
    func_01B0EA18(&ref->fade);
    ref->fade.object->flags = ref->fade.object->flags | 4;
    ref->fade.object->endThreshold = ref->endThreshold;
}
