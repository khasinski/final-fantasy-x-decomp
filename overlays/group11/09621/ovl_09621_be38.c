#include "common.h"

typedef struct {
    u8 *obj;
    float val;
} Arg0D88_09621_be38;

void EgoCam_set_eye_damp(Arg0D88_09621_be38 *a)
{
    u8 *p = a->obj;
    p[0x13A] = 0;
    *(float *)(p + 0x60) = a->val;
}
