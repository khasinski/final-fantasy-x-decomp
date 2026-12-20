#include "p8_types.h"
#include "model_trail.h"
#include "externs.h"


void **func_01B067F8(void *a0, int a1);
void func_01B01CA8(ModelTrail *trail, TrailRes *resource);
void func_01B066D8(void *a0, void *a1);
void func_01B06268(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B05138(int a0, void *a1, void *a2);
P8Task *func_01B05F08(P8TaskFn);
void func_01B060D0(P8Task *);
void func_01B02D70(P8Task *);

void func_01B02D90(void)
{
    CompactFadeScene *scene = (CompactFadeScene *)D_01B0A1E0;
    void *s4;
    ModelTrail *trail;
    FadeActor *first;
    FadeActor *second;
    float ang;
    P8Task *t;
    int i;

    s4 = *func_01B067F8(D_01B0A0B8, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01CA8(trail, s4);
        trail->steps = 0x96;
        trail->spacing = 2.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    func_01B066D8(D_01B0A0B8, &scene->actors[1]);
    first = &scene->actors[6];
    func_01B06268(D_01B0A0B8, first, 6, 0, 0, 0, 0.3f);
    {
        u8 *dst = (u8 *)scene->actors[6].position;
        u8 *src = (u8 *)scene->origin;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
    }
    first->position[1] += -850.0f;
    first->rotation[1] = scene->set.yaw;
    first->scale[1] *= 1.5f;
    second = &scene->actors[7];
    func_01B06268(D_01B0A0B8, second, 7, 0, 0, 0, 0.075f);
    {
        u8 *dst = (u8 *)scene->actors[7].position;
        u8 *src = (u8 *)scene->origin;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
    }
    second->position[1] += -1070.0f;
    second->rotation[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1] - 1100.0f;
    ang = scene->set.yaw + 2.8274333f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    func_01B05138(-1, scene->model, scene->angles);
    INIT_TRAIL_LIGHTING(scene);
    scene->set.state = 1;
    scene->set.fadeFrames = 100;
    t = func_01B05F08(func_01B02D70);
    scene->set.drawTask = t;
    func_01B060D0(t);
}
