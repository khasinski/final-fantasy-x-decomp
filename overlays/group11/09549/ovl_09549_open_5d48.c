#include "common.h"

#include "ovl_resident.h"
extern int D_01B00498;
extern int D_01B0049C;
extern int D_01B004A0;
extern void *D_01B004A8;
extern void *D_01B004AC;
extern void *D_01B004B0;
extern int D_01B004B4;
extern void *D_01B004B8;
extern int D_01B051A4;
extern u8 D_01B051A8;
extern u8 D_01B052B8;
extern char D_01B07098[];
extern char D_01B070B0[];
extern u8 D_01B29170;

extern void *D_006A3BCC;

extern int func_01B063F0(char *, ...);
extern void func_01B06DD8(void *);
extern int func_01B06F30(void *);
extern void func_001CDDD8(int);
extern void func_002D05F0(int);

#define SHARED_FN func_01B05D48
#define SHARED_S1 D_01B00498
#define SHARED_S2 D_01B0049C
#define SHARED_S3 D_01B004B4
#define SHARED_S4 D_01B004A0
#include "shared/func_01B01A08_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int func_01B05E00(void)
{
    if (func_00116068() == 0 || D_01B004A0 == 0) {
        return 0;
    }
    D_006A3BCC = D_01B004A8;
    D_01B004B0 = D_01B004AC;
    if (func_0014AA50(0) != 0) {
        func_01B06DD8(&D_01B051A8);
    }
    if (func_0014AA50(1) != 0) {
        func_01B06DD8(&D_01B052B8);
    }
    if (func_0014AA50(2) != 0) {
        func_01B06F30(&D_01B051A8);
        func_01B06F30(&D_01B052B8);
        func_01B063F0(D_01B07098, D_01B051A4);
        D_01B004B8 = &D_01B29170;
        func_002B4980(D_01B004B8);
        func_002D02E8(D_01B004B8, 0, 1000, 0x2000);
        func_002D05F0(0x2000);
        func_01B063F0(D_01B070B0, D_01B051A4);
        func_001CDDD8(D_01B004B4);
        return 1;
    }
    D_01B051A4++;
    return 1;
}
