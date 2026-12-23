#include "transform_node_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x54];
    int w54;
} OvlTarget_09726_3bd8;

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
    OvlTarget_09726_3bd8 *p590;
    u8 b594[0x10];
} Ovl9726Eff_09726_3bd8;

extern int g_ovl_ptr_814;

extern void fn_ovl_9a58(void *);
extern void fn_ovl_9b50(void *);
extern void fn_ovl_ab90(ComponentTransformInit *msg);
extern void fn_ovl_abe0(void *);
extern void fn_ovl_ac88(void *);
extern void fn_ovl_c4d0(void *);
extern void fn_ovl_c5d8(void *);
extern void EgoListItm_unlink(void *);

void rolling_thunder_burst_task(void **arg) {
    ComponentCommandBuffer message;
    void *end[15];
    Ovl9726Eff_09726_3bd8 *eff = (Ovl9726Eff_09726_3bd8 *)arg[1];

    eff->f580 += 1.0f / 30.0f;
    switch (eff->w58C) {
    case 0:
        if (eff->f580 >= 1.0f) {
            u8 *p592 = eff->b250;
            u8 *p688;
            u8 *p1072;

            message.words[0] = p592;
            message.words[1] = g_ovl_dat_0be8;
            fn_ovl_9a08(message.words);

            sceVu0CopyVector(&eff->f270, eff->b240);
            if (ego_chr_is_flying(eff->p590->w54) != 0) {
                eff->f274 += 20.0f;
            } else {
                eff->f274 += 4.0f;
            }

            p688 = eff->b2B0;
            message.words[0] = p688;
            message.words[1] = g_ovl_dat_0be8;
            fn_ovl_9a08(message.words);

            p1072 = eff->b430;
            {
                ComponentTransformInit *command;
                float f0 = eff->f584;
                float f2 = 0.3f;
                ComponentTransformInit *init;
                float f3;
                void *p9c0;
                /* DEBT(REG): Keep the scale component in f1 across the transform setup. */
                register float f1 __asm__("$f1");
                /* DEBT(REG): Hold the rotation node in a1 across the vector stores. */
                register void *p990 __asm__("$5");
                p9c0 = g_ovl_dat_09c0;
                init = &message.setup.transform;
                f3 = 0.8f;
                __asm__("" : "+f"(f3) : "f"(f2), "r"(init));
                f0 = f0 * f2;
                f1 = 1.0f;
                message.setup.transform.object = (ComponentTransformNode *)p1072;
                __asm__ volatile("" :  : "f"(f2) : "memory");
                p990 = g_ovl_dat_0990;
                eff->f2D8 = f1;
                __asm__ volatile("" : "+f"(f0) :  : "memory");
                f0 = f0 * f3;
                init->parent = g_ovl_dat_0be8;
                init->componentData = p9c0;
                {
                    ComponentTransformInit *argument = init;
                    eff->f2DC = f0;
                    message.setup.transform.position = p592;
                    init->rotation = p990;
                    message.setup.transform.scale = p688;
                    eff->f2D4 = f1;
                    eff->f2D0 = f1;
                    command = argument;
                }
                fn_ovl_ab90(command);
            }

            message.words[0] = eff->b120;
            message.words[1] = g_ovl_dat_0c08;
            message.words[2] = p1072;
            message.words[3] = g_ovl_res;
            message.words[4] = g_ovl_mgr;
            message.words[5] = 0;
            fn_ovl_ccf0(message.words);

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
            fn_ovl_9b50(&end[0]);
            end[1] = p544;
            fn_ovl_9a58(&end[1]);
            end[2] = p640;
            fn_ovl_9b50(&end[2]);
            end[3] = p640;
            fn_ovl_9a58(&end[3]);
            end[4] = p736;
            fn_ovl_ac88(&end[4]);
            end[5] = p736;
            fn_ovl_abe0(&end[5]);
            end[6] = p592;
            fn_ovl_9b50(&end[6]);
            end[7] = p592;
            fn_ovl_9a58(&end[7]);
            end[8] = p688;
            fn_ovl_9b50(&end[8]);
            end[9] = p688;
            fn_ovl_9a58(&end[9]);
            end[10] = p1072;
            fn_ovl_ac88(&end[10]);
            end[11] = p1072;
            fn_ovl_abe0(&end[11]);
            end[12] = p1428;
            fn_ovl_c5d8(&end[12]);
            end[13] = p1428;
            fn_ovl_c4d0(&end[13]);
            end[14] = arg[0];
            EgoListItm_unlink(&end[14]);
            eff->w58C = 255;
        }
        break;
    }
}
