#include "shared/camera/scene_camera.h"

extern s32 g_active_camera_index;
extern SceneCamera g_scene_cameras[4];
extern char g_msg_illegal_camera_no[];
extern char g_kacam_file_name[];
extern int printf(char *, ...);
extern void effect_debug_error_screen(int, char *, int);

static inline SceneCamera *get_slot(int i)
{
    return &g_scene_cameras[i];
}

int effect_camera_set_active(int id)
{
#include "shared/camera/scene_camera_switch.inc.c"
}
