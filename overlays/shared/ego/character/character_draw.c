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

void EgoChrDraw_mark_done(EgoChrDrawLocal **msg)
{
    (*msg)->flags |= 1;
}

void EgoChrDraw_init(EgoChrDrawInitLocal *msg)
{
    EgoChrDrawLocal *draw = msg->draw;

    EgoAttachNode(&draw->node, msg->parent, &g_ego_chr_draw_class);
    draw->object = msg->object;
    draw->situation = msg->situation;
}

void EgoChrDraw_free(void *m)
{
    (void)m;
}

void EgoChrDraw_visit(EgoShortVisit *visit)
{
    void *m0;
    void *m1;
    void *m3;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        EgoChrDrawLocal *draw = (EgoChrDrawLocal *)visit->cur;
        Ch_DrawMainSituation(draw->situation);
        if (draw->flags & 1) {
            m0 = draw->object;
            ego_obj_detach(&m0);
            m1 = draw->object;
            ego_obj_restore(&m1);
            ego_node_detach(&draw->node);
            m3 = draw;
            EgoChrDraw_free(&m3);
        }
    }
}
