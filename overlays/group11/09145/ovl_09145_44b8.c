/* Shared 09145-family color fade spawner (76 B). */

typedef struct {
    float r0, g0, b0;
    float r1, g1, b1;
    int t0, d0, t1, d1, id, d2;
    unsigned short flags;
} OvlFade_09145_44b8;
typedef struct { int pad[5]; void *arg; } OvlTask_09145_44b8;

extern OvlTask_09145_44b8 *effect_task_alloc(void *);
extern void effect_task_enqueue(OvlTask_09145_44b8 *);
extern void effect_target_shade_pulse_task(OvlTask_09145_44b8 *);

void effect_target_shade_pulse_start(OvlFade_09145_44b8 *f)
{
    OvlTask_09145_44b8 *t;

    f->flags = 0;
    f->r1 = 1.0f;
    f->g1 = 1.0f;
    f->b1 = 1.0f;
    t = effect_task_alloc((void *)effect_target_shade_pulse_task);
    t->arg = f;
    effect_task_enqueue(t);
}
