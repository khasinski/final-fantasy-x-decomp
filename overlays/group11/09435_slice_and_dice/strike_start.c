#include "target_motion.h"
#include "shared/battle/resident_api.h"

extern u8 g_strike_sound_cmds[];
extern const P8MotCmd g_strike_pos_side_turn_pos_motion_cmds[];
extern const P8MotCmd g_strike_neg_side_turn_pos_motion_cmds[];
extern const P8MotCmd g_strike_pos_side_turn_neg_motion_cmds[];
extern const P8MotCmd g_strike_neg_side_turn_neg_motion_cmds[];
extern void particle_apply_damage(P8PObj *);

extern int effect_target_get_chr_id(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_vibrate_stream_play(void *, int, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);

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
            commands = g_strike_pos_side_turn_pos_motion_cmds;
        } else {
            commands = g_strike_pos_side_turn_neg_motion_cmds;
        }
    } else {
        if (motion->initialRotation[1] <= angle) {
            commands = g_strike_neg_side_turn_pos_motion_cmds;
        } else {
            commands = g_strike_neg_side_turn_neg_motion_cmds;
        }
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, commands);

    scale = (op_random(0.2f) + 1.0f) * 0.35f;
    hit = motion->next - 1;
    effect = &motion->parts[hit];
    particle_mgr_start(&g_particle_mgr, effect, 1, scale, 3, 0, particle_apply_damage);
    effect_target_get_pos(motion->targets[hit], effect->trans.f, 4);
    effect->rot.v.y = motion->initialRotation[1];
    effect->param.chr = effect_target_get_chr_id(motion->targets[hit]);
    sound = motion->attachments[hit];
    effect_sound_seq_init(sound, g_effect_oef2_data, g_strike_sound_cmds);
    effect->attachment = sound;
    effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    effect_target_get_pos(-1, motion->start, 0);
    copy_vec4_a3(motion->end, motion->pivot);
    motion->duration = 0x24;
    motion->remaining = 0x24;
}
