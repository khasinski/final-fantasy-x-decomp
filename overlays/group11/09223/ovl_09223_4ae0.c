#include "common.h"
#include "externs.h"

extern int MsEffectSetMotionAlias(s32, s32);
extern s32 MsTestCheckMotion(s32);
extern void seed_burst_volley_start(void *);
extern void MsEffectEndMotion(s32, s32);

extern u16 D_01B03D58;
extern float D_01B03D5C;
extern u8 D_01B00E50[];

void seed_burst_scene_task(void **a0) {
    u16 next;

    switch (D_01B03D58) {
        case 0:
            MsEffectSetMotionAlias(D_01B004EC, 0xBA);
            next = 1;
            D_01B03D58 = next;
            D_01B03D5C = 0.0f;
            break;
        case 1:
            D_01B03D5C += 1.0f / 30.0f;
            if (D_01B03D5C < 0.75f) {
                break;
            }
            seed_burst_volley_start(D_01B00E50);
            D_01B03D58 = 2;
        case 2:
            if (MsTestCheckMotion(D_01B004EC) != 0) {
                MsEffectSetMotionAlias(D_01B004EC, 0xBB);
                next = 3;
                D_01B03D58 = next;
                D_01B03D5C = 0.0f;
            }
            break;
        case 3:
            D_01B03D5C += 1.0f / 30.0f;
            if (D_01B03D5C >= 1.4f) {
                MsEffectSetMotionAlias(D_01B004EC, 0xBC);
                next = 4;
                D_01B03D58 = next;
            }
            break;
        case 4:
            if (MsTestCheckMotion(D_01B004EC) != 0) {
                void *p;
                MsEffectEndMotion(D_01B004EC, 0);
                p = *a0;
                EgoListItm_unlink(&p);
            }
            break;
    }
}
