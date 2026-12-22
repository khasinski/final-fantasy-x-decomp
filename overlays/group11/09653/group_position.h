#ifndef FFX_09653_GROUP_POSITION_H
#define FFX_09653_GROUP_POSITION_H

#include "p6_node.h"
#ifndef TARGET_GROUP_HEIGHT_OFFSET
#define TARGET_GROUP_HEIGHT_OFFSET
#endif
#include "target_group.h"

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

extern GroupPosition D_01B06E00;
extern EgoNode D_01B00D20;
extern SceneVectorNode D_01B00A60;
extern SceneRotationNode D_01B07760[2];

#endif
