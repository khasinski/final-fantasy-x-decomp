#include "scene.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void EgoChrDraw_init(void *raw) {
    struct {
        EgoChrDrawNode *node;
        EgoNode *parent;
        EgoChr *caster;
        EgoChrs *group;
        s32 situation;
    } *arg = raw;
    EgoChrDrawNode *node = arg->node;
    EgoChr *a;
    EgoChrs *b;
    s32 c;

    EgoAttachNode(&node->node, arg->parent, &g_ego_chr_draw_class);
    a = arg->caster;
    b = arg->group;
    c = arg->situation;
    node->caster = a;
    node->group = b;
    node->situation = c;
}
