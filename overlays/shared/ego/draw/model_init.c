#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoOmd *node;
    EgoNode *parent;
    EgoStdMat *transform;
    void *mesh;
} EgoOmdInit;

extern void EgoNode_attach(EgoOmdInit *);

void EgoOmd_init_base(register EgoOmdInit *msg)
{
    EgoOmd *model = msg->node;
    EgoNode_attach(msg);
    model->transform = msg->transform;
    model->mesh = msg->mesh;
    *(u32 *)&model->red = 0x80808080;   /* all four, unchanged */
}
