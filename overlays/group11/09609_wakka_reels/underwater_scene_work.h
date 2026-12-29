#ifndef OVL_09688_SCENE_H
#define OVL_09688_SCENE_H

#include "shared/color/color_track.h"
#include "shared/battle/effect_types.h"
#include "shared/script/effect_script.h"
#include "shared/particle/trail/trail_flight.h"

typedef struct {
    P8PObj objects[39];
    float origin[4];
    ColorTrack flash;
    u8 pad2F00[0x80];
    TrailGroup group;     /* 0x2F80 */
    TrailVolley volley;  /* 0x5B00 */
    BounceGroup bounce;  /* 0x8420 */
    TrailBurst burst;  /* 0xD640 */
    float yaw;     /* 0xEAD0 */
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
extern s32 particle_mgr_update(P8PppMgr *, void *);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, s32);

#endif
