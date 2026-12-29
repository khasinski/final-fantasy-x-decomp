#include "shared/script/rcef/rcef_overlay.h"
extern int g_RcefMainCaster;
void aqua_breath_spawn_waves_vibrate_seq(W3Task *);
void aqua_breath_windup_m192_25f_seq(W3Task *task)
{
 rcefSetMotion(g_RcefMainCaster,192);
 rcefTaskSetSeq(task,aqua_breath_spawn_waves_vibrate_seq);
 rcefTaskWait(task,25);
}
