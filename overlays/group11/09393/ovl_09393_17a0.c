/* EE Battle-Effect Overlay: group 0x11, file 09393 (unique 0x01B017A0)
 * Load base: 0x01B00000, .text: 0x01B017A0..0x01B018DC (1 function)
 */
#include "common.h"
#include "vu0.h"

typedef struct Work09393_09393_17a0 {
    u8 pad0000[0x4C0];
    u8 unk4C0[5][0x130];  /* 0x04C0 */
    u8 pad0AB0[0xF64];
    float unk1A14;        /* 0x1A14 */
    u8 pad1A18[8];
    float unk1A20[4];     /* 0x1A20 */
    u8 pad1A30[0x30];
    u8 unk1A60[4];        /* 0x1A60 */
    float unk1A64;        /* 0x1A64 */
} Work09393_09393_17a0;

extern u8 g_finish_particle_offsets[5][0x10];
extern int g_finish_particle_delay_frames[5];
extern u8 g_particle_mgr[];
extern Work09393_09393_17a0 *g_scene_work;

float op_random_p(float a0);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, float f0, int t0, void *t1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float f0, float f1);

void hellbiter_boss_finish_cb(void)
{
    Work09393_09393_17a0 *w = g_scene_work;
    u8 *p = w->unk4C0[0];
    u8 *q = w->unk1A60;
    int i;

    for (i = 0; i < 5; i++) {
        float r = (op_random_p(0.5f) + 1.0f) * 0.15f;
        u8 *d0;
        u8 *d1;

        particle_mgr_start(g_particle_mgr, p, 3, g_finish_particle_delay_frames[i], r, 0, 0);
        *(float *)(p + 0xC4) = w->unk1A14;
        d0 = p + 0xD0;
        MMI_COPY_VEC_A3(d0, w->unk1A20);
        d1 = p + 0xE0;
        MMI_COPY_VEC_A3(d1, g_finish_particle_offsets[i]);
        p += 0x130;
    }

    effect_screen_fade_gray_start(q, 0x1E, 0x28, 0.5f, 1.0f);
    *(float *)(q + 4) = 0.65f;
}
