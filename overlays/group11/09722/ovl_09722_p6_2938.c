typedef unsigned char u8;

extern void *g_caster_id;
extern int fn_sys_1c5e90(void *a0, void *a1, int a2);
extern void EgoVec_detach_thunk(void *msg);
extern void EgoVec_free(void *msg);
extern void EgoStdMat_detach_thunk(void *msg);
extern void EgoStdMat_free_thunk(void *msg);
extern void EgoSe_detach_thunk(void *msg);
extern void EgoSe_free_thunk(void *msg);
extern void EgoListItm_unlink(void *msg);

void ego_multi_hit_strike_damage_task_07s(void **arg) {
    u8 *ctx = (u8 *)arg[1];
    *(float *)(ctx + 720) += 1.0f / 30.0f;
    switch (*(int *)(ctx + 732)) {
    case 0:
        if (*(float *)(ctx + 720) >= 0.7f) {
            fn_sys_1c5e90(g_caster_id, *(void **)(*(u8 **)(ctx + 736) + 84), 32);
            *(int *)(ctx + 732) += 1;
        }
        break;
    case 1:
        if ((*(int *)(ctx + 264) & 4) != 0) {
            void *m0;
            void *m1;
            void *m2;
            void *m3;
            void *m4;
            void *m5;
            void *m6;
            void *m7;
            void *m8;

            m0 = ctx + 288;
            EgoVec_detach_thunk(&m0);
            m1 = ctx + 288;
            EgoVec_free(&m1);
            m2 = ctx + 336;
            EgoVec_detach_thunk(&m2);
            m3 = ctx + 336;
            EgoVec_free(&m3);
            m4 = ctx + 384;
            EgoStdMat_detach_thunk(&m4);
            m5 = ctx + 384;
            EgoStdMat_free_thunk(&m5);
            m6 = ctx + 740;
            EgoSe_detach_thunk(&m6);
            m7 = ctx + 740;
            EgoSe_free_thunk(&m7);
            m8 = arg[0];
            EgoListItm_unlink(&m8);
            *(int *)(ctx + 732) = 255;
        }
        break;
    }
}
