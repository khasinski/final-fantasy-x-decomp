#include "common.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x3C];
    void *fn104;
    u8 pad108[0x3278];
    float f3380;
} Ovl09476Work_1490;

extern u8 wakizashi_track_sword_bone[];
extern u8 g_particle_mgr[];
extern Ovl09476Work_1490 *g_scene;

extern void particle_mgr_start(void *, void *, int, int, float, int, int);

void wakizashi_sword_glint_start(void)
{
    Ovl09476Work_1490 *s0 = g_scene;

    particle_mgr_start(g_particle_mgr, s0, 0, 0, 0.01f, 0, 0);
    s0->fC4 = s0->f3380;
    s0->fn104 = wakizashi_track_sword_bone;
}
