#include "ffx/model_work.h"
#include "mdc_draw.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x104];
    float f104;
} State9319_09319;

typedef struct {
    u8 pad00[0x04];
    s32 w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 pad16[0xAE];
    void *pC4;
} Obj758;

extern float D_01B006D8[];
extern Obj758 D_01B00758;
extern MdcHdr *D_01B056E8;
extern State9319_09319 *D_01B056EC;
extern u8 *D_01B056F0;

extern void *func_001038F8(void);
extern void func_001051A0(void *, int, int);
extern void func_0010D4D8(void *, int);
extern void func_00110820(void *, int);
extern void func_00110AC0(void *, int);
extern void func_00110BC8(void *, int, int);
extern void func_00117A68(void *);
extern void func_002A3BD8(void *, void *);
extern void func_002A3CA0(void *, void *, int, int, int, int);
struct Chr;

extern int func_01B01660(int);
extern void *func_01B016F8(int);
extern void *func_01B01D28(int);
extern void func_01B02948(int, int);
extern void *func_01B02EB8(void *);
extern void func_01B02F80(float (*)[4], float (*)[4]);
extern void func_01B03240(int, int, int);

void ovl_09319_1200(void)
{
    Obj758 *o = &D_01B00758;
    void *s1;
    int s0;

    s1 = func_01B02EB8(func_01B01D28(0));
    o->b15 = 32;
    o->w04 = 2;
    o->pC4 = s1;
    s0 = func_01B01660(0);
    func_01B03240(1, 15360, 12000);
    if (s0 == 13) {
        func_00110BC8(s1, 1, 1);
    }
    op_mdc_all_make_delhide(D_01B056E8, s1, 1, 0);
    func_00110AC0(s1, 0);
    if (s0 == 8) {
        func_001051A0(s1, 1, 18);
    } else {
        func_001051A0(s1, 1, 16);
    }
    func_00110820(s1, 0);
    func_00110648(s1, 0);
    func_01B02948(1, 1);
    func_00117A68(s1);
    func_002A3BD8(s1, D_01B056F0);
}

void ovl_09319_1318(void)
{
    State9319_09319 *s0 = D_01B056EC;
    s0->f104 = D_01B006D8[func_01B01660(0) - 8];
}

void ovl_09319_1360(float (*a0)[4], u8 a1)
{
    OverlayDraw draw;
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    void *s0;

    func_002A3CA0(func_01B016F8(1), D_01B056F0, 0, -128, -32, 0);
    s0 = func_01B016F8(1);
    func_0010D4A0(s0, -1);
    func_0010D4D8(s0, -1);

    draw.flags = 28;
    draw.packetStart = func_001038F8();
    draw.drawIdLo = 68;
    draw.drawIdHi = 128;
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 0;
    draw.green = 0;
    draw.blue = 0;
    draw.alpha = 0;
    draw.x1C = -128;
    draw.x1D = -128;
    draw.x1E = -128;
    draw.x1F = a1;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.x40 = 0;
    draw.x42 = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    draw.baseLevel = 0;
    draw.lightLevel = 0;

    func_01B02F80(m1, m2);
    func_002DCE38(m0, m2, a0);
    func_002DCE38(m0, m1, m0);
    func_002DD128(m4);
    func_002DD128(m3);
    draw.matrix = m0;
    draw.lightColors = m4;
    draw.lightPositions = m3;
    draw.localMatrix = a0;
    func_002B7BE8(D_01B056E8, mdcRequest(&draw), a0, m2, m1);
}
