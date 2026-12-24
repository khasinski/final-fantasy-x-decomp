#ifndef OVL_09609_SCENE_H
#define OVL_09609_SCENE_H

#include "trail_flight.h"
#include "effect_script.h"

typedef struct {
    s32 scriptIndex, count;
    u8 targets[32];
} FlightSlot;

typedef struct {
    BounceFlight items[4];
    int count, completed, finished;
} FinalVolley;

/* Like TrailScene through yaw, followed by a script queue in this variant. */
typedef struct {
    P8PObj objects[40];
    P8Vec origin;             /* 0x2F80 */
    TrailFlash flash;         /* 0x2F90 */
    TrailGroup group;         /* 0x30B0 */
    TrailVolley volley;       /* 0x5C30 */
    BounceGroup bounce;       /* 0x8550 */
    FinalVolley burst;        /* 0xD770 */
    float yaw;                /* 0xEC00 */
    FlightSlot slots[4];
    FlightSlot *current;
    s32 count, next, state, done;
} FlightScene;

extern FlightScene *g_scene;
extern P8PppMgr g_particle_mgr;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(P8Task *);
extern void effect_task_enqueue(P8Task *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);

extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, s32);

#endif
