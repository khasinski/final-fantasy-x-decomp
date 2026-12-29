#define SAMPLE_PARTICLE_POSITION ego_particle_sample_position
#include "shared/particle/path/particle_tracker_update.h"
#include "shared/ego/node/attach.h"
#include "shared/ego/node/children.h"
#include "group_position.h"

extern EgoClass g_ego_grp_pos_class; /* EgoGrpPos */

void EgoThLine_visit(EgoIter *visit)
{
    UpdateParticleTracker(visit);
}

void EgoThLine_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoThLine_detach(ParticleTracker **tracker)
{
    EgoDetachChild(&(*tracker)->node);
}

void EgoGrpPos_init(GroupPositionInit *init)
{
    EgoLinkChild(&init->object->node, init->parent);
    init->object->group = init->group;
    init->object->node.klass = &g_ego_grp_pos_class;
}

void EgoGrpPos_free(void)
{
}
