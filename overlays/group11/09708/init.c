#include "shared/particle/particle_scene_setup.h"

extern u8 g_effect_timeline;
extern u8 g_dive_effect_timeline;
extern struct Chr *g_tidus_chr;
extern struct Chr *g_yuna_chr;
extern u8 g_tt_scene;
extern u8 g_dive_tt_scene;
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_pc_yuna[];

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int macalania_spring1_effect_init(int effectId)
{
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(effectId);
    timed_effect_ring_init(&g_tt_scene, &g_effect_timeline, 9);
    timed_effect_ring_init(&g_dive_tt_scene, &g_dive_effect_timeline, 1);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    g_yuna_chr = AtelGetCharHandleFromBindPC2(1);
    if (g_yuna_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
    }
    return 1;
}
