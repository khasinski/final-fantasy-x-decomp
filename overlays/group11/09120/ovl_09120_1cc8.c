#include "externs.h"
typedef unsigned char u8;

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg34e0;

typedef struct {
    u8 pad00[0x4E0];
    u8 b4E0[0x20];
    u8 b500[0x610];
    int wB10;
    int wB14;
} Ovl9120Eff_09120;

extern void fire_burst_task(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void EgoChr_init(void *msg);
extern void EgoChr_get_optpos17_grounded_thunk(void *msg);
extern void EgoSe_init(void *msg);
extern void EgoSe_start_thunk(void *msg);

extern u8 g_target_ids;
extern u8 g_target_ego_chr[];
extern u8 g_burst_ses[];

void fire_burst_start(Ovl9120Eff_09120 *eff) {
    void *m0[10];
    u8 *p1248 = eff->b4E0;
    u8 *p768;
    u8 *p820;
    u8 *p7a8;
    u8 *p7a8_2;
    u8 *p540;

    m0[0] = eff;
    m0[1] = (void *)fire_burst_task;
    m0[2] = eff;
    EgoTask_init(m0);

    m0[0] = g_task_tag;
    m0[1] = eff;
    EgoTaskTag_push_back(m0);

    p820 = g_target_ego_chr;
    p768 = g_scene_root;
    ((Msg34e0 *)m0)->a = p820;
    ((Msg34e0 *)m0)->b = p768;
    ((Msg34e0 *)m0)->c = g_target_ids;
    ((Msg34e0 *)m0)->d = 0;
    EgoChr_init(m0);

    m0[0] = p1248;
    m0[1] = p768;
    fn_ovl_6280(m0);

    m0[0] = p820;
    m0[1] = eff->b500;
    m0[2] = 0;
    EgoChr_get_optpos17_grounded_thunk(m0);

    {
        void *p370 = g_effect_oef2;
        void **v0;
        p7a8 = g_burst_ses;
        p540 = g_root_mat;
        v0 = m0 + 4;
        m0[4] = p7a8;
        m0[8] = p370;
        p7a8_2 = p7a8 + 56;
        v0[1] = p768;
        v0[2] = p540;
        m0[7] = p1248;
        m0[9] = 0;
        EgoSe_init(v0);
    }

    m0[0] = p7a8;
    m0[1] = 0;
    EgoSe_start_thunk(m0);

    m0[0] = p7a8_2;
    m0[1] = p768;
    m0[2] = p540;
    m0[3] = p1248;
    m0[4] = g_effect_oef2;
    m0[5] = (void *)1;
    EgoSe_init(m0);

    m0[0] = p7a8_2;
    m0[1] = 0;
    EgoSe_start_thunk(m0);

    eff->wB10 = 0;
    eff->wB14 = 0;
}
