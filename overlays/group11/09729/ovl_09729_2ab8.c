#include "transform_node_init.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];
    u8 b120[0x20];
    float f140;
    float f144;
    float f148;
    float f14C;
    u8 b150[0x20];
    float f170;
    float f174;
    float f178;
    float f17C;
    u8 b180[0x150];
    int w2D0;
    float f2D4;
    int w2D8;
    int w2DC;
    void *p2E0;
    u8 b2E4[0x10];
} Ovl9729Eff;

extern void *g_ovl_ptr_05a0;
extern u8 g_ovl_dat_0740[];
extern u8 g_ovl_dat_0770[];
extern u8 g_ovl_dat_0980[];
extern u8 g_ovl_dat_0998[];
extern u8 g_ovl_dat_09b8[];
extern u8 g_ovl_mgr[];
extern void *g_ovl_res;

extern void ego_multi_hit_strike_damage_task_09s(void);
extern void fn_ovl_4808(void *);
extern void fn_ovl_8500(void *);
extern void fn_ovl_9688(ComponentTransformInit *msg);
extern void fn_ovl_af40(void *);
extern void fn_ovl_af78(void *);
extern void fn_ovl_b7e8(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void flash_flood_uw_burst_start(Ovl9729Eff *eff, void *tgt, float scale) {
    ComponentCommandBuffer message;
    u8 *p288 = eff->b120;
    u8 *p336 = eff->b150;
    u8 *p384 = eff->b180;
    u8 *p740 = eff->b2E4;
    /* DEBT(REG): Hold the parent in s1 so component data stays in s2. */
    register u8 *p998 __asm__("$17");

    message.words[0] = eff;
    message.words[1] = (void *)ego_multi_hit_strike_damage_task_09s;
    message.words[2] = eff;
    EgoTask_init(message.words);

    message.words[0] = g_ovl_dat_0980;
    message.words[1] = eff;
    EgoTaskTag_push_back(message.words);

    p998 = g_ovl_dat_0998;
    message.words[0] = p288;
    message.words[1] = p998;
    fn_ovl_8500(message.words);

    message.words[0] = p336;
    message.words[1] = p998;
    fn_ovl_8500(message.words);

    {
        /* DEBT(ORDER): The barriers keep the vector values live while interleaving node and command stores. */
        ComponentTransformInit *init;
        float f0 = 1.0f;
        __asm__("" : "+f"(f0));
        {
            void *v0 = g_ovl_dat_0740;
            *(ComponentTransformNode *volatile *)&message.setup.transform.object = (ComponentTransformNode *)p384;
            init = &message.setup.transform;
            __asm__("" : "+f"(f0) : "r"(init), "r"(v0));
            *(volatile float *)&eff->f17C = scale;
            *(volatile float *)&eff->f178 = f0;
            init->rotation = v0;
            *(void *volatile *)&message.setup.transform.scale = p336;
            {
                ComponentTransformInit *argument;
                argument = init;
                *(volatile float *)&eff->f170 = f0;
                *(volatile float *)&eff->f174 = f0;
                *(void *volatile *)&init->parent = p998;
                init->componentData = g_ovl_dat_0770;
                message.setup.transform.position = p288;
                fn_ovl_9688(argument);
            }
        }
    }

    message.words[0] = tgt;
    message.words[1] = &eff->f140;
    message.words[2] = 0;
    fn_ovl_4808(message.words);

    message.words[0] = eff->b20;
    message.words[1] = g_ovl_dat_09b8;
    message.words[2] = p384;
    message.words[3] = g_ovl_res;
    message.words[4] = g_ovl_mgr;
    message.words[5] = (void *)1;
    fn_ovl_b7e8(message.words);

    message.words[0] = p740;
    message.words[1] = p998;
    message.words[2] = g_ovl_dat_0770;
    message.words[3] = p288;
    message.words[4] = g_ovl_ptr_05a0;
    message.words[5] = 0;
    fn_ovl_af78(message.words);

    message.words[0] = p740;
    message.words[1] = 0;
    fn_ovl_af40(message.words);

    eff->f140 += (frnd() - 0.99f) * 10.0f + (-5.0f);
    eff->f148 += (frnd() - 0.99f) * 10.0f + (-5.0f);
    eff->f2D4 = scale;
    eff->p2E0 = tgt;
    eff->w2D0 = 0;
    eff->w2D8 = 0;
    eff->w2DC = 0;
}
