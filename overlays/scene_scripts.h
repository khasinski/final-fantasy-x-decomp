#ifndef FFX_SCENE_SCRIPTS_H
#define FFX_SCENE_SCRIPTS_H

#include "effect_script.h"

extern u8 *g_shape_packet_buf;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);

/* One frame of the two scripts of a scene. Returns nonzero when the scene script has ended. */
static __inline__ s32 run_scene_scripts(void)
{
    s32 done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    done = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    return done;
}

#endif
