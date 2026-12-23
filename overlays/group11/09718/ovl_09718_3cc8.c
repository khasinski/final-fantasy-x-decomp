#include "effect_character.h"
#include "ovl_vec.h"
#include "ovl_resident.h"
/* 09718 sub-effect init (900 B, shared by 9455 and 9718). */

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
} Work9718;

extern s32 ego_chr_is_flying(s32);
extern void ego_multi_hit_strike_damage_task_025s(void);
extern void ego_multi_hit_strike_burst_damage_task_025s(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void fn_ovl_9730(void *);
extern void fn_ovl_5a38(void *);
extern void fn_ovl_a8b8(void *);
extern void fn_ovl_ca18(void *);
extern void fn_ovl_c1a8(void *);
extern void fn_ovl_c170(void *);

extern u8 g_ovl_dat_670[];
extern u8 g_ovl_dat_6a0[];
extern u8 g_ovl_dat_8b0[];
extern u8 g_ovl_dat_8c8[];
extern u8 g_ovl_dat_8e8[];
extern u8 g_ovl_dat_edb0[];
extern void *g_ovl_ptr_4d8;
extern void *g_ovl_ptr_eddc;

void heat_blaster_burst_start(Work9718 *w, EgoChr *target, float scale)
{
    void *p[10];
    u8 *sub220;
    /* DEBT(REG): Keep sub280 in $17 to match the original register allocation. */
    register u8 *sub280 __asm__("$17");
    /* DEBT(REG): Keep sub2E0 in $18 to match the original register allocation. */
    register u8 *sub2E0 __asm__("$18");
    u8 *sub594;
    u8 *p8c8;
    float c99;
    float c10;
    float cm5;

    if (ego_chr_is_flying(target->id) != 0) {
        p[0] = w;
        p[1] = (void *)ego_multi_hit_strike_damage_task_025s;
        p[2] = w;
        EgoTask_init(p);

        p[0] = g_ovl_dat_8b0;
        p[1] = w;
        EgoTaskTag_push_back(p);

        p8c8 = g_ovl_dat_8c8;
        sub220 = w->sub220;
        p[0] = sub220;
        p[1] = p8c8;
        fn_ovl_9730(p);

        sub280 = w->sub280;
        sub2E0 = w->sub2E0;
        p[0] = target;
        p[1] = &w->pos240;
        p[2] = 0;
        fn_ovl_5a38(p);

        p[0] = sub280;
        p[1] = p8c8;
        fn_ovl_9730(p);

        {
            float f1 = 1.0f;
            void *p670 = g_ovl_dat_670;
            void **v0;
            /* DEBT(ORDER): Keep f1 live at this point to preserve instruction scheduling. */
            __asm__("" : "+f"(f1));
            p[4] = sub2E0;
            v0 = &p[4];
            {
                void *p6a0 = g_ovl_dat_6a0;
                /* DEBT(ORDER): Keep p670 live at this point to preserve instruction scheduling. */
                /* DEBT(ORDER): Keep p6a0, v0 live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(p670) : "r"(v0), "f"(f1) : "memory");
                w->scale2A0.w = scale;
                {
                    void **a0_ = v0;
                    /* DEBT(ORDER): Keep a0_, f1 live at this point to preserve instruction scheduling. */
                    __asm__("" : "+f"(f1) : "r"(a0_) : "memory");
                    *(volatile float *)&w->scale2A0.z = f1;
                    *(void *volatile *)&v0[1] = p8c8;
                    *(void *volatile *)&v0[2] = p6a0;
                    *(void *volatile *)&v0[4] = p670;
                    *(void *volatile *)&p[9] = sub280;
                    *(volatile float *)&w->scale2A0.x = f1;
                    *(volatile float *)&w->scale2A0.y = f1;
                    p[7] = sub220;
                    fn_ovl_a8b8(a0_);
                }
            }
        }

        p[0] = w->sub20;
        p[1] = g_ovl_dat_8e8;
        p[2] = sub2E0;
        p[3] = g_ovl_ptr_eddc;
        p[4] = g_ovl_dat_edb0;
        p[5] = (void *)3;
        fn_ovl_ca18(p);
    } else {
        p[0] = w;
        p[1] = (void *)ego_multi_hit_strike_burst_damage_task_025s;
        p[2] = w;
        EgoTask_init(p);

        p[0] = g_ovl_dat_8b0;
        p[1] = w;
        EgoTaskTag_push_back(p);

        p8c8 = g_ovl_dat_8c8;
        sub220 = w->sub220;
        p[0] = sub220;
        p[1] = p8c8;
        fn_ovl_9730(p);

        sub280 = w->sub280;
        sub2E0 = w->sub2E0;
        p[0] = target;
        p[1] = &w->pos240;
        p[2] = 0;
        fn_ovl_5a38(p);

        p[0] = sub280;
        p[1] = p8c8;
        fn_ovl_9730(p);

        w->scale2A0.x = 1.0f;
        w->scale2A0.y = 1.0f;
        w->scale2A0.z = 1.0f;
        w->scale2A0.w = scale;
        p[0] = sub2E0;
        p[1] = p8c8;
        p[2] = g_ovl_dat_6a0;
        p[3] = sub220;
        p[4] = g_ovl_dat_670;
        p[5] = sub280;
        fn_ovl_a8b8(p);

        p[0] = w->sub20;
        p[1] = g_ovl_dat_8e8;
        p[2] = sub2E0;
        p[3] = g_ovl_ptr_eddc;
        p[4] = g_ovl_dat_edb0;
        p[5] = (void *)2;
        fn_ovl_ca18(p);
    }

    sub594 = w->sub594;
    p[0] = sub594;
    p[1] = g_ovl_dat_8c8;
    p[2] = g_ovl_dat_6a0;
    p[3] = sub220;
    p[4] = g_ovl_ptr_4d8;
    p[5] = 0;
    fn_ovl_c1a8(p);

    c99 = 0.99f;
    p[0] = sub594;
    p[1] = 0;
    fn_ovl_c170(p);

    c10 = 10.0f;
    cm5 = -5.0f;
    w->pos240.x += (frnd() - c99) * c10 + cm5;
    w->pos240.y += (frnd() - c99) * 4.0f + -2.0f;
    w->pos240.z += (frnd() - c99) * c10 + cm5;

    w->f580 = 0.0f;
    w->f584 = scale;
    w->w588 = 0;
    w->w590 = target;
    w->state = 0;
}
