#include "transform_node_init.h"

extern void fn_ovl_1788(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_3258(void *msg);
extern void fn_ovl_6cb0(void *msg);
extern void fn_ovl_2fb8(void *msg);
extern void fn_ovl_9420(ComponentTransformInit *msg);
extern void fn_ovl_b580(void *msg);
extern void fn_ovl_ad10(void *msg);
extern void fn_ovl_acd8(void *msg);
extern void fn_ovl_5ff8(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern u8 g_ovl_dat_9c0[];
extern u8 g_ovl_dat_cb0[];
extern u8 g_ovl_b_608;
extern u8 g_ovl_dat_9d8[];
extern u8 g_ovl_dat_7b0[];
extern u8 g_ovl_dat_a60[];
extern void *g_ovl_ptr_d94c;
extern u8 g_ovl_dat_9f8[];
extern u8 g_ovl_dat_d920[];
extern void *g_ovl_ptr_5f0;
extern u8 g_ovl_dat_c40[];
extern u8 g_ovl_dat_d50[];

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg3258;

typedef struct {
    void *a;
    void *b;
    float c;
} Msg6128;

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];
    u8 b120[0x20];
    u8 b140[0x10];
    u8 b150[0x20];
    float f170;
    float f174;
    float f178;
    float f17C;
    u8 b180[0x150];
    int w2D0;
    u16 h2D4;
} Ovl9130Eff;

void ovl_09134_1608(Ovl9130Eff *eff) {
    ComponentCommandBuffer message;
    ComponentTransformInit *transform;
    u8 *p336 = eff->b150;
    u8 *p288 = eff->b120;
    u8 *p384 = eff->b180;
    u8 *pcb0;
    u8 *p9d8;
    u8 *p9f8;
    u8 *pc40;
    u8 *pd50;

    message.words[0] = eff;
    message.words[1] = (void *)fn_ovl_1788;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = g_ovl_dat_9c0;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    pcb0 = g_ovl_dat_cb0;
    p9d8 = g_ovl_dat_9d8;
    ((Msg3258 *)message.words)->a = pcb0;
    ((Msg3258 *)message.words)->b = p9d8;
    ((Msg3258 *)message.words)->c = g_ovl_b_608;
    ((Msg3258 *)message.words)->d = 0;
    fn_ovl_3258(message.words);

    message.words[0] = p288;
    message.words[1] = p9d8;
    fn_ovl_6cb0(message.words);

    message.words[0] = pcb0;
    message.words[1] = eff->b140;
    message.words[2] = 0;
    fn_ovl_2fb8(message.words);

    message.words[0] = p336;
    message.words[1] = p9d8;
    fn_ovl_6cb0(message.words);

    {
        float unit = 1.0f;
        void *p7b0 = g_ovl_dat_7b0;
        float scale = 0.9f;
        void *pa60 = g_ovl_dat_a60;
        ComponentTransformInit *init;
        /* DEBT(ORDER): Load both scale values before filling the transform command. */
        __asm__("" : "+f"(scale) : "f"(unit));
        message.setup.transform.object = (ComponentTransformNode *)p384;
        init = &message.setup.transform;
        /* DEBT(ORDER): Store the object before preparing the remaining component pointers. */
        __asm__("" : "+r"(p7b0), "+r"(pa60), "+f"(unit) : "r"(init), "m"(message.setup.transform.object));
        eff->f178 = unit;
        /* DEBT(ORDER): Store the third scale component before passing the command pointer. */
        __asm__("" : "+r"(init));
        {
            ComponentTransformInit *argument = init;
            /* DEBT(ORDER): Keep the fourth component live through the argument copy. */
            __asm__("" : "+f"(scale) : "r"(argument));
            *(volatile float *)&eff->f17C = scale;
            *(void *volatile *)&init->componentData = p7b0;
            *(void *volatile *)&init->rotation = pa60;
            *(void *volatile *)&message.setup.transform.scale = p336;
            *(volatile float *)&eff->f170 = unit;
            *(volatile float *)&eff->f174 = unit;
            *(void *volatile *)&init->parent = p9d8;
            message.setup.transform.position = p288;
            transform = argument;
        }
    }
    fn_ovl_9420(transform);

    p9f8 = g_ovl_dat_9f8;
    message.words[0] = eff->b20;
    message.words[1] = p9f8;
    message.words[2] = p384;
    message.words[3] = g_ovl_ptr_d94c;
    message.words[4] = g_ovl_dat_d920;
    message.words[5] = 0;
    fn_ovl_b580(message.words);

    pc40 = g_ovl_dat_c40;
    message.words[0] = pc40;
    message.words[1] = p9d8;
    message.words[2] = p384;
    message.words[3] = p288;
    message.words[4] = g_ovl_ptr_5f0;
    message.words[5] = 0;
    fn_ovl_ad10(message.words);

    pc40 += 56;
    message.words[0] = pc40;
    message.words[1] = p9d8;
    message.words[2] = p384;
    message.words[3] = p288;
    message.words[4] = g_ovl_ptr_5f0;
    message.words[5] = (void *)1;
    fn_ovl_ad10(message.words);

    message.words[0] = pc40;
    message.words[1] = 0;
    fn_ovl_acd8(message.words);

    pd50 = g_ovl_dat_d50;
    message.words[0] = pd50;
    message.words[1] = p9f8;
    fn_ovl_5ff8(message.words);

    *(float *)(pd50 + 48) = *(float *)(pd50 + 96) = 0.5f;
    *(float *)(pd50 + 56) = *(float *)(pd50 + 100) = *(float *)(pd50 + 104) = *(float *)(pd50 + 108) = 1.0f / 3.0f;
    *(float *)(pd50 + 52) = 1.0f / 3.0f;

    ((Msg6128 *)message.words)->a = pd50;
    ((Msg6128 *)message.words)->b = 0;
    ((Msg6128 *)message.words)->c = 0.1f;
    EgoBgVal_start_fade(message.words);
}
