/* Shared 09053-family helper (TU rank 25, 224 containers): resolve actor bone/anchor position. */
#include "p8_overlay.h"

extern void *func_01B01630(int);
extern float func_01B01B10(int);
extern void Ch_GetPos(void *, float *, float *, float *);
struct Chr;
extern void Ch_OptposGet(struct Chr *, int, void *);
extern float Ch_GetJimen(void *);

void func_01B017E8(int actor_idx, float *pos, int mode)
{
    void *obj;
    float tmp[4];

    obj = func_01B01630(actor_idx);
    Ch_GetPos(obj, &pos[0], &pos[1], &pos[2]);
    switch (mode) {
    case 0:
        break;
    case 1:
        Ch_OptposGet(obj, 6, tmp);
        pos[1] = tmp[1];
        break;
    case 2:
    {
        float h = func_01B01B10(actor_idx);
        Ch_OptposGet(obj, 6, tmp);
        pos[1] = tmp[1] - h * 0.5f;
        break;
    }
    case 4:
        Ch_OptposGet(obj, 0x10, pos);
        break;
    case 5:
        Ch_OptposGet(obj, 0x11, pos);
        break;
    case 6:
        Ch_OptposGet(obj, 0x10, pos);
        pos[1] = Ch_GetJimen(obj);
        break;
    case 7:
        Ch_OptposGet(obj, 0x11, pos);
        pos[1] = Ch_GetJimen(obj);
        break;
    case 3:
        pos[1] = Ch_GetJimen(obj);
        break;
    }
    pos[3] = 1.0f;
}
