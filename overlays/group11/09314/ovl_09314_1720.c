#include "scene.h"
#include "effect_script.h"
#include "externs.h"

extern void mana_beam_charge_sparks_task(P8Task *);
extern void mana_beam_hit_sparks_task(P8Task *);
extern ManaBeamHitEmitter g_hit_spark_emitters[];

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern s32 effect_target_get_chr_id(s32);
extern s32 effect_apply_damage(s32, s32);

void mana_beam_sync_caster_yaw(P8PObj *s0)
{
    s0->rot.v.y = effect_target_get_yaw(-1);
}

void mana_beam_start_charge_sparks(EffectScript *s0)
{
    P8Task *n = effect_task_alloc(mana_beam_charge_sparks_task);
    n->arg.value = s0->reg[0].number;
    effect_task_enqueue(n);
}

void mana_beam_apply_hit(EffectScript *s2)
{
    s32 s1 = s2->reg[0].number;
    ManaBeamHitEmitter *s0;
    P8Task *n;

    effect_apply_damage(effect_target_get_chr_id(s1), 0);
    {
        ManaBeamHitEmitter *tbl = g_hit_spark_emitters;
        s0 = &tbl[s1];
    }
    s0->targetIndex = s1;
    s0->framesLeft = s2->reg[1].number;
    n = effect_task_alloc(mana_beam_hit_sparks_task);
    n->arg.work = s0;
    effect_task_enqueue(n);
}

void mana_beam_face_target(EffectScript *a0)
{
    effect_caster_face_target(a0->reg[0].number, a0->reg[1].number, a0->reg[2].number);
}
