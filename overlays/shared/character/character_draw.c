/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B034B0..0x01B03630)
 * Shared across open battle-effect containers (3 functions, 372 bytes)
 */
#include "shared/battle/attack/leaping_swing_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void ego_obj_detach(void *m);
void ego_obj_restore(void *m);
void EgoChrDraw_free(void *m);

void EgoChrDraw_mark_done(EgoChrDrawLocal **a0)
{
    (*a0)->flags |= 1;
}

void EgoChrDraw_init(EgoChrDrawInitLocal *a0)
{
    EgoChrDrawLocal *s = a0->draw;

    EgoAttachNode(&s->node, a0->parent, &g_ego_chr_draw_class);
    s->object = a0->object;
    s->situation = a0->situation;
}

void EgoChrDraw_free(void *m)
{
    (void)m;
}

void EgoChrDraw_visit(EgoShortVisit *a0)
{
    void *m0;
    void *m1;
    void *m3;

    EgoVisitShortChildren(a0);

    if (a0->done & 1) {
        EgoChrDrawLocal *o = (EgoChrDrawLocal *)a0->cur;
        Ch_DrawMainSituation(o->situation);
        if (o->flags & 1) {
            m0 = o->object;
            ego_obj_detach(&m0);
            m1 = o->object;
            ego_obj_restore(&m1);
            ego_node_detach(&o->node);
            m3 = o;
            EgoChrDraw_free(&m3);
        }
    }
}
