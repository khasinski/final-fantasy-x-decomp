typedef unsigned char u8;
typedef unsigned short u16;
extern void EgoSe_start_thunk(void *);
extern int fn_sys_1c5e90(void *, int, int);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoListItm_unlink(void *);
extern u8 g_scene_ses[];
extern void *g_caster_id;
extern u8 g_bg_light[];

typedef struct { void *a; void *b; float c; float d; } Msg5ef0;

void firaga_task(void **arg) {
    u8 *ctx = (u8 *)arg[1];
    Msg5ef0 m;
    void *m_end;
    *(float *)(ctx + 720) += 1.0f / 30.0f;
    switch (*(u16 *)(ctx + 724)) {
    case 0:
        if (*(float *)(ctx + 720) >= 0.1f) {
            m.a = g_scene_ses;
            m.b = 0;
            EgoSe_start_thunk(&m);
            *(u16 *)(ctx + 724) += 1;
        }
        break;
    case 1:
        if (*(float *)(ctx + 720) >= 0.8f) {
            fn_sys_1c5e90(g_caster_id, -5, 0);
            *(u16 *)(ctx + 724) += 1;
        }
        break;
    case 2:
        if (*(float *)(ctx + 720) >= 2.0f) {
            u8 *p = g_bg_light;
            *(float *)(p + 108) = 1.0f;
            *(float *)(p + 104) = 1.0f;
            *(float *)(p + 100) = 1.0f;
            *(float *)(p + 96) = 1.0f;
            *(float *)(p + 56) = 1.0f;
            *(float *)(p + 52) = 1.0f;
            *(float *)(p + 48) = 1.0f;
            m.a = p;
            m.b = 0;
            m.c = 0.05f;
            m.d = 1.0f;
            EgoBgVal_start_fade_with_threshold(&m);
            m_end = arg[0];
            EgoListItm_unlink(&m_end);
        }
        break;
    }
}
