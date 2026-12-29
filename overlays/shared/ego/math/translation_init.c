#include "shared/task/scene_translation.h"

extern void EgoNode_attach(void *);
void EgoRtPos2_init_base(register SceneTranslationInit *msg) {
    EgoNode_attach(msg);
    msg->object->translation[3] = 1.0f;
    msg->object->source = msg->source;
}
