#ifndef FFX_EGO_VISIT_H
#define FFX_EGO_VISIT_H

#include "node.h"

/* The calls of a frame: run the tasks of a list, then visit a tree of nodes. See task_and_control_init.h for the argument blocks. */

extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

static __inline__ void ego_task_tag_run_tasks(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_run_tasks(&m);
}

/* `mark` is the number of the pass; nodes that carry it were visited already. */
static __inline__ void ego_ctrl_visit(EgoNode *node, u8 mark)
{
    struct { EgoNode *node; u8 done, mark; } m;
    m.node = node;
    m.mark = mark;
    EgoCtrl_visit(&m);
}

#endif
