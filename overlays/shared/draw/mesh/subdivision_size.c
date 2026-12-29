#include "shared/script/opus/lists_draw.h"
#include "ffx/model_draw.h"
#include "subdivided_faces.h"

int opus_subdiv_mesh_size(MdcHdr *model)
{
    int size = 0;
    int i;
    MdcModelEntry *ref = model->entries;

    for (i = 0; i < model->count; ref++, i++) {
        MdcTriangleGroup *h = mdcTriangleGroups(mdcModel(ref));
        while (h->type != -1) {
            size += h->count * 6 * sizeof(OpusSubdivTriangle);
            h = (MdcTriangleGroup *)(h->triangles + h->count);
        }
    }
    return size + offsetof(OpusSubdivMesh, ents);
}
