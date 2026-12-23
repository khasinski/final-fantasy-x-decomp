#include "p6_pair.h"
#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoPairModes D_01B004E0[];

extern void MsEffectEndMotion(s32, s32);

void power_wave_parented_caster_task(EgoTaskCall *call) {
    EgoPair9693 *w = call->context;

    for (;;) {
        switch (w->common.state) {
        case 0:
            MsEffectSetMotion(w->common.actor->id, 178);
            w->common.state++;
            break;
        case 1:
            if (MsEffectCheckMotion(w->common.actor->id) != 0) {
                MsEffectSetMotion(w->common.actor->id, 179);

                ego_vec_init(&w->common.origin, &D_01B00978);
                w->common.origin.v.x = (w->common.side * 2.0f + -1.0f) * -12.0f;
                w->common.origin.v.y = 25.0f;
                w->common.origin.v.z = -4.0f;
                w->common.origin.v.w = 1.0f;
                ego_vec_init(&w->common.scale, &D_01B00978);
                w->common.scale.v.x = 1.0f;
                w->common.scale.v.y = 1.0f;
                w->common.scale.v.z = 1.0f;
                w->common.scale.v.w = 130.0f;
                ego_std_mat_init(&w->first, &D_01B00978, w->parent, &w->common.origin, &D_01B00720, &w->common.scale);
                ego_part_init(&w->firstEffect, &D_01B00998, &w->first, D_01B181CC, &D_01B181A0,
                              D_01B004E0[w->common.side].first);

                w->common.timer = 40;
                w->common.state++;
            }
            break;
        case 2:
            if (w->common.timer <= 0) {
                w->common.state = 10;
                continue;
            }
            break;
        case 10:
            ego_vec_init(&w->common.secondScale, &D_01B00978);
            w->common.secondScale.v.x = 1.0f;
            w->common.secondScale.v.y = 1.0f;
            w->common.secondScale.v.z = 1.0f;
            w->common.secondScale.v.w = 600.0f;
            ego_std_mat_init(&w->second, &D_01B00978, w->parent, w->common.secondOrigin, &D_01B00720,
                             &w->common.secondScale);
            ego_part_init(&w->secondEffect, &D_01B00998, &w->second, D_01B181CC, &D_01B181A0,
                          D_01B004E0[w->common.side].second);

            w->common.timer = 110;
            w->common.state++;
            break;
        case 11:
            if (w->common.timer <= 0) {
                w->common.state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(w->common.actor->id, 180);
            w->common.side = 0;
            w->common.state++;
            break;
        case 21:
            if (MsEffectCheckMotion(w->common.actor->id) != 0) {
                MsEffectEndMotion(w->common.actor->id, 0);
                ego_task_unlink(call->task);
                w->common.state = 20000;
            }
            break;
        }
        w->common.timer--;
        break;
    }
}
