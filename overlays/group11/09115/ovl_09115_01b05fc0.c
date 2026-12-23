#include "script.h"

typedef struct {
    EgoTask *task;
    void (*callback)(OrbitTask *);
    OrbitWork *work;
} StartOrbit;

typedef struct {
    EgoTaskTag *queue;
    EgoTask *task;
} QueueOrbit;

extern EgoTaskTag D_01B00A70;
extern EgoNode D_01B00A88;

void EgoTask_init(StartOrbit *);
void EgoTaskTag_push_back(QueueOrbit *);

void aerospark_orbit_streams_start(OrbitWork *work, const float *end, const float *start)
{
    union {
        StartOrbit init;
        QueueOrbit enqueue;
        OrbitInitCommand orbit;
    } args;

    args.init.task = &work->task;
    args.init.callback = aerospark_orbit_streams_task;
    args.init.work = work;
    EgoTask_init(&args.init);

    args.enqueue.queue = &D_01B00A70;
    args.enqueue.task = &work->task;
    EgoTaskTag_push_back(&args.enqueue);

    args.orbit.node = &D_01B04BF0;
    args.orbit.parent = &D_01B00A88;
    args.orbit.end = end;
    args.orbit.start = start;
    EgoCirLine_init(&args.orbit);

    work->frames = 0;
    work->state = 0;
}
