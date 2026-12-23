#include "controller.h"

extern void thors_hammer_short_caster_task(ActorTask *);
extern u8 g_sym_0ce8[];

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void g_fn_10990(void *);

void thors_hammer_uw_caster_start(ActorController *controller, EgoChr *actor)
{
    union {
        struct {
            ActorController *object;
            void (*callback)(ActorTask *);
            ActorController *work;
        } start;
        struct {
            void *parent;
            ActorController *child;
        } attach;
        struct {
            EgoChr *actor;
            int id;
        } animation;
    } msg;

    msg.start.object = controller;
    msg.start.callback = thors_hammer_short_caster_task;
    msg.start.work = controller;
    EgoTask_init(&msg.start);

    msg.attach.parent = g_sym_0ce8;
    msg.attach.child = controller;
    EgoTaskTag_push_back(&msg.attach);

    controller->actor = actor;
    msg.animation.actor = actor;
    msg.animation.id = 188;
    g_fn_10990(&msg.animation);

    controller->stateFrames = 0;
    controller->state = 0;
}
