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

extern Part30_09525 D_01B00660[128];
extern int D_01B062C8;
extern int D_01B062F4;
extern ResPtr *D_01B06378;
extern u8 D_01B65100[];

extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern void *op_shape_draw(void *, void *, void *);
extern void sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(void *);
extern void oef2_cue_tex_and_sound_100(void *);
extern void salvage_sin_debris_clear(void);

void salvage_sin_debris_update_draw(void)
{
    Part30_09525 *p = D_01B00660;
    WorkC0 *w = (WorkC0 *)op_spr_alloc(0xC0);
    int i;

    w->pB4 = g_pppPacketPtr;
    w->pB0 = D_01B06378->p04;
    for (i = 127; i != -1; i--, p++) {
        if (p->h28 != 0) {
            float sc;
            register u8 *base __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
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
            w->pB4 = op_shape_draw(entry, w, base);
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
    D_01B057E0 = eff_id;
    func_00266F40();
    D_01B062A0 = AtelGetCharHandleFromBindPC2(0);
    oef2_cue_tex_and_sound_100(D_01B65100);
    salvage_sin_debris_clear();
    D_01B0629C = D_01B062A4 = D_01B062A8 = D_01B062B0 = D_01B062B4 = D_01B062B8 = D_01B062BC =
    D_01B062C0 = D_01B062C4 = D_01B062C8 = D_01B062CC = D_01B062D0 = D_01B062D4 = D_01B062D8 =
    D_01B062DC = D_01B062E0 = D_01B062E4 = D_01B062E8 = D_01B062EC = D_01B062F0 = D_01B062F4 =
    D_01B062F8 = D_01B062FC = D_01B062AC = 0;
    return 0;
}
