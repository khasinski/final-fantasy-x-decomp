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

extern void *D_01B00CF4;
extern int D_01B0A220;
extern u8 D_01B0A228[];
extern void *D_01B0A26C;
extern EffectScript D_01B0A270;
extern P8Motion D_01B0A2D0;
extern int D_01B0A2E4;
extern P8Motion D_01B0A2F0;
extern int D_01B0A304;
extern Ovl09494Work_09494 *D_01B0A310;
extern void *D_01B0A318;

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
    Ovl09494Work_09494 *w = D_01B0A310;
    int r;

    shape_draw_work_reset();
    D_01B00CF4 = D_01B0A318;
    r = effect_script_run(&D_01B0A270);
    if (Sg_GetPause() == 0) {
        int r1 = effect_motion_seq_update(&D_01B0A2D0);
        effect_motion_seq_update(&D_01B0A2F0);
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
    Ovl09494Work_09494 *w = D_01B0A310;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(D_01B0A228, D_01B0A26C);
    } else {
        r = 0;
    }
    if (r == 1 && w->w1F2C == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(D_01B0A220);
    }
}

void blitz_ace_uw_init_state(void)
{
    Ovl09494Work_09494 *w = D_01B0A310;

    effect_target_get_pos(-1, &w->v1C10, 0);
    w->f1F10 = effect_target_get_yaw(-1);
    w->w1F2C = 0;
    w->w1F1C = -1;
    w->w1F14 = -1;
    D_01B0A2E4 = 1;
    D_01B0A304 = 1;
    effect_overdrive_slot_reset();
}

void blitz_ace_uw_cleanup(void)
{
    Ovl09494Work_09494 *w = D_01B0A310;

    Sg_SetPause(0);
    Ch_Dispose(effect_target_get_handle(1));
    if (w->w1F1C != -1) {
        Ch_Dispose(effect_target_get_handle(2));
    }
}

void blitz_ace_load_extra_chrs(void)
{
    Ovl09494Work_09494 *w = D_01B0A310;

    effect_chr_load_start(0x4029);
    if (w->w1F1C != -1) {
        effect_chr_load_start(w->w1F1C);
    }
}
