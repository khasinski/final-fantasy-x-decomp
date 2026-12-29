#include "ffx/model_work.h"
#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shared/draw/mdc_draw.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/script/opus/lists_draw.h"
extern float Ch_GetDataScale(void *);
typedef float Mtx4[4][4];

extern float Ch_GetScaleX(void *);
extern float Ch_GetScaleY(void *);
extern float Ch_GetScaleZ(void *);
extern void mtx_rot_zxy(Mtx4, void *);
extern void effect_copy_screen_camera_mtx(Mtx4, Mtx4);
extern void effect_get_light_color_mtx(Mtx4);
extern void effect_get_light_dir_mtx(Mtx4);

#define BLITZ_WEAPON_DRAW blitz_weapon_draw_mdc
#define BLITZ_WEAPON_DRAW_FLAGS 0x1C
#include "blitz_weapon_draw.inc.c"
