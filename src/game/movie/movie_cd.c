/* tu_103 0x15b340-0x15bbf8: low; movie_cd (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

void *MovieGetCdModeTable(void) {
    return D_0030DCE0;
}

void sa_read_flag_init(void) {
    D_00591EC0 = 0;
    D_00591EC4 = 0;
}

int CdDiscWait(S58FE54 *s)
{
    if (s->b5075D != 0) {
        return 0;
    }
    if (sceCdStatus() == 1) {
        D_00591EB0 = 1;
        audioStop(s);
        for (;;) {
            if (sceCdDiskReady(1) == 2) {
                if (sceCdStatus() != 1) {
                    return 0;
                }
            }
            read_err_disp_set(1);
            movie_wait();
            func_0015DDB8();
        }
    }
    return 1;
}

int CdOpenCheck_sub(int a)
{
    if (sceCdStatus() == 1) {
        for (;;) {
            if (sceCdDiskReady(1) == 2) {
                if (sceCdStatus() != 1) {
                    return 0;
                }
            }
            read_err_disp_set(1);
            if (a == 0) {
                TkSyncV(0);
            } else {
                movie_wait();
            }
        }
    }
    return 1;
}

extern s32 D_00591EB4;
extern s32 D_00591EB8;
extern s32 D_00591EBC;
extern char D_0056B800[];
extern char D_0056B810[];
int hd_file_read_no_wait(int unused, char *buf, int size, int i, int fd);
struct R7CdMode;
int sceCdRead(int lbn, int sectors, void *buf, struct R7CdMode *mode);
int sceCdBreak(void);

void CdReadSectors(int lsn, int sectors, int buf, u8 *mode, S58FE54 *s)
{
    D_00591EB4 = buf;
    D_00591EBC = (int)mode;
    D_00591EA0 = lsn;
    D_00591EA8 = sectors;
    if (D_00591EB0 == 0) {
        if (lsn == D_00591EA4 + D_00591EAC - 1) {
            FlushCache(0);
            __builtin_memcpy((void *)buf, (void *)D_00591EB8, 0x800);
            buf += 0x800;
            sectors -= 1;
            lsn++;
        }
    }
    D_00591EAC = sectors;
    D_00591EB0 = 1;
    D_00591EA4 = lsn;
    if (s->b5075D != 0) {
        D_00591EB8 = buf + ((sectors - 1) << 11);
        if (s->w50544 < 0) {
            movie_err(D_0056B800, D_0056B810, 0xC2);
        }
        hd_file_read_no_wait(lsn, (char *)buf, sectors << 11, s->b50764, s->w50544);
    } else {
        int cnt;

        read_err_disp_set(0);
        for (;;) {
            for (cnt = 0; cnt < 60; cnt++) {
                if (sceCdDiskReady(1) == 2) {
                    sa_read_flag_init();
                    D_00591EB8 = buf + ((sectors - 1) << 11);
                    D_00591EC0 = 0;
                    if (D_00591EC4 == 0) {
                        FlushCache(0);
                        if (sceCdRead(lsn, sectors, (void *)buf, (struct R7CdMode *)mode) == 1) {
                            return;
                        }
                    }
                    read_err_disp_set(2);
                }
                CdDiscWait(s);
                movie_wait();
                func_0015DDB8();
            }
            sceCdBreak();
            movie_wait();
            func_0015DDB8();
        }
    }
}

int MovieCdRead(int a, int size, int c, S58FE54 *s)
{
    int n = size / 2048;
    int m;

    if (size & 0x7FF) {
        m = n + 1;
    } else {
        m = n;
    }
    D_00591EB0 = 1;
    CdReadSectors(a, m, c, D_0030DCE0, s);
    hdd_MovieDiscWait(0, s);
    return 1;
}

void MovieCdCallback(int a) {
    D_00591EC0 = a;
    D_00591EC4 = sceCdGetError();
}

CdCallback MovieCdSetCallback(CdCallback cb) {
    return sceCdCallback(cb);
}

int MovieCdGetReadStatus(void) {
    if (D_00591EC4 == 0) {
        return D_00591EC0 == 1 ? 0 : -1;
    }
    return D_00591EC4;
}

int movieOpenCd(S58FE54 *s)
{
    D_00591E9C = 0;
    D_00591EA0 = 0;
    D_00591EA4 = 0;
    D_00591EA8 = 0;
    D_00591EAC = 0;
    D_00591EB0 = 1;
    sa_read_flag_init();
    D_00591E78[0] = s->w506E4;
    D_00591E78[1] = s->w506E8;
    if (s->b5075D != 0) {
        return movie_hdd_file_open(s->b50764, s->w506E4);
    }
    return 1;
}

int hdd_StreamRead(int n, u8 *buf, int *out, S58FE54 *s)
{
    int sectors;

    if (D_00591E9C != 0) {
        int tmp = n + 0x800;
        *out = 0x800 - D_00591E9C;
        n = tmp - D_00591E9C;
        D_00591E78[0]--;
    } else {
        *out = 0;
    }
    sectors = n / 0x800;
    if (n & 0x7FF) {
        D_00591E9C = 0x800 - (n % 0x800);
        sectors++;
    } else {
        D_00591E9C = 0;
    }
    CdReadSectors(D_00591E78[0], sectors, (int)buf, D_0030DCE0, s);
    D_00591E78[0] += sectors;
    return 1;
}

extern u8 D_0030DCE8[];

int hdd_MovieDiscWait(int a0, S58FE54 *s)
{
    int st;
    int stopped;
    int cnt;

    if (s->b5075D != 0) {
        stopped = 0;
        for (;;) {
            sceIoctl(s->w50544, 1, &st);
            if (st == 0) {
                D_00591EB0 = 0;
                return 1;
            }
            movie_wait();
            if (a0 != 0) {
                if (stopped == 0) {
                    stopped = 1;
                    audioStop(s);
                }
                func_0015DDB8();
            }
        }
    } else {
        stopped = 0;
        for (;;) {
            cnt = 0;
            while (cnt < 0x96) {
                int r = MovieCdGetReadStatus();
                if (r == 0) {
                    D_00591EB0 = 0;
                    return 1;
                }
                if (r != -1) {
                    cnt = 0;
                    sa_read_flag_init();
                    D_00591EB0 = 1;
                    CdDiscWait(s);
                    CdReadSectors(D_00591EA0, D_00591EA8, D_00591EB4, D_0030DCE8, s);
                }
                movie_wait();
                if (a0 != 0) {
                    if (stopped == 0) {
                        stopped = 1;
                        audioStop(s);
                    }
                    func_0015DDB8();
                    func_00160BA8();
                }
                cnt++;
            }
            CdReadSectors(D_00591EA0, D_00591EA8, D_00591EB4, D_0030DCE8, s);
        }
    }
}

int hdd_DiskChangedCached(S58FE54 *s)
{
    if (s->b5075D != 0) {
        return D_00591EB0;
    }
    if (MovieCdGetReadStatus() != 0) {
        return 1;
    }
    D_00591EB0 = 0;
    return 0;
}
