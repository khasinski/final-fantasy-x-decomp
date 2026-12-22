#include "vu0.h"

#include "../../camera_commands.h"

void EgoCam_set_target(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0x20(%1)\n"
                     "sqc2     $vf31, 0x30(%1)"
                     :
                     : "r"(vector), "r"(state)
                     : "memory");
}

void EgoCam_set_target_goal(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0x30(%1)"
                     :
                     : "r"(vector), "r"(state)
                     : "memory");
}

void EgoCam_set_eye(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0x10(%1)\n"
                     "sqc2     $vf31, 0x00(%1)"
                     :
                     : "r"(vector), "r"(state)
                     : "memory");
}
