#include "transform_node_init.h"
#include "externs.h"

extern int fn_sys_1c5e90(void *a0, void *a1, int a2);
extern void fn_sys_2dd0b0(void *a0, void *a1);
extern float fn_sys_1aced8(void);
extern void fn_ovl_36a58(ComponentTransformInit *msg);
extern void fn_ovl_38bb8(void *msg);

extern float g_ovl_times_378[];
extern void *g_ovl_ptr_38c;
extern u8 g_ovl_dat_510[];

void boss_fire_burst_task(void **arg) {
    u8 *ctx = (u8 *)arg[1];
    void *words[10];
    void *m_end;
    float t;
    int step;

    t = *(float *)(ctx + 2832) + (1.0f / 30.0f);
    *(float *)(ctx + 2832) = t;
    step = *(int *)(ctx + 2836);
    if (t >= g_ovl_times_378[step]) {
        if (step == 2) {
            u8 *p7b0 = g_ovl_dat_7b0;
            fn_sys_1c5e90(g_ovl_ptr_38c, *(void **)(p7b0 + *(int *)(ctx + 2840) * 160 + 116), 0);
            step = *(int *)(ctx + 2836);
        }

        {
            u8 *p768 = g_ovl_dat_768;
            words[0] = ctx + step * 48 + 1056;
            words[1] = p768;
            fn_ovl_358d0(words);

            fn_sys_2dd0b0(ctx + *(int *)(ctx + 2836) * 48 + 1088, ctx + 1472);

            *(float *)(ctx + *(int *)(ctx + 2836) * 48 + 1088) += (fn_sys_1aced8() - 1.0f) * 8.0f - 4.0f;
            *(float *)(ctx + *(int *)(ctx + 2836) * 48 + 1092) += 2.5f - (fn_sys_1aced8() - 1.0f) * 7.0f;
            {
                float r = (fn_sys_1aced8() - 1.0f) * 8.0f - 4.0f;
                u8 *p = ctx + *(int *)(ctx + 2836) * 48;
                *(float *)(p + 1096) += r;
                *(float *)(p + 1100) = 1.0f;
                words[0] = p + 1248;
                words[1] = p768;
                fn_ovl_358d0(words);
            }

            {
                u8 *p = ctx + *(int *)(ctx + 2836) * 48;
                *(float *)(p + 1280) = 1.0f;
                *(float *)(p + 1284) = 1.0f;
                *(float *)(p + 1288) = 1.0f;
            }
            {
                float s = (fn_sys_1aced8() - 1.0f) * 0.6f + 0.9f;
                int st = *(int *)(ctx + 2836);
                void *p540 = g_ovl_dat_540;
                void *p510 = g_ovl_dat_510;
                /* DEBT(REG): Build the transform address in a0 before filling the command. */
                register void *slot __asm__("$4") = ctx + st * 336 + 1488;
                u8 *p = ctx + st * 48;
                words[4] = slot;
                {
                    ComponentTransformInit *init = (ComponentTransformInit *)(words + 4);
                    /* DEBT(REG): Keep the scale pointer in t0 while setting the position. */
                    register void *p1248 __asm__("$8") = p + 1248;
                    *(volatile float *)(p + 1292) = s;
                    init->parent = p768;
                    init->componentData = p540;
                    *(void *volatile *)&words[7] = p + 1056;
                    init->rotation = p510;
                    words[9] = p1248;
                    fn_ovl_36a58(init);
                }
            }

            {
                int st = *(int *)(ctx + 2836);
                words[0] = (u8 *)(sptr)(st << 8) + (sptr)ctx + 32;
                words[1] = g_ovl_dat_788;
                words[2] = ctx + st * 336 + 1488;
                words[3] = g_ovl_ptr_3af7c;
                words[4] = g_ovl_dat_3af50;
                words[5] = 0;
                fn_ovl_38bb8(words);
            }
        }

        *(int *)(ctx + 2836) += 1;
        if (*(int *)(ctx + 2836) >= 4) {
            m_end = arg[0];
            EgoListItm_unlink(&m_end);
        }
    }
}
