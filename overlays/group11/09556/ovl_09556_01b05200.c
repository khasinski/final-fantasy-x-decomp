/* PAL overlay 09556 at 0x01B05200. */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct 
{
  u8 pad00[0xA0];
  float mA0[16];
  u8 padE0[0x00];
} Arg5200_A1;
typedef struct 
{
  u8 pad00[0xD4];
  float fD4;
} Arg5200_A1_D4;
typedef struct 
{
  u8 pad00[0x24];
  float f24;
} Arg5200_A2;
typedef struct 
{
  u8 pad00[0x18];
  s32 state;
  s32 w1C;
  s32 timer;
  s32 w24;
  float f28;
  u32 pad2C;
  u8 sub30[0x160];
  u8 sub190[0x160];
  u8 sub2F0[0x20];
  float v310[4];
  u8 sub320[0x20];
  float v340[4];
  u8 sub350[0x20];
  float v370[4];
} Obj5200;
extern u8 razzia_slash_arc_task[];
extern void EgoTask_init(void *m);
extern void EgoTaskTag_push_back(void *m);
extern void func_01B0B7B0(void *m);
extern void EgoMovMat_init(void *m);
void razzia_slash_arc_start(Obj5200 *s0, u8 *a1, Arg5200_A2 *s7, s32 s6, s32 t0)
{
  float tmp[4];
  void *(*new_var)[10];
  void *msg[10];
  void **p0;
  float *p370;
  float f20;
  p0 = *(new_var = &msg);
  p370 = s0->v370;
  p0[1] = razzia_slash_arc_task;
  msg[0] = s0;
  msg[2] = s0;
  f20 = 1.0f;
  EgoTask_init(p0);
  msg[0] = D_01B008D0;
  msg[1] = s0;
  EgoTaskTag_push_back(*(new_var = &msg));
  msg[0] = s0->sub350;
  (*(new_var = &msg))[1] = D_01B008E8;
  func_01B0B7B0(*(new_var = &msg));

  {
    float f2 = 1500.0f;
    float f1 = -1500.0f;
    float f0 = (float)(1 - (s6 << 1));
    register float *a0p __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *va1;
    float *a2p;
    float *a1p;
    a0p = p370;
    va1 = a1;
    __asm__("" : "+r"(va1) : "r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    a2p = tmp;
    *(float *)&tmp[3] = f20;
    f0 = f0 * f2;
    *(float *)&tmp[1] = 0.0f;
    tmp[2] = f1;
    __asm__("" : "+f"(f20), "+f"(f1) : "r"(va1), "m"(tmp[1]), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    a1p = (float *) (va1 + 0xA0);
    tmp[0] = f0;
    sceVu0ApplyMatrix(a0p, a1p, a2p);
  }

  s0->v310[1] -= 0.2f;
  msg[0] = s0->sub2F0;
  p0[1] = D_01B008E8;
  func_01B0B7B0(p0);
  sceVu0CopyVector(s0->v310, p370);
  s0->v310[1] -= ((float) t0) * 10.0f;
  msg[0] = s0->sub320;
  p0[1] = D_01B008E8;
  func_01B0B7B0(p0);
  {
    register float f0 __asm__("$f0") = (float) s6; /* DEBT(REG): pin to match ee-gcc register allocation */
    float f1;
    float f2;
    float f3;
    void *v0;
    register void **v1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    void **a0p;
    s0->v340[3] = f20;
    f1 = 0.4f;
    __asm__("" :  : "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    v0 = s0->sub30;
    f2 = -0.5f;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    v1 = msg + 4;
    f0 = f0 + f0;
    f3 = 0.82f;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    s0->v340[1] = f1;
    a0p = v1;
    s0->v340[2] = f2;
    f20 = f20 - f0;
    msg[6] = s0->sub2F0;
    __asm__("" : "+r"(a0p) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    msg[4] = v0;
    v1[1] = D_01B008E8;
    __asm__("" : : "m"(v1[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    f20 = f20 * f3;
    msg[7] = s0->sub320;
    msg[8] = s7;
    msg[9] = 0;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    s0->v340[0] = f20;
    EgoMovMat_init(a0p);
  }
  p0[1] = D_01B008E8;
  msg[0] = s0->sub190;
  msg[2] = s0->sub350;
  msg[3] = s0->sub320;
  msg[4] = s7;
  p0[5] = (void *) 1;
  EgoMovMat_init(p0);
  s0->state = 0;
  s0->w1C = t0;
  s0->w24 = (1 - s6) * 10;
  s0->timer = ((1 - s6) * 11) + 10;
  s0->f28 = s7->f24 - (*((float *) (a1 + 0xD4)));
}
