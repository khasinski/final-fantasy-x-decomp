/* Effect 09573 (Death): the caster itself dies and fades away. RCEF tasks play its last motions, darken the screen
 * and draw a copy of its model, while particles appear around it more and more often. After 150 frames a burst starts
 * at its feet, then the copy fades out within 130 frames. At the end the damage of the command is applied to the
 * caster and it stays invisible. */
/* Overlay 09573, death of a boss: the model gives off sparks, turns transparent and disappears. */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "ffx/model_draw_types.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern int g_dissolve_frame;
extern int *g_caster_rcef_chr; /* model of the caster, drawn by this effect (rcefChrInit) */
extern int g_caster_id;
extern struct Chr *g_caster_chr;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

/* How the model is drawn, 0x10 behind its start (RcefObj100 of rcefBattle.c). */
#define CASTER_DRAW (&((OpMdDrawBlock *)(g_caster_rcef_chr + 4))->request)
#define FADE_OUT_FRAMES 130

void rcefMainColorUpdate(void);
void rcefColorSetManual(int enabled);
void *rcefChrAlloc(void);
void rcefChrDelete(void *obj);
void rcefChrNew(void *obj, int id, int mode, int skipHidden);
void rcefChrDraw(void *obj);
void Ch_EffectSetEffectLevel(struct Chr *h, int level);
struct Chr;
void op_et_bindeff_off_signal(struct Chr *chr);
int MsSetChrVisible(int chr, int visible);
void MsEffectEndMotion(int chr, int motion);

void rcef_seq_ready0_wait_motion(W3Task *task);
void boss_death_seq_start_dissolve(W3Task *task);
void rcef_seq_wait_only_task(W3Task *task);
void rcef_seq_restore_color_wait(W3Task *task);
void boss_death_seq_hide_and_end_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void boss_death_ground_burst_par_task(W3Task *task);
void boss_death_outward_spark_par_task(W3Task *task);
void boss_death_aura_par_task(W3Task *task);
void boss_death_motion_74_wait(W3Task *task);
void boss_death_motion_75_finish(W3Task *task);
void boss_death_chr_dissolve_init(W3Task *task);
void boss_death_chr_dissolve_sparks(W3Task *task);
void boss_death_chr_dissolve_pause(W3Task *task);
void boss_death_chr_dissolve_fade_out(W3Task *task);

void boss_death_seq_init_wait_cue(W3Task *task)
{
    int caster = g_RcefMainCaster;
    struct Chr *chr;

    g_caster_id = caster;
    chr = rcefGetChrHandle(caster);
    g_caster_chr = chr;
    Ch_ModelSetHide(chr, 0, 0);
    Ch_ModelSetHide(g_caster_chr, 1, 1);
    Ch_ModelSetHide(g_caster_chr, 2, 0);
    g_dissolve_frame = 0;
    g_caster_rcef_chr = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, boss_death_seq_start_dissolve);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void boss_death_seq_start_dissolve(W3Task *task)
{
    rcefPlaySe(0);
    op_et_bindeff_off_signal(g_caster_chr);
    Ch_EffectSetEffectLevel(g_caster_chr, 0);
    rcefMainCreateTask(&g_RcefMainCtx, boss_death_motion_74_wait);
    rcefMainCreateTask(&g_RcefMainCtx, boss_death_chr_dissolve_init);
    rcefTaskSetSeq(task, rcef_seq_wait_only_task);
}

void rcef_seq_wait_only_task(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_restore_color_wait);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_restore_color_wait(W3Task *task)
{
    rcefColorSwap();
    rcefTaskSetSeq(task, boss_death_seq_hide_and_end_motion);
    rcefTaskCallSeq(task, rcefTaskWaitColorSeq);
}

void boss_death_seq_hide_and_end_motion(W3Task *task)
{
    int caster = g_RcefMainCaster;

    MsSetChrVisibleAppear(caster, 0);
    MsEffectEndMotion(caster, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void boss_death_ground_burst_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcef_obj_set_pos(obj, 0, -0.1f, 0);
    rcef_obj_set_scale(obj, 0.2f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void boss_death_outward_spark_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float position[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float velocity[4];
    float one = 1.0f;
    float scale;
    float distance;
    int caster = g_RcefMainCtx.caster;

    position[0] = RCEF_RANDOM() * 2.0f - one;
    position[1] = -(RCEF_RANDOM()) * 0.5f - 0.5;
    position[2] = RCEF_RANDOM() * 2.0f - one;
    sceVu0Normalize(position, position);
    sceVu0ScaleVectorXYZ(velocity, position, 0.001f);
    distance = RCEF_RANDOM() * 5.0f + 20.0f;
    sceVu0ScaleVectorXYZ(position, position, distance);
    position[1] = position[1] * 0.8f;
    position[2] = position[2] * 1.8f;
    scale = RCEF_RANDOM() * 0.15f + 0.1f;
    obj->flagsBC |= RCEF_OBJ_FACE_VELOCITY;
    rcefObjAttachChrOpt(obj, caster, 0);
    obj->scale[0] = scale;
    obj->scale[1] = scale;
    obj->scale[2] = scale;
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->rot[1] = 0;
    obj->rot[2] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->pos[0] = position[0];
    obj->pos[1] = position[1];
    obj->pos[2] = position[2];
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    obj->rot[0] = 90.0f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void boss_death_aura_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcef_obj_set_pos(obj, 0, -10.0f, 0);
    rcef_obj_set_scale(obj, 0.3f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void boss_death_motion_74_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 74);
    rcefTaskSetSeq(task, boss_death_motion_75_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void boss_death_motion_75_finish(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 75);
    task->flags |= RCEF_TASK_END;
}

void boss_death_chr_dissolve_init(W3Task *task)
{
    void *model = rcefChrAlloc();

    g_caster_rcef_chr = model;
    rcefChrNew(model, g_caster_id, 1, 1);
    rcefColorSet(0, 0, 0, 64, 15);
    rcefColorSetManual(1);
    rcefTaskSetSeq(task, boss_death_chr_dissolve_sparks);
}

void boss_death_chr_dissolve_sparks(W3Task *task)
{
    int frame;

    frame = ++g_dissolve_frame;
    if (frame < 150) {
        if (frame < 75) {
            if (frame % 12 == 0) {
                rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
            }
        } else if ((frame & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
        }
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, boss_death_ground_burst_par_task);
        g_dissolve_frame = 0;
        rcefTaskSetSeq(task, boss_death_chr_dissolve_pause);
    }
    rcefMainColorUpdate();
    rcefChrDraw(g_caster_rcef_chr);
}

void boss_death_chr_dissolve_pause(W3Task *task)
{
    g_dissolve_frame++;
    if (g_dissolve_frame >= 5) {
        CASTER_DRAW->flags &= ~8;
        g_dissolve_frame = 0;
        rcefTaskSetSeq(task, boss_death_chr_dissolve_fade_out);
    }
    rcefMainColorUpdate();
    rcefChrDraw(g_caster_rcef_chr);
}

void boss_death_chr_dissolve_fade_out(W3Task *task)
{
    if (g_dissolve_frame < 50) {
        if ((g_dissolve_frame & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, boss_death_outward_spark_par_task);
        }
    }
    CASTER_DRAW->color.channel[3] = (FADE_OUT_FRAMES - g_dissolve_frame) * 128 / FADE_OUT_FRAMES;
    if (g_dissolve_frame != FADE_OUT_FRAMES) {
        rcefMainColorUpdate();
    }
    rcefChrDraw(g_caster_rcef_chr);
    g_dissolve_frame++;
    if (g_dissolve_frame > FADE_OUT_FRAMES) {
        rcefSetDamage(g_caster_id, 10);
        MsSetChrVisible(g_caster_id, 0);
        rcefChrDelete(g_caster_rcef_chr);
        rcefColorSetManual(0);
        task->flags |= RCEF_TASK_END;
        g_caster_rcef_chr = 0;
    }
}

#define RCEF_FIRST_SEQ boss_death_seq_init_wait_cue
#define RCEF_PAR_HEAP_SIZE 0xC0000
#include "shared/script/rcef/rcef_callbacks.inc.c"
