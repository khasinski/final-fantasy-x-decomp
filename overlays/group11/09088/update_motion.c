#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
s32 effect_motion_seq_update_battle(MotionSequence *seq)
{
    s32 ready;

    if (seq->finished == 1) {
        return 1;
    }

    if (seq->wait == 0) {
        seq->elapsed++;
        ready = MsEffectCheckMotion(seq->chr);
    } else {
        seq->wait--;
        ready = (seq->wait == 0);
    }

    if (ready != 0) {
        MotionCommand *cmd;
        seq->index++;
        cmd = &seq->commands[seq->index];
        if (cmd->motion == MOTION_SPEED) {
            effect_motion_seq_set_speed_battle(seq, cmd->duration);
            seq->index++;
            cmd = &seq->commands[seq->index];
        }
        if (cmd->motion != MOTION_SKIP) {
            MsEffectSetMotion(seq->chr, cmd->motion);
        }
        switch (cmd->duration) {
        case MOTION_END:
            effect_motion_seq_end_battle(seq, 0);
            break;
        case MOTION_WAIT:
            seq->wait = 0;
            seq->elapsed = 0;
            break;
        case MOTION_END_ALT:
            effect_motion_seq_end_battle(seq, 1);
            break;
        case MOTION_STOP:
            seq->finished = 1;
            break;
        default:
            seq->wait = cmd->duration;
            break;
        }
    }

    return seq->finished;
}
