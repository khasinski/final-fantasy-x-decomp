/* tu_173 0x1a4dd8-0x1a4fc8: medium; rcfxNail (config/tu_map.tsv) */
/* Creates and frees the nail of the particle simulation (rcfxParticle.c): a constraint that holds chosen particles at
 * points of an anchor matrix. It runs after the other forces; its calculation is in rcfxWind.c. rcbgPSim.c uses it to
 * fix groups of vertices of a simulated model. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

RcfxNail *rcfxNailNew(void) {
    RcfxNail *p = _rcAlloc(sizeof(*p), g_RcfxNailSrcName, 0x12);

    rcfxNailInit(p);
    return p;
}

void rcfxNailDelete(RcfxForce *force) {
    RcfxNail *p = (RcfxNail *)force;
    rcfxNailFini(p);
    _rcFree(p);
}

void rcfxNailInit(RcfxNail *o) {
    o->base.id = 0x30004;
    o->base.destroy = rcfxNailDelete;
    o->base.reset = rcfxNailUpdate;
    o->base.apply = rcfxNailCalc;
    o->base.priority = 2;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->count = 0;
    o->indices = 0;
    o->local = 0;
    o->target = 0;
    o->current = 0;
    o->lastTime = 0;
    o->anchor = 0;
}

void rcfxNailFini(RcfxNail *p) {
    if (p->indices) {
        _rcFree(p->indices);
        p->indices = 0;
    }
    if (p->local) {
        _rcFree(p->local);
        p->local = 0;
    }
    if (p->target) {
        _rcFree(p->target);
        p->target = 0;
    }
    if (p->current) {
        _rcFree(p->current);
        p->current = 0;
    }
}

void rcfxNailSetCnt(RcfxNail *o, s32 n) {
    o->count = n;
    o->indices = _rcRealloc(o->indices, n * 4, g_RcfxNailSrcName, 0x3D);
    o->local = _rcRealloc(o->local, n * 16, g_RcfxNailSrcName, 0x3E);
    o->target = _rcRealloc(o->target, n * 16, g_RcfxNailSrcName, 0x3F);
    o->current = _rcRealloc(o->current, n * 16, g_RcfxNailSrcName, 0x40);
}
