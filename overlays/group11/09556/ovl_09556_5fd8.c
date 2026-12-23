#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int w18;
    u8 pad1C[0x34];
    int w50;
} Obj5FD8;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
} Msg3_09556_5fd8;

extern u8 D_01B008D0[];
extern void razzia_scene_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void razzia_scene_start(Obj5FD8 *o)
{
    Msg3_09556_5fd8 m;
    m.p0 = o;
    m.p4 = (void *)razzia_scene_task;
    m.p8 = o;
    EgoTask_init(&m);
    m.p0 = D_01B008D0;
    m.p4 = o;
    EgoTaskTag_push_back(&m);
    o->w50 = 0;
    o->w18 = 0;
}
