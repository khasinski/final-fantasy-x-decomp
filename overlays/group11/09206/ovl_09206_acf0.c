#include "effect_script.h"
#include "effect_camera.h"

void func_01B09BA0(u32 id);
EffectCamera *func_01B09BE8(int id);
void func_01B09D00(EffectCamera *slot, int sel, float *src, int count, int n);

EffectScriptWord *func_01B0ACF0(EffectScript *vm, EffectScriptWord *pc)
{
    func_01B09BA0(pc->cmd.arg);
    return pc + 1;
}

EffectScriptWord *func_01B0AD20(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    s->screenDepth = *pc[1].values;
    return pc + 2;
}

EffectScriptWord *func_01B0AD58(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref1.x = x;
    s->ref1.y = y;
    s->ref1.z = z;
    return pc + 2;
}

EffectScriptWord *func_01B0ADA8(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref0.x = x;
    s->ref0.y = y;
    s->ref0.z = z;
    return pc + 2;
}

EffectScriptWord *func_01B0ADF8(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    s->roll = *pc[1].values;
    return pc + 2;
}

EffectScriptWord *func_01B0AE30(EffectScript *vm, EffectScriptWord *pc)
{
    EffectCamera *s = func_01B09BE8(pc->cmd.arg);
    func_01B09D00(s, pc[1].value, pc[2].values, pc[3].value, pc[4].value);
    return pc + 5;
}
