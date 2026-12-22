#include "scene_camera.h"

             /* 0x190 */

extern char D_01B0ADF0[];
extern char D_01B0AE10[];
extern char D_01B0AE20[];
extern int D_01B0B41C;

int Sg_GetCurExecFrames(void);
void func_01B03860(CameraTrack *, float *);
void func_01B03E70(CameraRoll *, float *);
void func_01B04030(CameraDepth *, float *);
void func_01B04248(void *);
int func_002EF240(const char *, ...);
void func_01B01510(int, const char *, int);
void sceVu0ApplyMatrix(void *, void *, void *);
void MsCameraSetRect(int, int, void *);
void MsCameraSetRoll(int, float);
void MsCameraSetScrDpt(int, float);
void effect_get_map_center(void *);
void Cam_GetPos(int, int, float *, float *, float *);
float func_01B01BA0(void *, void *);
void op_num(const char *, ...);

#define SHARED_FN func_01B02368
#define SHARED_S1 func_01B03860
#define SHARED_S2 func_01B03E70
#define SHARED_S3 func_01B04030
#define SHARED_S4 func_01B04248
#define SHARED_S5 D_01B0ADF0
#define SHARED_S6 func_01B01510
#define SHARED_S7 D_01B0AE10
#define SHARED_S8 D_01B0B41C
#define SHARED_S9 effect_get_map_center
#define SHARED_S10 D_01B0AE20
#define SHARED_S11 func_01B01BA0
#include "shared/func_01B01B50_09563.inc.c"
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
#undef SHARED_S10
#undef SHARED_S11
