#include "rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
extern int D_01B01ABC;
extern int D_01B01BD0[];
void func_01B00970(W3Task *);
void func_01B01898(W3Task *);
void func_01B017E0(W3Task *);
void func_01B00EA8(W3Task *);
void func_01B00A68(W3Task *);
void func_01B00B20(W3Task *);

#define SHARED_FN func_01B017E0
#define SHARED_S1 D_01B01BD0
#define SHARED_S2 func_01B01898
#define SHARED_S3 D_01B01ABC
#include "shared/func_01B01840_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN func_01B01898
#define SHARED_S1 func_01B00A68
#include "shared/func_01B018F8_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
