#include "shared/battle/overdrive/reels_scene_work.h"

#include "shared/battle/resident_api.h"
struct Chr;
extern float Ch_GetDataScale(struct Chr *chr);
extern struct Chr *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(void *);

void effect_caster_weapon_sync_pobj_mtx(P8PObj *obj) {
    struct Chr *chr = effect_caster_weapon_get_handle();
    float sc;

    Ch_ElemGetMatrix(chr, 0, obj->basis.matrix[0]);
    sc = 1000.0f / Ch_GetDataScale(chr);
    sceVu0ScaleVectorXYZ(obj->basis.matrix[0], obj->basis.matrix[0], sc);
    sceVu0ScaleVectorXYZ(obj->basis.matrix[1], obj->basis.matrix[1], sc);
    sceVu0ScaleVectorXYZ(obj->basis.matrix[2], obj->basis.matrix[2], sc);
    effect_caster_weapon_get_pos(obj->trans.f);
}
