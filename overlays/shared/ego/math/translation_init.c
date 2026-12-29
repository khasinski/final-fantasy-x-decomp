#include "shared/task/scene_translation.h"

extern void EgoNode_attach(void *);
void EgoRtPos2_init_base(register SceneTranslationInit *a0) {
    EgoNode_attach(a0);
    a0->object->translation[3] = 1.0f;
    a0->object->source = a0->source;
}
