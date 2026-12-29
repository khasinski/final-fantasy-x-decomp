/* tu_105 0x15c5a8-0x160780: low; movie_str (config/tu_map.tsv) */
/* Plays FMV movies. The play loop, started as a task by moviefunc.c, reads the stream in chunks from disc, hard
 * disk or a file, decodes each picture on the IPU, uploads it to the GS, feeds the sound decoders of movie_audio.c
 * and applies the camera data stored in the stream. Two shorter loops play a movie held in memory and the movie
 * texture of a character. The end of the file manages the 64 slots for character texture animations. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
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
/* IPU commands (top four bits) with their options. */
#define IPU_BCLR 0x00000000             /* clear the input */
#define IPU_IDEC 0x10000000             /* decode pictures of intra blocks to pixels */
#define IPU_BDEC 0x20000000             /* decode one macroblock */
#define IPU_BDEC_INTRA 0x08000000
#define IPU_BDEC_RESET_DC 0x04000000
#define IPU_VDEC_MACROBLOCK 0x30000000  /* decode a macroblock address increment */
#define IPU_VDEC_MOTION_CODE 0x38000000
#define IPU_FDEC 0x40000000             /* skip bits of the input */
#define IPU_SETIQ_INTRA 0x50000000      /* load a quantiser matrix */
#define IPU_SETIQ_NON_INTRA 0x58000000
#define IPU_CSC 0x70000000              /* convert macroblocks to pixels */
/* IPU_CTRL bits */
#define IPU_CTRL_RESET 0x40000000
#define IPU_CTRL_I_PICTURE 0x01000000   /* the picture type stays I, also for predicted pictures */
#define IPU_CTRL_INTRA_VLC 0x00200000   /* the MPEG-2 code table for intra blocks */
#define IPU_CTRL_START_CODE 15          /* bit numbers: found a start code, found an error */
#define IPU_CTRL_ERROR 14
#define IPU_CTRL_SCALE_TYPE_SHIFT 22
#define IPU_CTRL_SCAN_SHIFT 20
#define IPU_CTRL_DC_PRECISION_SHIFT 16
/* A shift for these command options. */
#define IPU_OUTPUT16_SHIFT 27
#define IPU_DITHER_SHIFT 26
#define IPU_QUANT_SHIFT 16

#define IPU_MACROBLOCK_ESCAPE 0x23      /* result of IPU_VDEC_MACROBLOCK */
/* A macroblock in memory: 16x16 luma and two 8x8 chroma blocks, as 16-bit or 8-bit values. */
#define MOVIE_REFERENCE_BYTES 0x300
#define MOVIE_PACKED_BYTES 0x180

/* Kinds of macroblock in a predicted picture. Bit 0: with a motion vector. */
enum { MOVIE_MB_MOTION_DIFFERENCE = 1, MOVIE_MB_INTRA = 2, MOVIE_MB_MOTION = 3, MOVIE_MB_END = 4 };

#define IPU_BUSY ((s32)IPU_CTRL < 0)           /* bit 31 */
#define DMA_BUSY(chcr) (((chcr) >> 8) & 1)      /* STR; 3 from the IPU, 4 to the IPU, 8 from the scratchpad, 9 to it */

void MovieStr_SetWork(MovWork *work) {
    g_MovieDecodeWork = work;
}

void MovieViewer_Init(MovieStrWork *work, int w, int h, int flag);
void audioInit(MovieStrWork *s);


int MovieStr_InitFileSource(char *dataPath, char *sizePath, MovieStrWork *work, int dispMode)
{
    int i;

    if (dispMode == 0) {
        MovieViewer_Init(work, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(work, 0x280, 0x1C0, dispMode);
    }
    audioInit(work);
    g_MovieStrWork->fromDisc = 0;
    for (i = 0; ; i++) {
        g_MovieStrWork->dataPath[i] = dataPath[i];
        if (dataPath[i] == 0) {
            break;
        }
    }
    for (i = 0; ; i++) {
        g_MovieStrWork->sizePath[i] = sizePath[i];
        if (sizePath[i] == 0) {
            break;
        }
    }
    g_MovieStrWork->dataSector = 0;
    g_MovieStrWork->dataBytes = 0;
    g_MovieStrWork->sizeSector = 0;
    g_MovieStrWork->sizeBytes = 0;
    g_MovieStrWork->rowPixels[0] = 0;
    g_MovieStrWork->rowPixels[1] = 0;
    g_MovieStrWork->referenceFrame = 0;
    g_MovieStrWork->packedFrame = 0;
    g_MovieStrWork->uploadTags = 0;
    return 0;
}

int MovieStr_InitCdSource(int dataSector, int dataBytes, int sizeSector, int sizeBytes, MovieStrWork *work, int dispMode)
{
    if (dispMode == 0) {
        MovieViewer_Init(work, 0x200, 0x1A0, 0);
    } else {
        MovieViewer_Init(work, 0x280, 0x1C0, dispMode);
    }
    audioInit(work);
    g_MovieStrWork->fromDisc = 1;
    g_MovieStrWork->dataPath[0] = 0;
    g_MovieStrWork->sizePath[0] = 0;
    g_MovieStrWork->dataSector = dataSector;
    g_MovieStrWork->dataBytes = dataBytes;
    g_MovieStrWork->sizeSector = sizeSector;
    g_MovieStrWork->sizeBytes = sizeBytes;
    g_MovieStrWork->rowPixels[0] = 0;
    g_MovieStrWork->rowPixels[1] = 0;
    g_MovieStrWork->referenceFrame = 0;
    g_MovieStrWork->packedFrame = 0;
    g_MovieStrWork->uploadTags = 0;
    return 0;
}

void movie_wait(void) {
    task_wait(1);
}

void MovieViewer_CameraSetup(void)
{
    MovieStrWork *s = g_MovieStrWork;
    u8 *part = s->data;
    int payload = ((MovieCameraHeader *)part)->payloadSize;
    float *data = (float *)(part + sizeof(MovieCameraHeader));
    int bytes = payload + (int)sizeof(MovieCameraHeader);

    s->data = part + bytes;
    if (bytes != (int)sizeof(MovieCameraHeader)) {
        set_movie_camera_data(data, s->width, 0x1C0, s);
        g_MovieStrWork->hasCamera = 1;
    }
}

int MovieRead(int file, int bytes, u8 *dst, int *offset, MovieStrWork *s)
{
    FlushCache(0);
    if (s->fromDisc != 0) {
        return hdd_StreamRead(bytes, dst, offset, s);
    }
    sceRead(file, dst, bytes);
    *offset = 0;
    return 1;
}

int syncStrPcSelect(int file, int drawing, MovieStrWork *s)
{
    if (s->fromDisc != 0) {
        return hdd_MovieDiscWait(drawing, s);
    }
    return func_206C650(drawing, s);
}

int syncStrCheckPC_HDD(MovieStrWork *s)
{
#ifndef FFX_TARGET_JP
    int busy = -1;
#else
    int busy;
#endif

    if (s->file < 0) {
        return 0;
    }
    sceIoctl(s->file, 1, &busy);
    return busy != 0;
}

int syncStrCheck(MovieStrWork *s)
{
    if (s->fromDisc != 0) {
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

/* The buffers must end below these addresses; in the wide display modes the movie may use more memory. */
#define MOVIE_MEMORY_LAST 0x1EFFFFFU
#define MOVIE_MEMORY_LAST_WIDE 0x1FA003FU

void MovieViewer_AllocBuffers(void)
{
    int mbWidth = g_MovieStrWork->mbWidth;
    int mbHeight = g_MovieStrWork->mbHeight;
    sptr base = (sptr)g_MovieStrWork->pictureMemory;
    int rowBytes = mbWidth << 10;
    int macroblocks = mbWidth * mbHeight;
    sptr secondRow;
    sptr reference;
    sptr packed;
    sptr tags;
    sptr guard;
    uptr end;

    g_MovieStrWork->rowPixels[0] = base;
    secondRow = base + rowBytes;
    g_MovieStrWork->rowPixels[1] = secondRow;
    reference = secondRow + rowBytes;
    g_MovieStrWork->referenceFrame = reference;
    packed = (macroblocks * MOVIE_REFERENCE_BYTES) + reference;
    g_MovieStrWork->packedFrame = packed;
    tags = (macroblocks * MOVIE_PACKED_BYTES) + packed;
    g_MovieStrWork->uploadTags = tags;
    guard = tags + (((mbWidth * 6) + 5) << 4);
    g_MovieStrWork->guardWord = guard;
    *(s32 *)guard = MOVIE_GUARD_WORD;
    end = g_MovieStrWork->guardWord + sizeof(s32);
    if (g_MovieStrWork->dispMode == 0) {
        if (end > MOVIE_MEMORY_LAST) {
            movie_err(g_MovieAssertEndBelowWorkStart, g_MovieStrSrcFileName, 0x172 + MOVIE_ALLOC_LINE);
        }
    } else {
        if (end > MOVIE_MEMORY_LAST_WIDE) {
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
void mpegstrendsub(MovieStrWork *work, int drawing);

/* DEBT(ALIAS): the first part of PlayLoop must not share its address load with the rest; the second string must keep its own. Without the alias of the work 57 off, without the one of the string 7 */
extern MovieStrWork *g_MoviePlayWork __asm__("g_MovieStrWork");
extern char g_MoviePlayAssertEndAdrsMagic[] __asm__("g_MovieAssertEndAdrsMagic");

/* DEBT(REG): keep the address of the work out of s1/s2 and, in JP, s3. */
#ifdef FFX_TARGET_JP
#define MOVIE_RESERVE_REGS() __asm__("" : : : "$17", "$18", "$19")
#else
#define MOVIE_RESERVE_REGS() __asm__("" : : : "$17", "$18")
#endif

#define MOVIE_VOLUME 0x7F
#define MOVIE_FADE_OUT 9 /* pictures */

void MovieViewer_PlayLoop(void)
{
    int bytes;
    int playedBuffer;

    {
        enum {
            flagsBase = offsetof(MovieStrWork, group) & ~0x7FFF,
            modeOffset = offsetof(MovieStrWork, group) - flagsBase,
            hddOffset = offsetof(MovieStrWork, fromHdd) - flagsBase
        };
        register u32 farBase __asm__("$16") = flagsBase; /* DEBT(REG): keep the member base in s0; natural form 106 */

        hdd_rmode_get(*(s8 *)((u8 *)g_MovieStrWork + farBase + modeOffset));
        *(s8 *)((u8 *)g_MovieStrWork + farBase + hddOffset) = 0;
        if (g_HddMode != 0) {
            int useHdd = hdd_rmode_get(*(s8 *)((u8 *)g_MovieStrWork + farBase + modeOffset));
            MOVIE_RESERVE_REGS();
            if (useHdd != 0) {
                *(s8 *)((u8 *)g_MovieStrWork + farBase + hddOffset) = 1;
            }
        }
    }
    {
        int dead_a;
        int dead_b;

        __asm__("" : "=r"(dead_a), "=r"(dead_b) : "r"(g_MoviePlayWork), "r"(dead_a)); /* DEBT(ORDER): load the work address again before the loop; natural form 106 */
        g_CdSys.setStreamSpindle(TkGetFFXCofingAdrs()->movie);
    }
    MovieSetDolbyFromSaveOption();

    for (;;) {
        SndDataSendSync(1);
        MovieViewer_Start(g_MoviePlayWork->dataPath, g_MoviePlayWork->sizePath);
        g_MoviePlayWork->totalFrames = 0;
        while (g_MoviePlayWork->frameBytes[g_MoviePlayWork->totalFrames] != 0) {
            g_MoviePlayWork->totalFrames++;
        }
        SndSetStraightStreamDigitalMode(g_MoviePlayWork->dolby == 0);
        while (SndReportStandbyStatus(0) != 0) {
            movie_wait();
        }
        if (g_MoviePlayWork->dolby != 0) {
            null_ac3_data_ten(0x5A, g_MoviePlayWork);
        }
        g_MoviePlayWork->flags |= MOVIE_FLAG_PREPARED;
        while ((g_MoviePlayWork->flags & MOVIE_FLAG_HOLD_START) != 0 || g_MoviePlayWork->drawBuffer != 0) {
            if ((g_MoviePlayWork->flags & MOVIE_FLAG_CLOSE) != 0) {
                goto end_outer; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            movie_wait();
        }
        {
            MovieFrameHeader *hdr = (MovieFrameHeader *)g_MoviePlayWork->data;
            g_MoviePlayWork->mbWidth = hdr->mbWidth;
            g_MoviePlayWork->mbHeight = hdr->mbHeight;
            g_MoviePlayWork->keepUploadTags = hdr->keepUploadTags;
            g_MoviePlayWork->height = g_MoviePlayWork->mbHeight << 4;
            g_MoviePlayWork->width = g_MoviePlayWork->mbWidth << 4;
        }
        if (g_MoviePlayWork->width == 0x140) {
            g_MoviePlayWork->dispMode = 2;
            if (g_MoviePlayWork->height == 0x1A0) {
                g_MoviePlayWork->dispMode = 5;
            }
        }
        if (g_MoviePlayWork->width == 0x280) {
            g_MoviePlayWork->dispMode = 1;
            if (g_MoviePlayWork->height == 0x1A0) {
                g_MoviePlayWork->dispMode = 4;
            }
        }
        if (g_MoviePlayWork->dispMode != g_MoviePlayWork->appliedDispMode) {
            g_MoviePlayWork->appliedDispMode = g_MoviePlayWork->dispMode;
        }
        if (g_MoviePlayWork->width == 0x200 && g_MoviePlayWork->height == 0x1A0 && (g_MoviePlayWork->flags & MOVIE_FLAG_KEEP_MODE) == 0) {
            g_MoviePlayWork->appliedDispMode = g_MoviePlayWork->dispMode = 6;
        }
        MovieSetDispMode(g_MoviePlayWork->dispMode);
        SET_DISP_MODE(g_MoviePlayWork->dispMode);
        if (g_MoviePlayWork->dispMode != 0) {
            g_MoviePlayWork->bufferCount = 5;
        }
        MovieViewer_AllocBuffers();
        MovieViewer_ClutUpload();
        if (g_MoviePlayWork->dispMode != 0) {
            TOInitMovieMessage(g_MoviePlayWork->width, g_MoviePlayWork->height);
        }
        rcuiSceneInit();

        for (;;) {
            MovieViewer_PictureSetup();
            MOVIE_CALL(g_MoviePlayWork, MovieDecoder_runCommand);
            if (g_MoviePlayWork->frame < g_MoviePlayWork->totalFrames - MOVIE_FADE_OUT) {
                if (g_MoviePlayWork->fadeStep < 4) {
                    g_MoviePlayWork->fadeStep++;
                }
                g_MoviePlayWork->volume = (g_MoviePlayWork->fadeStep * MOVIE_VOLUME) / 4;
                if (g_MoviePlayWork->volume > MOVIE_VOLUME) {
                    g_MoviePlayWork->volume = MOVIE_VOLUME;
                }
            } else {
                g_MoviePlayWork->volume = ((g_MoviePlayWork->totalFrames - g_MoviePlayWork->frame) * MOVIE_VOLUME) / MOVIE_FADE_OUT;
                if (g_MoviePlayWork->volume > MOVIE_VOLUME) {
                    g_MoviePlayWork->volume = MOVIE_VOLUME;
                }
            }
            if (g_MoviePlayWork->volume != g_MoviePlayWork->sentVolume) {
                g_MoviePlayWork->sentVolume = g_MoviePlayWork->volume;
                SndSetStraightStreamVolumeDirect(g_MoviePlayWork->volume);
            }
            MovieViewer_FrameOutWithMessage();
            bytes = ((MovieSoundHeader *)g_MoviePlayWork->data)->payloadSize;
            bytes += sizeof(MovieSoundHeader);
            g_MoviePlayWork->data += bytes;
            MOVIE_CALL(g_MoviePlayWork, MovieViewer_CameraSetup);
            {
                int st = -1;
                if (g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] == MOVIE_BUFFER_READING) {
                    st = syncStrCheck(g_MoviePlayWork);
                    if (st == 0) {
                        g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] = MOVIE_BUFFER_READY;
                        g_MoviePlayWork->readBuffer = (g_MoviePlayWork->readBuffer + 1) % g_MoviePlayWork->bufferCount;
                    }
                }
                if (g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] == MOVIE_BUFFER_EMPTY) {
                    if (st == -1) {
                        st = syncStrCheck(g_MoviePlayWork);
                    }
                    if (st == 0) {
                        bytes = MovieTakeSizes(g_MoviePlayWork->readBuffer);
                        if (bytes != 0) {
                            MovieRead(g_MoviePlayWork->file, bytes, g_MoviePlayWork->buffers[g_MoviePlayWork->readBuffer], &g_MoviePlayWork->bufferOffset[g_MoviePlayWork->readBuffer], g_MoviePlayWork);
                            g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] = MOVIE_BUFFER_READING;
                        }
                    }
                }
            }
            g_MoviePlayWork->frame++;
            if (g_MoviePlayWork->bufferFirstFrame[g_MoviePlayWork->playBuffer] == g_MoviePlayWork->frame) {
                if (g_MoviePlayWork->bufferFirstFrame[g_MoviePlayWork->playBuffer] == g_MoviePlayWork->framesRead) {
                    g_MoviePlayWork->flags |= MOVIE_FLAG_LAST_PICTURE;
                    MovieResetCameraMatrix();
                    if ((g_MoviePlayWork->flags & MOVIE_FLAG_KEEP_LAST) != 0) {
                        audioStop(g_MoviePlayWork);
                        movie_wait();
                        while ((g_MoviePlayWork->flags & MOVIE_FLAG_CLOSE) == 0) {
                            MovieViewer_FrameOutWithMessage();
                            movie_wait();
                        }
                    }
                    break;
                }
#ifdef FFX_TARGET_JP
                /* JP advances the reader only when the current buffer was not ready. */
                if (g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] != MOVIE_BUFFER_READY) {
                    if (g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] == MOVIE_BUFFER_EMPTY) {
                        bytes = MovieTakeSizes(g_MoviePlayWork->playBuffer);
                        if (bytes != 0) {
                            if (syncStrCheck(g_MoviePlayWork) != 0) {
                                syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                            }
                            MovieRead(g_MoviePlayWork->file, bytes, g_MoviePlayWork->buffers[g_MoviePlayWork->playBuffer], &g_MoviePlayWork->bufferOffset[g_MoviePlayWork->playBuffer], g_MoviePlayWork);
                            syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                            g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] = MOVIE_BUFFER_READY;
                        }
                    } else {
                        syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                        g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] = MOVIE_BUFFER_READY;
                    }
                    if (g_MoviePlayWork->readBuffer == g_MoviePlayWork->playBuffer) {
                        g_MoviePlayWork->readBuffer = (g_MoviePlayWork->readBuffer + 1) % g_MoviePlayWork->bufferCount;
                    }
                }
#else
                switch (g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer]) {
                case MOVIE_BUFFER_EMPTY:
                    bytes = MovieTakeSizes(g_MoviePlayWork->playBuffer);
                    if (bytes != 0) {
                        if (syncStrCheck(g_MoviePlayWork) != 0) {
                            syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                        }
                        MovieRead(g_MoviePlayWork->file, bytes, g_MoviePlayWork->buffers[g_MoviePlayWork->playBuffer], &g_MoviePlayWork->bufferOffset[g_MoviePlayWork->playBuffer], g_MoviePlayWork);
                        syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                        g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] = MOVIE_BUFFER_READY;
                    }
                    break;
                case MOVIE_BUFFER_READING:
                    syncStrPcSelect(g_MoviePlayWork->file, 1, g_MoviePlayWork);
                    g_MoviePlayWork->bufferState[g_MoviePlayWork->playBuffer] = MOVIE_BUFFER_READY;
                    break;
                case MOVIE_BUFFER_READY:
                    break;
                }
                if (g_MoviePlayWork->readBuffer == g_MoviePlayWork->playBuffer) {
                    g_MoviePlayWork->readBuffer = (g_MoviePlayWork->readBuffer + 1) % g_MoviePlayWork->bufferCount;
                }
#endif
                FlushCache(0);
                g_MoviePlayWork->data = g_MoviePlayWork->buffers[g_MoviePlayWork->playBuffer] + g_MoviePlayWork->bufferOffset[g_MoviePlayWork->playBuffer];
                playedBuffer = g_MoviePlayWork->playBuffer - 1;
                if (playedBuffer < 0) {
                    playedBuffer = g_MoviePlayWork->bufferCount - 1;
                }
                g_MoviePlayWork->bufferState[playedBuffer] = MOVIE_BUFFER_EMPTY;
                g_MoviePlayWork->playBuffer = (g_MoviePlayWork->playBuffer + 1) % g_MoviePlayWork->bufferCount;
#ifndef FFX_TARGET_JP
                if (g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] == MOVIE_BUFFER_EMPTY && syncStrCheck(g_MoviePlayWork) == 0) {
                    bytes = MovieTakeSizes(g_MoviePlayWork->readBuffer);
                    if (bytes != 0) {
                        MovieRead(g_MoviePlayWork->file, bytes, g_MoviePlayWork->buffers[g_MoviePlayWork->readBuffer], &g_MoviePlayWork->bufferOffset[g_MoviePlayWork->readBuffer], g_MoviePlayWork);
                        g_MoviePlayWork->bufferState[g_MoviePlayWork->readBuffer] = MOVIE_BUFFER_READING;
                    }
                }
#endif
            }
#ifndef FFX_TARGET_JP
            playedBuffer = g_MoviePlayWork->playBuffer - 1;
            if (playedBuffer < 0) {
                playedBuffer = g_MoviePlayWork->bufferCount - 1;
            }
            if (g_MoviePlayWork->bufferState[playedBuffer] != MOVIE_BUFFER_READY) {
                BREAK();
            }
#endif
            g_MoviePlayWork->flags |= MOVIE_FLAG_PLAYING;
            if ((g_MoviePlayWork->flags & (MOVIE_FLAG_PAUSE_REQUEST | MOVIE_FLAG_PAUSED)) != 0) {
                g_MoviePlayWork->flags = (g_MoviePlayWork->flags | MOVIE_FLAG_PAUSED) & ~MOVIE_FLAG_PAUSE_REQUEST;
                audioStop(g_MoviePlayWork);
                movie_wait();
                while ((g_MoviePlayWork->flags & MOVIE_FLAG_PAUSED) != 0) {
                    if ((g_MoviePlayWork->flags & MOVIE_FLAG_CLOSE) != 0) {
                        break;
                    }
                    MovieViewer_FrameOutWithMessage();
                    movie_wait();
                }
            } else {
                AudioStartOnce(g_MoviePlayWork);
                movie_wait();
            }
            if (*(s32 *)g_MoviePlayWork->guardWord != MOVIE_GUARD_WORD) {
                movie_err(g_MovieAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2C5 + MOVIE_PLAY_LINE);
            }
            if ((g_MoviePlayWork->flags & MOVIE_FLAG_CLOSE) != 0) {
                break;
            }
        }
    end_outer:
        mpegstrendsub(g_MoviePlayWork, 1);
        if ((g_MoviePlayWork->flags & MOVIE_FLAG_CLOSE) != 0) {
            break;
        }
        if ((g_MoviePlayWork->flags & MOVIE_FLAG_LOOP) == 0) {
            break;
        }
        MovieViewer_Init(g_MoviePlayWork, 0, 0, g_MoviePlayWork->dispMode);
        g_MoviePlayWork->flags |= MOVIE_FLAG_LOOP;
    }

    MovieResetCameraMatrix();
    while (1) {
        MovieViewer_FrameOutWithMessage();
        if (g_MoviePlayWork->drawBuffer != 0) {
            break;
        }
        movie_wait();
    }
    g_MoviePlayWork->pictureReady = 0;
    if (*(s32 *)g_MoviePlayWork->guardWord != MOVIE_GUARD_WORD) {
#ifdef FFX_TARGET_JP
        movie_err(g_MovieAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2DF + MOVIE_PLAY_LINE);
#else
        movie_err(g_MoviePlayAssertEndAdrsMagic, g_MovieStrSrcFileName, 0x2DF + MOVIE_PLAY_LINE);
#endif
    }
    SET_DISP_MODE(0);
    MovieSetDispMode(0);
    MovieEndMessageAndCamera();
    MOVIE_RESERVE_REGS();
    g_MoviePlayWork->flags |= MOVIE_FLAG_FINISHED;
    while (1) {
        task_wait(1);
    }
}

void MovieFrameWait(int drawing) {
    if (drawing == 0) {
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

void mpegstrendsub(MovieStrWork *work, int drawing)
{
    int status;

    if (work == 0) {
        return;
    }
    audioStop(work);
    if (work->file >= 0) {
        if (work->fromHdd != 0) {
            while (syncStrCheckPC_HDD(work) != 0) {
                MovieFrameWait(drawing);
            }
            func_206C630(work->file);
        } else if (g_MovieStrWork->fromDisc != 0) {
            while ((status = syncStrCheck(work)) != 0) {
                if (status != -1) {
                    sa_read_flag_init();
                    status = CdOpenCheck_sub(drawing);
                    if (status == 0) {
                        break;
                    }
                    if (status == 1) {
                        break;
                    }
                    if (status == 10) {
                        break;
                    }
                }
                MovieFrameWait(drawing);
            }
        } else {
            while (syncStrCheck(work) != 0) {
                MovieFrameWait(drawing);
            }
            func_206C630(work->file);
        }
        work->file = -1;
    }
    if (work->dolby != 0) {
        SndSetStraightStreamDigitalMode(1);
        while (1) {
            if (drawing == 0) {
                TkSndUpdate2();
            }
            if (SndReportStandbyStatus(0) == 0) {
                break;
            }
            MovieFrameWait(drawing);
        }
        work->dolby = 0;
    }
}


/* The stack trampoline leaves the decoder result in v0. */
extern int runMovieDecoder(void *stack, int size, int (*decode)(void *), void *arg)
    __asm__("SaCallOnStack");
int MovieViewer_IntraDecode(void *arg);
int MovieViewer_PredictedDecode(void *arg);

void MovieViewer_PictureSetup(void)
{
    MovieStrWork *work = g_MovieStrWork;
    MovieFrameHeader *hdr = (MovieFrameHeader *)work->data;

    work->mbWidth = hdr->mbWidth;
    work->mbHeight = hdr->mbHeight;
    work->width = work->mbWidth << 4;
    work->height = work->mbHeight << 4;
    if (work->width == 0x200 && work->height == 0x1A0) {
        if ((work->flags & MOVIE_FLAG_KEEP_MODE) != 0) {
            work->dispMode = 0;
        } else {
            work->dispMode = 6;
        }
    }
    if (g_MovieStrWork->width == 0x140) {
        g_MovieStrWork->dispMode = 2;
        if (g_MovieStrWork->height == 0x1A0) {
            g_MovieStrWork->dispMode = 5;
        }
    }
    if (g_MovieStrWork->width == 0x280) {
        g_MovieStrWork->dispMode = 1;
        if (g_MovieStrWork->height == 0x1A0) {
            g_MovieStrWork->dispMode = 4;
        }
    }
    if (g_MovieStrWork->dispMode != g_MovieStrWork->appliedDispMode) {
        g_MovieStrWork->appliedDispMode = g_MovieStrWork->dispMode;
        SET_DISP_MODE(g_MovieStrWork->dispMode);
        MovieSetDispMode(g_MovieStrWork->dispMode);
        EE_PROTO(int (*)(void), TOMovieMessageEnd)();
        TOInitMovieMessage(g_MovieStrWork->width, g_MovieStrWork->height);
        MovieViewer_AllocBuffers();
    }
    IpuInitBlockPointers();
    IPU_CTRL = IPU_CTRL_RESET;
    if (((MovieFrameHeader *)g_MovieStrWork->data)->predicted == 0) {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_IntraDecode, 0);
    } else {
        runMovieDecoder(g_MovieDecodeWork->decoderStack, sizeof(g_MovieDecodeWork->decoderStack), MovieViewer_PredictedDecode, 0);
    }
    g_MovieStrWork->pictureReady = 1;
}

void TexAnim_LoadImage101(sptr addr, int size);
void loadImage(void *dst, int size);
extern void IpuBuildUploadChain(uptr chain, uptr data, int x0, int y0, int w, int h, int bufferWidth, int tbp, int stepRows, int output16, int output32);
extern void GsGifDmaStartChain(sptr tag);

void MovieViewer_FrameOut(void)
{
    int started = 0;
    int row_buf = 0;
    int ready_buf = 1;
    int total;
    int output16;
    int output32;
    int dither;
    int y_off;
    int row;
    u32 cmd;

    total = g_MovieStrWork->mbWidth * g_MovieStrWork->mbHeight * MOVIE_PACKED_BYTES;
    output16 = g_MovieStrWork->output16;
    output32 = g_MovieStrWork->output32;
    if (output16 == 0) {
        dither = 0;
    } else {
        dither = g_MovieStrWork->dither;
    }
    y_off = g_MovieStrWork->offsetY;
    if (g_MovieStrWork->dispMode == 0) {
        y_off += 0 / g_MovieStrWork->width;
    }
    if (g_MovieStrWork->singleBuffer == 0 && g_MovieStrWork->drawBuffer == 0) {
        y_off += g_MovieStrWork->height;
    }

    sceGsSyncPath(0, 0);
    TexAnim_LoadImage101(g_MovieStrWork->packedFrame, total);

    for (row = 0; row < g_MovieStrWork->mbHeight; row++) {
        loadImage((void *)g_MovieStrWork->rowPixels[row_buf], g_MovieStrWork->mbWidth << 10);
        cmd = (dither << IPU_DITHER_SHIFT) | IPU_CSC;
        IPU_CMD = (output16 << IPU_OUTPUT16_SHIFT) | g_MovieStrWork->mbWidth | cmd;
        if (started != 0) {
            if (g_MovieStrWork->keepUploadTags == 0) {
                IpuBuildUploadChain(g_MovieStrWork->uploadTags, g_MovieStrWork->rowPixels[ready_buf], 0, (row - 1) * 16 + y_off, g_MovieStrWork->mbWidth * 16, 16,
                                    g_MovieStrWork->width, 0, 0, output16, output32);
            }
            sceGsSyncPath(0, 0);
            GsGifDmaStartChain(g_MovieStrWork->uploadTags);
        }
        ready_buf ^= 1;
        row_buf ^= 1;
        started = 1;
        while (IPU_BUSY)
            ;
        while (DMA_BUSY(D3_CHCR))
            ;
    }
    if (g_MovieStrWork->keepUploadTags == 0) {
        IpuBuildUploadChain(g_MovieStrWork->uploadTags, g_MovieStrWork->rowPixels[ready_buf], 0, (row - 1) * 16 + y_off, g_MovieStrWork->mbWidth * 16, 16,
                            g_MovieStrWork->width, 0, 0, output16, output32);
    }
    sceGsSyncPath(0, 0);
    GsGifDmaStartChain(g_MovieStrWork->uploadTags);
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

    sprintf(buf, g_MovieDbgFmtFrame, p->frame, p->totalFrames);
    MovieDebug_PrintStub(0x20, 0x20, buf);
    v = Sg_GetFukaTotal(0);
    sprintf(buf, g_MovieDbgFmtFuka, v);
    MovieDebug_PrintStub(0x20, 0x36, buf);
}

void MovieViewer_FrameOut(void);

void MovieViewer_FrameOutWithMessage(void)
{
    if (g_MovieStrWork->pictureReady == 0) {
        return;
    }
#ifndef FFX_TARGET_JP
    if (FFXGetVideoMode() != 0) {
        while ((TkGetGsRegisterCSR() & 0x2000) == 0) {
            TkSyncV(0);
        }
    }
#endif
    IPU_CTRL = IPU_CTRL_RESET;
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
void MovieViewer_BlockStep(int mb, int mvx, int mvy, int type);
void SaMovFillBlackMacroblock(void *p);

static inline int mov_ipu_not_eof(void)
{
    u32 startCode;
    if (((IPU_CTRL >> IPU_CTRL_ERROR) & 1) != 0) {
        return 0;
    }
    startCode = (IPU_CTRL >> IPU_CTRL_START_CODE) & 1;
    return startCode ^ 1;
}

int MovieViewer_IntraDecode(void *arg)
{
    MovieFrameHeader *hdr = (MovieFrameHeader *)g_MovieStrWork->data;
    int sz = hdr->payloadSize;
    /* fields of IPU_CTRL: intra DC precision, quantiser scale type, and (alternateScan) alternate scan */
#ifdef MOVIE_EARLY
    u32 idp = 0;
    u32 qst = hdr->quantType;
#else
    u32 idp = hdr->quantType >> 1;
    u32 qst = hdr->quantType & 1;
#endif
    u32 ctrl = hdr->alternateScan << IPU_CTRL_SCAN_SHIFT;
    u32 quant;
    u32 v;
    int idx;
    int mb;

    ctrl += (qst << IPU_CTRL_SCALE_TYPE_SHIFT) + (idp << IPU_CTRL_DC_PRECISION_SHIFT);
    quant = hdr->quantIntra << IPU_QUANT_SHIFT;
    IPU_CTRL = ctrl + (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
    v = IPU_CTRL | IPU_CTRL_RESET;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    g_MovieStrWork->data += sizeof(MovieFrameHeader);
    TexAnim_LoadImage101((sptr)g_MovieStrWork->data, sz);
    idx = -1;
    mb = 0;
    do {
        idx++;
        IPU_CMD = IPU_VDEC_MACROBLOCK;
        while (IPU_BUSY)
            ;
        loadImage(g_MovieDecodeWork->decoded, MOVIE_REFERENCE_BYTES);
        IPU_CTRL = ctrl + (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
        IPU_CMD = quant | (mb == 0 ? IPU_BDEC | IPU_BDEC_INTRA | IPU_BDEC_RESET_DC : IPU_BDEC | IPU_BDEC_INTRA);
        mb++;
        while (IPU_BUSY)
            ;
        while (DMA_BUSY(D3_CHCR))
            ;
        TexAnim_LoadImageRegs(g_MovieStrWork->referenceFrame + idx * MOVIE_REFERENCE_BYTES, g_MovieDecodeWork->decoded, MOVIE_REFERENCE_BYTES);
        while (DMA_BUSY(D8_CHCR))
            ;
        MovieViewer_BlockStep(idx, 0, 0, MOVIE_MB_INTRA);
        while (DMA_BUSY(D8_CHCR))
            ;
    } while (mov_ipu_not_eof());
    D4_CHCR = 0;
    v = IPU_CTRL | IPU_CTRL_RESET;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    while (DMA_BUSY(D4_CHCR))
        ;
    g_MovieStrWork->data += sz;
    return 0;
}

void IpuLoadMacroblock(int idx, int mvx, int mvy);
void MovieViewer_BlockStep(int idx, int mvx, int mvy, int type);

/* Decodes one motion code from the IPU input (command VDEC with the motion code table) and returns the result register,
 * whose low 16 bits are the signed code. */
static inline int mov_ipu_motion_code(void)
{
    IPU_CMD = IPU_VDEC_MOTION_CODE;
    while (IPU_BUSY)
        ;
    return IPU_CMD;
}

int MovieViewer_PredictedDecode(void *arg)
{
    MovieFrameHeader *hdr = (MovieFrameHeader *)g_MovieStrWork->data;
    u32 ctrl;
    u32 quant;  /* quantiser step of the intra blocks */
    u32 quantP; /* quantiser step of the blocks with motion */
    int sz;
    /* fields of IPU_CTRL: intra DC precision, quantiser scale type, and (alternateScan) alternate scan */
    u32 idp;
    u32 qst;
    u32 v;
    int idx;
    int first; /* reset the DC prediction */
    int type; /* MOVIE_MB_* */
    s16 mvx;
    s16 mvy;

    sz = hdr->payloadSize;
    quant = hdr->quantIntra;
    quantP = hdr->quantPredicted;
#ifdef MOVIE_EARLY
    /* Early P-frames use quantType directly and leave intra DC precision at zero. */
    idp = 0;
    qst = hdr->quantType;
#else
    idp = hdr->quantType >> 1;
    qst = hdr->quantType & 1;
#endif
    ctrl = hdr->alternateScan << IPU_CTRL_SCAN_SHIFT;
    ctrl += (qst << IPU_CTRL_SCALE_TYPE_SHIFT) + (idp << IPU_CTRL_DC_PRECISION_SHIFT);
    first = 1;
    IPU_CTRL = ctrl + (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
    v = IPU_CTRL | IPU_CTRL_RESET;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    g_MovieStrWork->data += sizeof(MovieFrameHeader);
    TexAnim_LoadImage101((sptr)g_MovieStrWork->data, sz);
    mvx = 0;
    mvy = 0;
    idx = -1;
    while (1) {
        IPU_CMD = IPU_VDEC_MACROBLOCK;
        idx++;
        while (IPU_BUSY)
            ;
        type = IPU_CMD & 0xFFFF;
        if (type == MOVIE_MB_END) {
            break;
        }
        do {
            IPU_CMD = IPU_VDEC_MACROBLOCK;
            while (IPU_BUSY)
                ;
        } while ((IPU_CMD & 0xFFFF) == IPU_MACROBLOCK_ESCAPE);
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
        case MOVIE_MB_MOTION_DIFFERENCE:
            loadImage(g_MovieDecodeWork->decoded, MOVIE_REFERENCE_BYTES);
            IPU_CTRL = ctrl + IPU_CTRL_I_PICTURE;
            IPU_CMD = IPU_BDEC | (quantP << IPU_QUANT_SHIFT);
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
        case MOVIE_MB_INTRA:
            loadImage(g_MovieDecodeWork->decoded, MOVIE_REFERENCE_BYTES);
            IPU_CTRL = ctrl + (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
            IPU_CMD = IPU_BDEC | IPU_BDEC_INTRA | (first << 26) | (quant << IPU_QUANT_SHIFT);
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
        case MOVIE_MB_MOTION:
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
    v = IPU_CTRL | IPU_CTRL_RESET;
    IPU_CTRL = v + ctrl;
    while (IPU_BUSY)
        ;
    while (DMA_BUSY(D4_CHCR))
        ;
    while (DMA_BUSY(D8_CHCR))
        ;
    g_MovieStrWork->data += sz;
    return 0;
}


void MovieViewer_Audio(void)
{
    MovieStrWork *s = g_MovieStrWork;

    switch (s->soundTrack) {
    case 0:
        AudioDecodeBlocks(s->data + sizeof(MovieSoundHeader), s->decodedPcm, 0, s);
        break;
    case 1:
        AudioDecodeBlocks(s->data + sizeof(MovieSoundHeader), s->decodedPcm, s->data + sizeof(MovieSoundHeader) + MOVIE_ADPCM_BYTES, s);
        break;
    }
}

void MovieViewer_AudioMixHalves(void)
{
    MovieStrWork *s = g_MovieStrWork;

    switch (s->soundTrack) {
    case 0:
        AudioMixHalves((s16 *)(s->data + sizeof(MovieSoundHeader)), 0, s);
        break;
    case 1:
        AudioMixHalves((s16 *)(s->data + 0x10), s->data + (MOVIE_PCM_BYTES(s) + 0x10), s);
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
    u8 *p = s->data;
    u32 codec = ((MovieSoundHeader *)p)->codec;
    int half;
    void *ac3;

    switch (codec) {
    case 0:
        break;
    case MOVIE_SOUND_DELTA: {
        int codedBytes = ((MovieSoundHeader *)p)->codedBytes;
        ac3 = 0;
        switch (s->soundTrack) {
        case 0:
            ac3 = 0;
            break;
        case 1:
            ac3 = p + ((((codedBytes + 15) / 16) * 16) + sizeof(MovieSoundHeader));
            break;
        }
        AudioDeltaDecode(g_MovieStrWork->data + sizeof(MovieSoundHeader), g_MovieStrWork->decodedPcm, codedBytes, ac3, g_MovieStrWork);
        break;
    }
    case MOVIE_SOUND_PACKED:
    case MOVIE_SOUND_PACKED2: {
        int codedBytes = ((MovieSoundHeader *)p)->codedBytes;
        ac3 = 0;
        switch (s->soundTrack) {
        case 0:
            ac3 = 0;
            break;
        case 1:
            ac3 = (p + (((MovieSoundHeader *)p)->payloadSize + sizeof(MovieSoundHeader))) - ((MovieSoundHeader *)p)->ac3Bytes;
            break;
        }
        AudioSaDecode(g_MovieStrWork->data + sizeof(MovieSoundHeader), g_MovieStrWork->decodedPcm, codedBytes, ac3, g_MovieStrWork);
        break;
    }
    case MOVIE_ADPCM_BYTES:
        AudioDecodeBlocks(p + sizeof(MovieSoundHeader), s->decodedPcm, 0, s);
        break;
    case 2 * MOVIE_ADPCM_BYTES:
        AudioDecodeBlocks(p + s->soundTrack * MOVIE_ADPCM_BYTES + sizeof(MovieSoundHeader), s->decodedPcm, 0, s);
        break;
#ifndef FFX_TARGET_JP
    case 2 * MOVIE_PCM_60HZ_BYTES:
        AudioMixHalves((s16 *)(p + (s->soundTrack * MOVIE_PCM_BYTES(s) + sizeof(MovieSoundHeader))), 0, s);
        break;
    case MOVIE_PCM_50HZ_BYTES:
    case MOVIE_PCM_60HZ_BYTES:
        AudioMixHalves((s16 *)(p + sizeof(MovieSoundHeader)), 0, s);
        break;
#else
    case MOVIE_PCM_60HZ_BYTES:
        AudioMixHalves((s16 *)(p + sizeof(MovieSoundHeader)), 0, s);
        break;
    case 2 * MOVIE_PCM_60HZ_BYTES:
        AudioMixHalves((s16 *)(p + (s->soundTrack * MOVIE_PCM_BYTES(s) + sizeof(MovieSoundHeader))), 0, s);
        break;
#endif
    case MOVIE_PCM_60HZ_BYTES + MOVIE_AC3_BYTES:
    case MOVIE_PCM_60HZ_BYTES + MOVIE_AC3_SHORT_BYTES:
        MovieViewer_AudioMixHalves();
        break;
    case MOVIE_ADPCM_BYTES + MOVIE_AC3_SHORT_BYTES:
    case MOVIE_ADPCM_BYTES + MOVIE_AC3_BYTES:
        MovieViewer_Audio();
        break;
    }

    if (codec == 0) {
        if (g_MovieStrWork->soundOff == 0
            && (g_MovieStrWork->pendingPcm[0] != 0 || g_MovieStrWork->pendingPcm[1] != 0)
            && SqsStraightStreamingDataEnableStatus() != 0) {
            alreadyStarted_inc(g_MovieStrWork);
            half = 0;
            if (g_MovieStrWork->pendingBlock[0] == -1) {
                half = 1;
            } else if (g_MovieStrWork->pendingBlock[1] < g_MovieStrWork->pendingBlock[0] && g_MovieStrWork->pendingBlock[1] >= 0) {
                half = 1;
            }
            if (g_MovieStrWork->dolby != 0 && g_MovieStrWork->pendingAc3[half] != 0) {
                ac3 = &g_MovieStrWork->waitingAc3[half];
            } else {
                ac3 = 0;
            }
            SndDataSendStraightStream_sub(g_MovieStrWork->waitingPcm[half], ac3, 0, g_MovieStrWork->pendingBlock[half], g_MovieStrWork);
            SndDataSendSync(1);
            g_MovieStrWork->pendingPcm[half] = 0;
            g_MovieStrWork->pendingAc3[half] = 0;
            g_MovieStrWork->pendingBlock[half] = -1;
        }
    } else {
        g_MovieStrWork->soundBlock++;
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
        if (s2->soundStarted != 0 && s2->stream.status.missedHalf != 0) {
            s2->underrunErrors++;
        }
    }
#ifdef MOVIE_EARLY
    TODebugGetPadPrintFlag();
    __asm__ volatile (""); /* DEBT(ORDER): keep the normal return after the debug query */
#elif defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
    if (TODebugGetPadPrintFlag()) {
        int y = 182;
        if (g_MovieStrWork->orderErrors) {
            TODapsSetPos(32, y);
            TODapsPrintf("db err=%d", g_MovieStrWork->orderErrors);
            y += 16;
        }
        if (g_MovieStrWork->overflowErrors) {
            TODapsSetPos(32, y);
            TODapsPrintf("uruu buff err=%d", g_MovieStrWork->overflowErrors);
            y += 16;
        }
        if (g_MovieStrWork->underrunErrors) {
            register MovieStrWork *work __asm__("$3");
            TODapsSetPos(32, y);
            work = g_MovieStrWork;
            __asm__("" : "+r"(work)); /* DEBT(REG): ee-gcc otherwise uses v0 for the final counter */
            TODapsPrintf("sound buff err=%d", work->underrunErrors);
            y += 16;
        }
    }
#endif
}

void IpuLoadMacroblock(int mb, int dx, int dy)
{
    int w = g_MovieStrWork->mbWidth;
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
    GsSetFrameRegs(g_MovieDecodeWork->reference[0], g_MovieStrWork->referenceFrame + ref_mb * MOVIE_REFERENCE_BYTES, 2 * MOVIE_REFERENCE_BYTES);
    while ((D8_CHCR >> 9) & 1) {
    }
    GsSetFrameRegs(g_MovieDecodeWork->reference[2], g_MovieStrWork->referenceFrame + (ref_mb + g_MovieStrWork->mbWidth) * MOVIE_REFERENCE_BYTES, 2 * MOVIE_REFERENCE_BYTES);
    if (px < 0 || px > g_MovieStrWork->width - 16 || py < 0 || py > g_MovieStrWork->height - 16) {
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
        if (px > g_MovieStrWork->width - 16) {
            mask[1] = 1;
            mask[3] = 1;
        }
        if (py > g_MovieStrWork->height - 16) {
            mask[2] = 1;
            mask[3] = 1;
        }
        if (px >= g_MovieStrWork->width) {
            mask[0] = 1;
            mask[2] = 1;
        }
        if (py >= g_MovieStrWork->height) {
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

void MovieViewer_BlockStep(int mb, int mvx, int mvy, int type)
{
    if (type == MOVIE_MB_INTRA) {
        SaMovPackDecodedToU8(g_MovieDecodeWork, mvx);
    }
    if (type == MOVIE_MB_MOTION) {
        SaMovClearMacroblock(g_MovieDecodeWork->decoded);
    }
    if (type & 1) {
        mvx %= 16;
        mvy %= 16;
        if (mvx < 0) {
            mvx += 16;
        }
        if (mvy < 0) {
            mvy += 16;
        }
        g_MovieDecodeWork->motionX = mvx;
        g_MovieDecodeWork->motionY = mvy;
        SaMovAddMotionPrediction(g_MovieDecodeWork);
    }
    TexAnim_LoadImageRegs(g_MovieStrWork->packedFrame + mb * MOVIE_PACKED_BYTES, g_MovieDecodeWork->output, MOVIE_PACKED_BYTES);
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
    D4_CHCR = DMA_CHCR_STR | DMA_CHCR_DIR;
}

void loadImage(void *dst, int size)
{
    sptr addr = (sptr)dst;
    if ((uptr)addr > 0x6FFFFFFFU) {
        addr -= (int)0x80000000;
    }
    D3_MADR = addr;
    D3_QWC = size / 16;
    D3_CHCR = DMA_CHCR_STR;
}

void GsSetFrameRegs(void *dst, sptr src, int size)
{
    D_SQWC = 0xFF0000;
    D_CTRL &= 0x7CF;
    D9_MADR = src;
    D9_SADR = (u32)(uptr)dst;
    D9_QWC = size / 16;
    D9_CHCR = DMA_CHCR_STR | DMA_CHCR_DIR;
}

void TexAnim_LoadImageRegs(sptr dst, const void *src, int size)
{
    D_SQWC = 0xFF0000;
    D_CTRL &= 0x7CF;
    D8_MADR = dst;
    D8_SADR = (u32)(uptr)src;
    D8_QWC = size / 16;
    D8_CHCR = DMA_CHCR_STR;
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
    w->sampleLimit[0] = 0x7F007F007F007F00;
    w->sampleLimit[1] = 0x7F007F007F007F00;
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
    IPU_CMD = IPU_SETIQ_INTRA;
    while (DMA_BUSY(D3_CHCR)) {
    }
    while (IPU_BUSY) {
    }
    TexAnim_LoadImage101((sptr)g_MovieStrWork->quantMatrix[1], 0x40);
    IPU_CMD = IPU_SETIQ_NON_INTRA;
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

void MovieViewer_Start(char *dataPath, char *sizePath)
{
    int i;
    int bytes;

    if (g_MovieStrWork->fromDisc != 0) {
        if (g_MovieStrWork->fromHdd == 0) {
            MovieCdRead(g_MovieStrWork->sizeSector, g_MovieStrWork->sizeBytes, g_MovieStrWork->quantFile[0], g_MovieStrWork);
        } else {
            g_MovieStrWork->file = movie_hdd_file_open(g_MovieStrWork->group, g_MovieStrWork->sizeSector);
            if (g_MovieStrWork->file < 0) {
                movie_err(g_MovieAssertHddFdValid, g_MovieStrSrcFileName, 0x86D + MOVIE_VIEWER_LINE);
            }
            MovieCdRead(g_MovieStrWork->sizeSector, g_MovieStrWork->sizeBytes, g_MovieStrWork->quantFile[0], g_MovieStrWork);
            sceClose(g_MovieStrWork->file);
            g_MovieStrWork->file = -1;
        }
    } else {
        func_206C550(sizePath, g_MovieStrWork->quantFile[0], g_MovieStrWork);
    }
    FlushCache(0);
    for (i = 0; i < 0x40; i++) {
        g_MovClutBufA[i] = g_MovieStrWork->quantFile[0][i];
        g_MovClutBufB[i] = g_MovieStrWork->quantFile[1][i];
    }
    FlushCache(0);
    if (g_MovieStrWork->fromDisc != 0) {
        g_MovieStrWork->file = movieOpenCd(g_MovieStrWork);
    } else {
        g_MovieStrWork->file = func_206C610(dataPath, g_MovieStrWork);
    }
    if (g_MovieStrWork->file < 0) {
        while (1) {
            movie_wait();
        }
    }
    bytes = MovieTakeSizes(g_MovieStrWork->playBuffer);
    MovieRead(g_MovieStrWork->file, bytes, g_MovieStrWork->buffers[g_MovieStrWork->playBuffer], &g_MovieStrWork->bufferOffset[g_MovieStrWork->playBuffer], g_MovieStrWork);
    syncStrPcSelect(g_MovieStrWork->file, 0, g_MovieStrWork);
    g_MovieStrWork->bufferState[g_MovieStrWork->playBuffer] = MOVIE_BUFFER_READY;
    g_MovieStrWork->data = g_MovieStrWork->buffers[g_MovieStrWork->playBuffer];
    g_MovieStrWork->playBuffer = (g_MovieStrWork->playBuffer + 1) % g_MovieStrWork->bufferCount;
    g_MovieStrWork->bufferState[g_MovieStrWork->playBuffer] = MOVIE_BUFFER_READING;
    FlushCache(0);
    bytes = MovieTakeSizes(g_MovieStrWork->playBuffer);
    if (g_MovieStrWork->bufferFirstFrame[g_MovieStrWork->playBuffer] != g_MovieStrWork->framesRead) {
        MovieRead(g_MovieStrWork->file, bytes, g_MovieStrWork->buffers[g_MovieStrWork->playBuffer], &g_MovieStrWork->bufferOffset[g_MovieStrWork->playBuffer], g_MovieStrWork);
    }
    g_MovieStrWork->readBuffer = g_MovieStrWork->playBuffer;
}



void MovieViewer_Init(MovieStrWork *work, int w, int h, int dispMode)
{
    int i;

    g_MovieStrWork = work;
    if (w != 0 || h != 0) {
        g_MovieStrWork->mbWidth = w / 16;
        g_MovieStrWork->mbHeight = h / 16;
        g_MovieStrWork->width = w;
        g_MovieStrWork->height = h;
    }
    g_MovieStrWork->totalFrames = 0xFFFF;
    g_MovieStrWork->unused506D8 = 0x7F;
    g_MovieStrWork->keepUploadTags = 0;
    g_MovieStrWork->drawBuffer = 0;
    g_MovieStrWork->frame = 0;
    g_MovieStrWork->lastFrame = 0;
    g_MovieStrWork->stalledUpdates = 0;
    g_MovieStrWork->unused50538 = 0;
    g_MovieStrWork->playBuffer = 0;
    g_MovieStrWork->readBuffer = 0;
    g_MovieStrWork->fadeStep = 0;
    g_MovieStrWork->volume = 0;
    g_MovieStrWork->sentVolume = -1;
    g_MovieStrWork->unused505A0 = 0;
    g_MovieStrWork->unused505A4 = 0;
    g_MovieStrWork->unused505A8 = 0;
    g_MovieStrWork->unused505AC = 0;
    g_MovieStrWork->flags = 2;
    g_MovieStrWork->unused506C4 = 0;
    g_MovieStrWork->soundTrack = 0;
    g_MovieStrWork->pictureReady = 0;
    g_MovieStrWork->file = -1;
    g_MovieStrWork->dispMode = 0;
    g_MovieStrWork->appliedDispMode = -1;
    g_MovieStrWork->output16 = 0;
    g_MovieStrWork->offsetY = 0;
    g_MovieStrWork->dither = 0;
    g_MovieStrWork->singleBuffer = 0;
    g_MovieStrWork->soundStarted = 0;
    g_MovieStrWork->dolby = 0;
    g_MovieStrWork->mono = 0;
    g_MovieStrWork->unused5071C = 0;
    g_MovieStrWork->unused5070C = 0;
    g_MovieStrWork->unused50710 = 0;
    g_MovieStrWork->pendingPcm[0] = 0;
    g_MovieStrWork->pendingPcm[1] = 0;
    g_MovieStrWork->pendingAc3[0] = 0;
    g_MovieStrWork->pendingAc3[1] = 0;
    g_MovieStrWork->soundOff = 0;
    g_MovieStrWork->soundBlock = 0;
    g_MovieStrWork->pendingBlock[0] = -1;
    g_MovieStrWork->pendingBlock[1] = -1;
    g_MovieStrWork->orderErrors = 0;
    g_MovieStrWork->blocksBeforeStart = 1;
    g_MovieStrWork->overflowErrors = 0;
    g_MovieStrWork->underrunErrors = 0;
    g_MovieStrWork->unused50772 = 0;
    g_MovieStrWork->mapLock = 0;
    g_MovieStrWork->framesRead = 0;
    g_MovieStrWork->hasCamera = 0;
    g_MovieStrWork->output32 = 0;
    g_MovieStrWork->bufferCount = 3;
    for (i = 0; i < 5; i++) {
        g_MovieStrWork->bufferState[i] = MOVIE_BUFFER_EMPTY;
        g_MovieStrWork->bufferOffset[i] = 0;
        g_MovieStrWork->bufferFirstFrame[i] = 0;
    }
    if (dispMode == 0) {
        g_MovieStrWork->readLimit = 0xE3000;
        g_MovieStrWork->bufferBytes = 0xE4000;
    } else {
        g_MovieStrWork->readLimit = 0xFF000;
        g_MovieStrWork->bufferBytes = 0x100000;
    }
    g_MovieStrWork->buffers[0] = g_MovieStrWork->readMemory;
    g_MovieStrWork->buffers[1] = g_MovieStrWork->buffers[0] + g_MovieStrWork->bufferBytes;
    g_MovieStrWork->buffers[2] = g_MovieStrWork->buffers[1] + g_MovieStrWork->bufferBytes;
    g_MovieStrWork->pictureMemory = g_MovieStrWork->buffers[2] + g_MovieStrWork->bufferBytes;
    g_MovieStrWork->buffers[3] = (u8 *)0x800000;
    g_MovieStrWork->buffers[4] = (u8 *)0x800000 + g_MovieStrWork->bufferBytes;
    for (i = 7; i >= 0; i--) {
        g_MovieStrWork->stream.words[i] = 0;
    }
#ifndef FFX_TARGET_JP
    if (FFXGetVideoMode() == 0) {
        g_MovieStrWork->pcmBytes = 0x6400;
    } else {
        g_MovieStrWork->pcmBytes = 0x7800;
    }
#endif
}

void movieHardWareInit(void)
{
    D_ENABLEW = 0x10000;
    D3_CHCR &= 0xFFFFFEFF;
    D_ENABLEW = 0;
    IPU_CTRL = IPU_CTRL_RESET;
    sceIpuSync(0, 0);
    IPU_CMD = IPU_BCLR;
    sceIpuSync(0, 0);
}

int MovieTakeSizes(int buffer)
{
    MovieStrWork *s = g_MovieStrWork;
    int total = 0;
    int bytes;
    int next;

    s->bufferFirstFrame[buffer] = s->framesRead;
    while (1) {
        bytes = s->frameBytes[s->framesRead];
        if (bytes == 0) {
            return total;
        }
        next = total + bytes;
        if (next >= s->readLimit) {
            break;
        }
        total = next;
        s->framesRead++;
    }
    return total;
}

void MovieMemReadAndDecodeTask(MovieWork *work)
{
    g_CdSys.selectGroup(work->group);
    g_CdSys.readFile(work->source, work->buffer, 0, 0);
    g_CdSys.sync(0);
    FlushCache(0);
    MovieMemDecodeLoop(work, work->buffer);
}

void MovieMemDecodeTask(MovieWork *work) {
    MovieMemDecodeLoop(work, work->buffer);
}

void IpuToDmaStartChain(sptr tag)
{
    D4_TADR = tag;
    D4_QWC = 0;
    D4_CHCR = DMA_CHCR_SEND_CHAIN;
}

extern u8 g_MovIntraQuantMatrix[];
extern u8 g_MovNonIntraQuantMatrix[];
void MovieViewer_TiledUpload(uptr chain, uptr data, int blockBytes, int w, int h, int tbp, int psm, int source32);
void GsRefTags(uptr tag_addr, uptr data_addr, int size);
void task_wait(int a);

void MovieMemDecodeLoop(MovieWork *work, MovieHeader *hdr)
{
    s32 buf_idx;
    MovieChunk *chunk = (MovieChunk *)(hdr + 1);
    int width = hdr->width;
    int height = hdr->height;
    int size = ((width / 16) * (height / 16)) << 10;
    u32 ipu_ctrl = hdr->ipuControl;
    int dither;
    int blockBytes;
    int psm;
    u32 frame;

    buf_idx = 0;
    if (work->output16 == 0) {
        psm = SCE_GS_PSMCT32;
        blockBytes = 16 * 16 * 4;
        dither = 0;
    } else {
        dither = work->dither;
        psm = SCE_GS_PSMCT16;
        blockBytes = 16 * 16 * 2;
    }
    work->width = width;
    work->height = height;
    work->x = 0;
    work->y = 0;
    work->drawSprite = 0;
    sceIpuInit();
    movieHardWareInit();
    MovieViewer_TiledUpload((uptr)work->displayTags[0], (uptr)work, blockBytes, width, height, work->tbp0, psm, 0);
    MovieViewer_TiledUpload((uptr)work->displayTags[1], (uptr)work, blockBytes, width, height, work->tbp1, psm, 0);
    MovReorderQuantMatrix(g_MovClutBufA, g_MovIntraQuantMatrix, 0);
    MovReorderQuantMatrix(g_MovClutBufB, g_MovNonIntraQuantMatrix, 0);
    FlushCache(0);
    work->frame = 0;
    while (1) {
        u8 *data;

        if (chunk->frames == 0xFFFFFFFFU) {
            chunk = (MovieChunk *)(hdr + 1);
            work->frame = 0;
            work->flags |= MOVIE_MEM_PLAYED;
        }
        FlushCache(0);
        data = (u8 *)(chunk + 1);
        GsRefTags((uptr)work->inputTags, (uptr)data, chunk->bytes);
        *(u32 *)&IPU_CTRL = IPU_CTRL_RESET;
        sceIpuSync(0, 0);
        IPU_CMD = IPU_BCLR;
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)work->inputTags);
        IPU_CTRL = ipu_ctrl | (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
        for (frame = 0; frame < chunk->frames;) {
            IPU_CMD = (work->output16 << IPU_OUTPUT16_SHIFT) | IPU_IDEC | (dither << IPU_DITHER_SHIFT) | (1 << IPU_QUANT_SHIFT);
            frame++;
            loadImage(work, size);
            if (work->flags & MOVIE_MEM_FULL_SCREEN) {
                task_wait(1);
            } else {
                task_wait(hdr->delay);
            }
            if (frame < chunk->frames) {
                IPU_CMD = IPU_FDEC | 32;
            }
            sceGsSyncPath(0, 0);
            if (work->flags & MOVIE_MEM_FULL_SCREEN) {
                EE_PROTO(void (*)(s32 *), Sg_GetDBuffDC)(&buf_idx); /* no result is reserved here, other callers use it */
                buf_idx = (buf_idx + 1) & 1;
            }
            GsGifDmaStartChain((sptr)work->displayTags[buf_idx]);
            if (work->flags & MOVIE_MEM_FULL_SCREEN) {
                Sg_DrawSetClearIgnore(1);
                Sg_DrawSetClearIgnoreZ(1);
            }
            if (work->stop != 0) {
                goto exit; /* DEBT(GOTO): the exit is aligned like the start of a loop */
            }
            work->frameReady = 1;
            work->frame++;
            buf_idx ^= 1;
        }
        chunk = (MovieChunk *)(data + chunk->bytes);
    }
    while (1) {
    exit:
        sceGsSyncPath(0, 0);
        work->stop = 0;
        return;
    }
}

void MovieInitIpuAndHardware(void) {
    sceGsSyncPath(0, 0);
    sceIpuInit();
    movieHardWareInit();
}

#define CHR_MOVIE_TBP 0x3400 /* texture memory of the movie on a character */

void chr_movie_decode_loop(ChrMovieBuf *movie)
{
    TexAnimHeader *file = movie->state.file;
    MovieHeader *hdr;
    u32 ipu_ctrl;
    u32 frame;
    MovieChunk *chunk;
    int width;
    int height;
    int size;

    hdr = (MovieHeader *)((u8 *)file + file->dataOffset);
    chunk = (MovieChunk *)(hdr + 1);
    width = hdr->width;
    height = hdr->height;
    size = ((width / 16) * (height / 16)) << 10;
    ipu_ctrl = hdr->ipuControl;
    sceIpuInit();
    movieHardWareInit();
    MovieViewer_TiledUpload((uptr)movie->state.displayTags, (uptr)movie, 16 * 16 * 4, width, height, CHR_MOVIE_TBP, SCE_GS_PSMCT32, 0);
    MovReorderQuantMatrix(g_MovClutBufA, g_MovIntraQuantMatrix, 0);
    MovReorderQuantMatrix(g_MovClutBufB, g_MovNonIntraQuantMatrix, 0);
    FlushCache(0);
    movie->state.frame = 0;
    movie->state.flags = 0;
    while (1) {
        u8 *data;

        if (chunk->frames == 0xFFFFFFFFU) {
            chunk = (MovieChunk *)(hdr + 1);
            movie->state.frame = 0;
            movie->state.flags |= MOVIE_MEM_PLAYED;
        }
        FlushCache(0);
        data = (u8 *)(chunk + 1);
        GsRefTags((uptr)movie->state.inputTags, (uptr)data, chunk->bytes);
        *(u32 *)&IPU_CTRL = IPU_CTRL_RESET;
        sceIpuSync(0, 0);
        IPU_CMD = IPU_BCLR;
        sceIpuSync(0, 0);
        IpuToDmaStartChain((sptr)movie->state.inputTags);
        IPU_CTRL = ipu_ctrl | (IPU_CTRL_I_PICTURE | IPU_CTRL_INTRA_VLC);
        frame = 0;
        if (chunk->frames != 0) {
            do {
                IPU_CMD = IPU_IDEC | (1 << IPU_QUANT_SHIFT);
                frame++;
                loadImage(movie, size);
                task_wait(1);
                if (frame < chunk->frames) {
                    IPU_CMD = IPU_FDEC | 32;
                }
                sceGsSyncPath(0, 0);
                GsGifDmaStartChain((sptr)movie->state.displayTags);
                sceGsSyncPath(0, 0);
                if (movie->state.stop != 0) {
                    sceGsSyncPath(0, 0);
                    movie->state.stop = 0;
                    return;
                }
                movie->state.frameReady = 1;
                movie->state.frame++;
            } while (frame < chunk->frames);
        }
        chunk = (MovieChunk *)(data + chunk->bytes);
    }
}

void *texanim_malloc_memory_get(int slot) {
    return g_TexAnimSlots[slot].work;
}

void texanim_malloc_memory_set(int slot, int offset) {
    g_TexAnimSlots[slot].work = (u8 *)g_TexAnimSlots[slot].work + offset;
}

void chr_texanim_memory_move(ChrParamSub *sub, int slot) {
    switch (g_TexAnimSlots[slot].version) {
    case 0:
        chr_texanim_memory_move_old(sub, slot);
        break;
    case 1:
        chr_texanim_memory_move_new(sub, slot);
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

void chr_texanim_del(int slot)
{
    ChrMovieBuf *movie;

    if (slot < 0) {
        movie_err(g_TexAnimAssertIdNonNegative, g_MovieStrSrcFileName, 0xB0F + MOVIE_TEXTURE_LINE);
    }
    if (slot >= 0x40) {
        movie_err(g_TexAnimAssertIdBelowMax, g_MovieStrSrcFileName, 0xB10 + MOVIE_TEXTURE_LINE);
    }
    switch (g_TexAnimSlots[slot].kind) {
    case 1:
        movie = g_TexAnimSlots[slot].work;
        if (movie != 0) {
            movie->state.task->leave.fn();
            user_free(g_TexAnimSlots[slot].work, MEM_OWNER_SASA);
            g_TexAnimSlots[slot].work = 0;
            g_ChrMovieActive = 0;
            g_ChrMovieIndex = -1;
        }
        break;
    case 2:
        if (g_TexAnimSlots[slot].work != 0) {
            user_free(g_TexAnimSlots[slot].work, MEM_OWNER_SASA);
            g_TexAnimSlots[slot].work = 0;
        }
        break;
    }
    g_TexAnimSlots[slot].animation = 0;
    g_TexAnimSlots[slot].header = 0;
}

void chr_movie_main(int slot)
{
    ChrMovieBuf *movie = g_TexAnimSlots[slot].work;
    SaTaskGroup *group;
    SaTask *task;

    if (movie == 0) {
        Sg_MemSetAlign(0x40);
        movie = (ChrMovieBuf *)user_malloc(sizeof(ChrMovieBuf), MEM_OWNER_SASA, g_MovieStrSrcFileName, 0xB2E + MOVIE_TEXTURE_LINE);
        group = sa_task_init(1);
        movie->state.task = group;
        movie->state.file = g_TexAnimSlots[slot].header;
        task = group->call.characterMovie(chr_movie_decode_loop, 1, 0);
        g_TexAnimSlots[slot].work = movie;
        task->args.characterMovie = movie;
        movie->state.stop = 0;
    }
    movie->state.task->enter.fn();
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
