#include "motion.h"
#include "ovl_resident.h"

extern u8 D_01B00610[];
extern const P8MotCmd D_01B00660[];
extern const P8MotCmd D_01B00678[];
extern const P8MotCmd D_01B00690[];
extern const P8MotCmd D_01B006A8[];
extern void particle_apply_damage(P8PObj *);

extern int effect_target_get_chr_id(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);

void slice_dice_strike_start(TargetMotion_09435 *motion)
{
    int side = motion->side;
    float angle;
    const P8MotCmd *commands;
    float scale;
    int hit;
    P8PObj *effect;
    u8 *sound;

    slice_dice_compute_dash_path(motion);
    angle = angle_unwrap_signed(motion->initialRotation[1], motion->targetRotation[1]);
    if (side == 0) {
        if (motion->initialRotation[1] <= angle) {
            commands = D_01B00660;
        } else {
            commands = D_01B00690;
        }
    } else {
        if (motion->initialRotation[1] <= angle) {
            commands = D_01B00678;
        } else {
            commands = D_01B006A8;
        }
    }
    effect_motion_seq_init(-1, &D_01B09228, commands);

    scale = (op_random(0.2f) + 1.0f) * 0.35f;
    hit = motion->next - 1;
    effect = &motion->parts[hit];
    particle_mgr_start(&D_01B09180, effect, 1, 3, 0, particle_apply_damage, scale);
    effect_target_get_pos(motion->targets[hit], effect->trans.f, 4);
    effect->rot.v.y = motion->initialRotation[1];
    effect->param.chr = effect_target_get_chr_id(motion->targets[hit]);
    sound = motion->attachments[hit];
    effect_sound_seq_init(sound, D_01B0ED00, D_01B00610);
    effect->attachment = sound;
    effect_vibrate_stream_play(D_01B0ED00, 1, 0);
    effect_target_get_pos(-1, motion->start, 0);
    copy_vec4_a3(motion->end, motion->pivot);
    motion->duration = 0x24;
    motion->remaining = 0x24;
}
