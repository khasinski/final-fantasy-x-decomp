/* 09662 sub-effect init (604 B). */

#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x20];
    u8 sub20[0x200];
    u8 sub220[0x20];
    Vec4 pos240;
    u8 pad250[0x30];
    u8 sub280[0x20];
    Vec4 scale2A0;
    u8 pad2B0[0x30];
    u8 sub2E0[0x2A0];
    float f580;
    float f584;
    s32 w588;
    s32 state;
    void *w590;
    u8 sub594[0x40];
} Work9662_09662;

extern void ego_multi_hit_strike_damage_task_025s(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void fn_ovl_c1a8(void *);
extern void fn_ovl_c170(void *);

extern u8 g_ovl_dat_8b0[];
extern void *g_ovl_ptr_4d8;
extern void *g_ovl_ptr_eddc;

void heat_blaster_uw_burst_start(Work9662_09662 *w, void *target, float scale)
{
    void *p[10];
    u8 *sub220 = w->sub220;
    u8 *sub280 = w->sub280;
    u8 *sub2E0 = w->sub2E0;
    u8 *sub594 = w->sub594;
    u8 *p8c8;
    u8 *p6a0;
    float c99;
    float c10;
    float cm5;

    {
        register void *v0_ __asm__("$2") = (void *)ego_multi_hit_strike_damage_task_025s; /* DEBT(REG): pin to match ee-gcc register allocation */
        p[0] = w;
        p[2] = w;
        p[1] = v0_;
        EgoTask_init(p);
    }

    c99 = 0.99f;
    p[0] = g_ovl_dat_8b0;
    p[1] = w;
    EgoTaskTag_push_back(p);

    c10 = 10.0f;
    p8c8 = g_ovl_dat_8c8;
    p[0] = sub220;
    p[1] = p8c8;
    fn_ovl_9730(p);

    cm5 = -5.0f;
    p[0] = target;
    p[1] = &w->pos240;
    p[2] = 0;
    fn_ovl_5a38(p);

    p[0] = sub280;
    p[1] = p8c8;
    fn_ovl_9730(p);

    {
        float f0 = 1.0f;
        void *p670 = g_ovl_dat_670;
        void **v1;
        __asm__("" : "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p[4] = sub2E0;
        v1 = &p[4];
        __asm__("" : "+f"(f0) : "r"(v1) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" :  : "r"(p670)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(volatile float *)&w->scale2A0.w = scale;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(volatile float *)&w->scale2A0.z = f0;
        p6a0 = g_ovl_dat_6a0;
        v1[4] = p670;
        *(void *volatile *)&p[9] = sub280;
        {
            void **a0_ = v1;
            *(volatile float *)&w->scale2A0.x = f0;
            *(volatile float *)&w->scale2A0.y = f0;
            v1[1] = p8c8;
            *(void *volatile *)&v1[2] = p6a0;
            p[7] = sub220;
            fn_ovl_a8b8(a0_);
        }
    }

    p[0] = w->sub20;
    p[1] = g_ovl_dat_8e8;
    p[2] = sub2E0;
    p[3] = g_ovl_ptr_eddc;
    p[4] = g_ovl_dat_edb0;
    p[5] = 0;
    fn_ovl_ca18(p);

    p[0] = sub594;
    p[1] = p8c8;
    p[2] = p6a0;
    p[3] = sub220;
    p[4] = g_ovl_ptr_4d8;
    p[5] = 0;
    fn_ovl_c1a8(p);

    p[0] = sub594;
    p[1] = 0;
    fn_ovl_c170(p);

    w->pos240.x += (frnd() - c99) * c10 + cm5;
    w->pos240.y += (frnd() - c99) * 4.0f + -2.0f;
    w->pos240.z += (frnd() - c99) * c10 + cm5;

    w->f584 = scale;
    w->w590 = target;
    w->f580 = 0.0f;
    w->w588 = 0;
    w->state = 0;
}
