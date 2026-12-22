#include "effect_script.h"
#include "effect_camera.h"

void effect_camera_set_active(u32 id);
EffectCamera *effect_camera_get_slot(int id);
void effect_camera_track_set_table(EffectCamera *slot, int sel, float *src, int count, int n);

EffectScriptWord *effect_script_op_camera_select(EffectScript *vm, EffectScriptWord *pc)
{
    effect_camera_set_active(pc->cmd.arg);
    return pc + 1;
}

EffectScriptWord *effect_script_op_camera_depth(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    s->screenDepth = *pc[1].values;
    return pc + 2;
}

EffectScriptWord *effect_script_op_camera_ref1(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref1.x = x;
    s->ref1.y = y;
    s->ref1.z = z;
    return pc + 2;
}

EffectScriptWord *effect_script_op_camera_ref0(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref0.x = x;
    s->ref0.y = y;
    s->ref0.z = z;
    return pc + 2;
}

EffectScriptWord *effect_script_op_camera_roll(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    s->roll = *pc[1].values;
    return pc + 2;
}

EffectScriptWord *effect_script_op_camera_track_table(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = effect_camera_get_slot(pc->cmd.arg);
    effect_camera_track_set_table(s, pc[1].value, pc[2].values, pc[3].value, pc[4].value);
    return pc + 5;
}
