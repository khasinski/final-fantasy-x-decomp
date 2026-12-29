/* Shared P6 -O0 helper: install the class selected by the layout and attach (76B, -O0). */
#include "effect_scheduler.h"

extern EgoClass g_ego_obj_class; /* The layout selects the concrete class. */
extern void ego_obj_init_base(EgoAttachArg *arg);

void ego_obj_init(EgoAttachArg *msg)
{
    msg->node->klass = &g_ego_obj_class;
    ego_obj_init_base(msg);
}
