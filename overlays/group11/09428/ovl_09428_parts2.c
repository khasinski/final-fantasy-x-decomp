#include "rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
extern int D_01B01B20;
extern int D_01B01C30[];
void func_01B00980(W3Task *);
void func_01B018F8(W3Task *);
void func_01B01840(W3Task *);
void func_01B00EE0(W3Task *);
void func_01B00A78(W3Task *);
void func_01B00B50(W3Task *);

#define SHARED_FN func_01B01840
#define SHARED_S1 D_01B01C30
#define SHARED_S2 func_01B018F8
#define SHARED_S3 D_01B01B20
#include "shared/func_01B01840_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN func_01B018F8
#define SHARED_S1 func_01B00A78
#include "shared/func_01B018F8_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
