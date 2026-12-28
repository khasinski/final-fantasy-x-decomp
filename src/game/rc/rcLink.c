/* tu_164 0x19d3c0-0x19d458: low; unk_19D3C0 (config/tu_map.tsv) */
/* Code that the game never calls. The main function only touches one or two functions each of the TIM2 and RSD
 * loaders, the vector and box helpers, the model simulation and the RCEF effect module, on local variables without
 * values. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

void func_0019D3C0(void)
{
    func_2023C10();
}

void rcDummyLinkRefs(void)
{
    Tim2Img a;
    RsdData b;
    RcBBox d;
    Vec4 c;
    W3ObjBig e;

    rcdtTm2Init(&a);
    rcdtTm2Fini(&a);
    rcdtRsd2Init(&b);
    rcdtRsd2Fini(&b);
    rcbgIDLoad();
    rcVec3fNormalize(&c);
    rcVec3fLength(&c);
    rcBBoxInit(&d);
    rcbgPSimInit(0);
    rcefMainFini(&e);
    rcefSetTargets(0, 0, 0, 0);
}

void func_0019D450(void)
{
}
