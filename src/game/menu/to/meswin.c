/* tu_232 0x20cc98-0x20d058: low; meswin (config/tu_map.tsv) */
/* File loading for the menus and message windows: reads one file of a disc file group into newly allocated memory, or
 * starts a read into a given buffer and lets the caller poll for its end. The startup of the interface loads the
 * fonts and menu textures with it, and the first-read step of the menu loads its data in the background. One unused
 * function uploads a file straight to GS memory. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

void *TODVDFileReadAuto(int group, int id)
{
    SysVt *vt = GetCD();
    int size;
    void *buf;

    vt->f10(group);
    size = vt->f14(id);
    if (size == 0) {
        return 0;
    }
    buf = user_malloc(size, 2, g_TOMeswinSrcFileName, 0xC67);
    if (buf == 0) {
        return 0;
    }
    TODVDFileRead(group, id, buf);
    return buf;
}

void TODVDFileStartRead(int group, int id, void *buffer)
{
    g_TOCdLib = GetCD();
    g_TOCdLib->f10(group);
    if (g_TOCdLib->f14(id) != 0) {
        g_TOCdLib->readFile(id, buffer, 0, 0);
    }
}

int TODVDFileReadPoll(void)
{
    return g_TOCdLib->f8(1);
}

void TODVDFileLoadToGsImage(int id, int dbp, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    DmaChannel *dma = sceDmaGetChan(2);
    SysVt *vt = GetCD();
    int size;
    Qword *pkt;
    int dbw;
    int qwc;

    vt->f10(0x12);
    size = vt->f14(id);
    pkt = (Qword *)user_malloc(size + 0x70, 2, g_TOMeswinSrcFileName, 0xCD5);
    if (pkt == 0) {
        return;
    }
    dbw = rrw / 64;
    if (dbw == 0) {
        dbw = 1;
    }
    qwc = size / 16;
    pkt[0].ul128 = 0;
    pkt[0].ui32[0] = (qwc + 6) | 0x70000000;
    pkt[1].ul64[0] = 0x1000000000000004UL;
    pkt[1].ul64[1] = 0xE;
    pkt[2].ul64[0] = ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)dpsm << 56);
    pkt[2].ul64[1] = 0x50;
    pkt[3].ul64[0] = ((u64)dsax << 32) | ((u64)dsay << 48);
    pkt[3].ul64[1] = 0x51;
    pkt[4].ul64[0] = (u64)rrw | ((u64)rrh << 32);
    pkt[4].ul64[1] = 0x52;
    pkt[5].ul64[0] = 0;
    pkt[5].ul64[1] = 0x53;
    pkt[6].ul64[0] = (qwc | 0x8000) | 0x0800000000000000UL;
    pkt[6].ul64[1] = 0x54;
    vt->readFile(id, &pkt[7], 0, 0);
    vt->f8(0);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(dma, pkt);
    sceGsSyncPath(0, 0);
    user_free(pkt, 2);
}

int TODVDFileGetSize(int id)
{
    g_CdSys.f10(0x12);
    return g_CdSys.f14(id);
}

void *TOMeswinGetBuildDateString(void)
{
    return &g_TOMeswinBuildDateString;
}
