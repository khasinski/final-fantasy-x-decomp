/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B018E8..0x01B01A84)
 * Load base: 0x01B00000, .text: 0x01B018E8..0x01B01A84 (2 functions, 6 chunks in map)
 */
#include "common.h"

struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
float Ch_GetJimen(void *chr);
void Ch_GetPos(void *chr, float *x, float *y, float *z);

void *effect_target_get_handle(int a0);
void effect_target_set_rot(float a0);
float effect_target_get_height(int a0);

void hellbiter_set_target_yaw(float a0)
{
    register float c __asm__("$f1") = 4.712389f; /* DEBT(REG): pin to match ee-gcc register allocation */
    float f = c - a0;

    if (f > 3.1415927f) {
        f -= 6.2831855f;
    } else if (f < -3.1415927f) {
        f += 6.2831855f;
    }
    effect_target_set_rot(f);
}

void hellbiter_target_get_pos(int a0, float *a1, int a2)
{
    float tmp[4];
    void *chr;
    float h;

    chr = effect_target_get_handle(a0);
    Ch_GetPos(chr, &a1[0], &a1[1], &a1[2]);
    switch (a2) {
    case 0:
        break;
    case 1:
        Ch_OptposGet(chr, 6, tmp);
        a1[1] = tmp[1];
        break;
    case 2:
        h = effect_target_get_height(a0);
        Ch_OptposGet(chr, 6, tmp);
        a1[1] = tmp[1] - h * 0.5f;
        break;
    case 3:
        a1[1] = Ch_GetJimen(chr);
        break;
    case 4:
        Ch_OptposGet(chr, 0x10, a1);
        break;
    case 5:
        Ch_OptposGet(chr, 0x11, a1);
        break;
    case 6:
        Ch_OptposGet(chr, 0x10, a1);
        a1[1] = Ch_GetJimen(chr);
        break;
    case 7:
        Ch_OptposGet(chr, 0x11, a1);
        a1[1] = Ch_GetJimen(chr);
        break;
    }
    a1[3] = 1.0f;
}
