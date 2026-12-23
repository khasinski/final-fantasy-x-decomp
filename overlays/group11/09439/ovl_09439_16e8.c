#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B016E8..0x01B01D5C)
 * .text: 9 functions (1,644 bytes)
 */
#include "effect_script.h"
#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
extern int D_01B08194;
extern EffectScript D_01B08120;
extern P8Motion D_01B08180;
extern u8 D_01B0DF70[];
extern u8 D_01B00540[];
extern u8 D_01B00558[];
extern u8 D_01B00570[];
extern const P8MotCmd D_01B00600[];
extern const P8MotCmd D_01B00610[];
extern P8Targets D_01B00658;
extern void particle_apply_damage(P8PObj *);

int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void effect_task_free(P8Task *a0);
int particle_mgr_update(void *a0, void *a1);
void effect_target_get_pos(int a0, void *a1, int a2);
float effect_target_get_yaw(int a0);
void effect_overdrive_slot_reset(void);
void *effect_target_get_handle(int a0);
void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_sound_seq_init(void *a0, void *a1, void *a2);
void effect_color_flash_start(ColorTrack *a0, int a1);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_screen_fade_gray_start(P8EffectTrack *a0, int a1, int a2, float f0, float f1);
void effect_vibrate_stream_play(void *a0, int a1, int a2);
void effect_targets_pick_weighted_hits(u8 *buf);
int effect_target_is_flying(int a0);
int effect_target_get_chr_id(int a0);
void effect_screen_shake_start(TargetTrack *a0, int a1);

void effect_clear_pause(void);

void dragon_fang_script_task(P8Task *a0)
{
    SceneWork_09439 *w = D_01B081A0;
    int r = effect_script_run(&D_01B08120);

    if (Sg_GetPause() == 0) {
        int r2 = effect_motion_seq_update(&D_01B08180);
        if (r != 0 && r2 != 0) {
            w->ready = 1;
            effect_clear_pause();
            effect_task_free(a0);
        }
    }
}

void dragon_fang_particle_task(P8Task *task)
{
    SceneWork_09439 *w = D_01B081A0;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&D_01B080D8, D_01B0811C);
    } else {
        r = 0;
    }
    if (r == 1 && w->ready == 1) {
        MsEffectTerminate(D_01B080D0);
    }
}

void dragon_fang_init_state(void)
{
    SceneWork_09439 *w = D_01B081A0;

    effect_target_get_pos(-1, w->origin, 0);
    w->yaw = effect_target_get_yaw(-1);
    w->ready = 0;
    w->characterKey = -1;
    D_01B08194 = 1;
    effect_overdrive_slot_reset();
}

void effect_clear_pause(void)
{
    Sg_SetPause(0);
}

void dragon_fang_afterimage_start(void)
{
    SceneWork_09439 *w = D_01B081A0;

    w->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void dragon_fang_slam_start(void)
{
    SceneWork_09439 *w = D_01B081A0;
    P8PObj *p = &w->objects[4];
    u8 *attachment;
    ColorTrack *color;

    particle_mgr_start(&D_01B080D8, p, 4, 8, 0, 0, 0.05f);
    {
        float *dst = p->trans.f;
        float *src = w->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    p->rot.v.y = w->yaw;
    p->trans.v.y -= 0.5f;
    p->offset.v.x = -1.7f;
    p->offset.v.z = -10.0f;
    attachment = w->attachment;
    effect_sound_seq_init(attachment, D_01B0DF70, D_01B00540);
    p->attachment = attachment;
    color = &w->color;
    color->delay = 8;
    color->blend = 0x48;
    color->start[3] = 0x80;
    color->start[2] = 0x80;
    color->start[1] = 0x80;
    color->start[0] = 0x80;
    color->end[0] = 0x80;
    color->end[1] = 0x80;
    color->end[2] = 0x80;
    color->end[3] = 0;
    color->fix = 0;
    effect_color_flash_start(color, 0x14);
    if (D_01B081B4 == 0) {
        effect_motion_seq_init(-1, &D_01B08180, D_01B00610);
    } else {
        P8EffectTrack *q;
        effect_motion_seq_init(-1, &D_01B08180, D_01B00600);
        q = &w->tracks[0];
        effect_screen_fade_gray_start(q, 0x14, 8, 1.0f, 0.5f);
        q->value10 = 0.6f;
    }
}

void dragon_fang_vibrate_play(void)
{
    if (D_01B081B4 != 0) {
        effect_vibrate_stream_play(D_01B0DF70, 0, 0);
    } else {
        effect_vibrate_stream_play(D_01B0DF70, 0, 1);
    }
}

void dragon_fang_target_bursts_start(void)
{
    u8 buf[16];
    u8 *tbl;
    SceneWork_09439 *w = D_01B081A0;
    P8PObj *object = &w->objects[6];
    TargetTrack *track = w->targets;
    int delay = 0;
    int i;

    effect_targets_pick_weighted_hits(buf);
    tbl = (D_01B081B4 != 0) ? D_01B00558 : D_01B00570;
    for (i = 0; i < D_01B00658.count; i++) {
        u8 id = buf[i];
        u8 *attachment;
        if (effect_target_is_flying(id) == 0) {
            int a2;
            float f0;
            if (D_01B081B4 != 0) {
                a2 = 2;
                f0 = 0.14f;
            } else {
                a2 = 3;
                f0 = 0.09f;
            }
            particle_mgr_start(&D_01B080D8, object, a2, delay, 0, particle_apply_damage, f0);
            effect_target_get_pos(id, object->trans.f, 6);
            object->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(&D_01B080D8, object, D_01B081B4 == 0, delay, 0, particle_apply_damage, 0.09f);
            effect_target_get_pos(id, object->trans.f, 4);
        }
        object->rot.v.y = w->yaw;
        object->param.chr = effect_target_get_chr_id(id);
        attachment = w->targetAttachments[i];
        effect_sound_seq_init(attachment, D_01B0DF70, tbl);
        object->attachment = attachment;
        object++;
        if (D_01B081B4 != 0) {
            effect_screen_shake_start(track, 0x1E);
            track->start[0] = 1.0f;
            track->start[1] = 0.5f;
            track->end[0] = 4.0f;
            track->end[1] = 2.0f;
        } else {
            effect_screen_shake_start(track, 0x14);
            track->start[0] = 0.5f;
            track->start[1] = 0.25f;
            track->end[0] = 2.0f;
            track->end[1] = 1.0f;
        }
        track->delay = delay;
        track->start[2] = 0.0f;
        track->end[2] = 0.0f;
        track->flags |= 3;
        delay += 8 + (func_002EFD78() % 3);
        track++;
    }
    if (D_01B081B4 != 0) {
        effect_screen_fade_gray_start(&w->tracks[1], 0x1E, 0x3C, 0.5f, 1.0f);
        w->tracks[1].value = 0.6f;
    }
}

void dragon_fang_afterimage_fade(void)
{
    SceneWork_09439 *w = D_01B081A0;

    op_et_weapon_afterimage_fade(w->characterKey);
    w->characterKey = -1;
}
