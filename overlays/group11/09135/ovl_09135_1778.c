#include "transform_node_init.h"
#include "externs.h"

extern void firaga_uw_task(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_3140(void *msg);
extern void fn_ovl_6b98(void *msg);
extern void fn_ovl_2ea0(void *msg);
extern void fn_ovl_9308(ComponentTransformInit *msg);
extern void fn_ovl_b468(void *msg);
extern void fn_ovl_abf8(void *msg);
extern void fn_ovl_abc0(void *msg);
extern void fn_ovl_5ee0(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern u8 g_ovl_dat_0b90[];
extern u8 g_ovl_dat_08b8[];
extern u8 g_ovl_dat_0940[];
extern void *g_ovl_res;
extern u8 g_ovl_mgr[];
extern u8 g_ovl_dat_0b20[];
extern u8 g_ovl_light[];

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg3140;

typedef struct {
    void *a;
    void *b;
    float c;
} Msg6010;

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
} Ovl9135Eff;

void firaga_uw_start(Ovl9135Eff *eff) {
    ComponentCommandBuffer message;
    ComponentTransformInit *transform;
    u8 *p288 = eff->b120;
    u8 *p384 = eff->b180;
    u8 *p336 = eff->b150;
    u8 *pb90;
    u8 *p8b8;
    u8 *p8d8;
    u8 *pb20;
    u8 *pb20_2;
    u8 *plight;

    message.words[0] = eff;
    message.words[1] = (void *)firaga_uw_task;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = g_ovl_dat_08a0;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    pb90 = g_ovl_dat_0b90;
    p8b8 = g_ovl_dat_08b8;
    ((Msg3140 *)message.words)->a = pb90;
    ((Msg3140 *)message.words)->b = p8b8;
    ((Msg3140 *)message.words)->c = g_ovl_b4f0;
    ((Msg3140 *)message.words)->d = 0;
    fn_ovl_3140(message.words);

    message.words[0] = p288;
    message.words[1] = p8b8;
    fn_ovl_6b98(message.words);

    message.words[0] = pb90;
    message.words[1] = eff->b140;
    message.words[2] = 0;
    fn_ovl_2ea0(message.words);

    message.words[0] = p336;
    message.words[1] = p8b8;
    fn_ovl_6b98(message.words);

    {
        float unit = 1.0f;
        void *p690 = g_ovl_dat_0690;
        float scale = 0.9f;
        void *p940 = g_ovl_dat_0940;
        ComponentTransformInit *init;
        /* DEBT(ORDER): Load both scale values before filling the transform command. */
        __asm__("" : "+f"(scale) : "f"(unit));
        message.setup.transform.object = (ComponentTransformNode *)p384;
        init = &message.setup.transform;
        /* DEBT(ORDER): Store the object before preparing the remaining component pointers. */
        __asm__("" : "+r"(p690), "+r"(p940), "+f"(unit) : "r"(init), "m"(message.setup.transform.object));
        eff->f178 = unit;
        /* DEBT(ORDER): Store the third scale component before passing the command pointer. */
        __asm__("" : "+r"(init));
        {
            ComponentTransformInit *argument = init;
            /* DEBT(ORDER): Keep the fourth component live through the argument copy. */
            __asm__("" : "+f"(scale) : "r"(argument));
            *(volatile float *)&eff->f17C = scale;
            *(void *volatile *)&init->componentData = p690;
            *(void *volatile *)&init->rotation = p940;
            *(void *volatile *)&message.setup.transform.scale = p336;
            *(volatile float *)&eff->f170 = unit;
            *(volatile float *)&eff->f174 = unit;
            *(void *volatile *)&init->parent = p8b8;
            message.setup.transform.position = p288;
            transform = argument;
        }
    }
    fn_ovl_9308(transform);

    p8d8 = g_ovl_dat_08d8;
    message.words[0] = eff->b20;
    message.words[1] = p8d8;
    message.words[2] = p384;
    message.words[3] = g_ovl_res;
    message.words[4] = g_ovl_mgr;
    message.words[5] = 0;
    fn_ovl_b468(message.words);

    pb20 = g_ovl_dat_0b20;
    pb20_2 = pb20 + 56;
    message.words[0] = pb20;
    message.words[1] = p8b8;
    message.words[2] = p384;
    message.words[3] = p288;
    message.words[4] = g_ovl_p4d8;
    message.words[5] = 0;
    fn_ovl_abf8(message.words);

    message.words[0] = pb20;
    message.words[1] = 0;
    fn_ovl_abc0(message.words);

    message.words[0] = pb20_2;
    message.words[1] = p8b8;
    message.words[2] = p384;
    message.words[3] = p288;
    message.words[4] = g_ovl_p4d8;
    message.words[5] = (void *)1;
    fn_ovl_abf8(message.words);

    message.words[0] = pb20_2;
    message.words[1] = 0;
    fn_ovl_abc0(message.words);

    plight = g_ovl_light;
    message.words[0] = plight;
    message.words[1] = p8d8;
    fn_ovl_5ee0(message.words);

    *(float *)(plight + 48) = *(float *)(plight + 96) = 0.5f;
    *(float *)(plight + 56) = *(float *)(plight + 100) = *(float *)(plight + 104) = *(float *)(plight + 108) = 1.0f / 3.0f;
    *(float *)(plight + 52) = 1.0f / 3.0f;

    ((Msg6010 *)message.words)->a = plight;
    ((Msg6010 *)message.words)->b = 0;
    ((Msg6010 *)message.words)->c = 0.1f;
    EgoBgVal_start_fade(message.words);
}
