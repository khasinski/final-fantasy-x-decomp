#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09571
 * .text: 0x01B007E0..0x01B00D60 (12 functions: tt_scene main + ppp part + delay loop).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern void *D_006A3BCC;

extern T6_PrOps D_01B00040[];
extern u8 D_01B005B8[];
extern int D_01B005E8;
extern int D_01B005EC;
extern int D_01B005F0;
extern int D_01B005F4;
extern int D_01B005F8;
extern void *D_01B005FC;
extern u8 *D_01B00600;
extern u8 *D_01B00604;
extern HeapCfg *D_01B00608;
extern HeapMgr D_01B00610;
extern Slot80 D_01B00640;
extern void *D_01B006C0;
extern u8 D_01B006C8[];
extern char D_01B011A0[];
extern char D_01B011B8[];
extern char D_01B011C8[];
extern char D_01B011D8[];
extern u8 D_01B01220[];
extern u8 D_01B3C510[];

extern int func_01B00E20(char *, ...);
extern int func_01B00E50(char *, ...);
extern void func_01B00EC0(void *, void *, int);
extern void func_01B00F70(void *);
extern void func_01B010C8(void *);

struct Chr;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *func_0013B150(int);
extern void func_001CDDD8(int);

void func_01B00898(void)
{
    int i;
    /* Five separate busy waits. EE GCC emits the loop delay slots. */
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
}

int func_01B00968(void)
{
    float pos[4];

    D_006A3924 = &D_01B00610;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    func_00107428(D_01B006C0, 0x2B, 0, (struct Vec4 *)pos);
    D_01B00640.pose.position.x = pos[0];
    D_01B00640.pose.position.y = pos[1];
    D_01B00640.pose.position.z = pos[2];
    func_002675B0(&D_01B00640);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00610;
    return func_00267FA0(&D_01B00640, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00A60(void)
{
    D_006A3924 = &D_01B00610;
    func_00267530(&D_01B00640);
    func_01B00E20(D_01B011A0, D_01B005F8);
    return 1;
}

int func_01B00AA8(void)
{
    return 1;
}

int func_01B00AB0(int arg)
{
    HeapCfg *c;

    func_01B00E20(D_01B011B8);
    D_01B005F4 = arg;
    D_01B00600 = D_01B3C510;
    D_01B00604 = D_01B00600 + 0x100000;
    D_01B005FC = D_01B01220;
    func_002B4980(D_01B005FC);
    func_002D02E8(D_01B005FC, 0, 0x3E8, 0x2000);
    D_01B00608 = P8ParticleConfig(D_01B005FC, 0);
    func_002678E0(D_01B00608, D_01B00040);
    func_00267A68(&D_01B00610, D_01B00608, D_01B00600, 0x100000);
    c = D_01B00608;
    BindParticleResources(&D_01B00610, c);
    func_01B00EC0(D_01B006C8, D_01B005B8, 1);
    D_01B006C0 = func_0013B150(0);
    if (D_01B006C0 == 0) {
        func_01B00E50(D_01B011C8);
    }
    return 1;
}

int func_01B00BE0(void)
{
    return 1;
}

int func_01B00BE8(void)
{
    return 1;
}

#define SHARED_FN func_01B00BF0
#define SHARED_S1 D_01B005E8
#define SHARED_S2 D_01B005EC
#define SHARED_S3 D_01B005F4
#define SHARED_S4 D_01B005F0
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int func_01B00CA8(void)
{
    if (func_00116068() == 0 || D_01B005F0 == 0) {
        return 0;
    }
    D_006A3BCC = D_01B00604;
    if (func_0014AA50(0) != 0) {
        func_01B00F70(D_01B006C8);
    }
    if (func_0014AA50(1) != 0) {
        func_01B010C8(D_01B006C8);
        func_01B00E20(D_01B011D8);
        func_001CDDD8(D_01B005F4);
        return 1;
    }
    D_01B005F8++;
    return 1;
}

int func_01B00D50(void)
{
    return 1;
}

int func_01B00D58(void)
{
    return 1;
}
