/* EE Battle-Effect Overlay: group 0x11, file 09572 (group_index 528)
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00CB8
 *
 * Effect scene: a shielding aura blinks on the target while its mesh alpha
 * pulses, then sparks burst upward and the target flashes twice.
 */
#include "rcef_overlay.h"

extern int D_01B00540[];
extern u8 D_01B00548[0x38];
extern u8 D_01B00CD0[8];
extern int D_01B00CC0; /* blink tick counter */

void func_01B00608(W3Task *t);
void func_01B00650(W3Task *t);
void func_01B00698(W3Task *t);
void func_01B00838(W3Task *t);
void func_01B00848(W3Task *t);
void func_01B00858(W3Task *t);
void func_01B00A20(W3Task *o);
void func_01B00AE8(W3Task *t);
void func_01B00B58(W3Task *t);
void func_01B00580(W3Task *t)
{
    Chr *chr = rcefGetChrHandle(D_00313CB0.caster);

    Ch_ModelSetAlpha(chr, 1, 1.0f);
    Ch_ModelSetHide(chr, 1, 0);
    D_01B00CC0 = 0;
    rcefTaskSetSeq(t, func_01B00608);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00608(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00650);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00650(W3Task *t)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&D_00313CB0, func_01B00AE8);
    rcefTaskSetSeqCont(t, func_01B00698);
}

void func_01B00698(W3Task *t)
{
    Chr *chr = rcefGetChrHandle(D_00313CB0.caster);
    RcefObj *o = (RcefObj *)t;

    if (D_01B00CC0 < 20) {
        if ((D_01B00CC0 & 7) == 0) {
            rcefMainCreateTask(&D_00313CB0, func_01B00858);
        }
    } else if (D_01B00CC0 < 70) {
        if (D_01B00CC0 % 5 == 0) {
            rcefMainCreateTask(&D_00313CB0, func_01B00858);
        }
    } else if (D_01B00CC0 % 3 == 0) {
        rcefMainCreateTask(&D_00313CB0, func_01B00858);
    }
    if (D_01B00CC0 >= 100) {
        if (D_01B00CC0 == 100) {
            rcefMainCreateTask(&D_00313CB0, func_01B00A20);
        }
        if (D_01B00CC0 < 120) {
            float v = (float)(D_01B00CC0 - 100) / 20.0f;

            Ch_ModelSetAlpha(chr, 1, 1.0f - v);
        } else {
            Ch_ModelSetHide(chr, 1, 1);
            rcefTaskSetSeq(t, func_01B00838);
            rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
        }
    }
    D_01B00CC0 = D_01B00CC0 + 1;
}

void func_01B00838(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00848);
}

void func_01B00848(W3Task *t)
{
    t->flags |= 4;
}
/* rising spark with a random jitter, spawned at the target */
void func_01B00858(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float dir[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float pos[3];
    float vel[3];
    float k = 4.656612873077393e-10f;
    float one = 1.0f;
    float h;
    int caster = D_00313CB0.caster;

    dir[0] = (float)func_002EFD78() * k * 2.0f - one;
    dir[1] = (float)func_002EFD78() * k * 2.0f - one;
    dir[2] = (float)func_002EFD78() * k * 2.0f - one;
    sceVu0Normalize(dir, dir);
    h = (float)func_002EFD78() * k * 20.0f + 10.0f;
    sceVu0ScaleVectorXYZ(pos, dir, h);
    sceVu0ScaleVectorXYZ(vel, dir, 0.1f);
    o->flagsBC |= 0x2000;
    rcefObjAttachChr(o, caster, 235);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0;
    o->rot[0] = 90.0f;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.75f;
    o->scale[1] = 0.75f;
    o->scale[2] = 0.75f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00848);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* target flash: bind to the caster's chr, tint, kick a spark */
void func_01B00A20(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    o->flagsBC |= 0x10;
    rcefObjAttachChr(o, caster, 235);
    o->pos[0] = 0;
    o->pos[1] = 15.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->rot[0] = -30.0f;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.65f;
    o->scale[1] = 0.65f;
    o->scale[2] = 0.65f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(&o->task, func_01B00848);
    rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
}

/* second flash on the same target (bigger, tinted red) */
void func_01B00AE8(W3Task *t)
{
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(t, func_01B00B58);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00B58(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    o->task.flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00CD0, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, D_01B00540, (struct HeapMgr *)D_01B00548);
    rcefMainCreateTask(&D_00313CB0, func_01B00580);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B00C98(void)
{
    return 0;
}

int func_01B00CA0(void)
{
    return 0;
}

int func_01B00CA8(void)
{
    return 0;
}

int func_01B00CB0(void)
{
    return 0;
}
