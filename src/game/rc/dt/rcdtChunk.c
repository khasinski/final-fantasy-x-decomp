/* tu_165 0x19d458-0x19d608: low; rcdtChunk (config/tu_map.tsv) */
/* A block of file data for the rc loaders: pointer and size. It either points at data already in memory, as
 * rcbgLoadBin in rcbgMain.c does with the map's background data, or loads a whole file into new memory. Only code
 * that the game never calls uses the second way: the RSD and TIM2 loaders and two debug loaders in rcbgDebug.c, for
 * field particles and the minimap. The parser in rcdtRsd2.c reads from the block. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

RcdtChunk *rcdtChunkNew(void) {
    RcdtChunk *p = _rcAlloc(8, g_RcdtChunkSrcFileName, 0x11);

    rcdtChunkInit(p);
    return p;
}

void rcdtChunkDelete(RcdtChunk *p)
{
    rcdtChunkFini(p);
    _rcFree(p);
}

void rcdtChunkInit(RcdtChunk *p)
{
    p->ptr = 0;
    p->size = 0;
}

void rcdtChunkFini(RcdtChunk *p)
{
    if (p->ptr != 0) {
        _rcFree(p->ptr);
        p->ptr = 0;
    }
}

void rcdtChunkSet(RcdtChunk *p, void *ptr, int size)
{
    p->ptr = ptr;
    p->size = size;
}

void rcdtChunkSetBin(RcdtChunk *p, void *ptr)
{
    p->ptr = ptr;
    p->size = 0x7FFFFFFF;
}

int rcdtChunkLoadFromFile(RcdtChunk *p, char *file)
{
    int fd;
    int size;
    void *buf;
    int ok;

    ok = 0;
    rcdtChunkFini(p);
    fd = sceOpen(file, 1);
    if (fd >= 0) {
        size = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        buf = _rcAlloc(size, g_RcdtChunkSrcFileName, 0x4F);
        if (buf != 0) {
            ok = 1;
            sceRead(fd, buf, size);
            rcdtChunkSet(p, buf, size);
        }
        sceClose(fd);
    }
    return ok;
}

u8 *rcdtChunkGetBegin(RcdtChunk *p)
{
    return p->ptr;
}
