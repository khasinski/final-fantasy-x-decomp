/* 09047 starts a group effect by enqueuing its embedded EgoTask. */
#include "p6_character_group.h"
#include "externs.h"

extern void func_01B02BE8(EgoTaskCall *);
extern void func_01B0B8A8(EgoTaskInit *);
extern void func_01B0BCB0(EgoTaskArg *);

void func_01B02F38(EgoGroupEffect *eff)
{
    union {
        EgoTaskInit init;
        EgoTaskArg enqueue;
    } msg;

    msg.init.obj = &eff->task;
    msg.init.func = func_01B02BE8;
    msg.init.context = eff;
    func_01B0B8A8(&msg.init);

    msg.enqueue.task = &D_01B008A0;
    msg.enqueue.link = &eff->task.link;
    func_01B0BCB0(&msg.enqueue);

    eff->state = 0;
    eff->elapsed = eff->elapsed20 = 0.0f;
}
