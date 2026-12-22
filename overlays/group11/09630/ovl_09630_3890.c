#include "p9_camera.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    void *pC4;
    void *pC8;
} StateB48_09630_3890;

extern StateB48_09630_3890 D_01B00B48;
extern P8PppMgr D_01B0BF48;
extern u8 D_01B0C050[];
extern MeshEffect09630 *D_01B0C0B0;


extern void func_01B03688(void);
extern void *func_01B04BF0(int);
extern void func_01B059E8(int, int);
extern void func_01B05A70(int, int);
extern void func_01B05BB0(int);
extern void func_01B05C68(int);
extern void func_01B05E98(int, int);
extern void func_01B06018(int, int);
extern void func_01B06340(int);
extern void *func_01B063B0(int);
extern void func_01B063F0(int);
extern void func_01B06AE8(void *, int);
extern void func_01B07B98(void *);
extern void func_01B09100(int);
extern void func_01B09240(void);
extern P9Camera *func_01B09430(int);
extern void func_01B0AEE8(BlurTrack *, int);
extern void func_01B0B2D0(P8Fade *, int, int, float, float);

void func_01B03890(void)
{
    MeshEffect09630 *w = D_01B0C0B0;
    P9Camera *o;

    func_01B09100(0);
    o = func_01B09430(0);
    o->useTransform = 1;
    func_002DD128(o);
    func_002DD318(o, o, w->heading);
    copy_vec(&o->transform.m[3], &w->poses[0].position);
}

void func_01B03908(void)
{
    func_00103208(func_01B04BF0(1));
    func_00103208(func_01B04BF0(2));
    func_01B063F0(0x3011);
    func_01B063F0(0x3013);
    func_01B06018(-1, 0);
    func_01B06AE8(D_01B0C050, 0);
    func_01B05A70(-1, 1);
    func_01B05E98(-1, 0);
    func_01B059E8(-1, 1);
    func_01B05BB0(1);
    func_01B05C68(1);
    func_00118098(0, 0);
    func_00118098(1, 0);
    func_00117E58(0);
    func_01B07B98(&D_01B0BF48);
    func_01B09240();
    func_001CE9A8(0);
}

void func_01B039D8(void)
{
    func_01B06340(0x3011);
    func_01B06340(0x3013);
}

void func_01B039F8(void)
{
    StateB48_09630_3890 *s = &D_01B00B48;
    void *h;

    h = func_01B063B0(0x3011);
    s->pC4 = h;
    s->b15 = 0x20;
    func_00110648(h, 0);

    h = func_01B063B0(0x3013);
    s->pC8 = h;
    s->b16 = 0x21;
    func_00110648(h, 0);

    s->w04 = 3;
    func_01B03688();
}

void func_01B03A70(void)
{
    MeshEffect09630 *w = D_01B0C0B0;
    BlurTrack *p;

    func_01B0B2D0(&w->fades[0], 0x1E, 0, 1.0f, 0.5f);
    p = &w->blur;
    p->start = 0x64;
    p->onFinish = 0;
    p->end = 0;
    p->delay = 0;
    func_01B0AEE8(p, 0x96);
    func_00118098(0, 0x10000);
    func_00118098(1, 0x8000);
}
