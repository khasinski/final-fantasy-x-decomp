#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x1B80];
    Vec4 v1B80;     /* 0x1B80 */
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 pad1BB0[0x30];
    Vec4 v1BE0;     /* 0x1BE0 */
    u8 pad1BF0[0x10];
    Vec4 v1C00;     /* 0x1C00 */
    Vec4 v1C10;     /* 0x1C10 */
    u8 pad1C20[0x2F0];
    float f1F10;    /* 0x1F10 */
    int w1F14;      /* 0x1F14 */
    int w1F18;      /* 0x1F18 */
    int w1F1C;      /* 0x1F1C */
    u8 pad1F20[0x0C];
    int w1F2C;      /* 0x1F2C */
} Ovl09494Work_09494;

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern P8Motion g_partner_motion_seq;
extern int g_partner_motion_seq_done;
extern Ovl09494Work_09494 *g_scene_work;
extern void *g_shape_packet_buf;

extern void effect_overdrive_slot_reset(void);
extern void *effect_target_get_handle(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_chr_load_start(int);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void blitz_ace_uw_cleanup(void);

void blitz_ace_script_task(void *a0)
{
    Ovl09494Work_09494 *w = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    if (Sg_GetPause() == 0) {
        int r1 = effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_partner_motion_seq);
        if (r == 0 || r1 == 0) {
            copy_vec(&w->v1B80, &w->v1BA0);
            copy_vec(&w->v1BE0, &w->v1C00);
        } else {
            w->w1F2C = 1;
            blitz_ace_uw_cleanup();
            effect_task_free(a0);
        }
    }
}

void blitz_ace_uw_particle_task(void)
{
    Ovl09494Work_09494 *w = g_scene_work;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    } else {
        r = 0;
    }
    if (r == 1 && w->w1F2C == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(g_effect_id);
    }
}

void blitz_ace_uw_init_state(void)
{
    Ovl09494Work_09494 *w = g_scene_work;

    effect_target_get_pos(-1, &w->v1C10, 0);
    w->f1F10 = effect_target_get_yaw(-1);
    w->w1F2C = 0;
    w->w1F1C = -1;
    w->w1F14 = -1;
    g_caster_motion_seq_done = 1;
    g_partner_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}

void blitz_ace_uw_cleanup(void)
{
    Ovl09494Work_09494 *w = g_scene_work;

    Sg_SetPause(0);
    Ch_Dispose(effect_target_get_handle(1));
    if (w->w1F1C != -1) {
        Ch_Dispose(effect_target_get_handle(2));
    }
}

void blitz_ace_load_extra_chrs(void)
{
    Ovl09494Work_09494 *w = g_scene_work;

    effect_chr_load_start(0x4029);
    if (w->w1F1C != -1) {
        effect_chr_load_start(w->w1F1C);
    }
}
