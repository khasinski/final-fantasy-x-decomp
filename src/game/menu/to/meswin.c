/* tu_232 0x20cc98-0x20d058: low; meswin (config/tu_map.tsv) */
/* File loading for the menus and message windows: reads one file of a disc file group into newly allocated memory, or
 * starts a read into a given buffer and lets the caller poll for its end. The startup of the interface loads the
 * fonts and menu textures with it, and the first-read step of the menu loads its data in the background. One unused
 * function uploads a file straight to GS memory. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_image.h"
#include "ffx/gs_regs.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"

/* Allocation diagnostics record the line in the original message-window source. */
#if defined(FFX_TARGET_JP)
#define MESWIN_UPLOAD_LINE 0x995
#elif defined(FFX_TARGET_OPM) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define MESWIN_UPLOAD_LINE 0x999
#elif defined(FFX_TARGET_SEP28)
#define MESWIN_UPLOAD_LINE 0x99B
#elif defined(FFX_TARGET_OCT26)
#define MESWIN_UPLOAD_LINE 0xC04
#elif defined(FFX_TARGET_USA)
#define MESWIN_UPLOAD_LINE 0xC46
#elif defined(FFX_TARGET_JP_INTL)
#define MESWIN_UPLOAD_LINE 0xC85
#else
#define MESWIN_UPLOAD_LINE 0xCD5
#endif

#ifdef FFX_MSG_EARLY
void TOReadMessageFileAsync(int id, void *buffer, int unused)
{
    g_TOCdLib = GetCD();
    g_TOCdLib->selectGroup(0x12);
    g_TOCdLib->readFile(id, buffer, 0, 0);
}
#else
void *TODVDFileReadAuto(int group, int id)
{
    SysVt *vt = GetCD();
    int size;
    void *buf;

    vt->selectGroup(group);
    size = vt->fileSize(id);
    if (size == 0) {
        return 0;
    }
    buf = user_malloc(size, MEM_OWNER_TONI, g_TOMeswinSrcFileName, MESWIN_UPLOAD_LINE - 110);
    if (buf == 0) {
        return 0;
    }
    TODVDFileRead(group, id, buf);
    return buf;
}

void TODVDFileStartRead(int group, int id, void *buffer)
{
    g_TOCdLib = GetCD();
    g_TOCdLib->selectGroup(group);
    if (g_TOCdLib->fileSize(id) != 0) {
        g_TOCdLib->readFile(id, buffer, 0, 0);
    }
}

#endif

int TODVDFileReadPoll(void)
{
    return g_TOCdLib->sync(1);
}

void TODVDFileLoadToGsImage(int id, int dbp, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    DmaChannel *dma = sceDmaGetChan(2);
    SysVt *vt = GetCD();
    int size;
    Qword *pkt;
    int dbw;
    int qwc;

    vt->selectGroup(0x12);
    size = vt->fileSize(id);
    pkt = (Qword *)user_malloc(size + 0x70, MEM_OWNER_TONI, g_TOMeswinSrcFileName, MESWIN_UPLOAD_LINE);
    if (pkt == 0) {
        return;
    }
    dbw = rrw / 64;
    if (dbw == 0) {
        dbw = 1;
    }
    qwc = size / 16;
    pkt[0].ul128 = 0;
    pkt[0].ui32[0] = DMA_TAG_END(qwc + 6);
    pkt[1].ul64[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1);
    pkt[1].ul64[1] = 0xE; /* A+D */
    pkt[2].ul64[0] = GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
    pkt[2].ul64[1] = GS_REG_BITBLTBUF;
    pkt[3].ul64[0] = ((u64)dsax << 32) | ((u64)dsay << 48);
    pkt[3].ul64[1] = GS_REG_TRXPOS;
    pkt[4].ul64[0] = (u64)rrw | ((u64)rrh << 32);
    pkt[4].ul64[1] = GS_REG_TRXREG;
    pkt[5].ul64[0] = 0; /* from main memory to the GS */
    pkt[5].ul64[1] = GS_REG_TRXDIR;
    pkt[6].ul64[0] = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 2, 0); /* IMAGE data */
    pkt[6].ul64[1] = GS_REG_HWREG;
    vt->readFile(id, &pkt[7], 0, 0);
    vt->sync(0);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(dma, pkt);
    sceGsSyncPath(0, 0);
    user_free(pkt, MEM_OWNER_TONI);
}

int TODVDFileGetSize(int id)
{
    g_CdSys.selectGroup(0x12);
    return g_CdSys.fileSize(id);
}

void *TOMeswinGetBuildDateString(void)
{
    return &g_TOMeswinBuildDateString;
}
