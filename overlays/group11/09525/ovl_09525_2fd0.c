#include "oef_overlay.h"
#include "externs.h"

void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);

typedef unsigned long u64;

typedef struct Part30_09525 {
    float pos[4];
    float vel[4];
    float f20;
    u16 h24;
    u16 h26;
    s16 h28;
    u8 pad2A[6];
} Part30_09525;

typedef struct WorkC0 {
    u16 h00;
    u16 h02;
    u32 w04;
    u64 q08;
    void *p10;
    void *p14;
    u8 b18;
    u8 pad19[3];
    void *p1C;
    u8 pad20[0x10];
    float mtx30[16];
    float mtx70[16];
    u8 *pB0;
    void *pB4;
    u8 padB8[8];
} WorkC0;

typedef struct ResPtr {
    u32 w00;
    u8 *p04;
} ResPtr;

extern Part30_09525 g_debris_particles[128];
extern int D_01B062C8;
extern int D_01B062F4;
extern ResPtr *g_particle_shape_tbl;
extern u8 g_effect_oef2_data[];

extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern void *op_shape_draw(void *, void *);
extern void sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(void *);
extern void oef2_cue_tex_and_sound_100(void *);
extern void salvage_sin_debris_clear(void);

void salvage_sin_debris_update_draw(void)
{
    Part30_09525 *p = g_debris_particles;
    WorkC0 *w = (WorkC0 *)op_spr_alloc(0xC0);
    int i;

    w->pB4 = g_pppPacketPtr;
    w->pB0 = g_particle_shape_tbl->p04;
    for (i = 127; i != -1; i--, p++) {
        if (p->h28 != 0) {
            float sc;
            u8 *base;
            u8 *entry;
            sceVu0UnitMatrix(w->mtx30);
            sc = p->f20;
            w->mtx30[10] = sc;
            w->mtx30[5] = sc;
            w->mtx30[0] = sc;
            sceVu0ApplyMatrix(&w->mtx30[12], g_pppCameraMatrix, p->pos);
            sceVu0CopyMatrix(w->mtx70, w->mtx30);
            sceVu0MulMatrix(w->mtx30, g_pppScreenMatrix, w->mtx30);
            w->mtx70[14] -= 100.0f;
            sceVu0MulMatrix(w->mtx70, g_pppScreenMatrix, w->mtx70);
            w->b18 = 0;
            w->h02 = 0x80;
            w->w04 = 0x70808080;
            w->q08 = 0;
            w->p10 = w->mtx30;
            w->p1C = w->mtx70;
            base = w->pB0;
            entry = base + *(s16 *)(base + p->h26 * 8 + 0x10);
            w->p14 = w->pB4;
            w->pB4 = op_shape_draw(entry, w);
            if (g_pppUpdatePaused == 0) {
                p->pos[0] += p->vel[0];
                p->pos[1] += p->vel[1];
                p->vel[1] += 1.0f;
                p->pos[2] += p->vel[2];
                p->h28--;
            }
        }
    }
    g_pppPacketPtr = w->pB4;
    op_spr_free(0xC0);
}

int salvage_sin_init(int eff_id)
{
    g_effect_id = eff_id;
    pppEffectInitStub();
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    oef2_cue_tex_and_sound_100(g_effect_oef2_data);
    salvage_sin_debris_clear();
    g_effect_frame = g_flag0_frame = g_flag1_frame = g_flag2_frame = g_flag3_frame = g_flag4_frame = g_flag5_frame =
    g_flag6_frame = g_flag7_frame = D_01B062C8 = g_flag10_frame = g_flag11_frame = g_flag0_started = g_flag1_started =
    g_flag2_started = g_flag3_started = g_flag4_started = g_flag5_started = g_flag6_started = g_flag7_started = D_01B062F4 =
    g_flag10_started = g_flag11_started = g_flag2_ready = 0;
    return 0;
}
