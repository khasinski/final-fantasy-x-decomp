#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
} ObjC4;

typedef struct {
    u8 pad00[0x2C];
    s32 w2C;
    s32 w30;
    s32 w34;
} Arg2C;

typedef struct {
    u8 pad00[0x14];
    union {
        void *p;
        s32 i;
    } p14;
} Node14;

typedef struct {
    s32 w00;
    s32 w04;
} Pair8_09314_1720;

extern u8 mana_beam_charge_sparks_task[];
extern u8 mana_beam_hit_sparks_task[];
extern Pair8_09314_1720 g_hit_spark_emitters[];

extern Node14 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern s32 effect_target_get_chr_id(s32);
extern s32 effect_apply_damage(s32, s32);

void mana_beam_sync_caster_yaw(ObjC4 *s0)
{
    s0->fC4 = effect_target_get_yaw(-1);
}

void mana_beam_start_charge_sparks(Arg2C *s0)
{
    Node14 *n = effect_task_alloc(mana_beam_charge_sparks_task);
    n->p14.i = s0->w2C;
    effect_task_enqueue(n);
}

void mana_beam_apply_hit(Arg2C *s2)
{
    s32 s1 = s2->w2C;
    Pair8_09314_1720 *s0;
    Node14 *n;

    effect_apply_damage(effect_target_get_chr_id(s1), 0);
    {
        Pair8_09314_1720 *tbl = g_hit_spark_emitters;
        s0 = &tbl[s1];
    }
    s0->w00 = s1;
    s0->w04 = s2->w30;
    n = effect_task_alloc(mana_beam_hit_sparks_task);
    n->p14.p = s0;
    effect_task_enqueue(n);
}

void mana_beam_face_target(Arg2C *a0)
{
    effect_caster_face_target(a0->w2C, a0->w30, a0->w34);
}
