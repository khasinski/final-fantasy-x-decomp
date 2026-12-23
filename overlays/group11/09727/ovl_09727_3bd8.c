#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad0[0x54];
    int w54;
} OvlTarget_09727_3bd8;

typedef struct {
    u8 pad00[0x108];
    int w108;
    u8 pad10C[0x14];
    u8 b120[0xE8];
    int w208;
    u8 pad20C[0x14];
    u8 b220[0x20];
    u8 b240[0x10];
    u8 b250[0x20];
    float f270;
    float f274;
    u8 pad278[0x08];
    u8 b280[0x30];
    u8 b2B0[0x20];
    float f2D0;
    float f2D4;
    float f2D8;
    float f2DC;
    u8 b2E0[0x150];
    u8 b430[0x150];
    float f580;
    float f584;
    int w588;
    int w58C;
    OvlTarget_09727_3bd8 *p590;
    u8 b594[0x10];
} Ovl9727Eff_09727_3bd8;

extern int g_ovl_ptr_814;
extern u8 g_ovl_dat_0990[];
extern u8 g_ovl_dat_09c0[];
extern u8 g_ovl_dat_0be8[];
extern u8 g_ovl_dat_0c08[];
extern u8 g_ovl_mgr[];
extern void *g_ovl_res;

extern void fn_ovl_9920(void *);
extern void fn_ovl_9970(void *);
extern void fn_ovl_9a68(void *);
extern void fn_ovl_aaa8(void *);
extern void fn_ovl_aaf8(void *);
extern void fn_ovl_aba0(void *);
extern void fn_ovl_c3e8(void *);
extern void fn_ovl_c4f0(void *);
extern void fn_ovl_cc08(void *);
extern void EgoListItm_unlink(void *);

void rolling_thunder_uw_burst_task(void **arg)
{
    void *m0[10];
    void *end[15];
    Ovl9727Eff_09727_3bd8 *eff = (Ovl9727Eff_09727_3bd8 *)arg[1];

    eff->f580 += 1.0f / 30.0f;
    switch (eff->w58C) {
    case 0:
        if (eff->f580 >= 1.0f) {
            u8 *p592 = eff->b250;
            u8 *p688;
            u8 *p1072;

            m0[0] = p592;
            m0[1] = g_ovl_dat_0be8;
            fn_ovl_9920(m0);

            sceVu0CopyVector(&eff->f270, eff->b240);
            eff->f274 += 20.0f;

            p688 = eff->b2B0;
            m0[0] = p688;
            m0[1] = g_ovl_dat_0be8;
            fn_ovl_9920(m0);

            p1072 = eff->b430;
            {
                void **m16;
                float f0 = eff->f584;
                void *p9c0;
                register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void **v0;
                float f2;
                void *p990;
                p9c0 = g_ovl_dat_09c0;
                f1 = 0.3f;
                v0 = m0 + 4;
                f2 = 0.8f;
                __asm__("" : "+r"(v0) : "f"(f1), "f"(f0), "f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : "+f"(f0), "+f"(f1), "+f"(f2), "+r"(v0) : "r"(p9c0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                f0 = f0 * f1;
                __asm__("" :  : "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                eff->f2D8 = 1.0f;
                m0[4] = p1072;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p990 = g_ovl_dat_0990;
                *(volatile float *)&eff->f2D0 = 1.0f;
                f0 = f0 * f2;
                *(volatile float *)&eff->f2D4 = 1.0f;
                __asm__ volatile("" : "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(void *volatile *)&v0[1] = g_ovl_dat_0be8;
                {
                    void **a0 = v0;
                    *(void *volatile *)&v0[2] = p9c0;
                    *(volatile float *)&eff->f2DC = f0;
                    m0[7] = p592;
                    *(void *volatile *)&v0[4] = p990;
                    m0[9] = p688;
                    m16 = a0;
                }
                fn_ovl_aaa8(m16);
            }

            m0[0] = eff->b120;
            m0[1] = g_ovl_dat_0c08;
            m0[2] = p1072;
            m0[3] = g_ovl_res;
            m0[4] = g_ovl_mgr;
            m0[5] = 0;
            fn_ovl_cc08(m0);

            MsSetDamage(g_ovl_ptr_814, eff->p590->w54, 32);
            eff->w58C++;
        }
        break;
    case 1:
        if ((eff->w108 & 4) && (eff->w208 & 4)) {
            u8 *p544 = eff->b220;
            u8 *p640 = eff->b280;
            u8 *p736 = eff->b2E0;
            u8 *p592 = eff->b250;
            u8 *p688 = eff->b2B0;
            u8 *p1072 = eff->b430;
            u8 *p1428 = eff->b594;

            end[0] = p544;
            fn_ovl_9a68(&end[0]);
            end[1] = p544;
            fn_ovl_9970(&end[1]);
            end[2] = p640;
            fn_ovl_9a68(&end[2]);
            end[3] = p640;
            fn_ovl_9970(&end[3]);
            end[4] = p736;
            fn_ovl_aba0(&end[4]);
            end[5] = p736;
            fn_ovl_aaf8(&end[5]);
            end[6] = p592;
            fn_ovl_9a68(&end[6]);
            end[7] = p592;
            fn_ovl_9970(&end[7]);
            end[8] = p688;
            fn_ovl_9a68(&end[8]);
            end[9] = p688;
            fn_ovl_9970(&end[9]);
            end[10] = p1072;
            fn_ovl_aba0(&end[10]);
            end[11] = p1072;
            fn_ovl_aaf8(&end[11]);
            end[12] = p1428;
            fn_ovl_c4f0(&end[12]);
            end[13] = p1428;
            fn_ovl_c3e8(&end[13]);
            end[14] = arg[0];
            EgoListItm_unlink(&end[14]);
            eff->w58C = 255;
        }
        break;
    }
}
