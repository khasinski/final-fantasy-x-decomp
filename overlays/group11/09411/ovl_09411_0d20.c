/* 09411 dual slot setup (248 B, 09411 @ 0x01B00D20). */

#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xE0];
    float fE0;
    float fE4;
    float fE8;
    u8 padEC[0x18];
    void *p104;
    u8 pad108[0x28];
} EffSlot_09411_0d20;

extern EffSlot_09411_0d20 g_slots_7c90[2];

extern void klikk_appear_attach_opt2_cb(void *);

void klikk_appear_start_spray(void)
{
    EffSlot_09411_0d20 *s = &g_slots_7c90[0];

    particle_mgr_start(g_mgr_7f50, s, 2, 0, 0, 0, 0.02f);
    s->p104 = (void *)klikk_appear_attach_opt2_cb;
    s->fE0 = 3000.0f;
    s->fE4 = 100.0f;
    s->fE8 = 650.0f;

    s++;
    particle_mgr_start(g_mgr_7f50, s, 2, 0, 0, 0, 0.02f);
    s->p104 = (void *)klikk_appear_attach_opt2_cb;
    s->fE0 = 3000.0f;
    s->fE4 = 100.0f;
    s->fE8 = -650.0f;
}
