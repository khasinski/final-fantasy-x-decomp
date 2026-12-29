#include "shared/script/rcef/rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
extern int g_cast_done;
extern int g_target_hit_flags[];
void aqua_breath_sustain_m193_90f_seq(W3Task *);
void aqua_breath_target_splash_seq(W3Task *);
void aqua_breath_target_hit_wait_seq(W3Task *);
void aqua_breath_ring_sweep_seq(W3Task *);
void aqua_breath_task_end_seq(W3Task *);
void aqua_breath_mouth_mist_fade_seq(W3Task *);

#define SHARED_FN aqua_breath_target_hit_wait_seq
#define SHARED_S1 g_target_hit_flags
#define SHARED_S2 aqua_breath_target_splash_seq
#define SHARED_S3 g_cast_done
#include "group11/09428_chimera_aqua_breath/aqua_breath_hit_wait.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN aqua_breath_target_splash_seq
#define SHARED_S1 aqua_breath_task_end_seq
#include "group11/09428_chimera_aqua_breath/aqua_breath_target_splash.inc.c"
#undef SHARED_FN
#undef SHARED_S1
