#include "externs.h"

extern void func_01B03150(EgoTaskCall *);

void func_01B03268(SceneTask09317 *a0, void *a1, s32 a2)
{
    union {
        EgoTaskInit init;
        EgoTaskArg enqueue;
    } args;

    args.init.obj = &a0->task;
    args.init.func = func_01B03150;
    args.init.context = a0;
    EgoTask_init(&args.init);

    args.enqueue.task = &D_01B00990;
    args.enqueue.link = &a0->task.link;
    EgoTaskTag_push_back(&args.enqueue);

    a0->w30 = a2;
    a0->p34 = a1;
    a0->state18 = 0;
}
