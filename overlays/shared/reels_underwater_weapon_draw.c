#include "shared/draw/mdc_draw.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"

extern MdcHdr *g_weapon_mdc;

extern void *Sg_PacketGetPtr(void);
extern void *effect_caster_weapon_get_handle(void);
extern float Ch_GetDataScale(void *chr);
extern float Ch_GetScaleX(void *chr);
extern float Ch_GetScaleY(void *chr);
extern float Ch_GetScaleZ(void *chr);
extern void mtx_rot_zxy(float (*m)[4], void *rot);
extern void effect_copy_screen_camera_mtx(float (*m1)[4], float (*m2)[4]);
extern void effect_get_light_color_mtx(float (*m)[4]);
extern void effect_get_light_dir_mtx(float (*m)[4]);

#define BLITZ_WEAPON_DRAW blitz_weapon_draw_mdc_underwater
#define BLITZ_WEAPON_DRAW_FLAGS 0x21C
#include "families/wakka_overdrive/blitz_weapon_draw.inc.c"
