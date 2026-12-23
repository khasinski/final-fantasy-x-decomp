#include "transform_node_init.h"

extern void ego_multi_hit_strike_damage_fade_task_05s(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_2c88(void *msg);
extern void fn_ovl_5a28(void *msg);
extern void fn_ovl_6bb0(ComponentTransformInit *msg);
extern int ego_chr_is_flying(int);
extern void fn_ovl_29e8(void *msg);
extern void fn_ovl_8d10(void *msg);
extern void fn_ovl_84a0(void *msg);
extern void fn_ovl_8468(void *msg);
extern void fn_ovl_5e90(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern u8 g_ovl_dat_850[];
extern u8 g_ovl_dat_868[];
extern u8 g_ovl_dat_920[];
extern u8 g_ovl_b_4a0;
extern u8 g_ovl_dat_640[];
extern u8 g_ovl_dat_610[];
extern u8 g_ovl_dat_888[];
extern void *g_ovl_ptr_b0dc;
extern u8 g_ovl_dat_b0b0[];
extern void *g_ovl_ptr_488;
extern u8 g_ovl_dat_8a8[];
extern u8 g_ovl_dat_5b0[];
extern u8 g_ovl_dat_d50[];

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg2c88_09132_16f0;

typedef struct { void *a; void *b; float c; } Msg5fc0;

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];      /* 0x20 */
    u8 b120[0x20];      /* 0x120 = 288 */
    float f140;         /* 0x140 = 320 */
    float f144;         /* 0x144 = 324 */
    float f148;         /* 0x148 = 328 */
    float f14C;         /* 0x14C = 332 */
    u8 b150[0x20];      /* 0x150 = 336 */
    float f170;         /* 0x170 = 368 */
    float f174;         /* 0x174 = 372 */
    float f178;
    float f17C;
    u8 b180[0x150];     /* 0x180 = 384 */
    int w2D0;           /* 0x2D0 = 720 */
    u16 h2D4;           /* 0x2D4 = 724 */
} Ovl9124Eff_09132_16f0;

void ovl_09132_16f0(Ovl9124Eff_09132_16f0 *eff)
{
    ComponentCommandBuffer message;
    ComponentTransformInit *transform;
    u8 *p384 = eff->b180;
    u8 *p288 = eff->b120;
    u8 *p336 = eff->b150;
    u8 *p868 = g_ovl_dat_868;
    u8 *p920;
    u8 *p8a8;
    u8 *pd50;
    u8 *p888;

    message.words[0] = eff;
    message.words[1] = (void *)ego_multi_hit_strike_damage_fade_task_05s;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = g_ovl_dat_850;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    p920 = g_ovl_dat_920;
    ((Msg2c88_09132_16f0 *)message.words)->a = p920;
    ((Msg2c88_09132_16f0 *)message.words)->b = p868;
    ((Msg2c88_09132_16f0 *)message.words)->c = g_ovl_b_4a0;
    ((Msg2c88_09132_16f0 *)message.words)->d = 0;
    fn_ovl_2c88(message.words);

    message.words[0] = p336;
    message.words[1] = p868;
    fn_ovl_5a28(message.words);

    message.words[0] = p288;
    message.words[1] = p868;
    fn_ovl_5a28(message.words);

    {
        float unit = 1.0f;
        void *p640 = g_ovl_dat_640;
        /* DEBT(REG): Hold the fourth scale component in f1 across the node stores. */
        register float scale __asm__("$f1") = 1.1f;
        ComponentTransformInit *init;
        /* DEBT(ORDER): Load both scale values before filling the transform command. */
        __asm__("" : "+f"(scale));
        init = &message.setup.transform;
        *(ComponentTransformNode *volatile *)&init->object = (ComponentTransformNode *)p384;
        *(volatile float *)&eff->f148 = unit;
        {
            /* DEBT(REG): Prepare the rotation node in a1 before storing the parent. */
            register void *p610 __asm__("$5") = g_ovl_dat_610;
            /* DEBT(ORDER): Keep component data and scale live until the command address is ready. */
            __asm__("" : "+r"(p640), "+f"(scale) : "r"(init));
            *(volatile float *)&eff->f14C = scale;
            *(void *volatile *)&init->parent = p868;
            init->componentData = p640;
            message.setup.transform.position = p336;
            init->rotation = p610;
        }
        message.setup.transform.scale = p288;
        eff->f144 = unit;
        eff->f140 = unit;
        transform = init;
    }
    fn_ovl_6bb0(transform);

    if (ego_chr_is_flying(g_ovl_b_4a0) != 0) {
        message.words[0] = p920;
        message.words[1] = &eff->f170;
        message.words[2] = 0;
        fn_ovl_29e8(message.words);

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_888;
        message.words[2] = p384;
        message.words[3] = g_ovl_ptr_b0dc;
        message.words[4] = g_ovl_dat_b0b0;
        message.words[5] = (void *)1;
        fn_ovl_8d10(message.words);
    } else {
        message.words[0] = p920;
        message.words[1] = &eff->f170;
        message.words[2] = (void *)1;
        fn_ovl_29e8(message.words);

        eff->f174 -= 0.2f;

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_888;
        message.words[2] = p384;
        message.words[3] = g_ovl_ptr_b0dc;
        message.words[4] = g_ovl_dat_b0b0;
        message.words[5] = 0;
        fn_ovl_8d10(message.words);
    }

    p8a8 = g_ovl_dat_8a8;
    message.words[0] = p8a8;
    message.words[1] = g_ovl_dat_868;
    message.words[2] = p384;
    message.words[3] = g_ovl_dat_5b0;
    message.words[4] = g_ovl_ptr_488;
    message.words[5] = 0;
    fn_ovl_84a0(message.words);

    message.words[0] = p8a8;
    message.words[1] = 0;
    fn_ovl_8468(message.words);

    pd50 = g_ovl_dat_d50;
    message.words[0] = pd50;
    message.words[1] = g_ovl_dat_888;
    fn_ovl_5e90(message.words);

    *(float *)(pd50 + 108) = 0.5f;
    *(float *)(pd50 + 104) = 0.5f;
    *(float *)(pd50 + 100) = 0.5f;
    *(float *)(pd50 + 96) = 0.5f;
    *(float *)(pd50 + 56) = 0.5f;
    *(float *)(pd50 + 52) = 0.5f;
    *(float *)(pd50 + 48) = 0.5f;

    ((Msg5fc0 *)message.words)->a = pd50;
    ((Msg5fc0 *)message.words)->b = 0;
    ((Msg5fc0 *)message.words)->c = 0.1f;
    EgoBgVal_start_fade(message.words);
}
