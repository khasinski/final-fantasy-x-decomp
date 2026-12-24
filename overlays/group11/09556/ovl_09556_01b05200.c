#include "razzia.h"
#include "ovl_resident.h"
#include "externs.h"

extern void razzia_slash_arc_task(EgoTaskCall *);
extern void EgoMovMat_init(void *);

static __inline__ void call_EgoMovMat_init(RazziaSpan *obj, EgoNode *parent, EgoVec *start, EgoVec *width, EgoVec *end,
                                           int horizontal)
{
    struct { RazziaSpan *obj; EgoNode *parent; EgoVec *start, *width, *end; int horizontal; } m;
    m.obj = obj;
    m.parent = parent;
    m.start = start;
    m.width = width;
    m.end = end;
    m.horizontal = horizontal;
    EgoMovMat_init(&m);
}

/* Slash from the side of Sandy (`side` 0 or 1) to the point `end` on the target. */
void razzia_slash_arc_start(RazziaSlashArc *o, EgoStdMat *from, EgoVec *end, int side, int targetFlying)
{
    EgoFloat4 offset;

    ego_task_init(&o->task, razzia_slash_arc_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->groundStart, &g_scene_root);
    offset.x = (1 - side * 2) * 1500.0f;
    offset.y = 0.0f;
    offset.z = -1500.0f;
    offset.w = 1.0f;
    sceVu0ApplyMatrix(&o->groundStart.v, from->mA0, &offset);
    /* The original changes `start` here, which is not set before the copy below. */
    o->start.v.y -= 0.2f;

    ego_vec_init(&o->start, &g_scene_root);
    sceVu0CopyVector(&o->start.v, &o->groundStart.v);
    o->start.v.y -= targetFlying * 10.0f;

    ego_vec_init(&o->width, &g_scene_root);
    o->width.v.x = (1.0f - side * 2.0f) * 0.82f;
    o->width.v.y = 0.4f;
    o->width.v.z = -0.5f;
    o->width.v.w = 1.0f;

    call_EgoMovMat_init(&o->span, &g_scene_root, &o->start, &o->width, end, 0);
    call_EgoMovMat_init(&o->groundSpan, &g_scene_root, &o->groundStart, &o->width, end, 1);

    o->state = 0;
    o->targetFlying = targetFlying;
    o->delay = (1 - side) * 10;
    o->timer = (1 - side) * 11 + 10;
    o->height = end->v.y - from->mA0[3].y;
}
