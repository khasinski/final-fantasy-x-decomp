#include "common.h"
#include "ovl_resident.h"

extern float D_01B00660[10][4];
extern float D_01B00858;
extern float D_01B0085C;
extern float D_01B00868;
extern int D_01B00B20;
extern float D_01B00B2C;
extern u8 D_01B00B40;
extern float D_01B00B50[];
extern char D_01B04990[];

extern void func_01B027D8(char *, ...);
extern void func_01B033E8(void *, int, int, float, int, float);
extern void func_01B04678(void *, float);
extern void op_spline_xyz(void *, void *, void *, int, float);

int yu_yevon_s1_path2_init(void)
{
    func_01B027D8(D_01B04990, D_01B00B20);
    op_spline_xyz_table(D_01B00B50, D_01B00660[0], 3);
    D_01B00B2C = 0.0f;
    return 1;
}

#define SHARED_FN yu_yevon_s1_path2_update
#include "shared/func_01B00E58_09713.inc.c"
#undef SHARED_FN
