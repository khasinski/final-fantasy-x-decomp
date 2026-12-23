/* 09411 bone position copy helper (84 B, 09411 @ 0x01B00CC8). */

#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x80];
    u8 b80[0x30];
    u8 bB0[0x20];
    u8 bD0[0x56];
    u8 b126;
} EffObj_09411;

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern void Ch_OptposGetMatrix(struct Chr *a, s32 b, sptr c, void *d);

void klikk_appear_attach_opt2_cb(EffObj_09411 *o)
{
    Ch_OptposGetMatrix(effect_target_get_handle(-1), 2, 0, o->b80);
    o->b126 = 2;
    MMI_COPY_VEC_A3(o->bD0, o->bB0);
}
