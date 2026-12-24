#include "blur_track.h"
#include "common.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x3C];
    void (*fn104)(void);
    u8 pad108[0x1C];
    u16 h124;
    u8 pad126[0xA];
} Item33f0;

typedef struct {
    Item33f0 items[8];
    u8 pad980[0x5300];
    BlurTrack blur;
    u8 pad5C9C[0x5DC];
    float f6278;
    u8 pad627C[0x30];
    s32 idx;
} State33f0;

extern State33f0 *g_scene_work;
extern u8 g_particle_mgr[];
extern void diamond_dust_track_hand_pos(void);
extern void particle_mgr_start(void *, void *, s32, float, s32, s32, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);

void diamond_dust_hand_charge_start(void)
{
    State33f0 *s = g_scene_work;
    Item33f0 *obj = &s->items[2];
    Item33f0 *cur;
    BlurTrack *p;

    particle_mgr_start(g_particle_mgr, obj, 2, 0.11f, 0, 0, 0);
    {
        void (*fn)(void) = diamond_dust_track_hand_pos;
        s32 v80 = 0x50;
        s32 v20 = 0x14;
        cur = &s->items[s->idx];
        obj->fn104 = fn;
        obj->fC4 = *(float *)&s->f6278;
        p = &s->blur;
        p->onFinish = 0;
        p->start = v80;
        p->end = v20;
        p->delay = 0;
        cur->h124 |= 1;
        effect_screen_blur_start(p, 0x3C);
    }
}
