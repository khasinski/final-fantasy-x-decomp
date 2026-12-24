/* EE Battle-Effect Overlay: group 0x11, file 09573
 * Load base: 0x01B00000, .text: 0x01B006C0..0x01B01130 (25 functions)
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern int g_dissolve_frame;  /* frame counter */
extern int *g_caster_rcef_chr; /* screen-effect object */
extern int g_caster_id;  /* caster */
extern struct Chr *g_caster_chr;  /* caster chr handle */
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcefMainColorUpdate(void);
void rcefColorSetManual(int a0);
void *rcefChrAlloc(void);
void rcefChrDelete(void *obj);
void rcefChrNew(void *obj, int a1, int a2, int a3);
void rcefChrDraw(void *obj);
void Ch_EffectSetEffectLevel(struct Chr *h, int a1);
struct Chr;
void op_et_bindeff_off_signal(struct Chr *chr);
int MsSetChrVisible(int chr, int a1);
void MsEffectEndMotion(int chr, int a1);

void rcef_seq_ready0_wait_motion(W3Task *t);
void boss_death_seq_start_dissolve(W3Task *t);
void rcef_seq_wait_only_task(W3Task *t);
void rcef_seq_restore_color_wait(W3Task *t);
void boss_death_seq_hide_and_end_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void boss_death_ground_burst_par_task(W3Task *t);
void boss_death_outward_spark_par_task(W3Task *t);
void boss_death_aura_par_task(W3Task *t);
void boss_death_motion_74_wait(W3Task *t);
void boss_death_motion_75_finish(W3Task *t);
void boss_death_chr_dissolve_init(W3Task *t);
void boss_death_chr_dissolve_sparks(W3Task *t);
void boss_death_chr_dissolve_pause(W3Task *t);
void boss_death_chr_dissolve_fade_out(W3Task *t);

void boss_death_seq_init_wait_cue(W3Task *t)
{
    int caster = g_RcefMainCaster;
    struct Chr *h;

    g_caster_id = caster;
    h = rcefGetChrHandle(caster);
    g_caster_chr = h;
    Ch_ModelSetHide(h, 0, 0);
    Ch_ModelSetHide(g_caster_chr, 1, 1);
    Ch_ModelSetHide(g_caster_chr, 2, 0);
    g_dissolve_frame = 0;
    g_caster_rcef_chr = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, boss_death_seq_start_dissolve);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void boss_death_seq_start_dissolve(W3Task *t)
{
    rcefPlaySe(0);
    op_et_bindeff_off_signal(g_caster_chr);
    Ch_EffectSetEffectLevel(g_caster_chr, 0);
    rcefMainCreateTask(&g_RcefMainCtx, boss_death_motion_74_wait);
    rcefMainCreateTask(&g_RcefMainCtx, boss_death_chr_dissolve_init);
    rcefTaskSetSeq(t, rcef_seq_wait_only_task);
}

void rcef_seq_wait_only_task(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_restore_color_wait);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_restore_color_wait(W3Task *t)
{
    rcefColorSwap();
    rcefTaskSetSeq(t, boss_death_seq_hide_and_end_motion);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void boss_death_seq_hide_and_end_motion(W3Task *t)
{
    int caster = g_RcefMainCaster;

    MsSetChrVisibleAppear(caster, 0);
    MsEffectEndMotion(caster, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void boss_death_ground_burst_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 0);
    o->pos[0] = 0;
    o->pos[1] = -0.1f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void boss_death_outward_spark_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float d[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float q[4];
    float k = 4.656612873077393e-10f;
    float one = 1.0f;
    float s;
    float h;
    int caster = g_RcefMainCtx.caster;

    d[0] = (float)rand() * k * 2.0f - one;
    d[1] = -((float)rand() * k) * 0.5f - 0.5;
    d[2] = (float)rand() * k * 2.0f - one;
    sceVu0Normalize(d, d);
    sceVu0ScaleVectorXYZ(q, d, 0.001f);
    h = (float)rand() * k * 5.0f + 20.0f;
    sceVu0ScaleVectorXYZ(d, d, h);
    d[1] = d[1] * 0.8f;
    d[2] = d[2] * 1.8f;
    s = (float)rand() * k * 0.15f + 0.1f;
    o->flagsBC |= 0x2000;
    rcefObjAttachChrOpt(o, caster, 0);
    o->scale[0] = s;
    o->scale[1] = s;
    o->scale[2] = s;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = d[0];
    o->pos[1] = d[1];
    o->pos[2] = d[2];
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->rot[0] = 90.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void boss_death_aura_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 0);
    o->pos[0] = 0;
    o->pos[1] = -10.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.3f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void boss_death_motion_74_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 74);
    rcefTaskSetSeq(t, boss_death_motion_75_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void boss_death_motion_75_finish(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 75);
    t->flags |= 4;
}

void boss_death_chr_dissolve_init(W3Task *t)
{
    void *o = rcefChrAlloc();

    g_caster_rcef_chr = o;
    rcefChrNew(o, g_caster_id, 1, 1);
    rcefColorSet(0, 0, 0, 64, 15);
    rcefColorSetManual(1);
    rcefTaskSetSeq(t, boss_death_chr_dissolve_sparks);
}

void boss_death_chr_dissolve_sparks(W3Task *t)
{
    int n;

    n = ++g_dissolve_frame;
    if (n < 150) {
        if (n < 75) {
            if (n % 12 == 0) {
                rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
            }
        } else if ((n & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
        }
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, boss_death_ground_burst_par_task);
        g_dissolve_frame = 0;
        rcefTaskSetSeq(t, boss_death_chr_dissolve_pause);
    }
    rcefMainColorUpdate();
    rcefChrDraw(g_caster_rcef_chr);
}

void boss_death_chr_dissolve_pause(W3Task *t)
{
    g_dissolve_frame = g_dissolve_frame + 1;
    if (g_dissolve_frame >= 5) {
        g_caster_rcef_chr[4] &= ~8;
        g_dissolve_frame = 0;
        rcefTaskSetSeq(t, boss_death_chr_dissolve_fade_out);
    }
    rcefMainColorUpdate();
    rcefChrDraw(g_caster_rcef_chr);
}

void boss_death_chr_dissolve_fade_out(W3Task *t)
{
    if (g_dissolve_frame < 50) {
        if ((g_dissolve_frame & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
        }
    }
    ((u8 *)g_caster_rcef_chr)[0x2B] = (130 - g_dissolve_frame) * 128 / 130;
    if (g_dissolve_frame != 130) {
        rcefMainColorUpdate();
    }
    rcefChrDraw(g_caster_rcef_chr);
    g_dissolve_frame = g_dissolve_frame + 1;
    if (g_dissolve_frame > 130) {
        rcefSetDamage(g_caster_id, 10);
        MsSetChrVisible(g_caster_id, 0);
        rcefChrDelete(g_caster_rcef_chr);
        rcefColorSetManual(0);
        t->flags |= 4;
        g_caster_rcef_chr = 0;
    }
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, boss_death_seq_init_wait_cue);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_callback14_stub(void) { return 0; }
int rcef_ovl_callback18_stub(void) { return 0; }
int rcef_ovl_callback3c_stub(void) { return 0; }
int rcef_ovl_callback20_stub(void) { return 0; }
