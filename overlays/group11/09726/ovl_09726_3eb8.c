#include "transform_node_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x54];
    int w54;
} OvlTarget_09726_3eb8;

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x200];
    u8 b220[0x20];
    float f240;
    float f244;
    float f248;
    float f24C;
    u8 pad250[0x30];
    u8 b280[0x20];
    float f2A0;
    float f2A4;
    float f2A8;
    float f2AC;
    u8 pad2B0[0x30];
    u8 b2E0[0x2A0];
    float f580;
    float f584;
    int w588;
    int w58C;
    OvlTarget_09726_3eb8 *p590;
    u8 b594[0x10];
} Ovl9726Eff_09726_3eb8;

extern void *g_ovl_ptr_7f8;
extern u8 g_ovl_dat_0bd0[];

extern void rolling_thunder_burst_task(void);
extern void fn_ovl_5d10(void *);
extern void fn_ovl_ab90(ComponentTransformInit *msg);
extern void fn_ovl_c448(void *);
extern void fn_ovl_c480(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void rolling_thunder_burst_start(Ovl9726Eff_09726_3eb8 *eff, OvlTarget_09726_3eb8 *tgt, float scale) {
    ComponentCommandBuffer message;
    u8 *p544 = eff->b220;
    u8 *p736 = eff->b2E0;
    u8 *p640 = eff->b280;
    u8 *pbe8 = g_ovl_dat_0be8;
    u8 *p1428;

    message.words[0] = eff;
    message.words[1] = (void *)rolling_thunder_burst_task;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = g_ovl_dat_0bd0;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    message.words[0] = p544;
    message.words[1] = pbe8;
    fn_ovl_9a08(message.words);

    message.words[0] = p640;
    message.words[1] = pbe8;
    fn_ovl_9a08(message.words);

    {
        /* DEBT(ORDER): The barriers keep the vector values live while interleaving node and command stores. */
        ComponentTransformInit *command;
        float f0 = 1.0f;
        void *p990 = g_ovl_dat_0990;
        void *p9c0 = g_ovl_dat_09c0;
        ComponentTransformInit *init;
        __asm__("" : "+f"(f0));
        message.setup.transform.object = (ComponentTransformNode *)p736;
        init = &message.setup.transform;
        __asm__("" : "+r"(p990) : "r"(init), "m"(message.setup.transform.object), "f"(f0));
        eff->f2A8 = f0;
        __asm__("" : "+r"(init));
        {
            ComponentTransformInit *argument = init;
            __asm__("" : "+r"(init));
            *(void *volatile *)&init->parent = pbe8;
            *(void *volatile *)&init->componentData = p9c0;
            init->rotation = p990;
            *(void *volatile *)&message.setup.transform.scale = p640;
            *(volatile float *)&eff->f2A0 = f0;
            *(volatile float *)&eff->f2A4 = f0;
            message.setup.transform.position = p544;
            command = argument;
        }
        fn_ovl_ab90(command);
    }

    if (ego_chr_is_flying(tgt->w54) != 0) {
        message.words[0] = tgt;
        message.words[1] = &eff->f240;
        message.words[2] = 0;
        fn_ovl_5d10(message.words);

        eff->f244 += (frnd() - 0.99f) * 20.0f + (-10.0f);
        eff->f2AC = (scale * 1.2f) * 0.9f;

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_0c08;
        message.words[2] = p736;
        message.words[3] = g_ovl_res;
        message.words[4] = g_ovl_mgr;
        message.words[5] = (void *)2;
        fn_ovl_ccf0(message.words);
    } else {
        message.words[0] = tgt;
        message.words[1] = &eff->f240;
        message.words[2] = (void *)1;
        fn_ovl_5d10(message.words);

        eff->f244 -= 0.2f;
        eff->f2AC = (scale * 0.3f) * 0.8f;

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_0c08;
        message.words[2] = p736;
        message.words[3] = g_ovl_res;
        message.words[4] = g_ovl_mgr;
        message.words[5] = (void *)1;
        fn_ovl_ccf0(message.words);
    }

    p1428 = eff->b594;
    message.words[0] = p1428;
    message.words[1] = g_ovl_dat_0be8;
    message.words[2] = g_ovl_dat_09c0;
    message.words[3] = p544;
    message.words[4] = g_ovl_ptr_7f8;
    message.words[5] = 0;
    fn_ovl_c480(message.words);

    message.words[0] = p1428;
    message.words[1] = 0;
    fn_ovl_c448(message.words);

    eff->f240 += (frnd() - 0.99f) * 20.0f + (-10.0f);
    eff->f248 += (frnd() - 0.99f) * 20.0f + (-10.0f);
    eff->f584 = scale;
    eff->p590 = tgt;
    eff->f580 = 0.0f;
    eff->w588 = 0;
    eff->w58C = 0;
}
