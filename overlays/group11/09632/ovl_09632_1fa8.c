#include "color_track.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x8];
    float vecD0[4];
} Sub980;

typedef struct {
    u8 pad00[0x980];
    Sub980 sub980;
    u8 padA60[0x1B0];
    float vecC10[4];
    ColorTrack subC20;
    u8 padCC0[0x148];
    float fE08;
} Ovl09632State_1fa8;

extern u8 g_particle_mgr[];
extern Ovl09632State_1fa8 *g_scene_work;

extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_color_flash_start(void *, int);
extern void yiSetBackColor(int *);

void yojimbo_summon_portal_open_start(void)
{
    int arr[4];
    Ovl09632State_1fa8 *s = g_scene_work;
    Sub980 *sub = &s->sub980;
    ColorTrack *c20;

    particle_mgr_start(g_particle_mgr, sub, 8, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(sub->vecD0, s->vecC10);

    sub->fC0 = -1.5707963705062866f;
    sub->fC4 = s->fE08;
    sub->vecD0[1] -= 30.0f;

    c20 = &s->subC20;
    c20->end[3] = 64;
    c20->delay = 130;
    c20->blend = 68;
    c20->start[3] = 0;
    c20->start[2] = 0;
    c20->start[1] = 0;
    c20->start[0] = 0;
    c20->end[0] = 0;
    c20->end[1] = 0;
    c20->end[2] = 0;
    c20->fix = 0;
    effect_color_flash_start(c20, 20);

    arr[0] = 0;
    arr[3] = 128;
    arr[1] = 0;
    arr[2] = 0;
    yiSetBackColor(arr);
}
