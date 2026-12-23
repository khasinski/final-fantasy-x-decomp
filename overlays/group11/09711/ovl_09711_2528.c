#include "scene_camera.h"

extern s32 D_01B0B420;
extern SceneCamera D_01B0B430[4];
extern char D_01B0AE30[];
extern char D_01B0AE10[];
extern int func_002EF240(char *, ...);
extern void effect_debug_error_screen(int, char *, int);

static inline SceneCamera *get_slot(int i)
{
    return &D_01B0B430[i];
}

int effect_camera_set_active(int id)
{
#include "shared/func_01B02528_09563_body.inc.c"
}
