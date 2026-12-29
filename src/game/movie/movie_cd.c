/* tu_103 0x15b340-0x15bbf8: low; movie_cd (config/tu_map.tsv) */
/* Reads movie data for movie_str.c in whole sectors, from the disc or from the installed copy on the hard disk. It
 * keeps the last sector so that reads of any length can follow each other, and checks when a read has ended. After a
 * read error on the disc it reads the sectors again; while the disc drive is open it stops the movie sound and waits
 * for the disc. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

sceCdRMode *MovieGetCdModeTable(void) {
    return &g_MovieCdModeTable;
}

void sa_read_flag_init(void) {
    g_MovieCdCbStatus = 0;
    g_MovieCdError = 0;
}

int CdDiscWait(MovieStrWork *s)
{
    if (s->fromHdd != 0) {
        return 0;
    }
    if (sceCdStatus() == 1) {
        g_MovieCdReadPending = 1;
        audioStop(s);
        for (;;) {
            if (sceCdDiskReady(1) == 2) {
                if (sceCdStatus() != 1) {
                    return 0;
                }
            }
            read_err_disp_set(1);
            movie_wait();
            MovieViewer_FrameOutWithMessage();
        }
    }
    return 1;
}

int CdOpenCheck_sub(int drawing)
{
    if (sceCdStatus() == 1) {
        for (;;) {
            if (sceCdDiskReady(1) == 2) {
                if (sceCdStatus() != 1) {
                    return 0;
                }
            }
            read_err_disp_set(1);
            if (drawing == 0) {
                TkSyncV(0);
            } else {
                movie_wait();
            }
        }
    }
    return 1;
}

extern sptr g_MovieCdReqBuf;
extern sptr g_MovieCdLastSectorBuf;
extern sceCdRMode *g_MovieCdReqMode;
extern char g_MovieAssertCdFdValid[];
extern char g_MovieCdSrcFileName[];
int hd_file_read_no_wait(int unused, char *buf, int size, int i, int fd);
int sceCdRead(int lbn, int sectors, void *buf, sceCdRMode *mode);
int sceCdBreak(void);

void CdReadSectors(int lsn, int sectors, sptr buf, sceCdRMode *mode, MovieStrWork *s)
{
    g_MovieCdReqBuf = buf;
    g_MovieCdReqMode = mode;
    g_MovieCdReqLsn = lsn;
    g_MovieCdReqSectors = sectors;
    if (g_MovieCdReadPending == 0) {
        if (lsn == g_MovieCdLastLsn + g_MovieCdLastSectors - 1) {
            FlushCache(0);
            __builtin_memcpy((void *)buf, (void *)g_MovieCdLastSectorBuf, 0x800);
            buf += 0x800;
            sectors -= 1;
            lsn++;
        }
    }
    g_MovieCdLastSectors = sectors;
    g_MovieCdReadPending = 1;
    g_MovieCdLastLsn = lsn;
    if (s->fromHdd != 0) {
        g_MovieCdLastSectorBuf = buf + ((sectors - 1) << 11);
        if (s->file < 0) {
            movie_err(g_MovieAssertCdFdValid, g_MovieCdSrcFileName, 0xC2);
        }
        hd_file_read_no_wait(lsn, (char *)buf, sectors << 11, s->group, s->file);
    } else {
        int cnt;

        read_err_disp_set(0);
        for (;;) {
            for (cnt = 0; cnt < 60; cnt++) {
                if (sceCdDiskReady(1) == 2) {
                    sa_read_flag_init();
                    g_MovieCdLastSectorBuf = buf + ((sectors - 1) << 11);
                    g_MovieCdCbStatus = 0;
                    if (g_MovieCdError == 0) {
                        FlushCache(0);
                        if (sceCdRead(lsn, sectors, (void *)buf, mode) == 1) {
                            return;
                        }
                    }
                    read_err_disp_set(2);
                }
                CdDiscWait(s);
                movie_wait();
                MovieViewer_FrameOutWithMessage();
            }
            sceCdBreak();
            movie_wait();
            MovieViewer_FrameOutWithMessage();
        }
    }
}

int MovieCdRead(int sector, int size, u8 *dst, MovieStrWork *s)
{
    int whole = size / 2048;
    int sectors;

    if (size & 0x7FF) {
        sectors = whole + 1;
    } else {
        sectors = whole;
    }
    g_MovieCdReadPending = 1;
    CdReadSectors(sector, sectors, (sptr)dst, &g_MovieCdModeTable, s);
    hdd_MovieDiscWait(0, s);
    return 1;
}

void MovieCdCallback(int reason) {
    g_MovieCdCbStatus = reason;
    g_MovieCdError = sceCdGetError();
}

CdCallback MovieCdSetCallback(CdCallback callback) {
    return sceCdCallback(callback);
}

int MovieCdGetReadStatus(void) {
    if (g_MovieCdError == 0) {
        return g_MovieCdCbStatus == 1 ? 0 : -1;
    }
    return g_MovieCdError;
}

int movieOpenCd(MovieStrWork *s)
{
    g_MovieCdSectorRemain = 0;
    g_MovieCdReqLsn = 0;
    g_MovieCdLastLsn = 0;
    g_MovieCdReqSectors = 0;
    g_MovieCdLastSectors = 0;
    g_MovieCdReadPending = 1;
    sa_read_flag_init();
    g_MovieCdReadPos[0] = s->dataSector;
    g_MovieCdReadPos[1] = s->dataBytes;
    if (s->fromHdd != 0) {
        return movie_hdd_file_open(s->group, s->dataSector);
    }
    return 1;
}

int hdd_StreamRead(int bytes, u8 *dst, int *offset, MovieStrWork *s)
{
    int sectors;

    if (g_MovieCdSectorRemain != 0) {
        int padded = bytes + 0x800;
        *offset = 0x800 - g_MovieCdSectorRemain;
        bytes = padded - g_MovieCdSectorRemain;
        g_MovieCdReadPos[0]--;
    } else {
        *offset = 0;
    }
    sectors = bytes / 0x800;
    if (bytes & 0x7FF) {
        g_MovieCdSectorRemain = 0x800 - (bytes % 0x800);
        sectors++;
    } else {
        g_MovieCdSectorRemain = 0;
    }
    CdReadSectors(g_MovieCdReadPos[0], sectors, (sptr)dst, &g_MovieCdModeTable, s);
    g_MovieCdReadPos[0] += sectors;
    return 1;
}

extern sceCdRMode g_MovieCdRetryMode;

int hdd_MovieDiscWait(int drawing, MovieStrWork *s)
{
    int busy;
    int stopped;
    int tries;

    if (s->fromHdd != 0) {
        stopped = 0;
        for (;;) {
            sceIoctl(s->file, 1, &busy);
            if (busy == 0) {
                g_MovieCdReadPending = 0;
                return 1;
            }
            movie_wait();
            if (drawing != 0) {
                if (stopped == 0) {
                    stopped = 1;
                    audioStop(s);
                }
                MovieViewer_FrameOutWithMessage();
            }
        }
    } else {
        stopped = 0;
        for (;;) {
            tries = 0;
            while (tries < 0x96) {
                int status = MovieCdGetReadStatus();
                if (status == 0) {
                    g_MovieCdReadPending = 0;
                    return 1;
                }
                if (status != -1) {
                    tries = 0;
                    sa_read_flag_init();
                    g_MovieCdReadPending = 1;
                    CdDiscWait(s);
                    CdReadSectors(g_MovieCdReqLsn, g_MovieCdReqSectors, g_MovieCdReqBuf, &g_MovieCdRetryMode, s);
                }
                movie_wait();
                if (drawing != 0) {
                    if (stopped == 0) {
                        stopped = 1;
                        audioStop(s);
                    }
                    MovieViewer_FrameOutWithMessage();
                    MOVIE_CALL(s, MovieDebug_SyncWaitMsgStub);
                }
                tries++;
            }
            CdReadSectors(g_MovieCdReqLsn, g_MovieCdReqSectors, g_MovieCdReqBuf, &g_MovieCdRetryMode, s);
        }
    }
}

int hdd_DiskChangedCached(MovieStrWork *s)
{
    if (s->fromHdd != 0) {
        return g_MovieCdReadPending;
    }
    if (MovieCdGetReadStatus() != 0) {
        return 1;
    }
    g_MovieCdReadPending = 0;
    return 0;
}

#ifndef FFX_PARTIAL_EE
/* Read mode passed to CdReadSectors during movie streaming. */
sceCdRMode g_MovieCdModeTable PAL_DATA("movie_cd_mode") = { 0, 1, 0 };
#endif
