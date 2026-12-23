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
extern void fn_ovl_34e0(void *msg);
extern void fn_ovl_3240(void *msg);
extern void fn_ovl_8cf8(void *msg);
extern void fn_ovl_8cc0(void *msg);

extern u8 g_ovl_b398;
extern u8 g_ovl_dat_0820[];
extern u8 g_ovl_dat_07a8[];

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

    m0[0] = g_ovl_dat_0750;
    m0[1] = eff;
    EgoTaskTag_push_back(m0);

    p820 = g_ovl_dat_0820;
    p768 = g_ovl_dat_0768;
    ((Msg34e0 *)m0)->a = p820;
    ((Msg34e0 *)m0)->b = p768;
    ((Msg34e0 *)m0)->c = g_ovl_b398;
    ((Msg34e0 *)m0)->d = 0;
    fn_ovl_34e0(m0);

    m0[0] = p1248;
    m0[1] = p768;
    fn_ovl_6280(m0);

    m0[0] = p820;
    m0[1] = eff->b500;
    m0[2] = 0;
    fn_ovl_3240(m0);

    {
        void *p370 = g_ovl_p370;
        void **v0;
        p7a8 = g_ovl_dat_07a8;
        p540 = g_ovl_dat_0540;
        v0 = m0 + 4;
        m0[4] = p7a8;
        m0[8] = p370;
        p7a8_2 = p7a8 + 56;
        v0[1] = p768;
        v0[2] = p540;
        m0[7] = p1248;
        m0[9] = 0;
        fn_ovl_8cf8(v0);
    }

    m0[0] = p7a8;
    m0[1] = 0;
    fn_ovl_8cc0(m0);

    m0[0] = p7a8_2;
    m0[1] = p768;
    m0[2] = p540;
    m0[3] = p1248;
    m0[4] = g_ovl_p370;
    m0[5] = (void *)1;
    fn_ovl_8cf8(m0);

    m0[0] = p7a8_2;
    m0[1] = 0;
    fn_ovl_8cc0(m0);

    eff->wB10 = 0;
    eff->wB14 = 0;
}
