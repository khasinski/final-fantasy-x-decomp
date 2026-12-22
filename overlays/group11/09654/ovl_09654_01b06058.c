#include "paired_scene.h"
#include "ovl_resident.h"

extern Scene9654 *g_state_db20;
extern u8 g_sym_dae0[];

extern void effect_task_free(void *);
extern void effect_target_set_org_mtx(int, int);
extern void effect_motion_seq_end(void *, int);
extern void effect_target_set_visible(int, int);
extern void g_fn_73a8(int);
extern void g_fn_7460(int);
extern void g_fn_af98(void);

int func_01B06058(void)
{
    return g_state_db20->mode == 0;
}

void func_01B06070(void)
{
    Scene9654 *st = g_state_db20;
    P8Task *p = st->scene.reflectionTask;

    if (p != 0) {
        effect_task_free(p);
        st->scene.reflectionTask = 0;
    }
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_sym_dae0, 0);
    effect_target_set_visible(-1, 1);
    g_fn_73a8(1);
    g_fn_7460(1);
    MsEffectCameraEnd(0);
    g_fn_af98();
    st->cleanedUp = 1;
}
