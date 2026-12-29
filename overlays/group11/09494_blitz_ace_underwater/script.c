#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern P8Motion g_partner_motion_seq;
extern int g_partner_motion_seq_done;
extern void *g_shape_packet_buf;

extern void effect_overdrive_slot_reset(void);
extern float effect_target_get_yaw(int);
extern void effect_chr_load_start(int);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void blitz_ace_uw_cleanup(void);

void blitz_ace_script_task(void *task)
{
    BlitzAceWork *w = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    if (Sg_GetPause() == 0) {
        int motion_done = effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_partner_motion_seq);
        if (r == 0 || motion_done == 0) {
            copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
            copy_vec(&w->ballMatrix.r[3], &w->ballPosition);
        } else {
            w->finished = 1;
            blitz_ace_uw_cleanup();
            effect_task_free(task);
        }
    }
}

void blitz_ace_uw_particle_task(P8Task *task)
{
    BlitzAceWork *w = g_scene_work;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        r = 0;
    }
    if (r == 1 && w->finished == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(g_effect_id);
    }
}

void blitz_ace_uw_init_state(void)
{
    BlitzAceWork *w = g_scene_work;

    effect_target_get_pos(-1, &w->origin, 0);
    w->yaw = effect_target_get_yaw(-1);
    w->finished = 0;
    w->partnerModel = -1;
    w->afterimage = -1;
    g_caster_motion_seq_done = 1;
    g_partner_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}

void blitz_ace_uw_cleanup(void)
{
    BlitzAceWork *w = g_scene_work;

    Sg_SetPause(0);
    Ch_Dispose(effect_target_get_handle(1));
    if (w->partnerModel != -1) {
        Ch_Dispose(effect_target_get_handle(2));
    }
}

void blitz_ace_load_extra_chrs(void)
{
    BlitzAceWork *w = g_scene_work;

    effect_chr_load_start(0x4029);
    if (w->partnerModel != -1) {
        effect_chr_load_start(w->partnerModel);
    }
}
