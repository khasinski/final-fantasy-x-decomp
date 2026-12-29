/* EE Battle-Effect Overlay: group 0x11, file 09526 (0x01B08508, -O0, shared across 19 containers)
 * Load base: 0x01B00000, .text: 0x01B08508..0x01B085C8 (1 function)
 */
#include "shared/ego/node/short_visit.h"
#include "shared/task/scene_translation.h"
#include "shared/battle/resident_api.h"

extern void EgoVec_visit(EgoShortVisit *);

/* Built without optimization: `register` keeps the parameter out of the stack, so it stands in the original. */
void EgoRtPos2_visit(register EgoShortVisit *visit)
{
    EgoVec_visit(visit);
    if (!(visit->done & 1)) {
        return;
    }
    {
        SceneTranslation *p = (SceneTranslation *)visit->cur;
        EgoShortVisit source;

        source.cur = (EgoNode *)p->source;
        source.mark = visit->mark;
        source.cur->klass->methods[EGO_NODE_VISIT].visitShort(&source);
        sceVu0ApplyMatrix(&p->node.v, p->source->matrix, p->translation);
    }
}
