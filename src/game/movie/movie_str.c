/* tu_105 0x15c5a8-0x160780: low; movie_str (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"

void MovieStr_SetWork(MovWork *v) {
    g_MovieDecodeWork = v;
}

struct S58FE54;
void MovieViewer_Init(struct S58FE54 *work, int w, int h, int flag);
void audioInit(struct S58FE54 *s);

typedef struct {
    u8 pad0[0x503C0];
    sptr w503C0;
    sptr w503C4;
    sptr w503C8;
    sptr w503CC;
    sptr w503D0;
    sptr w503D4;
    u8 pad503D8[0x50514 - 0x503D8];
    s32 w50514;
    s32 w50518;
    u8 pad5051C[0x505C4 - 0x5051C];
    char b505C4[0x80];
    char b50644[0xA0];
    s32 w506E4;
    s32 w506E8;
    s32 w506EC;
    s32 w506F0;
    sptr w506F4;
    u8 pad506F8[0x5075C - 0x506F8];
    s8 b5075C;
    u8 pad5075D[2];
    s8 b5075F;
} MovieStrWork;

extern MovieStrWork *_mov_D_0030DDF0 __asm__("D_0030DDF0");

int MovieStr_InitFileSource(char *a, char *b, S58FE54 *e, int f)
{
    int i;

    if (f == 0) {
        MovieViewer_Init(e, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(e, 0x280, 0x1C0, f);
    }
    audioInit(e);
    _mov_D_0030DDF0->b5075C = 0;
    for (i = 0; ; i++) {
        _mov_D_0030DDF0->b505C4[i] = a[i];
        if (a[i] == 0) {
            break;
        }
    }
    for (i = 0; ; i++) {
        _mov_D_0030DDF0->b50644[i] = b[i];
        if (b[i] == 0) {
            break;
        }
    }
    _mov_D_0030DDF0->w506E4 = 0;
    _mov_D_0030DDF0->w506E8 = 0;
    _mov_D_0030DDF0->w506EC = 0;
    _mov_D_0030DDF0->w506F0 = 0;
    _mov_D_0030DDF0->w503C0 = 0;
    _mov_D_0030DDF0->w503C4 = 0;
    _mov_D_0030DDF0->w503C8 = 0;
    _mov_D_0030DDF0->w503CC = 0;
    _mov_D_0030DDF0->w503D0 = 0;
    return 0;
}

int MovieStr_InitCdSource(int a, int b, int c, int d, S58FE54 *e, int f)
{
    if (f == 0) {
        MovieViewer_Init(e, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(e, 0x280, 0x1C0, f);
    }
    audioInit(e);
    _mov_D_0030DDF0->b5075C = 1;
    _mov_D_0030DDF0->b505C4[0] = 0;
    _mov_D_0030DDF0->b50644[0] = 0;
    _mov_D_0030DDF0->w506E4 = a;
    _mov_D_0030DDF0->w506E8 = b;
    _mov_D_0030DDF0->w506EC = c;
    _mov_D_0030DDF0->w506F0 = d;
    _mov_D_0030DDF0->w503C0 = 0;
    _mov_D_0030DDF0->w503C4 = 0;
    _mov_D_0030DDF0->w503C8 = 0;
    _mov_D_0030DDF0->w503CC = 0;
    _mov_D_0030DDF0->w503D0 = 0;
    return 0;
}

void movie_wait(void) {
    task_wait(1);
}

void MovieViewer_CameraSetup(void)
{
    S58FE54 *s = (S58FE54 *)D_0030DDF0;
    u8 *p = s->p5059C;
    int sz = *(int *)p;
    float *data = (float *)(p + 0x10);
    int n = sz + 0x10;

    s->p5059C = p + n;
    if (n != 0x10) {
        set_movie_camera_data(data, s->w5051C, 0x1C0, s);
        ((S58FE54 *)D_0030DDF0)->b5076D = 1;
    }
}

int MovieRead(int fd, int n, u8 *buf, int *out, S58FE54 *s)
{
    FlushCache(0);
    if (s->b5075C != 0) {
        return hdd_StreamRead(n, buf, out, s);
    }
    sceRead(fd, buf, n);
    *out = 0;
    return 1;
}

int syncStrPcSelect(int unused, int a, S58FE54 *s)
{
    if (s->b5075C != 0) {
        return hdd_MovieDiscWait(a, s);
    }
    return func_206C650(a, s);
}

int syncStrCheckPC_HDD(S58FE54 *s)
{
    int busy = -1;

    if (s->w50544 < 0) {
        return 0;
    }
    sceIoctl(s->w50544, 1, &busy);
    return busy != 0;
}

int syncStrCheck(S58FE54 *s)
{
    if (s->b5075C != 0) {
        return hdd_DiskChangedCached(s);
    }
    return syncStrCheckPC_HDD(s);
}

extern char g_MovieAssertEndBelowWorkStart[];
extern char g_MovieStrSrcFileName[];
extern char g_MovieAssertEndBelowWorkLimit[];

void MovieViewer_AllocBuffers(void)
{
    int a = _mov_D_0030DDF0->w50514;
    int b = _mov_D_0030DDF0->w50518;
    sptr base = _mov_D_0030DDF0->w506F4;
    int step = a << 10;
    int prod = a * b;
    sptr p1;
    sptr p2;
    sptr p3;
    sptr p4;
    sptr p5;
    uptr end;

    _mov_D_0030DDF0->w503C0 = base;
    p1 = base + step;
    _mov_D_0030DDF0->w503C4 = p1;
    p2 = p1 + step;
    _mov_D_0030DDF0->w503C8 = p2;
    p3 = (prod * 0x300) + p2;
    _mov_D_0030DDF0->w503CC = p3;
    p4 = (prod * 0x180) + p3;
    _mov_D_0030DDF0->w503D0 = p4;
    p5 = p4 + (((a * 6) + 5) << 4);
    _mov_D_0030DDF0->w503D4 = p5;
    *(s32 *)p5 = 0x12345678;
    end = _mov_D_0030DDF0->w503D4 + 4;
    if (_mov_D_0030DDF0->b5075F == 0) {
        if (end > 0x1EFFFFFU) {
            movie_err(g_MovieAssertEndBelowWorkStart, g_MovieStrSrcFileName, 0x172);
        }
    } else {
        if (end > 0x1FA003FU) {
            movie_err(g_MovieAssertEndBelowWorkLimit, g_MovieStrSrcFileName, 0x17A);
        }
    }
}

void MovieViewer_PlayLoopTask(void) {
    func_00171530(D_0030DDF0 + 0x80, 0x10000, MovieViewer_PlayLoop, 0);
}

typedef struct MovieMainWork {
    u8 pad0[0x10100];
    s32 a10100[0x100];
    u8 pad10500[0x503D4 - 0x10500];
    s32 *p503D4;
    u8 pad503D8[0x50514 - 0x503D8];
    s32 w50514;
    s32 w50518;
    s32 w5051C;
    s32 w50520;
    s32 w50524;
    s32 w50528;
    u8 pad5052C[0x50534 - 0x5052C];
    s32 w50534;
    u8 pad50538[0x5053C - 0x50538];
    s32 w5053C;
    s32 w50540;
    s32 w50544;
    s32 w50548;
    s32 w5054C[5];
    u8 *p50560[5];
    s32 w50574[5];
    s32 w50588[5];
    u8 *p5059C;
    u8 pad505A0[0x505C0 - 0x505A0];
    u32 w505C0;
    char b505C4[0x80];
    char b50644[0x88];
    s32 w506CC;
    s32 w506D0;
    s32 w506D4;
    u8 pad506D8[4];
    s32 w506DC;
    u8 pad506E0[0x50708 - 0x506E0];
    s32 w50708;
    u8 pad5070C[0x50714 - 0x5070C];
    s32 w50714;
    u8 pad50718[0x50754 - 0x50718];
    s32 w50754;
    u8 pad50758[0x5075D - 0x50758];
    s8 b5075D;
    u8 pad5075E[1];
    s8 b5075F;
    s8 b50760;
    u8 pad50761[3];
    s8 b50764;
} MovieMainWork;

extern MovieMainWork *_movm_D_0030DDF0 __asm__("D_0030DDF0");
extern char g_MovieAssertEndAdrsMagic[];
extern char _movm_g_MovieAssertEndAdrsMagic[] __asm__("g_MovieAssertEndAdrsMagic");
void MovieSetDolbyFromSaveOption(void);
void MovieSetDispMode(int);
void MovieViewer_Start(char *, char *);
void SndSetStraightStreamDigitalMode(int);
int SndReportStandbyStatus(int);
void null_ac3_data_ten(int frames, S58FE54 *s0);
void MovieViewer_ClutUpload(void);
void rcuiSceneInit(void);
int MovieTakeSizes(int);
void MovieViewer_PictureSetup(void);
void MovieDecoder_runCommand(void);
void MovieViewer_FrameOutWithMessage(void);
void AudioStartOnce(S58FE54 *s);
void MovieResetCameraMatrix(void);
void MovieEndMessageAndCamera(void);
void mpegstrendsub(S58FE54 *s, int a);

void MovieViewer_PlayLoop(void)
{
    int n;
    int prev;

    {
        register u32 off5 __asm__("$16") = 0x50000;
        hdd_rmode_get(*(s8 *)((u8 *)D_0030DDF0 + off5 + 0x764));
        *(s8 *)((u8 *)D_0030DDF0 + off5 + 0x75D) = 0;
        if (*(s8 *)&D_005661F4 != 0) {
            int rm = hdd_rmode_get(*(s8 *)((u8 *)D_0030DDF0 + off5 + 0x764));
            __asm__("" : : : "$17", "$18");
            if (rm != 0) {
                *(s8 *)((u8 *)D_0030DDF0 + off5 + 0x75D) = 1;
            }
        }
    }
    {
        typedef struct { u8 pad[0x84]; void (*f84)(int); } Vt84;
        int dead_a, dead_b;
        Vt84 *vt = (Vt84 *)&D_0078E498;
        __asm__("" : "=r"(dead_a), "=r"(dead_b) : "r"(_movm_D_0030DDF0), "r"(dead_a));
        vt->f84((s8)TkGetFFXCofingAdrs()[0xF]);
    }
    MovieSetDolbyFromSaveOption();

    for (;;) {
        ((int (*)(int))SndDataSendSync)(1);
        MovieViewer_Start(_movm_D_0030DDF0->b505C4, _movm_D_0030DDF0->b50644);
        _movm_D_0030DDF0->w50708 = 0;
        while (_movm_D_0030DDF0->a10100[_movm_D_0030DDF0->w50708] != 0) {
            _movm_D_0030DDF0->w50708++;
        }
        SndSetStraightStreamDigitalMode(_movm_D_0030DDF0->w50714 == 0);
        while (SndReportStandbyStatus(0) != 0) {
            movie_wait();
        }
        if (({ s32 _x = _movm_D_0030DDF0->w50714;  _x; }) != 0) {
            null_ac3_data_ten(0x5A, (S58FE54 *)_movm_D_0030DDF0);
        }
        _movm_D_0030DDF0->w505C0 |= 0x200;
        while ((_movm_D_0030DDF0->w505C0 & 0x100) != 0 || ({  _movm_D_0030DDF0->w50534 != 0; })) {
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
        ((void (*)(int, int))Sg_SetDispMode)(_movm_D_0030DDF0->b5075F, 0);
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
            MovieDecoder_runCommand();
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
            MovieViewer_CameraSetup();
            {
                int st = -1;
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 1) {
                    st = syncStrCheck((S58FE54 *)_movm_D_0030DDF0);
                    if (st == 0) {
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] = 2;
                        _movm_D_0030DDF0->w50540 = (_movm_D_0030DDF0->w50540 + 1) % _movm_D_0030DDF0->w50754;
                    }
                }
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 0) {
                    if (st == -1) {
                        st = syncStrCheck((S58FE54 *)_movm_D_0030DDF0);
                    }
                    if (st == 0) {
                        n = MovieTakeSizes(_movm_D_0030DDF0->w50540);
                        if (n != 0) {
                            MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w50540], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w50540], (S58FE54 *)_movm_D_0030DDF0);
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
                        audioStop((S58FE54 *)_movm_D_0030DDF0);
                        movie_wait();
                        while ((_movm_D_0030DDF0->w505C0 & 8) == 0) {
                            MovieViewer_FrameOutWithMessage();
                            movie_wait();
                        }
                    }
                    break;
                }
                switch (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C]) {
                case 0:
                    n = MovieTakeSizes(_movm_D_0030DDF0->w5053C);
                    if (n != 0) {
                        if (syncStrCheck((S58FE54 *)_movm_D_0030DDF0) != 0) {
                            syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, (S58FE54 *)_movm_D_0030DDF0);
                        }
                        MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w5053C], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w5053C], (S58FE54 *)_movm_D_0030DDF0);
                        syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, (S58FE54 *)_movm_D_0030DDF0);
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                    }
                    break;
                case 1:
                    syncStrPcSelect(_movm_D_0030DDF0->w50544, 1, (S58FE54 *)_movm_D_0030DDF0);
                    _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w5053C] = 2;
                    break;
                case 2:
                    break;
                }
                if (_movm_D_0030DDF0->w50540 == _movm_D_0030DDF0->w5053C) {
                    _movm_D_0030DDF0->w50540 = (_movm_D_0030DDF0->w50540 + 1) % _movm_D_0030DDF0->w50754;
                }
                FlushCache(0);
                _movm_D_0030DDF0->p5059C = _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w5053C] + _movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w5053C];
                prev = _movm_D_0030DDF0->w5053C - 1;
                if (prev < 0) {
                    prev = _movm_D_0030DDF0->w50754 - 1;
                }
                _movm_D_0030DDF0->w50588[prev] = 0;
                _movm_D_0030DDF0->w5053C = (_movm_D_0030DDF0->w5053C + 1) % _movm_D_0030DDF0->w50754;
                if (_movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] == 0 && syncStrCheck((S58FE54 *)_movm_D_0030DDF0) == 0) {
                    n = MovieTakeSizes(_movm_D_0030DDF0->w50540);
                    if (n != 0) {
                        MovieRead(_movm_D_0030DDF0->w50544, n, _movm_D_0030DDF0->p50560[_movm_D_0030DDF0->w50540], &_movm_D_0030DDF0->w50574[_movm_D_0030DDF0->w50540], (S58FE54 *)_movm_D_0030DDF0);
                        _movm_D_0030DDF0->w50588[_movm_D_0030DDF0->w50540] = 1;
                    }
                }
            }
            prev = _movm_D_0030DDF0->w5053C - 1;
            if (prev < 0) {
                prev = _movm_D_0030DDF0->w50754 - 1;
            }
            if (_movm_D_0030DDF0->w50588[prev] != 2) {
                BREAK();
            }
            _movm_D_0030DDF0->w505C0 |= 4;
            if ((_movm_D_0030DDF0->w505C0 & 0x4040) != 0) {
                _movm_D_0030DDF0->w505C0 = (_movm_D_0030DDF0->w505C0 | 0x40) & ~0x4000;
                audioStop((S58FE54 *)_movm_D_0030DDF0);
                movie_wait();
                while ((_movm_D_0030DDF0->w505C0 & 0x40) != 0) {
                    if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
                        break;
                    }
                    MovieViewer_FrameOutWithMessage();
                    movie_wait();
                }
            } else {
                AudioStartOnce((S58FE54 *)_movm_D_0030DDF0);
                movie_wait();
            }
            if (*_movm_D_0030DDF0->p503D4 != 0x12345678) {
                movie_err(g_MovieAssertEndAdrsMagic, (char *)g_MovieStrSrcFileName, 0x2C5);
            }
            if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
                break;
            }
        }
    end_outer:
        mpegstrendsub((S58FE54 *)_movm_D_0030DDF0, 1);
        if ((_movm_D_0030DDF0->w505C0 & 8) != 0) {
            break;
        }
        if ((_movm_D_0030DDF0->w505C0 & 0x80) == 0) {
            break;
        }
        MovieViewer_Init((S58FE54 *)_movm_D_0030DDF0, 0, 0, _movm_D_0030DDF0->b5075F);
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
    if (*_movm_D_0030DDF0->p503D4 != 0x12345678) {
        movie_err(_movm_g_MovieAssertEndAdrsMagic, (char *)g_MovieStrSrcFileName, 0x2DF);
    }
    ((void (*)(int, int))Sg_SetDispMode)(0, 0);
    MovieSetDispMode(0);
    MovieEndMessageAndCamera();
    __asm__("" : : : "$17", "$18");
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

void mpegstrendsub(S58FE54 *s, int a)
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
        } else if (((S58FE54 *)D_0030DDF0)->b5075C != 0) {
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

typedef struct MovieStrView { /* DEBT(NAME): overlay of D_0030DDF0 for MovieViewer_PictureSetup */
    u8 pad0[0x50514];
    s32 w50514;
    s32 w50518;
    s32 w5051C;
    s32 w50520;
    u8 pad50524[0x5059C - 0x50524];
    u8 *p5059C;
    u8 pad505A0[0x505C0 - 0x505A0];
    s32 w505C0;
    u8 pad505C4[0x506DC - 0x505C4];
    s32 w506DC;
    u8 pad506E0[0x5075F - 0x506E0];
    s8 b5075F;
    s8 b50760;
} MovieStrView;

extern MovieStrView *_mov2_D_0030DDF0 __asm__("D_0030DDF0"); /* DEBT(TYPE): local view of D_0030DDF0 */
/* The stack trampoline leaves the decoder result in v0. */
extern int runMovieDecoder(void *stack, int size, int (*decode)(void *), void *arg)
    __asm__("func_00171530");
int MovieViewer_IntraDecode(void *arg);
int MovieViewer_PredictedDecode(void *arg);

void MovieViewer_PictureSetup(void)
{
    MovieStrView *m = _mov2_D_0030DDF0;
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
    if (_mov2_D_0030DDF0->w5051C == 0x140) {
        _mov2_D_0030DDF0->b5075F = 2;
        if (_mov2_D_0030DDF0->w50520 == 0x1A0) {
            _mov2_D_0030DDF0->b5075F = 5;
        }
    }
    if (_mov2_D_0030DDF0->w5051C == 0x280) {
        _mov2_D_0030DDF0->b5075F = 1;
        if (_mov2_D_0030DDF0->w50520 == 0x1A0) {
            _mov2_D_0030DDF0->b5075F = 4;
        }
    }
    if (_mov2_D_0030DDF0->b5075F != _mov2_D_0030DDF0->b50760) {
        _mov2_D_0030DDF0->b50760 = _mov2_D_0030DDF0->b5075F;
        ((void (*)(int, int))Sg_SetDispMode)(_mov2_D_0030DDF0->b5075F, 0); /* DEBT(TYPE): movie calls clear a1 */
        MovieSetDispMode(_mov2_D_0030DDF0->b5075F);
        TOMovieMessageEnd();
        TOInitMovieMessage(_mov2_D_0030DDF0->w5051C, _mov2_D_0030DDF0->w50520);
        MovieViewer_AllocBuffers();
    }
    IpuInitBlockPointers();
    *(volatile u32 *)0x10002010 = 0x40000000; /* volatile: IPU_CTRL (HW MMIO) */
    if (_mov2_D_0030DDF0->p5059C[8] == 0) {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_IntraDecode, 0);
    } else {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_PredictedDecode, 0);
    }
    _mov2_D_0030DDF0->w506DC = 1;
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
    u8 *base = D_0030DDF0 + 0x50000;
    int mb_w = *(s32 *)(base + 0x514);
    int mb_h = *(s32 *)(base + 0x518);
    int total = mb_w * mb_h * 0x180;
    int flg61 = *(s8 *)(base + 0x761);
    int flg6E = *(s8 *)(base + 0x76E);
    register int flg62 __asm__("$20") = (flg61 != 0) ? *(s8 *)(base + 0x762) : 0; /* DEBT(REG): keeps flg62 in $s4 instead of $s3 */
    int y_off;
    int row;

    {
        u8 *b = D_0030DDF0 + 0x50000;
        y_off = *(s32 *)(b + 0x6E0);
        if (*(s8 *)(b + 0x75F) == 0) {
            y_off += 0 / *(s32 *)(b + 0x51C);
        }
        if (*(s8 *)(b + 0x763) == 0 && *(s32 *)(b + 0x534) == 0) {
            y_off += *(s32 *)(b + 0x520);
        }
    }

    func_002DA610(0, 0);
    TexAnim_LoadImage101(*(sptr *)(D_0030DDF0 + 0x503CC), total);

    row = 0;
    while (row < *(s32 *)(D_0030DDF0 + 0x50518)) {
        u8 *b = D_0030DDF0 + 0x50000;
        u32 cmd;
        loadImage(*(void **)((b + (buf_idx << 2)) + 0x3C0), *(s32 *)(b + 0x514) << 10);
        cmd = (flg62 << 26) | 0x70000000U;
        *(volatile u32 *)0x10002000 = ((flg61 << 27) | *(s32 *)(D_0030DDF0 + 0x50514)) | cmd; /* volatile: IPU_CMD (HW MMIO) */
        if (started != 0) {
            u8 *b2 = D_0030DDF0 + 0x50000;
            if (*(s32 *)(b2 + 0x524) == 0) {
                IpuBuildUploadChain(
                    *(uptr *)(b2 + 0x3D0),
                    *(uptr *)((b2 + (prev_idx << 2)) + 0x3C0),
                    0,
                    ((row - 1) << 4) + y_off,
                    *(s32 *)(b2 + 0x514) << 4,
                    0x10,
                    *(s32 *)(b2 + 0x51C),
                    0,
                    0,
                    flg61,
                    flg6E
                );
            }
            func_002DA610(0, 0);
            GsGifDmaStartChain((sptr)(*(void **)(D_0030DDF0 + 0x503D0)));
        }
        prev_idx ^= 1;
        buf_idx ^= 1;
        started = 1;
        while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
            ;
        while ((*(volatile u32 *)0x1000B000 >> 8) & 1) /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
            ;
        row++;
    }

    {
        u8 *b2 = D_0030DDF0 + 0x50000;
        if (*(s32 *)(b2 + 0x524) == 0) {
            IpuBuildUploadChain(
                *(uptr *)(b2 + 0x3D0),
                *(uptr *)((b2 + (prev_idx << 2)) + 0x3C0),
                0,
                ((row - 1) << 4) + y_off,
                *(s32 *)(b2 + 0x514) << 4,
                0x10,
                *(s32 *)(b2 + 0x51C),
                0,
                0,
                flg61,
                flg6E
            );
        }
    }
    func_002DA610(0, 0);
    GsGifDmaStartChain((sptr)(*(void **)(D_0030DDF0 + 0x503D0)));
    while ((*(volatile u32 *)0x1000B400 >> 8) & 1) /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
        ;
    func_002DA610(0, 0);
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
    int *p = (int *)(D_0030DDF0 + 0x50730);

    func_002F0008(buf, g_MovieDbgFmtEe, p[0], p[1]);
    MovieDebug_PrintStub(0x20, 0x66, buf);
    func_002F0008(buf, g_MovieDbgFmtIop, p[3], p[2]);
    MovieDebug_PrintStub(0x20, 0x76, buf);
    func_002F0008(buf, g_MovieDbgFmtPcm, p[4]);
    MovieDebug_PrintStub(0x20, 0x86, buf);
    func_002F0008(buf, g_MovieDbgFmtVol, p[5]);
    MovieDebug_PrintStub(0x20, 0x96, buf);
}

void movie_csc(void)
{
    char buf[0x80];
    u8 *p = D_0030DDF0;
    int v;

    func_002F0008(buf, g_MovieDbgFmtFrame, *(int *)(p + 0x50528), *(int *)(p + 0x50708));
    MovieDebug_PrintStub(0x20, 0x20, buf);
    v = ((int (*)(int))Sg_GetFukaTotal)(0);
    func_002F0008(buf, g_MovieDbgFmtFuka, v);
    MovieDebug_PrintStub(0x20, 0x36, buf);
}

void MovieViewer_FrameOut(void);

void MovieViewer_FrameOutWithMessage(void)
{
    if (*(s32 *)(D_0030DDF0 + 0x506DC) == 0) {
        return;
    }
    if (FFXGetVideoMode() != 0) {
        while ((TkGetGsRegisterCSR() & 0x2000) == 0) {
            TkSyncV(0);
        }
    }
    *(volatile int *)0x10002010 = 0x40000000; /* volatile: IPU_CTRL (HW MMIO) */
    MovieSetFrameOutFlag();
    func_00171530(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_FrameOut, 0);
    if (TODebugGetPadPrintFlag() != 0) {
        movie_csc();
    }
    TODrawMovieMessage();
}

void TexAnim_LoadImage101(sptr addr, int size);
void GsSetFrameRegs(void *dst, sptr src, int size);
void TexAnim_LoadImageRegs(sptr dst, const void *src, int size);
void MovieViewer_BlockStep(int a, int b, int c, int d);
void SaMovFillBlackMacroblock(void *p);

static inline int mov_ipu_not_eof(void)
{
    u32 b15;
    if (((*(volatile u32 *)0x10002010 >> 14) & 1) != 0) { /* volatile: IPU_CTRL (HW MMIO) */
        return 0;
    }
    b15 = (*(u32 *)0x10002010 >> 15) & 1;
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
    register u32 r2_2_1 __asm__("$2");
    register uptr r2_4_1 __asm__("$4");
    u32 r2_5_1;
    MovieFrameHeader *hdr = *(MovieFrameHeader **)(D_0030DDF0 + 0x5059C);
    volatile int sz;
    register u32 bE __asm__("$7"); /* DEBT(REG): shift the frame control byte in a3 */
    register u32 ctrl_flags __asm__("$19"); /* DEBT(REG): retain IPU flags across macroblock transfers in s3 */
    u32 p9;
    u32 ipu_ctrl;
    int idx;
    int mb;

    sz = hdr->payloadSize;
    {
        u32 f0;
        r2_2_1 = hdr->controlF;
        bE = hdr->controlE;
        f0 = r2_2_1 & 1;
        r2_2_1 >>= 1;
        f0 <<= 22;
        r2_2_1 <<= 16;
        ctrl_flags = bE << 20;
        f0 += r2_2_1;
        ctrl_flags += f0;
    }
    {
        volatile u32 *p5 = (volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
        u32 b9;
        register u32 v6 __asm__("$6"); /* DEBT(REG): stage the initial IPU control write in a2 */
        register u32 v3 __asm__("$3"); /* DEBT(REG): combine control flags in v1 before the IPU store */
        __asm__("" : "+r"(hdr), "+r"(ctrl_flags)); /* DEBT(ORDER): finish control flags before loading command9 */
        b9 = hdr->command9;
        v6 = ctrl_flags + 0x01200000;
        *p5 = v6;
        p9 = b9 << 16;
        r2_2_1 = *p5 | 0x40000000;
        v3 = r2_2_1 + ctrl_flags;
        *p5 = v3;
    }
    while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
        ;
    idx = -1;
    mb = 0;
    TexAnim_LoadImage101((sptr)(*(u8 **)(D_0030DDF0 + 0x5059C) += sizeof(MovieFrameHeader)), sz);
    {
        r2_2_1 = ctrl_flags + 0x01200000;
        ipu_ctrl = r2_2_1;
    }
    while (1) {
        int next_mb;
        idx++;
        *(volatile u32 *)0x10002000 = 0x30000000; /* volatile: IPU_CMD (HW MMIO) */
        next_mb = mb + 1;
        while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
            ;
        loadImage(g_MovieDecodeWork->decoded, 0x300);
        {
            r2_5_1 = ipu_ctrl;
            *(volatile u32 *)0x10002010 = r2_5_1; /* volatile: IPU_CTRL (HW MMIO) */
        }
        *(u32 *)0x10002000 = p9 | (mb == 0 ? 0x2C000000 : 0x28000000);
        mb = next_mb;
        while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
            ;
        while ((*(volatile u32 *)0x1000B000 >> 8) & 1) /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
            ;
        TexAnim_LoadImageRegs(*(sptr *)(D_0030DDF0 + 0x503C8) + idx * 0x300, g_MovieDecodeWork->decoded, 0x300);
        while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            ;
        MovieViewer_BlockStep(idx, 0, 0, 2);
        while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            ;
        if (!mov_ipu_not_eof()) {
            break;
        }
    }
    {
        volatile u32 *p3 = (volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
        u32 c5 = 0x40000000;
        register volatile s32 *p8 __asm__("$8") = (volatile s32 *)0x10002010; /* DEBT(REG): keep the polling address separate from the reset store */
        *(volatile u32 *)0x1000B400 = 0; /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
        r2_4_1 = *p3;
        r2_2_1 = (r2_4_1 | c5) + ctrl_flags;
        *p3 = r2_2_1;
        while (*p8 < 0)
            ;
    }
    while ((*(volatile u32 *)0x1000B400 >> 8) & 1) /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
        ;
    {
        typedef struct {
            u8 pad[0x59C];
            u8 *p59C;
        } MovOff59C;
        r2_5_1 = 0x50000;
        {
            MovOff59C *base = (MovOff59C *)(D_0030DDF0 + (int)r2_5_1);
            r2_4_1 = (uptr)base->p59C;
            r2_5_1 = sz;
            base->p59C = (u8 *)r2_4_1 + (int)r2_5_1;
        }
    }
    return 0;
}

void IpuLoadMacroblock(int idx, int mvx, int mvy);
void MovieViewer_BlockStep(int idx, int mvx, int mvy, int type);

int MovieViewer_PredictedDecode(void *arg)
{
    register u32 r2_4_1 __asm__("$4");
    register u32 r2_3_1 __asm__("$3");
    register uptr r2_2_1 __asm__("$2");
    register uptr r2_5_1 __asm__("$5");
    MovieFrameHeader *hdr = *(MovieFrameHeader **)(D_0030DDF0 + 0x5059C);
    volatile int b9; /* DEBT(FAKE): stack slot the original keeps */
    int sz;
    register u32 bE __asm__("$7"); /* DEBT(REG): shift the frame control byte in a3 */
    int bA;
    u32 ctrl_flags;
    int first = 1;
    int mvx;
    int mvy;
    int mb;
    int idx;
    u32 val;
    int type;

    sz = hdr->payloadSize;
    b9 = hdr->command9;
    {
        u32 bF2 = hdr->controlF;
        u32 f0;
        bE = hdr->controlE;
        f0 = bF2 & 1;
        bA = hdr->commandA;
        bF2 >>= 1;
        f0 <<= 22;
        bF2 <<= 16;
        ctrl_flags = bE << 20;
        f0 += bF2;
        ctrl_flags += f0;
    }
    {
        volatile u32 *p5 = (volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
        u32 v6;
        v6 = ctrl_flags + 0x01200000;
        *p5 = v6;
        r2_2_1 = *p5 | 0x40000000;
        r2_3_1 = r2_2_1 + ctrl_flags;
        *p5 = r2_3_1;
    }
    while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
        ;
    mvx = 0;
    mvy = 0;
    TexAnim_LoadImage101((sptr)(*(u8 **)(D_0030DDF0 + 0x5059C) += sizeof(MovieFrameHeader)), sz);
    __asm__(""); /* DEBT(ORDER): start macroblock processing after input DMA setup */
    mb = 0;
    goto check_mb; /* DEBT(GOTO): preserve ee-gcc CFG */

    while (1) {
        mb++;
        do {
            *(volatile u32 *)0x10002000 = 0x30000000; /* volatile: IPU_CMD (HW MMIO) */
            while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
                ;
        } while ((*(volatile u32 *)0x10002000 & 0xFFFF) == 0x23); /* volatile: IPU_CMD (HW MMIO) */
        if (val & 1) {
            *(volatile u32 *)0x10002000 = 0x38000000; /* volatile: IPU_CMD (HW MMIO) */
            while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
                ;
            mvx = ((s32)(*(u32 *)0x10002000 << 20)) >> 16;
            *(u32 *)0x10002000 = 0x38000000;
            {
                volatile s32 *p6 = (volatile s32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
                __asm__("" : "+r"(p6)); /* DEBT(ORDER): keep the control address separate from the command port */
                while (*p6 < 0)
                    ;
            }
            mvy = ((s32)(*(u32 *)0x10002000 << 20)) >> 16;
            *(u32 *)0x10002000 = 0x38000000;
            {
                register volatile s32 *p6b __asm__("$6") = (volatile s32 *)0x10002010; /* DEBT(REG): keep the IPU polling address in a2 */
                while (*p6b < 0)
                    ;
            }
            {
                u32 t = *(u32 *)0x10002000;
                mvx = (s16)(mvx + t);
            }
            *(u32 *)0x10002000 = 0x38000000;
            {
                r2_5_1 = 0x10002010;
                while (*(volatile s32 *)r2_5_1 < 0) /* volatile: IPU_CTRL (HW MMIO) */
                    ;
            }
            {
                u32 t = *(volatile u32 *)0x10002000; /* volatile: IPU_CMD (HW MMIO) */
                mvy = (s16)(mvy + t);
            }
        }
        switch (type) {
        case 1:
            loadImage(g_MovieDecodeWork->decoded, 0x300);
            {
                volatile u32 *p6 = (volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
                volatile u32 *p4; /* volatile: IPU_CMD (HW MMIO) */
                r2_3_1 = 0x01000000;
                r2_3_1 = ctrl_flags + r2_3_1;
                r2_5_1 = 0x20000000;
                p4 = (volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
                __asm__ volatile("" : "+r"(p4)); /* DEBT(ORDER): form the command port after loading the mode bit */
                r2_2_1 = bA << 16;
                *p6 = r2_3_1;
                r2_2_1 |= r2_5_1;
                p4 = (u32 *)((uptr)p4 | 0x2000);
                *p4 = r2_2_1;
            }
            {
                int a5 = mvx;
                IpuLoadMacroblock(idx, a5, mvy);
            }
            while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000B000 >> 8) & 1) /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000D400 >> 8) & 1) /* volatile: DMA D9_CHCR (toSPR) (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                ;
            MovieViewer_BlockStep(idx, mvx, mvy, type);
            if (!((*(volatile u32 *)0x10002010 >> 14) & 1)) { /* volatile: IPU_CTRL (HW MMIO) */
                (void)*(volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
            }
            break;
        case 2:
            loadImage(g_MovieDecodeWork->decoded, 0x300);
            {
                volatile u32 *p6; /* volatile: EE T0_COUNT pointer (HW MMIO) */
                u32 v5;
                r2_2_1 = b9;
                p6 = (volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
                r2_4_1 = 0x01200000;
                __asm__("" : "+r"(p6)); /* DEBT(ORDER): stage the command and mode before combining flags */
                r2_3_1 = first << 26;
                v5 = r2_2_1 << 16;
                r2_4_1 = ctrl_flags + r2_4_1;
                __asm__("" :  : "r"(r2_4_1), "r"(v5)); /* DEBT(ORDER): keep the control write ordered against command assembly */
                p6 = (u32 *)((uptr)p6 | 0x2010);
                v5 |= 0x28000000;
                *p6 = r2_4_1;
                r2_3_1 |= v5;
                {
                    r2_2_1 = 0x10002000;
                    first = 0;
                    __asm__(""); /* DEBT(ORDER): test the first block after forming the command address */
                    *(volatile u32 *)r2_2_1 = r2_3_1;
                }
            }
            while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000B000 >> 8) & 1) /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000D400 >> 8) & 1) /* volatile: DMA D9_CHCR (toSPR) (HW MMIO) */
                ;
            while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                ;
            MovieViewer_BlockStep(idx, 0, 0, type);
            if (!((*(volatile u32 *)0x10002010 >> 14) & 1)) { /* volatile: IPU_CTRL (HW MMIO) */
                (void)*(volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
            }
            break;
        case 3:
            IpuLoadMacroblock(idx, mvx, mvy);
            while ((*(volatile u32 *)0x1000D400 >> 8) & 1) /* volatile: DMA D9_CHCR (toSPR) (HW MMIO) */
                ;
            MovieViewer_BlockStep(idx, mvx, mvy, type);
            while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                ;
            break;
        }
    check_mb:
        *(volatile u32 *)0x10002000 = 0x30000000; /* volatile: IPU_CMD (HW MMIO) */
        idx = mb;
        while (*(volatile s32 *)0x10002010 < 0) /* volatile: IPU_CTRL (HW MMIO) */
            ;
        val = *(volatile u32 *)0x10002000; /* volatile: IPU_CMD (HW MMIO) */
        type = val & 0xFFFF;
        if (type == 4) {
            break;
        }
    }
    {
        volatile u32 *p3 = (volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
        u32 c5 = 0x40000000;
        register volatile s32 *p8 __asm__("$8") = (volatile s32 *)0x10002010; /* DEBT(REG): keep the polling address separate from the reset store */
        *(volatile u32 *)0x1000B400 = 0; /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
        r2_4_1 = *p3;
        r2_2_1 = (r2_4_1 | c5) + ctrl_flags;
        *p3 = r2_2_1;
        while (*p8 < 0)
            ;
    }
    while ((*(volatile u32 *)0x1000B400 >> 8) & 1) /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
        ;
    while ((*(volatile u32 *)0x1000D000 >> 8) & 1) /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
        ;
    *(u8 **)(D_0030DDF0 + 0x5059C) += sz;
    return 0;
}

extern S58FE54 *_mov_s58fe54 __asm__("D_0030DDF0");
extern void _mov_AudioMixHalves(s16 *buf, void *sub, struct S58FE54 *s) __asm__("AudioMixHalves");

void MovieViewer_Audio(void)
{
    S58FE54 *s = _mov_s58fe54;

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
    S58FE54 *s = _mov_s58fe54;

    switch (s->w506C8) {
    case 0:
        _mov_AudioMixHalves((s16 *)(s->p5059C + 0x10), 0, s);
        break;
    case 1:
        _mov_AudioMixHalves((s16 *)(s->p5059C + 0x10), s->p5059C + (s->w50758 + 0x10), s);
        break;
    }
}

typedef struct {
    u8 b[0x2300];
} MovStrSubBlk;

typedef struct {
    u8 pad0[0x2DDC0];
    u8 buf2DDC0[0xF000];
    u8 buf3CDC0[2][0x7800];
    MovStrSubBlk buf4BDC0[2];
    u8 pad503C0[0x5059C - 0x503C0];
    u8 *p5059C;
    u8 pad505A0[0x506C8 - 0x505A0];
    s32 w506C8;
    u8 pad506CC[0x50714 - 0x506CC];
    s32 w50714;
    u8 pad50718[8];
    s32 w50720;
    s32 w50724[2];
    u8 pad5072C[4];
    SqsStreamStatus stream;
    u8 pad5074C[12];
    s32 w50758;
    u8 pad5075C[9];
    s8 b50765;
    s8 b50766;
    s8 b50767;
    s8 b50768[2];
    s8 b5076A[2];
    u8 pad5076C[5];
    u8 b50771;
} __attribute__((aligned(8))) MovStrAudioCtx;

extern MovStrAudioCtx *_movaud_D_0030DDF0 __asm__("D_0030DDF0");
void AudioDeltaDecode(u8 *src, s16 *buf, int len, void *sub, struct S58FE54 *s);
void AudioSaDecode(u8 *in, s16 *out, int n, void *sub, struct S58FE54 *s);
void alreadyStarted_inc(struct S58FE54 *s);
void SndDataSendStraightStream_sub(void *a, void *b, void *c, int d, struct S58FE54 *s);
void SndDataSendSync(int);
int SqsStraightStreamingDataEnableStatus(void);

void MovieDecoder_runCommand(void)
{
    MovStrAudioCtx *s = _movaud_D_0030DDF0;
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
        AudioDeltaDecode(_movaud_D_0030DDF0->p5059C + 0x10, (s16 *)_movaud_D_0030DDF0->buf2DDC0, arg2, sub, (struct S58FE54 *)_movaud_D_0030DDF0);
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
        AudioSaDecode(_movaud_D_0030DDF0->p5059C + 0x10, (s16 *)_movaud_D_0030DDF0->buf2DDC0, arg2, sub, (struct S58FE54 *)_movaud_D_0030DDF0);
        break;
    }
    case 0x1C30:
        AudioDecodeBlocks(p + 0x10, s->buf2DDC0, 0, (S58FE54 *)s);
        break;
    case 0x3860:
        AudioDecodeBlocks(p + s->w506C8 * 0x1C30 + 0x10, s->buf2DDC0, 0, (S58FE54 *)s);
        break;
    case 0xC800:
        AudioMixHalves((s16 *)(p + (s->w506C8 * s->w50758 + 0x10)), 0, (S58FE54 *)s);
        break;
    case 0x7800:
    case 0x6400:
        AudioMixHalves((s16 *)(p + 0x10), 0, (S58FE54 *)s);
        break;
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
        if (_movaud_D_0030DDF0->b50766 == 0
            && (_movaud_D_0030DDF0->b5076A[0] != 0 || _movaud_D_0030DDF0->b5076A[1] != 0)
            && SqsStraightStreamingDataEnableStatus() != 0) {
            alreadyStarted_inc((struct S58FE54 *)_movaud_D_0030DDF0);
            idx = 0;
            if (_movaud_D_0030DDF0->w50724[0] == -1) {
                idx = 1;
            } else if (_movaud_D_0030DDF0->w50724[1] < _movaud_D_0030DDF0->w50724[0] && _movaud_D_0030DDF0->w50724[1] >= 0) {
                idx = 1;
            }
            if (_movaud_D_0030DDF0->w50714 != 0 && _movaud_D_0030DDF0->b50768[idx] != 0) {
                sub = &_movaud_D_0030DDF0->buf4BDC0[idx];
            } else {
                sub = 0;
            }
            SndDataSendStraightStream_sub(_movaud_D_0030DDF0->buf3CDC0[idx], sub, 0, _movaud_D_0030DDF0->w50724[idx], (struct S58FE54 *)_movaud_D_0030DDF0);
            SndDataSendSync(1);
            _movaud_D_0030DDF0->b5076A[idx] = 0;
            _movaud_D_0030DDF0->b50768[idx] = 0;
            _movaud_D_0030DDF0->w50724[idx] = -1;
        }
    } else {
        _movaud_D_0030DDF0->w50720++;
    }

    {
        SqsStreamStatus *st = SqsStraightStreamingRecord();
        MovStrAudioCtx *s2 = _movaud_D_0030DDF0;
        s2->stream.playbackIndex = st->playbackIndex;
        s2->stream.writeHalf = st->writeHalf;
        s2->stream.blockIndex = st->blockIndex;
        s2->stream.playbackAtWrite = st->playbackAtWrite;
        s2->stream.firstWord = st->firstWord;
        s2->stream.iopStatus = st->iopStatus;
        s2->stream.missedHalf = st->missedHalf;
        if (s2->b50765 != 0 && s2->stream.missedHalf != 0) {
            s2->b50771++;
        }
    }
}

void IpuLoadMacroblock(int mb, int dx, int dy)
{
    int w = *(s32 *)(D_0030DDF0 + 0x50514);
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
    GsSetFrameRegs(g_MovieDecodeWork->reference[0], *(sptr *)(D_0030DDF0 + 0x503C8) + ref_mb * 0x300, 0x600);
    while ((*(volatile u32 *)0x1000D000 >> 9) & 1) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
    }
    GsSetFrameRegs(g_MovieDecodeWork->reference[2], *(sptr *)(D_0030DDF0 + 0x503C8) + (ref_mb + *(s32 *)(D_0030DDF0 + 0x50514)) * 0x300, 0x600);
    if (px < 0 || px > *(s32 *)(D_0030DDF0 + 0x5051C) - 16 || py < 0 || py > *(s32 *)(D_0030DDF0 + 0x50520) - 16) {
        int mask[4];
        int i;

        while ((*(volatile u32 *)0x1000D000 >> 9) & 1) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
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
        if (px > *(s32 *)(D_0030DDF0 + 0x5051C) - 16) {
            mask[1] = 1;
            mask[3] = 1;
        }
        if (py > *(s32 *)(D_0030DDF0 + 0x50520) - 16) {
            mask[2] = 1;
            mask[3] = 1;
        }
        if (px >= *(s32 *)(D_0030DDF0 + 0x5051C)) {
            mask[0] = 1;
            mask[2] = 1;
        }
        if (py >= *(s32 *)(D_0030DDF0 + 0x50520)) {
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
void func_00170E14(void *p);
void SaMovAddMotionPrediction(void *p);

void MovieViewer_BlockStep(int a, int b, int c, int d)
{
    if (d == 2) {
        SaMovPackDecodedToU8(g_MovieDecodeWork, b);
    }
    if (d == 3) {
        func_00170E14(g_MovieDecodeWork->decoded);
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
    TexAnim_LoadImageRegs(_mov_D_0030DDF0->w503CC + a * 0x180, g_MovieDecodeWork->output, 0x180);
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
    *(volatile int *)0x1000B410 = addr; /* volatile: DMA D4_MADR (toIPU) (HW MMIO) */
    *(volatile int *)0x1000B420 = size / 16; /* volatile: DMA D4_QWC (toIPU) (HW MMIO) */
    *(volatile int *)0x1000B400 = 0x101; /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
}

void loadImage(void *dst, int size)
{
    sptr addr = (sptr)dst;
    if ((uptr)addr > 0x6FFFFFFFU) {
        addr -= (int)0x80000000;
    }
    *(volatile int *)0x1000B010 = addr; /* volatile: DMA D3_MADR (fromIPU) (HW MMIO) */
    *(volatile int *)0x1000B020 = size / 16; /* volatile: DMA D3_QWC (fromIPU) (HW MMIO) */
    *(volatile int *)0x1000B000 = 0x100; /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
}

void GsSetFrameRegs(void *dst, sptr src, int size)
{
    *(volatile int *)0x1000E030 = 0xFF0000; /* volatile: DMA D_SQWC (HW MMIO) */
    *(int *)0x1000E000 &= 0x7CF;
    *(volatile int *)0x1000D410 = src; /* volatile: DMA D9_MADR (toSPR) (HW MMIO) */
    *(volatile int *)0x1000D480 = (u32)(uptr)dst; /* volatile: DMA D9_SADR (toSPR) (HW MMIO) */
    *(volatile int *)0x1000D420 = size / 16; /* volatile: DMA D9_QWC (toSPR) (HW MMIO) */
    *(volatile int *)0x1000D400 = 0x101; /* volatile: DMA D9_CHCR (toSPR) (HW MMIO) */
}

void TexAnim_LoadImageRegs(sptr dst, const void *src, int size)
{
    *(volatile int *)0x1000E030 = 0xFF0000; /* volatile: DMA D_SQWC (HW MMIO) */
    *(int *)0x1000E000 &= 0x7CF;
    *(volatile int *)0x1000D010 = dst; /* volatile: DMA D8_MADR (fromSPR) (HW MMIO) */
    *(volatile int *)0x1000D080 = (u32)(uptr)src; /* volatile: DMA D8_SADR (fromSPR) (HW MMIO) */
    *(volatile int *)0x1000D020 = size / 16; /* volatile: DMA D8_QWC (fromSPR) (HW MMIO) */
    *(volatile int *)0x1000D000 = 0x100; /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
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
    func_002DA610(0, 0);
    sceIpuInit();
    movieHardWareInit();
    MovReorderQuantMatrix(D_0030DDF0, g_MovClutBufA, 0);
    MovReorderQuantMatrix(D_0030DDF0 + 0x40, g_MovClutBufB, 0);
    FlushCache(0);
    TexAnim_LoadImage101((sptr)D_0030DDF0, 0x40);
    *(volatile int *)0x10002000 = 0x50000000; /* volatile: IPU_CMD (HW MMIO) */
    while (((*(volatile u32 *)0x1000B000 >> 8) & 1) != 0) { /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
    }
    while (*(volatile int *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    TexAnim_LoadImage101((sptr)(D_0030DDF0 + 0x40), 0x40);
    *(volatile int *)0x10002000 = 0x58000000; /* volatile: IPU_CMD (HW MMIO) */
    while (((*(volatile u32 *)0x1000B000 >> 8) & 1) != 0) { /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
    }
    while (*(volatile int *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
}

typedef struct {
    u8 pad0[0x10080];
    u8 b10080[0x40];
    u8 b100C0[0x40];
    u8 pad10100[0x5053C - 0x10100];
    s32 w5053C;
    s32 w50540;
    s32 w50544;
    s32 w50548;
    s32 w5054C[5];
    u8 *p50560[5];
    s32 w50574[5];
    s32 w50588[5];
    u8 *p5059C;
    u8 pad505A0[0x506EC - 0x505A0];
    s32 w506EC;
    s32 w506F0;
    u8 pad506F4[0x50754 - 0x506F4];
    s32 w50754;
    s32 w50758;
    s8 b5075C;
    s8 b5075D;
    u8 pad5075E[6];
    s8 b50764;
} MovieStrOpen;

extern MovieStrOpen *_movopen_D_0030DDF0 __asm__("D_0030DDF0");
extern char g_MovieAssertHddFdValid[];
int MovieCdRead(int a, int size, u8 *buf, struct S58FE54 *s);
int func_206C550(char *a, u8 *b, MovieStrOpen *s);
int movieOpenCd(MovieStrOpen *s);
int func_206C610(char *a);

void MovieViewer_Start(char *a0, char *a1)
{
    int i;
    int v;

    if (_movopen_D_0030DDF0->b5075C != 0) {
        if (_movopen_D_0030DDF0->b5075D == 0) {
            MovieCdRead(_movopen_D_0030DDF0->w506EC, _movopen_D_0030DDF0->w506F0, _movopen_D_0030DDF0->b10080, (struct S58FE54 *)_movopen_D_0030DDF0);
        } else {
            _movopen_D_0030DDF0->w50544 = movie_hdd_file_open(_movopen_D_0030DDF0->b50764, _movopen_D_0030DDF0->w506EC);
            if (_movopen_D_0030DDF0->w50544 < 0) {
                movie_err(g_MovieAssertHddFdValid, g_MovieStrSrcFileName, 0x86D);
            }
            MovieCdRead(_movopen_D_0030DDF0->w506EC, _movopen_D_0030DDF0->w506F0, _movopen_D_0030DDF0->b10080, (struct S58FE54 *)_movopen_D_0030DDF0);
            sceClose(_movopen_D_0030DDF0->w50544);
            _movopen_D_0030DDF0->w50544 = -1;
        }
    } else {
        func_206C550(a1, _movopen_D_0030DDF0->b10080, _movopen_D_0030DDF0);
    }
    FlushCache(0);
    for (i = 0; i < 0x40; i++) {
        g_MovClutBufA[i] = _movopen_D_0030DDF0->b10080[i];
        g_MovClutBufB[i] = _movopen_D_0030DDF0->b100C0[i];
    }
    FlushCache(0);
    {
        register MovieStrOpen *p __asm__("$5") = _movopen_D_0030DDF0; /* DEBT(REG): pin to $a1 to match lw $a1 / move $a0,$a1 */
        if (p->b5075C != 0) {
            _movopen_D_0030DDF0->w50544 = movieOpenCd(p);
        } else {
            _movopen_D_0030DDF0->w50544 = func_206C610(a0);
        }
    }
    if (_movopen_D_0030DDF0->w50544 < 0) {
        while (1) {
            movie_wait();
        }
    }
    v = MovieTakeSizes(_movopen_D_0030DDF0->w5053C);
    MovieRead(_movopen_D_0030DDF0->w50544, v, _movopen_D_0030DDF0->p50560[_movopen_D_0030DDF0->w5053C], &_movopen_D_0030DDF0->w50574[_movopen_D_0030DDF0->w5053C], (S58FE54 *)_movopen_D_0030DDF0);
    syncStrPcSelect(_movopen_D_0030DDF0->w50544, 0, (S58FE54 *)_movopen_D_0030DDF0);
    _movopen_D_0030DDF0->w50588[_movopen_D_0030DDF0->w5053C] = 2;
    _movopen_D_0030DDF0->p5059C = _movopen_D_0030DDF0->p50560[_movopen_D_0030DDF0->w5053C];
    _movopen_D_0030DDF0->w5053C = (_movopen_D_0030DDF0->w5053C + 1) % _movopen_D_0030DDF0->w50754;
    _movopen_D_0030DDF0->w50588[_movopen_D_0030DDF0->w5053C] = 1;
    FlushCache(0);
    v = MovieTakeSizes(_movopen_D_0030DDF0->w5053C);
    if (_movopen_D_0030DDF0->w5054C[_movopen_D_0030DDF0->w5053C] != _movopen_D_0030DDF0->w50548) {
        MovieRead(_movopen_D_0030DDF0->w50544, v, _movopen_D_0030DDF0->p50560[_movopen_D_0030DDF0->w5053C], &_movopen_D_0030DDF0->w50574[_movopen_D_0030DDF0->w5053C], (S58FE54 *)_movopen_D_0030DDF0);
    }
    _movopen_D_0030DDF0->w50540 = _movopen_D_0030DDF0->w5053C;
}

typedef struct {
    u8 pad0[0x50514];
    s32 w50514;
    s32 w50518;
    s32 w5051C;
    s32 w50520;
    s32 w50524;
    s32 w50528;
    s32 w5052C;
    s32 w50530;
    s32 w50534;
    s32 w50538;
    s32 w5053C;
    s32 w50540;
    s32 w50544;
    s32 w50548;
    s32 w5054C[5];
    u8 *p50560[5];
    s32 w50574[5];
    s32 w50588[5];
    u8 *p5059C;
    s32 w505A0;
    s8 b505A4;
    u8 pad505A5[3];
    s32 w505A8;
    s8 b505AC;
    u8 pad505AD[0x13];
    s32 w505C0;
    u8 pad505C4[0x100];
    s32 w506C4;
    s32 w506C8;
    s32 w506CC;
    s32 w506D0;
    s32 w506D4;
    s32 w506D8;
    s32 w506DC;
    s32 w506E0;
    u8 pad506E4[0x10];
    u8 *p506F4;
    s32 w506F8;
    s32 w506FC;
    u8 pad50700[8];
    s32 w50708;
    s32 w5070C;
    s32 w50710;
    s32 w50714;
    u8 pad50718[4];
    s32 w5071C;
    s32 w50720;
    s32 w50724;
    s32 w50728;
    u8 pad5072C[4];
    s32 w50730[8];
    s32 w50750;
    s32 w50754;
    s32 w50758;
    s8 b5075C;
    s8 b5075D;
    s8 b5075E;
    s8 b5075F;
    s8 b50760;
    s8 b50761;
    s8 b50762;
    s8 b50763;
    s8 b50764;
    s8 b50765;
    s8 b50766;
    s8 b50767;
    s8 b50768;
    s8 b50769;
    s8 b5076A;
    s8 b5076B;
    s8 b5076C;
    s8 b5076D;
    s8 b5076E;
    s8 b5076F;
    s8 b50770;
    s8 b50771;
    s8 b50772;
    s8 b50773;
    u8 pad50774[0xC];
    u8 buf50780[1];
} MovieStrInit;

extern MovieStrInit *_movinit_D_0030DDF0 __asm__("D_0030DDF0");

void MovieViewer_Init(struct S58FE54 *buf, int w, int h, int flag)
{
    int i;

    _movinit_D_0030DDF0 = (MovieStrInit *)buf;
    if (w != 0 || h != 0) {
        _movinit_D_0030DDF0->w50514 = w / 16;
        _movinit_D_0030DDF0->w50518 = h / 16;
        _movinit_D_0030DDF0->w5051C = w;
        _movinit_D_0030DDF0->w50520 = h;
    }
    _movinit_D_0030DDF0->w50708 = 0xFFFF;
    _movinit_D_0030DDF0->w506D8 = 0x7F;
    _movinit_D_0030DDF0->w50524 = 0;
    _movinit_D_0030DDF0->w50534 = 0;
    _movinit_D_0030DDF0->w50528 = 0;
    _movinit_D_0030DDF0->w5052C = 0;
    _movinit_D_0030DDF0->w50530 = 0;
    _movinit_D_0030DDF0->w50538 = 0;
    _movinit_D_0030DDF0->w5053C = 0;
    _movinit_D_0030DDF0->w50540 = 0;
    _movinit_D_0030DDF0->w506CC = 0;
    _movinit_D_0030DDF0->w506D0 = 0;
    _movinit_D_0030DDF0->w506D4 = -1;
    _movinit_D_0030DDF0->w505A0 = 0;
    _movinit_D_0030DDF0->b505A4 = 0;
    _movinit_D_0030DDF0->w505A8 = 0;
    _movinit_D_0030DDF0->b505AC = 0;
    _movinit_D_0030DDF0->w505C0 = 2;
    _movinit_D_0030DDF0->w506C4 = 0;
    _movinit_D_0030DDF0->w506C8 = 0;
    _movinit_D_0030DDF0->w506DC = 0;
    _movinit_D_0030DDF0->w50544 = -1;
    _movinit_D_0030DDF0->b5075F = 0;
    _movinit_D_0030DDF0->b50760 = -1;
    _movinit_D_0030DDF0->b50761 = 0;
    _movinit_D_0030DDF0->w506E0 = 0;
    _movinit_D_0030DDF0->b50762 = 0;
    _movinit_D_0030DDF0->b50763 = 0;
    _movinit_D_0030DDF0->b50765 = 0;
    _movinit_D_0030DDF0->w50714 = 0;
    _movinit_D_0030DDF0->b50767 = 0;
    _movinit_D_0030DDF0->w5071C = 0;
    _movinit_D_0030DDF0->w5070C = 0;
    _movinit_D_0030DDF0->w50710 = 0;
    _movinit_D_0030DDF0->b5076A = 0;
    _movinit_D_0030DDF0->b5076B = 0;
    _movinit_D_0030DDF0->b50768 = 0;
    _movinit_D_0030DDF0->b50769 = 0;
    _movinit_D_0030DDF0->b50766 = 0;
    _movinit_D_0030DDF0->w50720 = 0;
    _movinit_D_0030DDF0->w50724 = -1;
    _movinit_D_0030DDF0->w50728 = -1;
    _movinit_D_0030DDF0->b5076F = 0;
    _movinit_D_0030DDF0->w50750 = 1;
    _movinit_D_0030DDF0->b50770 = 0;
    _movinit_D_0030DDF0->b50771 = 0;
    _movinit_D_0030DDF0->b50772 = 0;
    _movinit_D_0030DDF0->b50773 = 0;
    _movinit_D_0030DDF0->w50548 = 0;
    _movinit_D_0030DDF0->b5076D = 0;
    _movinit_D_0030DDF0->b5076E = 0;
    _movinit_D_0030DDF0->w50754 = 3;
    for (i = 0; i < 5; i++) {
        _movinit_D_0030DDF0->w50588[i] = 0;
        _movinit_D_0030DDF0->w50574[i] = 0;
        _movinit_D_0030DDF0->w5054C[i] = 0;
    }
    if (flag == 0) {
        _movinit_D_0030DDF0->w506F8 = 0xE3000;
        _movinit_D_0030DDF0->w506FC = 0xE4000;
    } else {
        _movinit_D_0030DDF0->w506F8 = 0xFF000;
        _movinit_D_0030DDF0->w506FC = 0x100000;
    }
    _movinit_D_0030DDF0->p50560[0] = _movinit_D_0030DDF0->buf50780;
    _movinit_D_0030DDF0->p50560[1] = _movinit_D_0030DDF0->p50560[0] + _movinit_D_0030DDF0->w506FC;
    _movinit_D_0030DDF0->p50560[2] = _movinit_D_0030DDF0->p50560[1] + _movinit_D_0030DDF0->w506FC;
    _movinit_D_0030DDF0->p506F4 = _movinit_D_0030DDF0->p50560[2] + _movinit_D_0030DDF0->w506FC;
    _movinit_D_0030DDF0->p50560[3] = (u8 *)0x800000;
    _movinit_D_0030DDF0->p50560[4] = (u8 *)0x800000 + _movinit_D_0030DDF0->w506FC;
    for (i = 7; i >= 0; i--) {
        _movinit_D_0030DDF0->w50730[i] = 0;
    }
    if (FFXGetVideoMode() == 0) {
        _movinit_D_0030DDF0->w50758 = 0x6400;
    } else {
        _movinit_D_0030DDF0->w50758 = 0x7800;
    }
}

void movieHardWareInit(void)
{
    *(volatile int *)0x1000F590 = 0x10000; /* volatile: DMA D_ENABLEW (HW MMIO) */
    *(volatile int *)0x1000B000 &= 0xFFFFFEFF; /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
    *(int *)0x1000F590 = 0;
    *(volatile int *)0x10002010 = 0x40000000; /* volatile: IPU_CTRL (HW MMIO) */
    sceIpuSync(0, 0);
    *(volatile int *)0x10002000 = 0; /* volatile: IPU_CMD (HW MMIO) */
    sceIpuSync(0, 0);
}

int MovieTakeSizes(int a)
{
    S58FE54 *s = (S58FE54 *)D_0030DDF0;
    int sum = 0;
    int v;
    int next;

    s->w5054C[a] = s->w50548;
    while (1) {
        v = s->w10100[s->w50548];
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
    D_0078E498.f10(work->group);
    D_0078E498.readFile(work->source, work->buffer, 0, 0);
    D_0078E498.f8(0);
    FlushCache(0);
    MovieMemDecodeLoop(work, work->buffer);
}

void MovieMemDecodeTask(MovieWork *work) {
    MovieMemDecodeLoop(work, work->buffer);
}

void IpuToDmaStartChain(sptr a)
{
    *(volatile int *)0x1000B430 = a; /* volatile: DMA D4_TADR (toIPU) (HW MMIO) */
    *(volatile int *)0x1000B420 = 0; /* volatile: DMA D4_QWC (toIPU) (HW MMIO) */
    *(volatile int *)0x1000B400 = 0x105; /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
}

extern u8 g_MovIntraQuantMatrix[];
extern u8 g_MovNonIntraQuantMatrix[];
void MovieViewer_TiledUpload(uptr tag, uptr data, int stride, int w, int h, int tbp, int psm, int flag);
void GsRefTags(uptr tag_addr, uptr data_addr, int size);
void task_wait(int a);

void MovieMemDecodeLoop(MovieWork *arg, MovieHeader *hdr)
{
    u32 r2_2_1;
    s32 buf_idx;
    MovieChunk *p = (MovieChunk *)(hdr + 1);
    int w = hdr->width;
    int h = hdr->height;
    int size = ((w / 16) * (h / 16)) << 10;
    u32 ipu_ctrl = hdr->ipuControl;
    int dither;
    int psm;
    int fmt;
    register u32 frame __asm__("$19"); /* DEBT(REG): keep the frame counter in s3 across decoder calls. */

    buf_idx = 0;
    if (arg->output16 == 0) {
        fmt = 0;
        psm = 0x400;
        dither = 0;
    } else {
        dither = arg->dither;
        fmt = 2;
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
        *(u32 *)0x10002010 = 0x40000000;
        sceIpuSync(0, 0);
        *(volatile u32 *)0x10002000 = 0; /* volatile: IPU_CMD (HW MMIO) */
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)arg->inputTags);
        *(u32 *)0x10002010 = ipu_ctrl | 0x1200000;
        frame = 0;
        if (p->frames != 0) {
            do {
                *(volatile u32 *)0x10002000 = (arg->output16 << 27) | 0x10000000 | (dither << 26) | 0x10000; /* volatile: IPU_CMD (HW MMIO) */
                frame++;
                loadImage(arg, size);
                if (arg->flags & 0x400) {
                    task_wait(1);
                } else {
                    task_wait(hdr->delay);
                }
                {
                    r2_2_1 = (frame < p->frames);
                    if (r2_2_1) {
                        *(volatile u32 *)0x10002000 = 0x40000020; /* volatile: IPU_CMD (HW MMIO) */
                    }
                }
                func_002DA610(0, 0);
                if (arg->flags & 0x400) {
                    Sg_GetDBuffDC(&buf_idx);
                    r2_2_1 = buf_idx;
                    buf_idx = (r2_2_1 + 1) & 1;
                }
                GsGifDmaStartChain((sptr)arg->displayTags[buf_idx]);
                if (arg->flags & 0x400) {
                    Sg_DrawSetClearIgnore(1);
                    Sg_DrawSetClearIgnoreZ(1);
                }
                if (arg->stop != 0) {
                    goto exit; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                {
                    s32 cnt = arg->frame;
                    s32 b = buf_idx;
                    arg->frameReady = 1;
                    arg->frame = cnt + 1;
                    buf_idx = b ^ 1;
                }
                {
                    r2_2_1 = (frame < p->frames);
                    if (!r2_2_1) {
                        break;
                    }
                }
            } while (1);
        }
        p = (MovieChunk *)(data + p->bytes);
    }
    while (1) {
    exit:
        func_002DA610(0, 0);
        arg->stop = 0;
        return;
    }
}

void MovieInitIpuAndHardware(void) {
    func_002DA610(0, 0);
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
    MovieViewer_TiledUpload((uptr)arg->state.displayTags, (uptr)arg, 0x400, w, h, 0x3400, 0, 0);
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
        *(u32 *)0x10002010 = 0x40000000;
        sceIpuSync(0, 0);
        *(volatile u32 *)0x10002000 = 0; /* volatile: IPU_CMD (HW MMIO) */
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)arg->state.inputTags);
        *(u32 *)0x10002010 = ipu_ctrl | 0x1200000;
        frame = 0;
        if (p->frames != 0) {
            do {
                *(volatile u32 *)0x10002000 = 0x10010000; /* volatile: IPU_CMD (HW MMIO) */
                frame++;
                loadImage(arg, size);
                task_wait(1);
                {
                    u32 cond2 = (frame < p->frames);
                    if (cond2) {
                        *(volatile u32 *)0x10002000 = 0x40000020; /* volatile: IPU_CMD (HW MMIO) */
                    }
                }
                func_002DA610(0, 0);
                GsGifDmaStartChain((sptr)arg->state.displayTags);
                func_002DA610(0, 0);
                if (arg->state.stop != 0) {
                    func_002DA610(0, 0);
                    arg->state.stop = 0;
                    return;
                }
                {
                    s32 cnt = arg->state.frame;
                    arg->state.frameReady = 1;
                    arg->state.frame = cnt + 1;
                }
                {
                    u32 cond = (frame < p->frames);
                    if (!cond) {
                        break;
                    }
                }
            } while (1);
        }
        p = (MovieChunk *)(data + p->bytes);
    }
}

void *texanim_malloc_memory_get(int i) {
    return D_0078D898[i].work;
}

void texanim_malloc_memory_set(int i, int v) {
    D_0078D898[i].work = (u8 *)D_0078D898[i].work + v;
}

void chr_texanim_memory_move(ChrParamSub *a, int b) {
    switch (D_0078D898[b].version) {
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
    TexAnimSlot *p = D_0078D898;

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
        movie_err(g_TexAnimAssertSlotAvail, g_MovieStrSrcFileName, 0xAFE);
        return -1;
    }
    return -1;
}

void chr_texanim_count(s32 *used, s32 *capacity)
{
    int count = 0;
    TexAnimSlot *slot = D_0078D898;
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
        movie_err(g_TexAnimAssertIdNonNegative, g_MovieStrSrcFileName, 0xB0F);
    }
    if (i >= 0x40) {
        movie_err(g_TexAnimAssertIdBelowMax, g_MovieStrSrcFileName, 0xB10);
    }
    switch (D_0078D898[i].kind) {
    case 1:
        p = D_0078D898[i].work;
        if (p != 0) {
            p->state.task->leave.fn();
            user_free(D_0078D898[i].work, 0xA);
            D_0078D898[i].work = 0;
            g_ChrMovieActive = 0;
            g_ChrMovieIndex = -1;
        }
        break;
    case 2:
        if (D_0078D898[i].work != 0) {
            user_free(D_0078D898[i].work, 0xA);
            D_0078D898[i].work = 0;
        }
        break;
    }
    D_0078D898[i].animation = 0;
    D_0078D898[i].header = 0;
}


void chr_movie_main(int i)
{
    ChrMovieBuf *p = D_0078D898[i].work;
    SaTaskGroup *t;
    SaTask *r;

    if (p == 0) {
        Sg_MemSetAlign(0x40);
        p = (ChrMovieBuf *)user_malloc(sizeof(ChrMovieBuf), 0xA, g_MovieStrSrcFileName, 0xB2E);
        t = sa_task_init(1);
        p->state.task = t;
        p->state.file = D_0078D898[i].header;
        r = t->call.characterMovie(chr_movie_decode_loop, 1, 0);
        D_0078D898[i].work = p;
        r->args.characterMovie = p;
        p->state.stop = 0;
    }
    p->state.task->enter.fn();
}
