/* Effect 09089: tear and water ripples of an event scene with Tidus and Yuna; its log strings call them s1_tear and
 * s1_hamon. This init loads the particles and sets up four timed lists: two tears on a bone of Yuna, one ripple at a
 * fixed place, and ripples under both characters. spring_effect_draw starts and stops the lists by the effect flags 0
 * to 4 of the event script; flag 3 ends the effect. */
#include "shared/particle/particle_scene_setup.h"
extern u8 g_hamon_effect_timeline[];
extern u8 g_tear_effect_timeline[];
extern u8 g_tear2_effect_timeline[];
extern u8 g_hamon2_effect_timeline[];
extern void *g_yuna_chr;
extern void *g_tidus_chr;
extern u8 g_hamon_tt_scene[];
extern u8 g_tear_tt_scene[];
extern u8 g_tear2_tt_scene[];
extern u8 g_hamon2_tt_scene[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_yuna[];

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(const char *);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int spring_effect_init(int arg)
{
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(arg);
    timed_effect_ring_init(g_hamon_tt_scene, g_hamon_effect_timeline, 1);
    timed_effect_ring_init(g_tear_tt_scene, g_tear_effect_timeline, 1);
    timed_effect_ring_init(g_tear2_tt_scene, g_tear2_effect_timeline, 1);
    timed_effect_ring_init(g_hamon2_tt_scene, g_hamon2_effect_timeline, 2);
    g_yuna_chr = AtelGetCharHandleFromBindPC2(1);
    if (g_yuna_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
    }
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
    }
    return 1;
}
