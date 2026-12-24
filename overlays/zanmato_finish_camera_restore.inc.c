/* Gives the caster and the camera back after Yojimbo's Zanmato (09478, short form 09654). The includer defines
 * ZanmatoScene and declares g_scene. */
extern u8 g_motion_seq[];

extern void effect_task_free(void *);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_motion_seq_end(void *, int);
extern void effect_target_set_visible(int, int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_camera_free(void);

void zanmato_finish_camera_restore(void)
{
    ZanmatoScene *work = g_scene;
    P8Task *task = work->scene.reflectionTask;

    if (task != 0) {
        effect_task_free(task);
        work->scene.reflectionTask = 0;
    }
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_motion_seq, 0);
    effect_target_set_visible(-1, 1);
    effect_set_other_allies_visible(1);
    effect_set_opponents_visible(1);
    MsEffectCameraEnd(0);
    effect_camera_free();
    work->cleanedUp = 1;
}
