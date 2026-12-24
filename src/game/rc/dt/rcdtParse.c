/* tu_166 0x19d608-0x19d688: medium; rcdtParse (config/tu_map.tsv) */
/* Two small pieces of the rc data loaders: the end, size and empty test of a data block (the rest is in rcdtChunk.c),
 * and the creation of the parser that reads such a block (its functions are in rcdtRsd2.c). */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

u8 *rcdtChunkGetEnd(RcdtChunk *p)
{
    return p->ptr + p->size;
}

int rcdtChunkGetSize(RcdtChunk *p)
{
    return p->size;
}

int rcdtChunkIsEmpty(RcdtChunk *p)
{
    int r;

    r = 0;
    if (p->ptr == 0 || p->size == 0) {
        r = 1;
    }
    return r;
}

RcdtParse *rcdtParseNew(void) {
    RcdtParse *p = _rcAlloc(0x8C, g_RcdtParseSrcFileName, 0x17);

    rcdtParseInit(p);
    return p;
}
