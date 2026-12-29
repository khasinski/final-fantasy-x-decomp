#ifndef OVL_09609_SCENE_H
#define OVL_09609_SCENE_H

#include "shared/particle/trail/trail_flight.h"
#include "shared/script/effect_script.h"

/* Like TrailScene through yaw, followed by a script queue in this variant. */
typedef struct {
    P8PObj objects[40];
    P8Vec origin;             /* 0x2F80 */
    ColorTrack flash;         /* 0x2F90 */
    u8 pad3030[0x80];
    TrailGroup group;         /* 0x30B0 */
    TrailVolley volley;       /* 0x5C30 */
    BounceGroup bounce;       /* 0x8550 */
    TrailBurst burst;         /* 0xD770 */
    float yaw;                /* 0xEC00 */
    FlightSlot slots[4];
    FlightSlot *current;
    s32 count, next, state, done;
} ReelsScene;

extern ReelsScene *g_scene;
extern P8PppMgr g_particle_mgr;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(P8Task *);
extern void effect_task_enqueue(P8Task *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);

extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, s32);

#endif
