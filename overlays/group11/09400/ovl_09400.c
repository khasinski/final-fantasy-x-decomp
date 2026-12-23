/* EE Battle-Effect Overlay: group 0x11, file 09400
 * Load base: 0x01B00000, .text: 0x01B00418..0x01B00D60 (24 functions)
 *
 * Wave of motes sweeping between the caster and the first target, followed by
 * damage-motion cues on the target.
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B003D8[];
extern u8 D_01B003E0[0x38];
extern int D_01B00D68;
extern u8 D_01B00D70[];
extern s32 g_RcefMainCaster;

float func_001A30E0_f(int chr_id) __asm__("rcefGetChrEyeHeight");
float func_001A3140_f(int chr_id) __asm__("rcefGetChrWidth");

void rcef_seq_ready0_wait_motion(W3Task *t);
void needles_seq_windup_motion_wait(W3Task *t);
void needles_seq_start_volley(W3Task *t);
void needles_seq_emit_2x60(W3Task *t);
void needles_seq_end_motion_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void needles_projectile_task_1k(W3Task *t);
void needles_spawn_hit_anime(W3Task *t);
void needles_hit_anime_task_small(W3Task *t);
void needles_dmg_delay_15f(W3Task *t);
void needles_dmg_hit_motion_1(W3Task *t);
void needles_dmg_hit_motion_2(W3Task *t);
void rcef_seq_apply_damage_finish(W3Task *t);

void needles_seq_wait_cue_idle(W3Task *t)
{
    D_01B00D68 = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, needles_seq_windup_motion_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void needles_seq_windup_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, needles_seq_start_volley);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void needles_seq_start_volley(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster, 179);
    rcefMainCreateTask(&D_00313CB0, needles_dmg_delay_15f);
    rcefPlaySe(0);
    rcefTaskSetSeqCont(t, needles_seq_emit_2x60);
}

void needles_seq_emit_2x60(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, needles_projectile_task_1k);
    rcefMainCreateTask(&D_00313CB0, needles_projectile_task_1k);
    if (++D_01B00D68 >= 60) {
        rcefTaskSetSeq(t, needles_seq_end_motion_wait);
    }
}

void needles_seq_end_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_motion(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void needles_projectile_task_1k(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float m1[16];
    float m2[16];
    float va[4];
    float vb[4];
    float d[4];
    int caster = D_00313CB0.caster;
    int tgt = D_00313CB0.targets[0];
    float a, b, lc, lt, hc, ht, x;
    float k;
    int ki;

    a = (float)func_002EFD78() * 4.656612873077393e-10f;
    b = (float)func_002EFD78() * 4.656612873077393e-10f;
    rcefGetChrMatrixOpt(caster, 0, m1);
    rcefGetChrMatrixOpt(tgt, 0, m2);
    lc = func_001A30E0_f(caster);
    lt = func_001A30E0_f(tgt);
    hc = func_001A3140_f(caster);
    ht = func_001A3140_f(tgt);
    va[3] = 1.0f;
    vb[3] = 1.0f;
    vb[2] = -ht;
    vb[0] = (a * ht + a * ht) - ht;
    va[0] = (a * hc + a * hc) - hc;
    va[1] = -b * lc;
    x = -hc;
    va[2] = x + x;
    vb[1] = -b * lt;
    sceVu0ApplyMatrix(va, m1, va);
    sceVu0ApplyMatrix(vb, m2, vb);
    VEC3_SUB(d, vb, va);
    k = 0.06666667f;
    VEC3_SCALE(d, d, k);
    ki = o->flagsBC | 0x2000;
    o->flagsBC = ki;
    o->pos[0] = va[0];
    o->pos[1] = va[1];
    o->pos[2] = va[2];
    o->vel[0] = d[0];
    o->vel[1] = d[1];
    o->vel[2] = d[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.01f;
    rcefObjSetupDraw(&D_00313CB0, o, 1);
    *((u8 *)o + 984) = 66;
    if (func_002EFD78() % 6 < 3) {
        rcefTaskSetSeq(t, needles_spawn_hit_anime);
        rcefTaskWait(t, 15);
    } else {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
        rcefTaskWait(t, 30);
    }
}

void needles_spawn_hit_anime(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, needles_hit_anime_task_small);
    t->flags |= 4;
}

void needles_hit_anime_task_small(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float m[16];
    float w[4];
    int tgt = D_00313CB0.targets[0];
    float l, h, x, y, ang, z;

    rcefGetChrMatrixOpt(tgt, 0, m);
    l = func_001A30E0_f(tgt);
    h = func_001A3140_f(tgt);
    x = (float)func_002EFD78() * 4.656612873077393e-10f;
    x = x * h;
    x = x + x;
    w[0] = x - h;
    y = (float)func_002EFD78() * 4.656612873077393e-10f;
    w[3] = 1.0f;
    w[2] = -h * 0.5f;
    w[1] = y * -l;
    sceVu0ApplyMatrix(w, m, w);
    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    z = (float)func_002EFD78() * 4.656612873077393e-10f * 0.05f + 0.05f;
    o->rot[2] = ang;
    o->flagsBC |= 0x4000;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = w[0];
    o->pos[1] = w[1];
    o->pos[2] = w[2];
    o->scale[2] = o->scale[1] = o->scale[0] = z;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void needles_dmg_delay_15f(W3Task *t)
{
    rcefTaskSetSeq(t, needles_dmg_hit_motion_1);
    rcefTaskWait(t, 15);
}

void needles_dmg_hit_motion_1(W3Task *t)
{
    MsDamageSetMotion(D_00313E50, 5, 1);
    rcefTaskSetSeq(t, needles_dmg_hit_motion_2);
    rcefTaskWait(t, 20);
}

void needles_dmg_hit_motion_2(W3Task *t)
{
    MsDamageSetMotion(D_00313E50, 5, 1);
    rcefTaskSetSeq(t, rcef_seq_apply_damage_finish);
    rcefTaskWait(t, 20);
}

void rcef_seq_apply_damage_finish(W3Task *t)
{
    rcefSetDamage(D_00313E50, 0);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00D70, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B003D8, (struct HeapMgr *)D_01B003E0);
    rcefMainCreateTask(&D_00313CB0, needles_seq_wait_cue_idle);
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

int func_01B00D40(void) { return 0; }
int func_01B00D48(void) { return 0; }
int func_01B00D50(void) { return 0; }
int func_01B00D58(void) { return 0; }
