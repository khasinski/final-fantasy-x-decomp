#include "scene_camera.h"

             /* 0x190 */

extern char D_01B05C20[];
extern char D_01B05C40[];
extern char D_01B05C68[];
extern int D_01B07014;

int Sg_GetCurExecFrames(void);
void func_01B03048(CameraTrack *, float *);
void func_01B03658(CameraRoll *, float *);
void func_01B03818(CameraDepth *, float *);
void func_01B03A30(void *);
int func_002EF240(const char *, ...);
void func_01B00CF8(int, const char *, int);
void sceVu0ApplyMatrix(void *, void *, void *);
void MsCameraSetRect(int, int, void *);
void MsCameraSetRoll(int, float);
void MsCameraSetScrDpt(int, float);
void effect_get_map_center(void *);
void Cam_GetPos(int, int, float *, float *, float *);
float vec3_distance(void *, void *);
void op_num(const char *, ...);

#define SHARED_FN func_01B01B50
#define SHARED_S1 func_01B03048
#define SHARED_S2 func_01B03658
#define SHARED_S3 func_01B03818
#define SHARED_S4 func_01B03A30
#define SHARED_S5 D_01B05C20
#define SHARED_S6 func_01B00CF8
#define SHARED_S7 D_01B05C40
#define SHARED_S8 D_01B07014
#define SHARED_S9 effect_get_map_center
#define SHARED_S10 D_01B05C68
#define SHARED_S11 vec3_distance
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
