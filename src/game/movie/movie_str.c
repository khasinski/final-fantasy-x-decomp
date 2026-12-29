/* tu_105 0x15c5a8-0x160780: low; movie_str (config/tu_map.tsv) */
/* Plays FMV movies. The play loop, started as a task by moviefunc.c, reads the stream in chunks from disc, hard
 * disk or a file, decodes each picture on the IPU, uploads it to the GS, feeds the sound decoders of movie_audio.c
 * and applies the camera data stored in the stream. Two shorter loops play a movie held in memory and the movie
 * texture of a character. The end of the file manages the 64 slots for character texture animations. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"
#include "ffx/source_lines.h"

#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_OPM) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define MOVIE_EARLY
#endif

/* IPU and DMA registers, with the names of the EE User's Manual. All are volatile because they are hardware. */
#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile u32 *)0x10002010)
#define D3_CHCR (*(volatile u32 *)0x1000B000)
#define D3_MADR (*(volatile u32 *)0x1000B010)
#define D3_QWC (*(volatile u32 *)0x1000B020)
#define D4_CHCR (*(volatile u32 *)0x1000B400)
#define D4_MADR (*(volatile u32 *)0x1000B410)
#define D4_QWC (*(volatile u32 *)0x1000B420)
#define D4_TADR (*(volatile u32 *)0x1000B430)
#define D8_CHCR (*(volatile u32 *)0x1000D000)
#define D8_MADR (*(volatile u32 *)0x1000D010)
#define D8_QWC (*(volatile u32 *)0x1000D020)
#define D8_SADR (*(volatile u32 *)0x1000D080)
#define D9_CHCR (*(volatile u32 *)0x1000D400)
#define D9_MADR (*(volatile u32 *)0x1000D410)
#define D9_QWC (*(volatile u32 *)0x1000D420)
#define D9_SADR (*(volatile u32 *)0x1000D480)
#define D_CTRL (*(volatile u32 *)0x1000E000)
#define D_SQWC (*(volatile u32 *)0x1000E030)
#define D_ENABLEW (*(volatile u32 *)0x1000F590)
#define IPU_BUSY ((s32)IPU_CTRL < 0)           /* bit 31 */
#define DMA_BUSY(chcr) (((chcr) >> 8) & 1)      /* STR; 3 from the IPU, 4 to the IPU, 8 from the scratchpad, 9 to it */

void MovieStr_SetWork(MovWork *v) {
    g_MovieDecodeWork = v;
}

void MovieViewer_Init(MovieStrWork *work, int w, int h, int flag);
void audioInit(MovieStrWork *s);


int MovieStr_InitFileSource(char *a, char *b, MovieStrWork *e, int f)
{
    int i;

    if (f == 0) {
        MovieViewer_Init(e, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(e, 0x280, 0x1C0, f);
    }
    audioInit(e);
    g_MovieStrWork->b5075C = 0;
    for (i = 0; ; i++) {
        g_MovieStrWork->b505C4[i] = a[i];
        if (a[i] == 0) {
            break;
        }
    }
    for (i = 0; ; i++) {
        g_MovieStrWork->b50644[i] = b[i];
        if (b[i] == 0) {
            break;
        }
    }
    g_MovieStrWork->w506E4 = 0;
    g_MovieStrWork->w506E8 = 0;
    g_MovieStrWork->w506EC = 0;
    g_MovieStrWork->w506F0 = 0;
    g_MovieStrWork->w503C0[0] = 0;
    g_MovieStrWork->w503C0[1] = 0;
    g_MovieStrWork->w503C8 = 0;
    g_MovieStrWork->w503CC = 0;
    g_MovieStrWork->w503D0 = 0;
    return 0;
}

int MovieStr_InitCdSource(int a, int b, int c, int d, MovieStrWork *e, int f)
{
    if (f == 0) {
        MovieViewer_Init(e, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(e, 0x280, 0x1C0, f);
    }
    audioInit(e);
    g_MovieStrWork->b5075C = 1;
    g_MovieStrWork->b505C4[0] = 0;
    g_MovieStrWork->b50644[0] = 0;
    g_MovieStrWork->w506E4 = a;
    g_MovieStrWork->w506E8 = b;
    g_MovieStrWork->w506EC = c;
    g_MovieStrWork->w506F0 = d;
    g_MovieStrWork->w503C0[0] = 0;
    g_MovieStrWork->w503C0[1] = 0;
    g_MovieStrWork->w503C8 = 0;
    g_MovieStrWork->w503CC = 0;
    g_MovieStrWork->w503D0 = 0;
    return 0;
}

void movie_wait(void) {
    task_wait(1);
}

void MovieViewer_CameraSetup(void)
{
    MovieStrWork *s = g_MovieStrWork;
    u8 *p = s->p5059C;
    int sz = *(int *)p;
    float *data = (float *)(p + 0x10);
    int n = sz + 0x10;

    s->p5059C = p + n;
    if (n != 0x10) {
        set_movie_camera_data(data, s->w5051C, 0x1C0, s);
        g_MovieStrWork->b5076D = 1;
    }
}

int MovieRead(int fd, int n, u8 *buf, int *out, MovieStrWork *s)
{
    FlushCache(0);
    if (s->b5075C != 0) {
        return hdd_StreamRead(n, buf, out, s);
    }
    sceRead(fd, buf, n);
    *out = 0;
    return 1;
}

int syncStrPcSelect(int unused, int a, MovieStrWork *s)
{
    if (s->b5075C != 0) {
        return hdd_MovieDiscWait(a, s);
    }
    return func_206C650(a, s);
}

int syncStrCheckPC_HDD(MovieStrWork *s)
{
#ifndef FFX_TARGET_JP
    int busy = -1;
#else
    int busy;
#endif

    if (s->w50544 < 0) {
        return 0;
    }
    sceIoctl(s->w50544, 1, &busy);
    return busy != 0;
}

int syncStrCheck(MovieStrWork *s)
{
    if (s->b5075C != 0) {
        return hdd_DiskChangedCached(s);
    }
    return syncStrCheckPC_HDD(s);
}

#ifdef FFX_TARGET_JP
enum { MOVIE_ALLOC_LINE = -1, MOVIE_PLAY_LINE = -42 };
#else
enum { MOVIE_ALLOC_LINE = 0, MOVIE_PLAY_LINE = 0 };
#endif

extern char g_MovieAssertEndBelowWorkStart[];
extern char g_MovieStrSrcFileName[];
extern char g_MovieAssertEndBelowWorkLimit[];

void MovieViewer_AllocBuffers(void)
{
    int a = g_MovieStrWork->w50514;
    int b = g_MovieStrWork->w50518;
    sptr base = (sptr)g_MovieStrWork->p506F4;
    int step = a << 10;
    int prod = a * b;
    sptr p1;
    sptr p2;
    sptr p3;
    sptr p4;
    sptr p5;
    uptr end;

    g_MovieStrWork->w503C0[0] = base;
    p1 = base + step;
    g_MovieStrWork->w503C0[1] = p1;
    p2 = p1 + step;
    g_MovieStrWork->w503C8 = p2;
    p3 = (prod * 0x300) + p2;
    g_MovieStrWork->w503CC = p3;
    p4 = (prod * 0x180) + p3;
    g_MovieStrWork->w503D0 = p4;
    p5 = p4 + (((a * 6) + 5) << 4);
    g_MovieStrWork->w503D4 = p5;
    *(s32 *)p5 = 0x12345678;
    end = g_MovieStrWork->w503D4 + sizeof(s32);
    if (g_MovieStrWork->b5075F == 0) {
        if (end > 0x1EFFFFFU) {
            movie_err(g_MovieAssertEndBelowWorkStart, g_MovieStrSrcFileName, 0x172 + MOVIE_ALLOC_LINE);
        }
    } else {
        if (end > 0x1FA003FU) {
            movie_err(g_MovieAssertEndBelowWorkLimit, g_MovieStrSrcFileName, 0x17A + MOVIE_ALLOC_LINE);
        }
    }
}

#ifndef FFX_TARGET_JP
void MovieViewer_PlayLoopTask(void) {
    SaCallOnStack(g_MovieStrWork->taskStack, sizeof(g_MovieStrWork->taskStack), MovieViewer_PlayLoop, 0);
}
#endif


extern char g_MovieAssertEndAdrsMagic[];
void MovieSetDolbyFromSaveOption(void);
void MovieSetDispMode(int);
void MovieViewer_Start(char *, char *);
void SndSetStraightStreamDigitalMode(int);
int SndReportStandbyStatus(int);
void null_ac3_data_ten(int frames, MovieStrWork *s0);
void MovieViewer_ClutUpload(void);
void rcuiSceneInit(void);
int MovieTakeSizes(int);
void MovieViewer_PictureSetup(void);
void MovieDecoder_runCommand(void);
void MovieViewer_FrameOutWithMessage(void);
void AudioStartOnce(MovieStrWork *s);
void MovieResetCameraMatrix(void);
void MovieEndMessageAndCamera(void);
void mpegstrendsub(MovieStrWork *s, int a);

/* DEBT(ALIAS): the first part of PlayLoop must not share its address load with the rest; the second string must keep its own. Without the alias of the work 57 off, without the one of the string 7 */
extern MovieStrWork *_movm_D_0030DDF0 __asm__("g_MovieStrWork");
extern char _movm_g_MovieAssertEndAdrsMagic[] __asm__("g_MovieAssertEndAdrsMagic");

/* DEBT(REG): keep the address of the work out of s1/s2 and, in JP, s3. */
#ifdef FFX_TARGET_JP
#define MOVIE_RESERVE_REGS() __asm__("" : : : "$17", "$18", "$19")
#else
#define MOVIE_RESERVE_REGS() __asm__("" : : : "$17", "$18")
#endif

void MovieViewer_PlayLoop(void)
{
    int n;
    int prev;

    {
        enum {
            flagsBase = offsetof(MovieStrWork, b50764) & ~0x7FFF,
            modeOffset = offsetof(MovieStrWork, b50764) - flagsBase,
            hddOffset = offsetof(MovieStrWork, b5075D) - flagsBase
        };
        register u32 off5 __asm__("$16") = flagsBase; /* DEBT(REG): keep the member base in s0; natural form 106 */

        hdd_rmode_get(*(s8 *)((u8 *)g_MovieStrWork + off5 + modeOffset));
        *(s8 *)((u8 *)g_MovieStrWork + off5 + hddOffset) = 0;
        if (g_HddMode != 0) {
            int rm = hdd_rmode_get(*(s8 *)((u8 *)g_MovieStrWork + off5 + modeOffset));
            MOVIE_RESERVE_REGS();
            if (rm != 0) {
                *(s8 *)((u8 *)g_MovieStrWork + off5 + hddOffset) = 1;
            }
        }
    }
    {
        int dead_a;
        int dead_b;

        __asm__("" : "=r"(dead_a), "=r"(dead_b) : "r"(_movm_D_0030DDF0), "r"(dead_a)); /* DEBT(ORDER): load the work address again before the loop; natural form 106 */
        g_CdSys.f84((s8)TkGetFFXCofingAdrs()[0xF]);
    }
    MovieSetDolbyFromSaveOption();

    for (;;) {
        SndDataSendSync(1);
        MovieViewer_Start(_movm_D_0030DDF0->b505C4, _movm_D_0030DDF0->b50644);
        _movm_D_0030DDF0->w50708 = 0;
        while (_movm_D_0030DDF0->frameBytes[_movm_D_0030DDF0->w50708] != 0) {
            _movm_D_0030DDF0->w50708++;
        }
        SndSetStraightStreamDigitalMode(_movm_D_0030DDF0->w50714 == 0);
        while (SndReportStandbyStatus(0) != 0) {
            movie_wait();
        }
        if (_movm_D_0030DDF0->w50714 != 0) {
            null_ac3_data_ten(0x5A, _movm_D_0030DDF0);
        }
        _movm_D_0030DDF0->w505C0 |= 0x200;
        while ((_movm_D_0030DDF0->w505C0 & 0x100) != 0 || _movm_D_0030DDF0->w50534 != 0) {
            if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
                goto end_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            movie_wait();
        }
        {
            u8 *hdr = _movm_D_0030DDF0->p5059C;
            _movm_D_0030DDF0->w50514 = hdr[0xB];
            _movm_D_0030DDF0->w50518 = hdr[0xC];
            _movm_D_0030DDF0->w50524 = hdr[0xD];
            _movm_D_0030DDF0->w50520 = _movm_D_0030DDF0->w50518 << 4;
            _movm_D_0030DDF0->w5051C = _movm_D_0030DDF0->w50514 << 4;
        }
        if (_movm_D_0030DDF0->w5051C == 0x140) {
            _movm_D_0030DDF0->b5075F = 2;
            if (_movm_D_0030DDF0->w50520 == 0x1A0) {
                _movm_D_0030DDF0->b5075F = 5;
            }
        }
        if (_movm_D_0030DDF0->w5051C == 0x280) {
            _movm_D_0030DDF0->b5075F = 1;
            if (_movm_D_0030DDF0->w50520 == 0x1A0) {
                _movm_D_0030DDF0->b5075F = 4;
            }
        }
        if (_movm_D_0030DDF0->b5075F != _movm_D_0030DDF0->b50760) {
            _movm_D_0030DDF0->b50760 = _movm_D_0030DDF0->b5075F;
        }
        if (_movm_D_0030DDF0->w5051C == 0x200 && _movm_D_0030DDF0->w50520 == 0x1A0 && (_movm_D_0030DDF0->w505C0 & 0x10000) == 0) {
            _movm_D_0030DDF0->b50760 = _movm_D_0030DDF0->b5075F = 6;
        }
        MovieSetDispMode(_movm_D_0030DDF0->b5075F);
        SET_DISP_MODE(_movm_D_0030DDF0->b5075F);
        if (_movm_D_0030DDF0->b5075F != 0) {
            _movm_D_0030DDF0->w50754 = 5;
        }
        MovieViewer_AllocBuffers();
        MovieViewer_ClutUpload();
        if (_movm_D_0030DDF0->b5075F != 0) {
            TOInitMovieMessage(_movm_D_0030DDF0->w5051C, _movm_D_0030DDF0->w50520);
        }
        rcuiSceneInit();

        for (;;) {
            MovieViewer_PictureSetup();
            MOVIE_CALL(_movm_D_0030DDF0, MovieDecoder_runCommand);
            if (_movm_D_0030DDF0->w50528 < _movm_D_0030DDF0->w50708 - 9) {
                if (_movm_D_0030DDF0->w506CC < 4) {
                    _movm_D_0030DDF0->w506CC++;
                }
                _movm_D_0030DDF0->w506D0 = (_movm_D_0030DDF0->w506CC * 0x7F) / 4;
                if (_movm_D_0030DDF0->w506D0 > 0x7F) {
                    _movm_D_0030DDF0->w506D0 = 0x7F;
                }
            } else {
                _movm_D_0030DDF0->w506D0 = ((_movm_D_0030DDF0->w50708 - _movm_D_0030DDF0->w50528) * 0x7F) / 9;
                if (_movm_D_0030DDF0->w506D0 > 0x7F) {
                    _movm_D_0030DDF0->w506D0 = 0x7F;
                }
            }
            if (_movm_D_0030DDF0->w506D0 != _movm_D_0030DDF0->w506D4) {
                _movm_D_0030DDF0->w506D4 = _movm_D_0030DDF0->w506D0;
                SndSetStraightStreamVolumeDirect(_movm_D_0030DDF0->w506D0);
            }
            MovieViewer_FrameOutWithMessage();
            n = *(s32 *)(_movm_D_0030DDF0->p5059C + 8);
            n += 0x10;
            _movm_D_0030DDF0->p5059C += n;
            MOVIE_CALL(_movm_D_0030DDF0, MovieViewer_CameraSetup);
            {
                int st = -1;
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 1) {
                    st = syncStrCheck(_movm_D_0030DDF0);
                    if (st == 0) {
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] = 2;
                        _movm_D_0030DDF0->w50540 = (_movm_D_0030DDF0->w50540 + 1) % _movm_D_0030DDF0->w50754;
                    }
                }
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 0) {
                    if (st == -1) {
                        st = syncStrCheck(_movm_D_0030DDF0);
                    }
                    if (st == 0) {
                        n = MovieTakeSizes(_movm_D_0030DDF0->w50540);
                        if (n != 0) {
                            MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w50540], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w50540], _movm_D_0030DDF0);
                            _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] = 1;
                        }
                    }
                }
            }
            _movm_D_0030DDF0->w50528++;
            if (_movm_D_0030DDF0->w5054C[_movm_D_0030DDF0->w5053C] == _movm_D_0030DDF0->w50528) {
                if (_movm_D_0030DDF0->w5054C[_movm_D_0030DDF0->w5053C] == _movm_D_0030DDF0->w50548) {
                    _movm_D_0030DDF0->w505C0 |= 0x1000;
                    MovieResetCameraMatrix();
                    if ((_movm_D_0030DDF0->w505C0 & 0x2000) != 0) {
                        audioStop(_movm_D_0030DDF0);
                        movie_wait();
                        while ((_movm_D_0030DDF0->w505C0 & 8) == 0) {
                            MovieViewer_FrameOutWithMessage();
                            movie_wait();
                        }
                    }
                    break;
                }
#ifdef FFX_TARGET_JP
                /* JP advances the reader only when the current buffer was not ready. */
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] != 2) {
                    if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] == 0) {
                        n = MovieTakeSizes(_movm_D_0030DDF0->w5053C);
                        if (n != 0) {
                            if (syncStrCheck(_movm_D_0030DDF0) != 0) {
                                syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                            }
                            MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w5053C], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w5053C], _movm_D_0030DDF0);
                            syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                            _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                        }
                    } else {
                        syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                    }
                    if (_movm_D_0030DDF0->w50540 == _movm_D_0030DDF0->w5053C) {
                        _movm_D_0030DDF0->w50540 = (_movm_D_0030DDF0->w50540 + 1) % _movm_D_0030DDF0->w50754;
                    }
                }
#else
                switch (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C]) {
                case 0:
                    n = MovieTakeSizes(_movm_D_0030DDF0->w5053C);
                    if (n != 0) {
                        if (syncStrCheck(_movm_D_0030DDF0) != 0) {
                            syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                        }
                        MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w5053C], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w5053C], _movm_D_0030DDF0);
                        syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                    }
                    break;
                case 1:
                    syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, _movm_D_0030DDF0);
                    _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                    break;
                case 2:
                    break;
                }
                if (_movm_D_0030DDF0->w50540 == _movm_D_0030DDF0->w5053C) {
                    _movm_D_0030DDF0->w50540 = (_movm_D_0030DDF0->w50540 + 1) % _movm_D_0030DDF0->w50754;
                }
#endif
                FlushCache(0);
                _movm_D_0030DDF0->p5059C = _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w5053C] + _movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w5053C];
                prev = _movm_D_0030DDF0->w5053C - 1;
                if (prev < 0) {
                    prev = _movm_D_0030DDF0->w50754 - 1;
                }
                _movm_D_0030DDF0->w50588[prev] = 0;
                _movm_D_0030DDF0->w5053C = (_movm_D_0030DDF0->w5053C + 1) % _movm_D_0030DDF0->w50754;
#ifndef FFX_TARGET_JP
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 0 && syncStrCheck(_movm_D_0030DDF0) == 0) {
                    n = MovieTakeSizes(_movm_D_0030DDF0->w50540);
                    if (n != 0) {
                        MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w50540], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w50540], _movm_D_0030DDF0);
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] = 1;
                    }
                }
#endif
            }
#ifndef FFX_TARGET_JP
            prev = _movm_D_0030DDF0->w5053C - 1;
            if (prev < 0) {
                prev = _movm_D_0030DDF0->w50754 - 1;
            }
            if (_movm_D_0030DDF0->w50588[prev] != 2) {
                BREAK();
            }
#endif
            _movm_D_0030DDF0->w505C0 |= 4;
            if ((_movm_D_0030DDF0->w505C0 & 0x4040) != 0) {
                _movm_D_0030DDF0->w505C0 = (_movm_D_0030DDF0->w505C0 | 0x40) & ~0x4000;
                audioStop(_movm_D_0030DDF0);
                movie_wait();
                while ((_movm_D_0030DDF0->w505C0 & 0x40) != 0) {
                    if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
                        break;
                    }
                    MovieViewer_FrameOutWithMessage();
                    movie_wait();
                }
            } else {
                AudioStartOnce(_movm_D_0030DDF0);
                movie_wait();
            }
            if (*(s32 *)_movm_D_0030DDF0->w503D4 != 0x12345678) {
                movie_err(g_MovieAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2C5 + MOVIE_PLAY_LINE);
            }
            if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
                break;
            }
        }
    end_outer:
        mpegstrendsub(_movm_D_0030DDF0, 1);
        if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
            break;
        }
        if ((_movm_D_0030DDF0->w505C0 & 0x80) == 0) {
            break;
        }
        MovieViewer_Init(_movm_D_0030DDF0, 0, 0, _movm_D_0030DDF0->b5075F);
        _movm_D_0030DDF0->w505C0 |= 0x80;
    }

    MovieResetCameraMatrix();
    while (1) {
        MovieViewer_FrameOutWithMessage();
        if (_movm_D_0030DDF0->w50534 != 0) {
            break;
        }
        movie_wait();
    }
    _movm_D_0030DDF0->w506DC = 0;
    if (*(s32 *)_movm_D_0030DDF0->w503D4 != 0x12345678) {
#ifdef FFX_TARGET_JP
        movie_err(g_MovieAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2DF + MOVIE_PLAY_LINE);
#else
        movie_err(_movm_g_MovieAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2DF + MOVIE_PLAY_LINE);
#endif
    }
    SET_DISP_MODE(0);
    MovieSetDispMode(0);
    MovieEndMessageAndCamera();
    MOVIE_RESERVE_REGS();
    _movm_D_0030DDF0->w505C0 |= 0x8000;
    while (1) {
        task_wait(1);
    }
}

void MovieFrameWait(int a) {
    if (a == 0) {
        TkSyncV(0);
    } else {
        MovieViewer_FrameOutWithMessage();
        task_wait(1);
    }
}

void func_206C630(int fd);
int CdOpenCheck_sub(int a);
void SndSetStraightStreamDigitalMode(int a);
void TkSndUpdate2(void);
int SndReportStandbyStatus(int a);

void mpegstrendsub(MovieStrWork *s, int a)
{
    int st;

    if (s == 0) {
        return;
    }
    audioStop(s);
    if (s->w50544 >= 0) {
        if (s->b5075D != 0) {
            while (syncStrCheckPC_HDD(s) != 0) {
                MovieFrameWait(a);
            }
            func_206C630(s->w50544);
        } else if (g_MovieStrWork->b5075C != 0) {
            while ((st = syncStrCheck(s)) != 0) {
                if (st != -1) {
                    sa_read_flag_init();
                    st = CdOpenCheck_sub(a);
                    if (st == 0) {
                        break;
                    }
                    if (st == 1) {
                        break;
                    }
                    if (st == 10) {
                        break;
                    }
                }
                MovieFrameWait(a);
            }
        } else {
            while (syncStrCheck(s) != 0) {
                MovieFrameWait(a);
            }
            func_206C630(s->w50544);
        }
        s->w50544 = -1;
    }
    if (s->w50714 != 0) {
        SndSetStraightStreamDigitalMode(1);
        while (1) {
            if (a == 0) {
                TkSndUpdate2();
            }
            if (SndReportStandbyStatus(0) == 0) {
                break;
            }
            MovieFrameWait(a);
        }
        s->w50714 = 0;
    }
}


/* The stack trampoline leaves the decoder result in v0. */
extern int runMovieDecoder(void *stack, int size, int (*decode)(void *), void *arg)
    __asm__("SaCallOnStack");
int MovieViewer_IntraDecode(void *arg);
int MovieViewer_PredictedDecode(void *arg);

void MovieViewer_PictureSetup(void)
{
    MovieStrWork *m = g_MovieStrWork;
    u8 *hdr = m->p5059C;

    m->w50514 = hdr[0xB];
    m->w50518 = hdr[0xC];
    m->w5051C = m->w50514 << 4;
    m->w50520 = m->w50518 << 4;
    if (m->w5051C == 0x200 && m->w50520 == 0x1A0) {
        if ((m->w505C0 & 0x10000) != 0) {
            m->b5075F = 0;
        } else {
            m->b5075F = 6;
        }
    }
    if (g_MovieStrWork->w5051C == 0x140) {
        g_MovieStrWork->b5075F = 2;
        if (g_MovieStrWork->w50520 == 0x1A0) {
            g_MovieStrWork->b5075F = 5;
        }
    }
    if (g_MovieStrWork->w5051C == 0x280) {
        g_MovieStrWork->b5075F = 1;
        if (g_MovieStrWork->w50520 == 0x1A0) {
            g_MovieStrWork->b5075F = 4;
        }
    }
    if (g_MovieStrWork->b5075F != g_MovieStrWork->b50760) {
        g_MovieStrWork->b50760 = g_MovieStrWork->b5075F;
        SET_DISP_MODE(g_MovieStrWork->b5075F);
        MovieSetDispMode(g_MovieStrWork->b5075F);
        EE_PROTO(int (*)(void), TOMovieMessageEnd)();
        TOInitMovieMessage(g_MovieStrWork->w5051C, g_MovieStrWork->w50520);
        MovieViewer_AllocBuffers();
    }
    IpuInitBlockPointers();
    IPU_CTRL = 0x40000000;
    if (g_MovieStrWork->p5059C[8] == 0) {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_IntraDecode, 0);
    } else {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_PredictedDecode, 0);
    }
    g_MovieStrWork->w506DC = 1;
}

void TexAnim_LoadImage101(sptr addr, int size);
void loadImage(void *dst, int size);
extern void IpuBuildUploadChain(uptr tag, uptr data_arg, int x0, int y0, int w, int h, int bw, int tbp, int step_y, int psm_mode, int flag);
extern void GsGifDmaStartChain(sptr a);

void MovieViewer_FrameOut(void)
{
    int started = 0;
    int buf_idx = 0;
    int prev_idx = 1;
    int total;
    int output16;
    int flg6E;
    int dither;
    int y_off;
    int row;
    u32 cmd;

    total = g_MovieStrWork->w50514 * g_MovieStrWork->w50518 * 0x180;
    output16 = g_MovieStrWork->b50761;
    flg6E = g_MovieStrWork->b5076E;
    if (output16 == 0) {
        dither = 0;
    } else {
        dither = g_MovieStrWork->b50762;
    }
    y_off = g_MovieStrWork->w506E0;
    if (g_MovieStrWork->b5075F == 0) {
        y_off += 0 / g_MovieStrWork->w5051C;
    }
    if (g_MovieStrWork->b50763 == 0 && g_MovieStrWork->w50534 == 0) {
        y_off += g_MovieStrWork->w50520;
    }

    sceGsSyncPath(0, 0);
    TexAnim_LoadImage101(g_MovieStrWork->w503CC, total);

    for (row = 0; row < g_MovieStrWork->w50518; row++) {
        loadImage((void *)g_MovieStrWork->w503C0[buf_idx], g_MovieStrWork->w50514 << 10);
        cmd = (dither << 26) | 0x70000000;
        IPU_CMD = (output16 << 27) | g_MovieStrWork->w50514 | cmd;
        if (started != 0) {
            if (g_MovieStrWork->w50524 == 0) {
                IpuBuildUploadChain(g_MovieStrWork->w503D0, g_MovieStrWork->w503C0[prev_idx], 0, (row - 1) * 16 + y_off, g_MovieStrWork->w50514 * 16, 16,
                                    g_MovieStrWork->w5051C, 0, 0, output16, flg6E);
            }
            sceGsSyncPath(0, 0);
            GsGifDmaStartChain(g_MovieStrWork->w503D0);
        }
        prev_idx ^= 1;
        buf_idx ^= 1;
        started = 1;
        while (IPU_BUSY)
            ;
        while (DMA_BUSY(D3_CHCR))
            ;
    }
    if (g_MovieStrWork->w50524 == 0) {
        IpuBuildUploadChain(g_MovieStrWork->w503D0, g_MovieStrWork->w503C0[prev_idx], 0, (row - 1) * 16 + y_off, g_MovieStrWork->w50514 * 16, 16,
                            g_MovieStrWork->w5051C, 0, 0, output16, flg6E);
    }
    sceGsSyncPath(0, 0);
    GsGifDmaStartChain(g_MovieStrWork->w503D0);
    while (DMA_BUSY(D4_CHCR))
        ;
    sceGsSyncPath(0, 0);
}

extern char g_MovieDbgFmtEe[];
extern char g_MovieDbgFmtIop[];
extern char g_MovieDbgFmtPcm[];
extern char g_MovieDbgFmtVol[];
extern char g_MovieDbgFmtFrame[];
extern char g_MovieDbgFmtFuka[];

void print_sound_debug_info(void)
{
    char buf[0x80];
    s32 *p = g_MovieStrWork->stream.words;

    sprintf(buf, g_MovieDbgFmtEe, p[0], p[1]);
    MovieDebug_PrintStub(0x20, 0x66, buf);
    sprintf(buf, g_MovieDbgFmtIop, p[3], p[2]);
    MovieDebug_PrintStub(0x20, 0x76, buf);
    sprintf(buf, g_MovieDbgFmtPcm, p[4]);
    MovieDebug_PrintStub(0x20, 0x86, buf);
    sprintf(buf, g_MovieDbgFmtVol, p[5]);
    MovieDebug_PrintStub(0x20, 0x96, buf);
}

/* Prints the frame number and the Fuka total of the movie as debug text; despite its name it converts no colors. */
void movie_csc(void)
{
    char buf[0x80];
    MovieStrWork *p = g_MovieStrWork;
    int v;

    sprintf(buf, g_MovieDbgFmtFrame, p->w50528, p->w50708);
    MovieDebug_PrintStub(0x20, 0x20, buf);
    v = Sg_GetFukaTotal(0);
    sprintf(buf, g_MovieDbgFmtFuka, v);
    MovieDebug_PrintStub(0x20, 0x36, buf);
}

void MovieViewer_FrameOut(void);

void MovieViewer_FrameOutWithMessage(void)
{
    if (g_MovieStrWork->w506DC == 0) {
        return;
    }
#ifndef FFX_TARGET_JP
    if (FFXGetVideoMode() != 0) {
        while ((TkGetGsRegisterCSR() & 0x2000) == 0) {
            TkSyncV(0);
        }
    }
#endif
    IPU_CTRL = 0x40000000;
    MovieSetFrameOutFlag();
    SaCallOnStack(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_FrameOut, 0);
    if (TODebugGetPadPrintFlag() != 0) {
#ifdef FFX_MSG_LEGACY
        MOVIE_CALL(g_MovieStrWork, print_sound_debug_info);
#endif
        MOVIE_CALL(g_MovieStrWork, movie_csc);
    }
    MOVIE_CALL(g_MovieStrWork, TODrawMovieMessage);
}

void TexAnim_LoadImage101(sptr addr, int size);
void GsSetFrameRegs(void *dst, sptr src, int size);
void TexAnim_LoadImageRegs(sptr dst, const void *src, int size);
void MovieViewer_BlockStep(int a, int b, int c, int d);
void SaMovFillBlackMacroblock(void *p);

static inline int mov_ipu_not_eof(void)
{
    u32 b15;
    if (((IPU_CTRL >> 14) & 1) != 0) {
        return 0;
    }
    b15 = (IPU_CTRL >> 15) & 1;
    return b15 ^ 1;
}

typedef struct MovieFrameHeader {
    s32 payloadSize;
    u8 pad04[5];
    u8 command9, commandA;
    u8 pad0B[3];
    u8 controlE, controlF;
} MovieFrameHeader;

int MovieViewer_IntraDecode(void *arg)
{
    MovieFrameHeader *hdr = (MovieFrameHeader *)g_MovieStrWork->p5059C;
    int sz = hdr->payloadSize;
    /* fields of IPU_CTRL: intra DC precision, quantiser scale type, and (controlE) alternate scan */
#ifdef MOVIE_EARLY
    u32 idp = 0;
    u32 qst = hdr->controlF;
#else
    u32 idp = hdr->controlF >> 1;
    u32 qst = hdr->controlF & 1;
#endif
    u32 ctrl = hdr->controlE << 20;
    u32 quant;
    u32 v;
    int idx;
    int mb;

    ctrl += (qst << 22) + (idp << 16);
    quant = hdr->command9 << 16;
    IPU_CTRL = ctrl + 0x01200000;
    v = IPU_CTRL | 0x40000000;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    g_MovieStrWork->p5059C += sizeof(MovieFrameHeader);
    TexAnim_LoadImage101((sptr)g_MovieStrWork->p5059C, sz);
    idx = -1;
    mb = 0;
    do {
        idx++;
        IPU_CMD = 0x30000000;
        while (IPU_BUSY)
            ;
        loadImage(g_MovieDecodeWork->decoded, 0x300);
        IPU_CTRL = ctrl + 0x01200000;
        IPU_CMD = quant | (mb == 0 ? 0x2C000000 : 0x28000000);
        mb++;
        while (IPU_BUSY)
            ;
        while (DMA_BUSY(D3_CHCR))
            ;
        TexAnim_LoadImageRegs(g_MovieStrWork->w503C8 + idx * 0x300, g_MovieDecodeWork->decoded, 0x300);
        while (DMA_BUSY(D8_CHCR))
            ;
        MovieViewer_BlockStep(idx, 0, 0, 2);
        while (DMA_BUSY(D8_CHCR))
            ;
    } while (mov_ipu_not_eof());
    D4_CHCR = 0;
    v = IPU_CTRL | 0x40000000;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    while (DMA_BUSY(D4_CHCR))
        ;
    g_MovieStrWork->p5059C += sz;
    return 0;
}

void IpuLoadMacroblock(int idx, int mvx, int mvy);
void MovieViewer_BlockStep(int idx, int mvx, int mvy, int type);

/* Decodes one motion code from the IPU input (command VDEC with the motion code table) and returns the result register,
 * whose low 16 bits are the signed code. */
static inline int mov_ipu_motion_code(void)
{
    IPU_CMD = 0x38000000;
    while (IPU_BUSY)
        ;
    return IPU_CMD;
}

int MovieViewer_PredictedDecode(void *arg)
{
    MovieFrameHeader *hdr = (MovieFrameHeader *)g_MovieStrWork->p5059C;
    u32 ctrl;
    u32 quant;  /* quantiser step of the intra blocks */
    u32 quantP; /* quantiser step of the blocks with motion */
    int sz;
    /* fields of IPU_CTRL: intra DC precision, quantiser scale type, and (controlE) alternate scan */
    u32 idp;
    u32 qst;
    u32 v;
    int idx;
    int first; /* reset the DC prediction */
    int type; /* 1 motion and difference, 2 intra, 3 motion only, 4 end of the frame */
    s16 mvx;
    s16 mvy;

    sz = hdr->payloadSize;
    quant = hdr->command9;
    quantP = hdr->commandA;
#ifdef MOVIE_EARLY
    /* Early P-frames use controlF directly and leave intra DC precision at zero. */
    idp = 0;
    qst = hdr->controlF;
#else
    idp = hdr->controlF >> 1;
    qst = hdr->controlF & 1;
#endif
    ctrl = hdr->controlE << 20;
    ctrl += (qst << 22) + (idp << 16);
    first = 1;
    IPU_CTRL = ctrl + 0x01200000;
    v = IPU_CTRL | 0x40000000;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    g_MovieStrWork->p5059C += sizeof(MovieFrameHeader);
    TexAnim_LoadImage101((sptr)g_MovieStrWork->p5059C, sz);
    mvx = 0;
    mvy = 0;
    idx = -1;
    while (1) {
        IPU_CMD = 0x30000000;
        idx++;
        while (IPU_BUSY)
            ;
        type = IPU_CMD & 0xFFFF;
        if (type == 4) {
            break;
        }
        do {
            IPU_CMD = 0x30000000;
            while (IPU_BUSY)
                ;
        } while ((IPU_CMD & 0xFFFF) == 0x23);
        if (type & 1) {
            /* each part of the vector is a coarse code in units of 16 and a fine one */
            int code;

            code = mov_ipu_motion_code();
            mvx = code << 4;
            code = mov_ipu_motion_code();
            mvy = code << 4;
            code = mov_ipu_motion_code();
            mvx += code;
            mvy += mov_ipu_motion_code();
        }
        switch (type) {
        case 1:
            loadImage(g_MovieDecodeWork->decoded, 0x300);
            IPU_CTRL = ctrl + 0x01000000;
            IPU_CMD = 0x20000000 | (quantP << 16); /* BDEC, not intra */
            IpuLoadMacroblock(idx, mvx, mvy);
            while (IPU_BUSY)
                ;
            while (DMA_BUSY(D3_CHCR))
                ;
            while (DMA_BUSY(D9_CHCR))
                ;
            while (DMA_BUSY(D8_CHCR))
                ;
            MovieViewer_BlockStep(idx, mvx, mvy, type);
            mov_ipu_not_eof();
            break;
        case 2:
            loadImage(g_MovieDecodeWork->decoded, 0x300);
            IPU_CTRL = ctrl + 0x01200000;
            IPU_CMD = 0x28000000 | (first << 26) | (quant << 16); /* BDEC, intra */
            first = 0;
            while (IPU_BUSY)
                ;
            while (DMA_BUSY(D3_CHCR))
                ;
            while (DMA_BUSY(D9_CHCR))
                ;
            while (DMA_BUSY(D8_CHCR))
                ;
            MovieViewer_BlockStep(idx, 0, 0, type);
            mov_ipu_not_eof();
            break;
        case 3:
            IpuLoadMacroblock(idx, mvx, mvy);
            while (DMA_BUSY(D9_CHCR))
                ;
            MovieViewer_BlockStep(idx, mvx, mvy, type);
            while (DMA_BUSY(D8_CHCR))
                ;
            break;
        }
    }
    D4_CHCR = 0;
    v = IPU_CTRL | 0x40000000;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    while (DMA_BUSY(D4_CHCR))
        ;
    while (DMA_BUSY(D8_CHCR))
        ;
    g_MovieStrWork->p5059C += sz;
    return 0;
}


void MovieViewer_Audio(void)
{
    MovieStrWork *s = g_MovieStrWork;

    switch (s->w506C8) {
    case 0:
        AudioDecodeBlocks(s->p5059C + 0x10, s->buf2DDC0, 0, s);
        break;
    case 1:
        AudioDecodeBlocks(s->p5059C + 0x10, s->buf2DDC0, s->p5059C + 0x1C40, s);
        break;
    }
}

void MovieViewer_AudioMixHalves(void)
{
    MovieStrWork *s = g_MovieStrWork;

    switch (s->w506C8) {
    case 0:
        AudioMixHalves((s16 *)(s->p5059C + 0x10), 0, s);
        break;
    case 1:
        AudioMixHalves((s16 *)(s->p5059C + 0x10), s->p5059C + (MOVIE_PCM_BYTES(s) + 0x10), s);
        break;
    }
}



void AudioDeltaDecode(u8 *src, s16 *buf, int len, void *sub, MovieStrWork *s);
void AudioSaDecode(u8 *in, s16 *out, int n, void *sub, MovieStrWork *s);
void alreadyStarted_inc(MovieStrWork *s);
void SndDataSendStraightStream_sub(void *a, void *b, void *c, int d, MovieStrWork *s);
int SqsStraightStreamingDataEnableStatus(void);

void MovieDecoder_runCommand(void)
{
    MovieStrWork *s = g_MovieStrWork;
    u8 *p = s->p5059C;
    u32 sz = *(u32 *)p;
    int idx;
    void *sub;

    switch (sz) {
    case 0:
        break;
    case 0x40: {
        int arg2 = *(s32 *)(p + 4);
        sub = 0;
        switch (s->w506C8) {
        case 0:
            sub = 0;
            break;
        case 1:
            sub = p + ((((arg2 + 15) / 16) * 16) + 0x10);
            break;
        }
        AudioDeltaDecode(g_MovieStrWork->p5059C + 0x10, g_MovieStrWork->buf2DDC0, arg2, sub, g_MovieStrWork);
        break;
    }
    case 0x50:
    case 0x51: {
        int arg2 = *(s32 *)(p + 4);
        sub = 0;
        switch (s->w506C8) {
        case 0:
            sub = 0;
            break;
        case 1:
            sub = (p + (*(s32 *)(p + 8) + 0x10)) - *(s32 *)(p + 12);
            break;
        }
        AudioSaDecode(g_MovieStrWork->p5059C + 0x10, g_MovieStrWork->buf2DDC0, arg2, sub, g_MovieStrWork);
        break;
    }
    case 0x1C30:
        AudioDecodeBlocks(p + 0x10, s->buf2DDC0, 0, s);
        break;
    case 0x3860:
        AudioDecodeBlocks(p + s->w506C8 * 0x1C30 + 0x10, s->buf2DDC0, 0, s);
        break;
#ifndef FFX_TARGET_JP
    case 0xC800:
        AudioMixHalves((s16 *)(p + (s->w506C8 * MOVIE_PCM_BYTES(s) + 0x10)), 0, s);
        break;
    case 0x7800:
    case 0x6400:
        AudioMixHalves((s16 *)(p + 0x10), 0, s);
        break;
#else
    case 0x6400:
        AudioMixHalves((s16 *)(p + 0x10), 0, s);
        break;
    case 0xC800:
        AudioMixHalves((s16 *)(p + (s->w506C8 * MOVIE_PCM_BYTES(s) + 0x10)), 0, s);
        break;
#endif
    case 0x8700:
    case 0x8000:
        MovieViewer_AudioMixHalves();
        break;
    case 0x3830:
    case 0x3F30:
        MovieViewer_Audio();
        break;
    }

    if (sz == 0) {
        if (g_MovieStrWork->b50766 == 0
            && (g_MovieStrWork->b5076A[0] != 0 || g_MovieStrWork->b5076A[1] != 0)
            && SqsStraightStreamingDataEnableStatus() != 0) {
            alreadyStarted_inc(g_MovieStrWork);
            idx = 0;
            if (g_MovieStrWork->w50724[0] == -1) {
                idx = 1;
            } else if (g_MovieStrWork->w50724[1] < g_MovieStrWork->w50724[0] && g_MovieStrWork->w50724[1] >= 0) {
                idx = 1;
            }
            if (g_MovieStrWork->w50714 != 0 && g_MovieStrWork->b50768[idx] != 0) {
                sub = &g_MovieStrWork->buf4BDC0[idx];
            } else {
                sub = 0;
            }
            SndDataSendStraightStream_sub(g_MovieStrWork->buf3CDC0[idx], sub, 0, g_MovieStrWork->w50724[idx], g_MovieStrWork);
            SndDataSendSync(1);
            g_MovieStrWork->b5076A[idx] = 0;
            g_MovieStrWork->b50768[idx] = 0;
            g_MovieStrWork->w50724[idx] = -1;
        }
    } else {
        g_MovieStrWork->w50720++;
    }

    {
        SqsStreamStatus *st = SqsStraightStreamingRecord();
        MovieStrWork *s2 = g_MovieStrWork;
        s2->stream.status.playbackIndex = st->playbackIndex;
        s2->stream.status.writeHalf = st->writeHalf;
        s2->stream.status.blockIndex = st->blockIndex;
        s2->stream.status.playbackAtWrite = st->playbackAtWrite;
        s2->stream.status.firstWord = st->firstWord;
        s2->stream.status.iopStatus = st->iopStatus;
        s2->stream.status.missedHalf = st->missedHalf;
        if (s2->b50765 != 0 && s2->stream.status.missedHalf != 0) {
            s2->b50771++;
        }
    }
#ifdef MOVIE_EARLY
    TODebugGetPadPrintFlag();
    __asm__ volatile (""); /* DEBT(ORDER): keep the normal return after the debug query */
#elif defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
    if (TODebugGetPadPrintFlag()) {
        int y = 182;
        if (g_MovieStrWork->b5076F) {
            TODapsSetPos(32, y);
            TODapsPrintf("db err=%d", g_MovieStrWork->b5076F);
            y += 16;
        }
        if (g_MovieStrWork->b50770) {
            TODapsSetPos(32, y);
            TODapsPrintf("uruu buff err=%d", g_MovieStrWork->b50770);
            y += 16;
        }
        if (g_MovieStrWork->b50771) {
            register MovieStrWork *work __asm__("$3");
            TODapsSetPos(32, y);
            work = g_MovieStrWork;
            __asm__("" : "+r"(work)); /* DEBT(REG): ee-gcc otherwise uses v0 for the final counter */
            TODapsPrintf("sound buff err=%d", work->b50771);
            y += 16;
        }
    }
#endif
}

void IpuLoadMacroblock(int mb, int dx, int dy)
{
    int w = g_MovieStrWork->w50514;
    int mb_y = mb / w;
    int mb_x = mb % w;
    int ref_y = mb_y + dy / 16;
    int ref_x = mb_x + dx / 16;
    int px;
    int py;
    int ref_mb;

    if (dy % 16 < 0) {
        ref_y--;
    }
    if (dx % 16 < 0) {
        ref_x--;
    }
    px = mb_x * 16 + dx;
    py = mb_y * 16 + dy;
    ref_mb = ref_y * w + ref_x;
    GsSetFrameRegs(g_MovieDecodeWork->reference[0], g_MovieStrWork->w503C8 + ref_mb * 0x300, 0x600);
    while ((D8_CHCR >> 9) & 1) {
    }
    GsSetFrameRegs(g_MovieDecodeWork->reference[2], g_MovieStrWork->w503C8 + (ref_mb + g_MovieStrWork->w50514) * 0x300, 0x600);
    if (px < 0 || px > g_MovieStrWork->w5051C - 16 || py < 0 || py > g_MovieStrWork->w50520 - 16) {
        int mask[4];
        int i;

        while ((D8_CHCR >> 9) & 1) {
        }
        mask[0] = 0;
        mask[1] = 0;
        mask[2] = 0;
        mask[3] = 0;
        if (px < 0) {
            mask[0] = 1;
            mask[2] = 1;
        }
        if (py < 0) {
            mask[0] = 1;
            mask[1] = 1;
        }
        if (px < -15) {
            mask[1] = 1;
            mask[3] = 1;
        }
        if (py < -15) {
            mask[2] = 1;
            mask[3] = 1;
        }
        if (px > g_MovieStrWork->w5051C - 16) {
            mask[1] = 1;
            mask[3] = 1;
        }
        if (py > g_MovieStrWork->w50520 - 16) {
            mask[2] = 1;
            mask[3] = 1;
        }
        if (px >= g_MovieStrWork->w5051C) {
            mask[0] = 1;
            mask[2] = 1;
        }
        if (py >= g_MovieStrWork->w50520) {
            mask[0] = 1;
            mask[1] = 1;
        }
        for (i = 0; i < 4; i++) {
            if (mask[i] != 0) {
                SaMovFillBlackMacroblock(g_MovieDecodeWork->reference[i]);
            }
        }
    }
}

void SaMovPackDecodedToU8(void *p, int offset);
void SaMovClearMacroblock(void *p);
void SaMovAddMotionPrediction(void *p);

void MovieViewer_BlockStep(int a, int b, int c, int d)
{
    if (d == 2) {
        SaMovPackDecodedToU8(g_MovieDecodeWork, b);
    }
    if (d == 3) {
        SaMovClearMacroblock(g_MovieDecodeWork->decoded);
    }
    if (d & 1) {
        b %= 16;
        c %= 16;
        if (b < 0) {
            b += 16;
        }
        if (c < 0) {
            c += 16;
        }
        g_MovieDecodeWork->motionX = b;
        g_MovieDecodeWork->motionY = c;
        SaMovAddMotionPrediction(g_MovieDecodeWork);
    }
    TexAnim_LoadImageRegs(g_MovieStrWork->w503CC + a * 0x180, g_MovieDecodeWork->output, 0x180);
}

void MovReorderQuantMatrix(u8 *dst, u8 *src, int alt)
{
    u8 *order;
    int i;

    if (alt == 0) {
        order = g_MovZigzagScanTable;
    } else {
        order = g_MovAlternateScanTable;
    }
    for (i = 0; i < 64; i++) {
        dst[i] = src[order[i]];
    }
}

void TexAnim_LoadImage101(sptr addr, int size)
{
    if ((uptr)addr > 0x6FFFFFFFU) {
        addr -= (int)0x80000000;
    }
    D4_MADR = addr;
    D4_QWC = size / 16;
    D4_CHCR = 0x101;
}

void loadImage(void *dst, int size)
{
    sptr addr = (sptr)dst;
    if ((uptr)addr > 0x6FFFFFFFU) {
        addr -= (int)0x80000000;
    }
    D3_MADR = addr;
    D3_QWC = size / 16;
    D3_CHCR = 0x100;
}

void GsSetFrameRegs(void *dst, sptr src, int size)
{
    D_SQWC = 0xFF0000;
    D_CTRL &= 0x7CF;
    D9_MADR = src;
    D9_SADR = (u32)(uptr)dst;
    D9_QWC = size / 16;
    D9_CHCR = 0x101;
}

void TexAnim_LoadImageRegs(sptr dst, const void *src, int size)
{
    D_SQWC = 0xFF0000;
    D_CTRL &= 0x7CF;
    D8_MADR = dst;
    D8_SADR = (u32)(uptr)src;
    D8_QWC = size / 16;
    D8_CHCR = 0x100;
}

void IpuInitBlockPointers(void)
{
    MovWork *w = g_MovieDecodeWork;

    w->decodedPtr = w->decoded;
    w->outputPtr = w->output;
    w->referencePtr = w->reference[0];
    w->q40 = 0x8000800080008000;
    w->blk[0] = w->reference[0];
    w->blk[1] = w->reference[1];
    w->blk[2] = w->reference[2];
    w->blk[3] = w->reference[3];
    w->q48 = 0x8000800080008000;
    w->q50 = 0x7F007F007F007F00;
    w->q58 = 0x7F007F007F007F00;
}

extern u8 g_MovClutBufA[];
extern u8 g_MovClutBufB[];

void MovieViewer_ClutUpload(void)
{
    sceGsSyncPath(0, 0);
    sceIpuInit();
    movieHardWareInit();
    MovReorderQuantMatrix(g_MovieStrWork->quantMatrix[0], g_MovClutBufA, 0);
    MovReorderQuantMatrix(g_MovieStrWork->quantMatrix[1], g_MovClutBufB, 0);
    FlushCache(0);
    TexAnim_LoadImage101((sptr)g_MovieStrWork->quantMatrix[0], 0x40);
    IPU_CMD = 0x50000000;
    while (DMA_BUSY(D3_CHCR)) {
    }
    while (IPU_BUSY) {
    }
    TexAnim_LoadImage101((sptr)g_MovieStrWork->quantMatrix[1], 0x40);
    IPU_CMD = 0x58000000;
    while (DMA_BUSY(D3_CHCR)) {
    }
    while (IPU_BUSY) {
    }
}


extern char g_MovieAssertHddFdValid[];
int MovieCdRead(int a, int size, u8 *buf, MovieStrWork *s);
int func_206C550(char *a, u8 *b, MovieStrWork *s);
int movieOpenCd(MovieStrWork *s);
int func_206C610(char *a, MovieStrWork *s);

void MovieViewer_Start(char *a0, char *a1)
{
    int i;
    int v;

    if (g_MovieStrWork->b5075C != 0) {
        if (g_MovieStrWork->b5075D == 0) {
            MovieCdRead(g_MovieStrWork->w506EC, g_MovieStrWork->w506F0, g_MovieStrWork->quantFile[0], g_MovieStrWork);
        } else {
            g_MovieStrWork->w50544 = movie_hdd_file_open(g_MovieStrWork->b50764, g_MovieStrWork->w506EC);
            if (g_MovieStrWork->w50544 < 0) {
                movie_err(g_MovieAssertHddFdValid, g_MovieStrSrcFileName, 0x86D + MOVIE_VIEWER_LINE);
            }
            MovieCdRead(g_MovieStrWork->w506EC, g_MovieStrWork->w506F0, g_MovieStrWork->quantFile[0], g_MovieStrWork);
            sceClose(g_MovieStrWork->w50544);
            g_MovieStrWork->w50544 = -1;
        }
    } else {
        func_206C550(a1, g_MovieStrWork->quantFile[0], g_MovieStrWork);
    }
    FlushCache(0);
    for (i = 0; i < 0x40; i++) {
        g_MovClutBufA[i] = g_MovieStrWork->quantFile[0][i];
        g_MovClutBufB[i] = g_MovieStrWork->quantFile[1][i];
    }
    FlushCache(0);
    if (g_MovieStrWork->b5075C != 0) {
        g_MovieStrWork->w50544 = movieOpenCd(g_MovieStrWork);
    } else {
        g_MovieStrWork->w50544 = func_206C610(a0, g_MovieStrWork);
    }
    if (g_MovieStrWork->w50544 < 0) {
        while (1) {
            movie_wait();
        }
    }
    v = MovieTakeSizes(g_MovieStrWork->w5053C);
    MovieRead(g_MovieStrWork->w50544, v, g_MovieStrWork->p50560[g_MovieStrWork->w5053C], &g_MovieStrWork->w50574[g_MovieStrWork->w5053C], g_MovieStrWork);
    syncStrPcSelect(g_MovieStrWork->w50544, 0, g_MovieStrWork);
    g_MovieStrWork->w50588[g_MovieStrWork->w5053C] = 2;
    g_MovieStrWork->p5059C = g_MovieStrWork->p50560[g_MovieStrWork->w5053C];
    g_MovieStrWork->w5053C = (g_MovieStrWork->w5053C + 1) % g_MovieStrWork->w50754;
    g_MovieStrWork->w50588[g_MovieStrWork->w5053C] = 1;
    FlushCache(0);
    v = MovieTakeSizes(g_MovieStrWork->w5053C);
    if (g_MovieStrWork->w5054C[g_MovieStrWork->w5053C] != g_MovieStrWork->w50548) {
        MovieRead(g_MovieStrWork->w50544, v, g_MovieStrWork->p50560[g_MovieStrWork->w5053C], &g_MovieStrWork->w50574[g_MovieStrWork->w5053C], g_MovieStrWork);
    }
    g_MovieStrWork->w50540 = g_MovieStrWork->w5053C;
}



void MovieViewer_Init(MovieStrWork *buf, int w, int h, int flag)
{
    int i;

    g_MovieStrWork = buf;
    if (w != 0 || h != 0) {
        g_MovieStrWork->w50514 = w / 16;
        g_MovieStrWork->w50518 = h / 16;
        g_MovieStrWork->w5051C = w;
        g_MovieStrWork->w50520 = h;
    }
    g_MovieStrWork->w50708 = 0xFFFF;
    g_MovieStrWork->w506D8 = 0x7F;
    g_MovieStrWork->w50524 = 0;
    g_MovieStrWork->w50534 = 0;
    g_MovieStrWork->w50528 = 0;
    g_MovieStrWork->w5052C = 0;
    g_MovieStrWork->w50530 = 0;
    g_MovieStrWork->w50538 = 0;
    g_MovieStrWork->w5053C = 0;
    g_MovieStrWork->w50540 = 0;
    g_MovieStrWork->w506CC = 0;
    g_MovieStrWork->w506D0 = 0;
    g_MovieStrWork->w506D4 = -1;
    g_MovieStrWork->w505A0 = 0;
    g_MovieStrWork->b505A4 = 0;
    g_MovieStrWork->w505A8 = 0;
    g_MovieStrWork->b505AC = 0;
    g_MovieStrWork->w505C0 = 2;
    g_MovieStrWork->w506C4 = 0;
    g_MovieStrWork->w506C8 = 0;
    g_MovieStrWork->w506DC = 0;
    g_MovieStrWork->w50544 = -1;
    g_MovieStrWork->b5075F = 0;
    g_MovieStrWork->b50760 = -1;
    g_MovieStrWork->b50761 = 0;
    g_MovieStrWork->w506E0 = 0;
    g_MovieStrWork->b50762 = 0;
    g_MovieStrWork->b50763 = 0;
    g_MovieStrWork->b50765 = 0;
    g_MovieStrWork->w50714 = 0;
    g_MovieStrWork->b50767 = 0;
    g_MovieStrWork->w5071C = 0;
    g_MovieStrWork->w5070C = 0;
    g_MovieStrWork->w50710 = 0;
    g_MovieStrWork->b5076A[0] = 0;
    g_MovieStrWork->b5076A[1] = 0;
    g_MovieStrWork->b50768[0] = 0;
    g_MovieStrWork->b50768[1] = 0;
    g_MovieStrWork->b50766 = 0;
    g_MovieStrWork->w50720 = 0;
    g_MovieStrWork->w50724[0] = -1;
    g_MovieStrWork->w50724[1] = -1;
    g_MovieStrWork->b5076F = 0;
    g_MovieStrWork->w50750 = 1;
    g_MovieStrWork->b50770 = 0;
    g_MovieStrWork->b50771 = 0;
    g_MovieStrWork->b50772 = 0;
    g_MovieStrWork->b50773 = 0;
    g_MovieStrWork->w50548 = 0;
    g_MovieStrWork->b5076D = 0;
    g_MovieStrWork->b5076E = 0;
    g_MovieStrWork->w50754 = 3;
    for (i = 0; i < 5; i++) {
        g_MovieStrWork->w50588[i] = 0;
        g_MovieStrWork->w50574[i] = 0;
        g_MovieStrWork->w5054C[i] = 0;
    }
    if (flag == 0) {
        g_MovieStrWork->w506F8 = 0xE3000;
        g_MovieStrWork->w506FC = 0xE4000;
    } else {
        g_MovieStrWork->w506F8 = 0xFF000;
        g_MovieStrWork->w506FC = 0x100000;
    }
    g_MovieStrWork->p50560[0] = g_MovieStrWork->buf50780;
    g_MovieStrWork->p50560[1] = g_MovieStrWork->p50560[0] + g_MovieStrWork->w506FC;
    g_MovieStrWork->p50560[2] = g_MovieStrWork->p50560[1] + g_MovieStrWork->w506FC;
    g_MovieStrWork->p506F4 = g_MovieStrWork->p50560[2] + g_MovieStrWork->w506FC;
    g_MovieStrWork->p50560[3] = (u8 *)0x800000;
    g_MovieStrWork->p50560[4] = (u8 *)0x800000 + g_MovieStrWork->w506FC;
    for (i = 7; i >= 0; i--) {
        g_MovieStrWork->stream.words[i] = 0;
    }
#ifndef FFX_TARGET_JP
    if (FFXGetVideoMode() == 0) {
        g_MovieStrWork->w50758 = 0x6400;
    } else {
        g_MovieStrWork->w50758 = 0x7800;
    }
#endif
}

void movieHardWareInit(void)
{
    D_ENABLEW = 0x10000;
    D3_CHCR &= 0xFFFFFEFF;
    D_ENABLEW = 0;
    IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
    IPU_CMD = 0;
    sceIpuSync(0, 0);
}

int MovieTakeSizes(int a)
{
    MovieStrWork *s = g_MovieStrWork;
    int sum = 0;
    int v;
    int next;

    s->w5054C[a] = s->w50548;
    while (1) {
        v = s->frameBytes[s->w50548];
        if (v == 0) {
            return sum;
        }
        next = sum + v;
        if (next >= s->w506F8) {
            break;
        }
        sum = next;
        s->w50548++;
    }
    return sum;
}

void MovieMemReadAndDecodeTask(MovieWork *work)
{
    g_CdSys.f10(work->group);
    g_CdSys.readFile(work->source, work->buffer, 0, 0);
    g_CdSys.f8(0);
    FlushCache(0);
    MovieMemDecodeLoop(work, work->buffer);
}

void MovieMemDecodeTask(MovieWork *work) {
    MovieMemDecodeLoop(work, work->buffer);
}

void IpuToDmaStartChain(sptr a)
{
    D4_TADR = a;
    D4_QWC = 0;
    D4_CHCR = 0x105;
}

extern u8 g_MovIntraQuantMatrix[];
extern u8 g_MovNonIntraQuantMatrix[];
void MovieViewer_TiledUpload(uptr tag, uptr data, int stride, int w, int h, int tbp, int psm, int flag);
void GsRefTags(uptr tag_addr, uptr data_addr, int size);
void task_wait(int a);

void MovieMemDecodeLoop(MovieWork *arg, MovieHeader *hdr)
{
    s32 buf_idx;
    MovieChunk *p = (MovieChunk *)(hdr + 1);
    int w = hdr->width;
    int h = hdr->height;
    int size = ((w / 16) * (h / 16)) << 10;
    u32 ipu_ctrl = hdr->ipuControl;
    int dither;
    int psm;
    int fmt;
    u32 frame;

    buf_idx = 0;
    if (arg->output16 == 0) {
        fmt = SCE_GS_PSMCT32;
        psm = 0x400;
        dither = 0;
    } else {
        dither = arg->dither;
        fmt = SCE_GS_PSMCT16;
        psm = 0x200;
    }
    arg->width = w;
    arg->height = h;
    arg->wF714C = 0;
    arg->wF7150 = 0;
    arg->wF7148 = 0;
    sceIpuInit();
    movieHardWareInit();
    MovieViewer_TiledUpload((uptr)arg->displayTags[0], (uptr)arg, psm, w, h, arg->tbp0, fmt, 0);
    MovieViewer_TiledUpload((uptr)arg->displayTags[1], (uptr)arg, psm, w, h, arg->tbp1, fmt, 0);
    MovReorderQuantMatrix(g_MovClutBufA, g_MovIntraQuantMatrix, 0);
    MovReorderQuantMatrix(g_MovClutBufB, g_MovNonIntraQuantMatrix, 0);
    FlushCache(0);
    arg->frame = 0;
    while (1) {
        u8 *data;

        if (p->frames == 0xFFFFFFFFU) {
            p = (MovieChunk *)(hdr + 1);
            arg->frame = 0;
            arg->flags |= 0x2000;
        }
        FlushCache(0);
        data = (u8 *)(p + 1);
        GsRefTags((uptr)arg->inputTags, (uptr)data, p->bytes);
        *(u32 *)&IPU_CTRL = 0x40000000;
        sceIpuSync(0, 0);
        IPU_CMD = 0;
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)arg->inputTags);
        IPU_CTRL = ipu_ctrl | 0x1200000;
        for (frame = 0; frame < p->frames;) {
            IPU_CMD = (arg->output16 << 27) | 0x10000000 | (dither << 26) | 0x10000;
            frame++;
            loadImage(arg, size);
            if (arg->flags & 0x400) {
                task_wait(1);
            } else {
                task_wait(hdr->delay);
            }
            if (frame < p->frames) {
                IPU_CMD = 0x40000020;
            }
            sceGsSyncPath(0, 0);
            if (arg->flags & 0x400) {
                EE_PROTO(void (*)(s32 *), Sg_GetDBuffDC)(&buf_idx); /* no result is reserved here, other callers use it */
                buf_idx = (buf_idx + 1) & 1;
            }
            GsGifDmaStartChain((sptr)arg->displayTags[buf_idx]);
            if (arg->flags & 0x400) {
                Sg_DrawSetClearIgnore(1);
                Sg_DrawSetClearIgnoreZ(1);
            }
            if (arg->stop != 0) {
                goto exit; /* DEBT(GOTO): the exit is aligned like the start of a loop */
            }
            arg->frameReady = 1;
            arg->frame++;
            buf_idx ^= 1;
        }
        p = (MovieChunk *)(data + p->bytes);
    }
    while (1) {
    exit:
        sceGsSyncPath(0, 0);
        arg->stop = 0;
        return;
    }
}

void MovieInitIpuAndHardware(void) {
    sceGsSyncPath(0, 0);
    sceIpuInit();
    movieHardWareInit();
}

void chr_movie_decode_loop(ChrMovieBuf *arg)
{
    TexAnimHeader *file = arg->state.file;
    MovieHeader *hdr;
    u32 ipu_ctrl;
    u32 frame;
    MovieChunk *p;
    int w;
    int h;
    int size;

    hdr = (MovieHeader *)((u8 *)file + file->dataOffset);
    p = (MovieChunk *)(hdr + 1);
    w = hdr->width;
    h = hdr->height;
    size = ((w / 16) * (h / 16)) << 10;
    ipu_ctrl = hdr->ipuControl;
    sceIpuInit();
    movieHardWareInit();
    MovieViewer_TiledUpload((uptr)arg->state.displayTags, (uptr)arg, 0x400, w, h, 0x3400, SCE_GS_PSMCT32, 0);
    MovReorderQuantMatrix(g_MovClutBufA, g_MovIntraQuantMatrix, 0);
    MovReorderQuantMatrix(g_MovClutBufB, g_MovNonIntraQuantMatrix, 0);
    FlushCache(0);
    arg->state.frame = 0;
    arg->state.flags = 0;
    while (1) {
        u8 *data;

        if (p->frames == 0xFFFFFFFFU) {
            p = (MovieChunk *)(hdr + 1);
            arg->state.frame = 0;
            arg->state.flags |= 0x2000;
        }
        FlushCache(0);
        data = (u8 *)(p + 1);
        GsRefTags((uptr)arg->state.inputTags, (uptr)data, p->bytes);
        *(u32 *)&IPU_CTRL = 0x40000000;
        sceIpuSync(0, 0);
        IPU_CMD = 0;
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)arg->state.inputTags);
        IPU_CTRL = ipu_ctrl | 0x1200000;
        frame = 0;
        if (p->frames != 0) {
            do {
                IPU_CMD = 0x10010000;
                frame++;
                loadImage(arg, size);
                task_wait(1);
                if (frame < p->frames) {
                    IPU_CMD = 0x40000020;
                }
                sceGsSyncPath(0, 0);
                GsGifDmaStartChain((sptr)arg->state.displayTags);
                sceGsSyncPath(0, 0);
                if (arg->state.stop != 0) {
                    sceGsSyncPath(0, 0);
                    arg->state.stop = 0;
                    return;
                }
                arg->state.frameReady = 1;
                arg->state.frame++;
            } while (frame < p->frames);
        }
        p = (MovieChunk *)(data + p->bytes);
    }
}

void *texanim_malloc_memory_get(int i) {
    return g_TexAnimSlots[i].work;
}

void texanim_malloc_memory_set(int i, int v) {
    g_TexAnimSlots[i].work = (u8 *)g_TexAnimSlots[i].work + v;
}

void chr_texanim_memory_move(ChrParamSub *a, int b) {
    switch (g_TexAnimSlots[b].version) {
    case 0:
        chr_texanim_memory_move_old(a, b);
        break;
    case 1:
        chr_texanim_memory_move_new(a, b);
        break;
    }
}

extern char g_TexAnimAssertSlotAvail[];
extern char g_TexAnimAssertIdNonNegative[];
extern char g_TexAnimAssertIdBelowMax[];
void chr_texanim_set_old(int i, Chr *b, ChrParamSub *a);
void chr_texanim_set_new(int i, Chr *b, ChrParamSub *a);

int chr_texanim_set(ChrParamSub *sub, Chr *owner)
{
    int i;
    TexAnimSlot *p = g_TexAnimSlots;

    for (i = 0; i < 0x40; i++, p++) {
        if (p->header == 0) {
            TexAnimHeader *hdr;

            p->header = DISC_GET(TexAnimHeader, sub->animation);
            hdr = DISC_GET(TexAnimHeader, sub->animation);
            p->version = hdr->version;
            p->kind = hdr->kind;
            switch (hdr->kind) {
            case 1:
                g_ChrMovieActive = 1;
                g_ChrMovieIndex = i;
                break;
            case 2:
                switch (p->version) {
                case 0:
                    chr_texanim_set_old(i, owner, sub);
                    break;
                case 1:
                    chr_texanim_set_new(i, owner, sub);
                    break;
                }
                break;
            }
            return i;
        }
    }
    if (i == 0x40) {
        movie_err(g_TexAnimAssertSlotAvail, g_MovieStrSrcFileName, 0xAFE + MOVIE_TEXTURE_LINE);
        return -1;
    }
    return -1;
}

void chr_texanim_count(s32 *used, s32 *capacity)
{
    int count = 0;
    TexAnimSlot *slot = g_TexAnimSlots;
    TexAnimSlot *end = slot + 64;

    do {
        if (slot->header != 0) {
            count++;
        }
        slot++;
    } while ((sptr)slot < (sptr)end);
    *used = count;
    *capacity = 64;
}

void chr_texanim_del(int i)
{
    ChrMovieBuf *p;

    if (i < 0) {
        movie_err(g_TexAnimAssertIdNonNegative, g_MovieStrSrcFileName, 0xB0F + MOVIE_TEXTURE_LINE);
    }
    if (i >= 0x40) {
        movie_err(g_TexAnimAssertIdBelowMax, g_MovieStrSrcFileName, 0xB10 + MOVIE_TEXTURE_LINE);
    }
    switch (g_TexAnimSlots[i].kind) {
    case 1:
        p = g_TexAnimSlots[i].work;
        if (p != 0) {
            p->state.task->leave.fn();
            user_free(g_TexAnimSlots[i].work, MEM_OWNER_SASA);
            g_TexAnimSlots[i].work = 0;
            g_ChrMovieActive = 0;
            g_ChrMovieIndex = -1;
        }
        break;
    case 2:
        if (g_TexAnimSlots[i].work != 0) {
            user_free(g_TexAnimSlots[i].work, MEM_OWNER_SASA);
            g_TexAnimSlots[i].work = 0;
        }
        break;
    }
    g_TexAnimSlots[i].animation = 0;
    g_TexAnimSlots[i].header = 0;
}

void chr_movie_main(int i)
{
    ChrMovieBuf *p = g_TexAnimSlots[i].work;
    SaTaskGroup *t;
    SaTask *r;

    if (p == 0) {
        Sg_MemSetAlign(0x40);
        p = (ChrMovieBuf *)user_malloc(sizeof(ChrMovieBuf), MEM_OWNER_SASA, g_MovieStrSrcFileName, 0xB2E + MOVIE_TEXTURE_LINE);
        t = sa_task_init(1);
        p->state.task = t;
        p->state.file = g_TexAnimSlots[i].header;
        r = t->call.characterMovie(chr_movie_decode_loop, 1, 0);
        g_TexAnimSlots[i].work = p;
        r->args.characterMovie = p;
        p->state.stop = 0;
    }
    p->state.task->enter.fn();
}

#ifndef FFX_PARTIAL_EE
/* 8x8 coefficient weights in row order. MovReorderQuantMatrix applies
 * the selected scan order before the matrices are sent to the IPU. */
u8 g_MovIntraQuantMatrix[64] PAL_DATA("movie_quant_intra") = {
     8, 16, 19, 22, 26, 27, 29, 34,
    16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38,
    22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48,
    26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83
};
u8 g_MovNonIntraQuantMatrix[64] PAL_DATA("movie_quant_non_intra") = {
    16, 17, 18, 19, 20, 21, 22, 23,
    17, 18, 19, 20, 21, 22, 23, 24,
    18, 19, 20, 21, 22, 23, 24, 25,
    19, 20, 21, 22, 23, 24, 26, 27,
    20, 21, 22, 23, 25, 26, 27, 28,
    21, 22, 23, 24, 26, 27, 28, 30,
    22, 23, 24, 26, 27, 28, 30, 31,
    23, 24, 25, 27, 28, 30, 31, 33
};
u8 g_MovZigzagScanTable[64] PAL_DATA("movie_zigzag") = {
     0,  1,  8, 16,  9,  2,  3, 10,
    17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63
};
u8 g_MovAlternateScanTable[64] PAL_DATA("movie_alternate_scan") = {
     0,  8, 16, 24,  1,  9,  2, 10,
    17, 25, 32, 40, 48, 56, 57, 49,
    41, 33, 26, 18,  3, 11,  4, 12,
    19, 27, 34, 42, 50, 58, 35, 43,
    51, 59, 20, 28,  5, 13,  6, 14,
    21, 29, 36, 44, 52, 60, 37, 45,
    53, 61, 22, 30,  7, 15, 23, 31,
    38, 46, 54, 62, 39, 47, 55, 63
};
#endif
