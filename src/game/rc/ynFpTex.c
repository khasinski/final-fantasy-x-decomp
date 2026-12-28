/* tu_162 0x19cfe0-0x19d040: low; unk_19CFE0 (config/tu_map.tsv) */
/* Short access functions through which the field particles use the animated textures of the background
 * (rcbgTrxTex.c): find one by number, select its frame, get the frame count, set its GS address. The last function
 * calls the debug listing of the field particles for the script command FpDispDebug. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

RcbgTrxTex *Yn_FpTrxTexGet(int a) {
    return (RcbgTrxTex *)Yn_SceneFindObject(0x20006, a);
}

void rcbgTrxPairSetNo_thunk(RcbgTrxTex *p, int v) {
    rcbgTrxPairSetNo(p, v);
}

int Yn_FpTrxTexGetCnt(RcbgTrxTex *o) {
    return rcbgTrxPairGetCnt(o);
}

void Yn_FpTrxTexSetAddr(RcbgTrxTex *o, V2Tex0 tex) {
    rcbgTrxTexSetAddr(o, tex);
}

void pppFpDispDebug_thunk(void) {
    pppFpDispDebug();
}
