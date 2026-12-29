#include "shared/ego/ego.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/effect_scheduler.h"

typedef struct {
    s32 x, y, z;
} MotionVector_09230_3610;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    MotionVector_09230_3610 position;
    u8 pad2C[4];
    MotionVector_09230_3610 velocity;
    MotionVector_09230_3610 acceleration;
} EgoSpinVec;

void EgoSpinVec_visit(EgoShortVisit *arg)
{
    EgoVisitShortChildren(arg);
    if (arg->done & 1) {
        EgoSpinVec *o = (EgoSpinVec *)arg->cur;
        o->velocity.x += o->acceleration.x;
        o->velocity.y += o->acceleration.y;
        o->velocity.z += o->acceleration.z;
        o->position.x += o->velocity.x;
        o->position.y += o->velocity.y;
        o->position.z += o->velocity.z;
    }
}
