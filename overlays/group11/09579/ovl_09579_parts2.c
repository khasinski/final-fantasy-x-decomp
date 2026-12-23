#include "rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
extern int D_01B01ABC;
extern int D_01B01BD0[];
void aqua_breath_sustain_m193_90f_seq(W3Task *);
void aqua_breath_target_splash_seq(W3Task *);
void aqua_breath_target_hit_wait_seq(W3Task *);
void aqua_breath_ring_sweep_seq(W3Task *);
void aqua_breath_task_end_seq(W3Task *);
void aqua_breath_mouth_mist_fade_seq(W3Task *);

#define SHARED_FN aqua_breath_target_hit_wait_seq
#define SHARED_S1 D_01B01BD0
#define SHARED_S2 aqua_breath_target_splash_seq
#define SHARED_S3 D_01B01ABC
#include "shared/func_01B01840_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN aqua_breath_target_splash_seq
#define SHARED_S1 aqua_breath_task_end_seq
#include "shared/func_01B018F8_09428.inc.c"
#undef SHARED_FN
#undef SHARED_S1
