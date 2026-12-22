/* EE Battle-Effect Overlay: group 0x11, file 09125
 * .text: 0x01B01678..0x01B01854 (2 functions).
 */
#include "p6_overlay.h"
#include "ovl_resident.h"

extern int D_01B00044;
extern void *D_01B00048;
extern void *D_01B0004C;
extern int D_01B00464;
extern u8 D_01B00620[];
extern EgoTaskTag D_01B00830;
extern u8 D_01B00844;
extern EgoNode D_01B00848;
extern EgoNode D_01B00868;
extern u8 D_01B0B000[];

extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoCtrl_visit(void *);
extern void func_01B06B88(void *);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);

extern int op_oef2_tex_clut_cue_check(int);

int ego_effect_wait_ready(void)
{
    while (1) {
        switch (D_01B00044) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                D_01B00044++;
                break;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                D_01B00044++;
                break;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(D_01B00464, 1);
            D_01B00044++;
            break;
        case 3:
            if (MsEffectMotionLevel(D_01B00464) > 0) {
                D_01B00044++;
            }
            return 0;
        default:
            return 0;
        }
    }
}

int ego_effect_tick(void)
{
    EgoIter it;
    EgoTaskTag *root;

    if (D_01B00044 >= 4) {
        g_PppCurrentHeapMgr = D_01B0B000;
        D_01B00048 = D_01B0004C;
        ego_sync_camera_and_pause();
        D_01B00844++;
        root = &D_01B00830;
        EgoTaskTag_run_tasks(&root);
        it.cur = (EgoNode *)D_01B00620;
        it.mark = D_01B00844;
        func_01B06B88(&it);
        it.cur = &D_01B00848;
        it.mark = D_01B00844;
        EgoCtrl_visit(&it);
        it.cur = &D_01B00868;
        it.mark = D_01B00844;
        EgoCtrl_visit(&it);
        if ((D_01B00830.flags & 1) != 0 && D_01B00868.count == 0) {
            MsEffectTerminate(D_01B00464);
            return 0;
        }
    }
    return 0;
}
