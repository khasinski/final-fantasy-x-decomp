#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

void rcefGetChrPosOpt(int chr_id, int idx, float *out);

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

void mortar_smoke_trail_emitter_task(W3Task *task);
void rcef_seq_task_finish(W3Task *task);

/* Launch the effect from caster joint 6 toward the average target position. */
void mortar_shell_arc_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float p[4];
    float c[4];
    float a[4];
    float g[4];
    float tmp[4];
    float m[20];
    float kf;
    float z;
    /* DEBT(REG): Keep h in $f2 for the assignment from 0.1f. */
    register float h __asm__("$f2");
    float thirty;
    int n = 60;
    int i;
    int clear;
    int caster = g_RcefMainCtx.caster;

    rcefGetChrPosOpt(caster, 6, p);
    rcefGetChrMatrixOpt(caster, 6, m);
    kf = -150.0f;
    VEC3_SCALE(tmp, m + 8, kf);
    VEC3_ADD(p, p, tmp);
    kf = 20.0f;
    VEC3_SCALE(tmp, m + 4, kf);
    VEC3_ADD(p, p, tmp);
    z = 0.0f;
    c[3] = z;
    c[2] = z;
    c[1] = z;
    c[0] = z;
    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefGetChrPosOpt(g_RcefMainCtx.targets[i], 0, tmp);
        VEC3_ADD(c, c, tmp);
    }
    VEC3_SCALE(c, c, 1.0f / (float)g_RcefMainCtx.target_count);
    VEC3_SUB(a, c, p);
    /* The original keeps this zero in s7 across the effect setup calls. */
    /* DEBT(FAKE): Handwritten template uses move to control the emitted instructions. */
    OVL_MOVE_ZERO(clear);
    VEC3_SCALE(a, a, 1.0f / (float)n);
    h = 0.1f;
    thirty = 30.0f;
    /* DEBT(ORDER): Keep h, thirty live across this point. */
    __asm__("" : "+f"(thirty));
    g[0] = 0;
    g[1] = h;
    a[1] -= thirty * h;
    g[2] = 0;
    g[3] = 0;
    rcefMainCreateTask(&g_RcefMainCtx, mortar_smoke_trail_emitter_task);
    obj->pos[0] = p[0];
    obj->pos[1] = p[1];
    obj->pos[2] = p[2];
    obj->vel[0] = a[0];
    obj->vel[1] = a[1];
    obj->vel[2] = a[2];
    obj->acc[0] = g[0];
    obj->acc[1] = g[1];
    obj->acc[2] = g[2];
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->acc[3] = 0;
    obj->scale[3] = 0;
    obj->scale[0] = 0.26f;
    obj->scale[1] = 0.26f;
    obj->scale[2] = 0.26f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    {
        /* DEBT(REG): Keep held in $23 for the value clear. */
        register int held __asm__("$23") = clear;
        /* DEBT(ORDER): Require held at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(held));
    }
    rcefTaskWait(task, 54);
}
