#ifndef OVL_09688_SCENE_H
#define OVL_09688_SCENE_H

#include "color_track.h"
#include "p8_types.h"
#include "effect_script.h"
#include "trail_flight.h"

typedef struct {
    TrailFlight items[16];
    s32 delay, next, mode, count, completed, finished;
} BurstGroup;

typedef struct {
    P8PObj items[39];
    float origin[4];
    ColorTrack flash;
    u8 pad2F00[0x80];
    TrailGroup elem;     /* 0x2F80 */
    TrailVolley status;  /* 0x5B00 */
    BurstGroup attack;   /* 0x8420 */
    TrailBurst aurochs;  /* 0xD640 */
    float heading;     /* 0xEAD0 */
    FlightSlot slots[4];
    FlightSlot *cur_slot;
    s32 num_slots, slot_idx, state, done;
} Scene9688;

extern Scene9688 *g_scene;
extern P8PppMgr g_particle_mgr;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(P8Task *);
extern void effect_task_enqueue(P8Task *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern s32 particle_mgr_update(P8PppMgr *, s32);
extern int particle_mgr_free(P8PppMgr *, P8PObj *);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, s32);

#endif
