/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B018E8..0x01B01A84)
 * Load base: 0x01B00000, .text: 0x01B018E8..0x01B01A84 (2 functions, 6 chunks in map)
 */
#include "common.h"

struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);
float Ch_GetJimen(void *chr);
void Ch_GetPos(void *chr, float *x, float *y, float *z);

void *effect_target_get_handle(int idx);
void effect_target_set_rot(int index, float yaw);
float effect_target_get_height(int idx);

void hellbiter_set_target_yaw(int index, float yaw)
{
    yaw = 4.712389f - yaw;
    if (yaw > 3.1415927f) {
        yaw -= 6.2831855f;
    } else if (yaw < -3.1415927f) {
        yaw += 6.2831855f;
    }
    effect_target_set_rot(index, yaw);
}

void hellbiter_target_get_pos(int idx, float *pos, int mode)
{
    float point[4];
    void *chr;
    float height;

    chr = effect_target_get_handle(idx);
    Ch_GetPos(chr, &pos[0], &pos[1], &pos[2]);
    switch (mode) {
    case 0:
        break;
    case 1:
        Ch_OptposGet(chr, 6, point);
        pos[1] = point[1];
        break;
    case 2:
        height = effect_target_get_height(idx);
        Ch_OptposGet(chr, 6, point);
        pos[1] = point[1] - height * 0.5f;
        break;
    case 3:
        pos[1] = Ch_GetJimen(chr);
        break;
    case 4:
        Ch_OptposGet(chr, 0x10, pos);
        break;
    case 5:
        Ch_OptposGet(chr, 0x11, pos);
        break;
    case 6:
        Ch_OptposGet(chr, 0x10, pos);
        pos[1] = Ch_GetJimen(chr);
        break;
    case 7:
        Ch_OptposGet(chr, 0x11, pos);
        pos[1] = Ch_GetJimen(chr);
        break;
    }
    pos[3] = 1.0f;
}
