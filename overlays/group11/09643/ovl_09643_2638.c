#include "blur_track.h"
#include "particle_shake.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B02638..0x01B02830)
 * .text: 1 function (504 bytes)
 */
#include "common.h"
#include "vu0.h"

extern u8 *D_01B094A8;
extern u8 D_01B09360[];

void Sg_SetFocus(int a0, int a1);
void func_01B05980(void *a0, void *a1);
void func_01B06348(void *a0, void *a1, void *a2);
void func_01B043E0(int a0, void *a1, void *a2);
int func_01B05510(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B08D30(BlurTrack *a0, int a1);
void func_01B08E38(ParticleShake *a0, int a1);
void func_01B04A60(int a0);

#define SHARED_FN func_01B02638
#define SHARED_S1 D_01B094A8
#define SHARED_S2 func_01B05980
#define SHARED_S3 D_01B09360
#define SHARED_S4 func_01B06348
#define SHARED_S5 func_01B043E0
#define SHARED_S6 func_01B05510
#define SHARED_S7 func_01B08D30
#define SHARED_S8 func_01B08E38
#define SHARED_S9 func_01B04A60
#include "shared/func_01B035E0_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
