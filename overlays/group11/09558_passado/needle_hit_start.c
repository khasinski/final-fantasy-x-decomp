#include "attack_objects.h"
#include "shared/battle/resident_api.h"

extern float MsGetChrWidth(int);
#ifdef FFX_EFFECT_JP
extern s32 g_passado_hit_motion_kinds[];
#endif

#ifdef FFX_EFFECT_JP
void passado_needle_hit_start(SecondaryEffect *s, EgoStdMat *target, EgoChr *targetChr, EgoIVec *rotation)
#else
/* `last` marks the last needle; it is not used. */
void passado_needle_hit_start(SecondaryEffect *s, EgoStdMat *target, EgoChr *targetChr, EgoIVec *rotation, s32 last)
#endif
{
#if !defined(FFX_EFFECT_EARLY) && !defined(FFX_EFFECT_JP)
    EgoFloat4 offset;
#endif
    float width;

    width = MsGetChrWidth(D_01B007C8);
    if (width > 20.0f) {
        width = 20.0f;
    }
    width *= 0.1f;

    ego_task_init(&s->task, passado_needle_hit_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    ego_vec_init(&s->origin, &D_01B00B98);
    ego_chr_get_optpos17(targetChr, &s->origin.v);
#if defined(FFX_EFFECT_EARLY) || defined(FFX_EFFECT_JP)
    s->origin.v.x += width * ((frnd() - 0.99f) * 14.0f + -7.0f);
    s->origin.v.y += width * ((frnd() - 0.99f) * 14.0f + -7.0f);
    s->origin.v.z -= width * ((frnd() - 0.99f) * 5.0f + 4.0f);
#else
    offset.x = width * ((frnd() - 0.99f) * 14.0f + -7.0f);
    offset.y = width * ((frnd() - 0.99f) * 14.0f + -7.0f);
    offset.z = width * ((frnd() - 0.99f) * 5.0f + 4.0f);
    offset.w = 0.0f;
    sceVu0ApplyMatrix(&offset, target->worldRotation, &offset);
    sceVu0AddVector(&s->origin.v, &s->origin.v, &offset);
#endif
    s->origin.v.w = 1.0f;
    ego_vec_init(&s->scale, &D_01B00B98);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = (frnd() - 0.99f) + 0.5f;
    ego_std_mat_init(&s->transform, &D_01B00B98, &D_01B00970, &s->origin, rotation, &s->scale);
    ego_part_init(&s->part, &D_01B00BB8, &s->transform, D_01B110FC, &D_01B110D0, 2);

#ifdef FFX_EFFECT_JP
    MsDamageSetMotion(D_01B007C8, g_passado_hit_motion_kinds[MsRnd() & 1], 1);
    MsSetDamage(D_01B007BC, D_01B007C8, 6);
#else
    MsSetDamage(D_01B007BC, D_01B007C8, 0);
#endif
    TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B007A8, 5, 0));
    s->target = target;
    s->state = 0;
}
