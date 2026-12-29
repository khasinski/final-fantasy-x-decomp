#ifndef FFX_09653_GROUP_POSITION_H
#define FFX_09653_GROUP_POSITION_H

#include "shared/ego/node/node.h"
#ifndef TARGET_GROUP_HEIGHT_OFFSET
#define TARGET_GROUP_HEIGHT_OFFSET
#endif
#include "shared/ego/character/target_group.h"

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float position[4];
    TargetGroup *group;
    u8 pad34[12];
} GroupPosition;

typedef struct {
    GroupPosition *object;
    EgoNode *parent;
    TargetGroup *group;
} GroupPositionInit;

#endif
