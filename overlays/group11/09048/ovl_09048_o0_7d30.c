/* Shared P6 -O0 helper: position node init (hash 6c451b, 140B). */
#include "p6_overlay.h"

#include "../../types/P6PosNode.h"

typedef struct {
    EgoPosNode *obj;         /* 0x00 */
    void *parent;           /* 0x04 */
    void *chr;              /* 0x08 */
} EgoPosInitArg;

extern void func_01B080A8(void *);

void func_01B07D30(register EgoPosInitArg *arg)
{
    func_01B080A8(arg);
    arg->obj->v.w = 1.0f;
    arg->obj->chr = arg->chr;
    arg->obj->mode = 1;
    arg->obj->bone = 6;
    arg->obj->off_x = 0.0f;
    arg->obj->off_y = 0.0f;
    arg->obj->off_z = 0.0f;
}
