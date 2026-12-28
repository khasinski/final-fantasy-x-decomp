/* tu_318 0x2a0618-0x2a0820: low; ~opu; split at 0x2a0618: flag split: 0x2A0618-0x2A0718 needs -Btools/cc/ee-as-delay/ -Wa,-mips4 (config/cflags.txt), func_0029FD20 does not (config/tu_map.tsv) */
/* Small helpers for the vector commands of the effect scripts in opu_29DC40.c. Two convert an angle between radians,
 * as characters use them, and the script unit of 4096 steps per turn, which runs the other way and starts a quarter
 * turn off. The other four read or set the position and direction of a character by its number; setting goes to the
 * battle code during a battle, else to the character module. */
#include "common.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/particle_light.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_work_ext.h"

float opus_ffxdeg_to_normaldeg(float angle)
{
    int value;

    angle *= 2048.0f;
    angle /= 3.141592f;
    value = (int)angle;
    value &= 0xFFF;
    value = -value;
    value += 1024;
    value &= 0xFFF;
    return (float)value;
}

float opus_normaldeg_to_ffxdeg(float x)
{
    int i = (int)x;

    return (float)((-(i & 0xFFF) + 0x400) & 0xFFF) * 3.141592f * 0.00048828125f;
}

int opus_get_chr_pos(int id, float *out)
{
    Chr *chr;

    MMI_SQ_ZERO(0x0, out);
    chr = owu_chr_hd[id];
    if (chr != 0) {
        Ch_GetPos(chr, out, out + 1, out + 2);
    }
    NO_RESULT;
}

void opus_get_chr_dirf(int id, float *out)
{
    Chr *chr = owu_chr_hd[id];

    if (chr != 0) {
        *out = Ch_GetRot(chr);
    }
}

void opus_set_chr_pos(int id, float *pos)
{
    Chr *chr;

    if (MsBattleChrStart() != 0) {
        MsSetChrPos(id, pos);
    } else {
        chr = owu_chr_hd[id];
        if (chr != 0) {
            Ch_SetPos3(chr, pos[0], pos[1], pos[2]);
        }
    }
}

void opus_set_chr_dirf(int id, float v)
{
    Chr *chr;

    if (MsBattleChrStart() != 0) {
        MsSetChrDirF(id, v);
    } else {
        chr = owu_chr_hd[id];
        if (chr != 0) {
            Ch_SetDirF(chr, v);
        }
    }
}
