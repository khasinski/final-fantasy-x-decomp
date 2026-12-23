#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int D_01B00458;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern Slot80 D_01B00530;
extern float D_01B00BD0[4];
extern char D_01B02B38[];


extern int func_01B01EB0(char *, ...);

int sahagin_eaten_pole_init(void)
{
    func_01B01EB0(D_01B02B38, D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppStartPart(&D_01B00530, 0x1000, PARTICLE_PART(D_01B00474->parts, 0), 1);
    {
        float f1;
        float f0;
        float f3;
        /* DEBT(REG): Keep f2 in $f2 to avoid a register copy during setup. */
        register float f2 __asm__("$f2");
        /* DEBT(REG): Keep f4 in $f4 to avoid an extra move. */
        register float f4 __asm__("$f4");
        float *bd0;
        int one;
        int ret;

        f1 = 1.0f;
        /* DEBT(ORDER): Keep f1 live across this instruction boundary. */
        bd0 = D_01B00BD0;
        f0 = 0.3125f;
        /* DEBT(ORDER): Keep f0, f1 live across this instruction boundary. */
        __asm__("" : "+f"(f0) : "f"(f1));
        /* DEBT(ORDER): Keep bd0, f0 live across this instruction boundary. */
        __asm__("" : "+r"(bd0) : "f"(f0) : "$2");
        f3 = -154.371979f;
        one = 1;
        /* DEBT(ORDER): Keep one, f3 live across this instruction boundary. */
        __asm__("" : "+r"(one) : "f"(f3));
        bd0[3] = f1;
        ret = 1;
        f2 = 16.6666718f;
        /* DEBT(ORDER): Keep f2, ret live across the preceding stores. */
        __asm__("" : "+r"(ret), "+r"(one) : "r"(bd0), "m"(bd0[3]), "m"(D_01B00530.pose.scale[1]), "m"(D_01B00530.pose.scale[3]));
        D_01B00530.pose.position.z = f3;
        D_01B00530.pose.scale[2] = f0;
        __asm__("" : "+f"(f1), "+f"(f2), "+f"(f0), "+f"(f4) : "m"(D_01B00530.pose.position.z), "m"(D_01B00530.pose.scale[2]) : "$f4");
        f4 = -40.2568626f;
        /* DEBT(ORDER): Keep f4, f2 live across the preceding stores. */
        D_01B00BD0[0] = f2;
        D_01B00530.pose.position.x = f2;
        D_01B00530.pose.position.y = f4;
        D_01B00530.pose.position.w = f1;
        D_01B00530.pose.scale[0] = f0;
        /* DEBT(ORDER): Keep f0, f1 live across the preceding stores. */
        __asm__("" : "+f"(f1), "+f"(f0) : "m"(D_01B00530.pose.position.y), "m"(D_01B00530.pose.position.x), "m"(D_01B00530.pose.position.w), "m"(D_01B00530.pose.scale[0]) : "memory");
        D_01B00530.pose.scale[1] = f0;
        D_01B00530.pose.scale[3] = f1;
        D_01B00530.pose.angles[3] = one;
        D_01B00530.pose.angles[1] = 0;
        D_01B00530.pose.angles[2] = 0;
        D_01B00530.pose.angles[0] = 0;
        bd0[2] = f3;
        bd0[1] = f4;
        return ret;
    }
}

int sahagin_eaten_pole_update(void)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&D_01B00530);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppRunPart(&D_01B00530, PARTICLE_STEP_CALLBACKS);
    return 1;
}
