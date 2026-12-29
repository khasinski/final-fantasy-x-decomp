#include "shared/battle/resident_api.h"
#include "shared/ego/ixion_visit.h"
#include "shared/task/scene_translation.h"

/* In this variant of SceneTranslation the source's visit method runs before its
 * world matrix transforms the local offset. */
typedef struct {
    EgoVec node;
    EgoFloat4 translation;
    EgoStdMat *source;
} EgoRtPos2;

#if defined(__R5900__)
typedef char EgoRtPos2Layout[
    offsetof(EgoRtPos2, translation) == offsetof(SceneTranslation, translation) &&
    offsetof(EgoRtPos2, source) == offsetof(SceneTranslation, source) &&
    sizeof(EgoRtPos2) == sizeof(SceneTranslation) ? 1 : -1];
#endif

extern void EgoVec_visit(IxionVisit *);

void EgoRtPos2_visit(register IxionVisit *visit)
{
    EgoRtPos2 *position;
    EgoShortVisit source;

    EgoVec_visit(visit);
    if (!(visit->done & 1)) {
        return;
    }
    position = visit->node;
    source.cur = &position->source->node;
    source.mark = visit->mark;
    source.cur->klass->methods[EGO_NODE_VISIT].visitShort(&source);
    sceVu0ApplyMatrix(&position->node.v, position->source->worldMatrix, &position->translation);
}
