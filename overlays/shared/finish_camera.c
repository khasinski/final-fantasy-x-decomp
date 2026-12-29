#include "shared/battle/attack/paired_scene.h"
#include "shared/battle/resident_api.h"

typedef Scene9654 ZanmatoScene;
extern ZanmatoScene *g_scene;

int zanmato_is_unslicable_mode(void)
{
    return g_scene->mode == 0;
}

#include "zanmato_finish_camera_restore.inc.c"
