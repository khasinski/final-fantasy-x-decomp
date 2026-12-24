#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int g_effect_frame;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_pole_part;
extern float g_pole_pos[4];
extern char g_msg_pole_init[];


extern int effect_debug_log(char *, ...);

int sahagin_eaten_pole_init(void)
{
    effect_debug_log(g_msg_pole_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_pole_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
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
        bd0 = g_pole_pos;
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
        __asm__("" : "+r"(ret), "+r"(one) : "r"(bd0), "m"(bd0[3]), "m"(g_pole_part.pose.scale[1]), "m"(g_pole_part.pose.scale[3]));
        g_pole_part.pose.position.z = f3;
        g_pole_part.pose.scale[2] = f0;
        __asm__("" : "+f"(f1), "+f"(f2), "+f"(f0), "+f"(f4) : "m"(g_pole_part.pose.position.z), "m"(g_pole_part.pose.scale[2]) : "$f4");
        f4 = -40.2568626f;
        /* DEBT(ORDER): Keep f4, f2 live across the preceding stores. */
        g_pole_pos[0] = f2;
        g_pole_part.pose.position.x = f2;
        g_pole_part.pose.position.y = f4;
        g_pole_part.pose.position.w = f1;
        g_pole_part.pose.scale[0] = f0;
        /* DEBT(ORDER): Keep f0, f1 live across the preceding stores. */
        __asm__("" : "+f"(f1), "+f"(f0) : "m"(g_pole_part.pose.position.y), "m"(g_pole_part.pose.position.x), "m"(g_pole_part.pose.position.w), "m"(g_pole_part.pose.scale[0]) : "memory");
        g_pole_part.pose.scale[1] = f0;
        g_pole_part.pose.scale[3] = f1;
        g_pole_part.pose.angles[3] = one;
        g_pole_part.pose.angles[1] = 0;
        g_pole_part.pose.angles[2] = 0;
        g_pole_part.pose.angles[0] = 0;
        bd0[2] = f3;
        bd0[1] = f4;
        return ret;
    }
}

int sahagin_eaten_pole_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    pppSetMatrix(&g_pole_part);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppRunPart(&g_pole_part, PARTICLE_STEP_CALLBACKS);
    return 1;
}
