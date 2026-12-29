/* tu_131 0x180618-0x180b70: low; unk_180618 (config/tu_map.tsv) */
/* Reads map files from the host PC (host0:) instead of the CD, for development. An index file, one for each of two
 * groups, gives the name of a map file by its number, and that file is then read whole into memory. Its only user, a
 * loader in yiMap.c, has no caller. Two unused image helpers at the start count the references to each image and
 * limit the palette alpha to 0x7F. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

void yiImage_CountReferences(YiRenderWork *s)
{
    u32 i, j;

    for (i = 0; i < s->objectCount; i++) {
        for (j = 0; j < s->objects[i]->count; j++) {
            YiImageObjectPart *sub = &s->objects[i]->subs[j];
            if (sub->imgIdx != 0) {
                s->images[sub->imgIdx - 1].referenceCount++;
            }
        }
    }
}

int yiImage_ClampClutAlpha(YiRenderWork *s)
{
    u32 i;
    int j;
    int n;
    u32 *clut;

    for (i = 0; i < s->imageCount; i++) {
        switch (s->images[i].psm) {
        case SCE_GS_PSMT4:
            n = 0x10;
            break;
        case SCE_GS_PSMT8:
            n = 0x100;
            break;
        default:
            n = 0;
            break;
        }
        clut = s->images[i].clutData;
        for (j = 0; j < n; j++, clut++) {
            if ((*clut >> 24) >= 0x80) {
                *clut = (*clut & 0x00FFFFFF) | 0x7F000000;
            }
        }
    }
    NO_RESULT;
}

int Yi_OpenHostFile(char *name) {
    char path[0x100];
    int fd;
    int n;

    n = 2;
    __builtin_memcpy(path, g_YiHostPathPrefix, 7); /* strcpy(path, "host0:") with the literal kept in rodata */
    strcat(path, name);
    FlushCache(0);
    do {
        fd = sceOpen(path, 1);
        if (fd >= 0) {
            break;
        }
    } while (--n > 0);
    return fd;
}

int Yi_ReadFileChunked(int fd, char *buf, int size) {
    int n;

    while (size > 0) {
        n = sceRead(fd, buf, size > 0x40000 ? 0x40000 : size);
        if (n < 0) {
            sceClose(fd);
            printf(g_YiFileReadErrorMsg);
            return -1;
        }
        size -= n;
        buf += n;
    }
    FlushCache(0);
    NO_RESULT;
}

int Yi_FileSeek(int a, int b, int c) {
    return sceLseek(a, b, c);
}

int Yi_FileGetSize(int a) {
    int x = Yi_FileSeek(a, 0, 1);
    int y = Yi_FileSeek(a, 0, 2);

    Yi_FileSeek(a, x, 0);
    return y;
}

void Yi_FileClose(int a) {
    if (a >= 0) {
        sceClose(a);
    }
}

extern char g_YiPackedFileNames[][0x80];
extern char g_YiMapFileNameBadGroupMsg[];
extern char g_YiMapFileNameInFuncMsg[];
extern char g_YiMapFileNameOffsetFmt[];
extern char g_YiMapFileNameIndexFmt[];
extern char g_YiMapFileNameSizeFmt[];
extern char g_YiMapFileNameResultFmt[];
extern char g_YiPackedFileName[];
void func_002EA328(int a) __attribute__((noreturn));

char *TkResolveMapFileName(u32 group, int idx)
{
    int hdr[2];
    int fd;

    if (group >= 2) {
        printf(g_YiMapFileNameBadGroupMsg);
        func_002EA328(0);
    }
    g_YiPackedFileName[0] = 0;
    fd = Yi_OpenHostFile(g_YiPackedFileNames[group]);
    Yi_FileSeek(fd, 0, 0);
    Yi_FileSeek(fd, idx * 8, 0);
    Yi_ReadFileChunked(fd, (char *)hdr, 8);
    Yi_FileSeek(fd, hdr[0], 0);
    Yi_ReadFileChunked(fd, g_YiPackedFileName, hdr[1]);
    Yi_FileClose(fd);
    printf(g_YiMapFileNameInFuncMsg);
    printf(g_YiMapFileNameOffsetFmt, hdr[0]);
    printf(g_YiMapFileNameIndexFmt, idx);
    printf(g_YiMapFileNameSizeFmt, hdr[1]);
    printf(g_YiMapFileNameResultFmt, g_YiPackedFileName);
    return g_YiPackedFileName;
}

void TkReadMapFile(u32 group, int idx, char *buf) {
    char *name = TkResolveMapFileName(group, idx);
    int fd;
    int size;

    printf(g_YiReadMapFileFmt, name);
    fd = Yi_OpenHostFile(name);
    size = Yi_FileGetSize(fd);
    Yi_FileSeek(fd, 0, 0);
    Yi_ReadFileChunked(fd, buf, size);
    Yi_FileClose(fd);
}

int Yi_GetPackedFileSize(u32 group, int idx) {
    int h;
    int size;

    h = Yi_OpenHostFile(TkResolveMapFileName(group, idx));
    if (h >= 0) {
        size = Yi_FileGetSize(h);
        Yi_FileClose(h);
    } else {
        size = -1;
    }
    return size;
}

#ifndef FFX_PARTIAL_EE
/* TkResolveMapFileName selects the field or battle index by group. */
char g_YiPackedFileNames[2][0x80] PAL_DATA("yi_packed_names") = {
    "/ffx/proj/event/header/mapfile2.idx",
    "/ffx/proj/map/btlmaster/info/btlmapfile2.idx"
};
#endif
