#include "shared/ego/node/short_visit.h"
#include "shared/ego/node/children.h"
#include "group_position.h"

typedef struct {
    TargetGroup *group;
    float *result;
    const float *origin;
} CenterCommand;

extern float g_01b00a50[4];
extern void EgoTgts_get_center(CenterCommand *);

/* Follows the center of a target group. */
void EgoGrpPos_visit(EgoShortVisit *visit)
{
    EgoShortVisit groupVisit;
    CenterCommand command;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        GroupPosition *self = (GroupPosition *)visit->cur;
        if (self->group != 0) {
            groupVisit.cur = &self->group->node;
            groupVisit.mark = visit->mark;
            EgoVisitShortNode(groupVisit.cur, &groupVisit);
            command.group = self->group;
            command.result = self->position;
            command.origin = g_01b00a50;
            EgoTgts_get_center(&command);
            self->position[3] = 1.0f;
        }
    }
}

void EgoGrpPos_push_front(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoGrpPos_detach(GroupPosition **position)
{
    EgoDetachChild(&(*position)->node);
}
