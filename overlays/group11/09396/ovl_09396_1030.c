/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B01030..0x01B01374)
 * .text: 2 functions (836 bytes)
 */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"

typedef unsigned long u64;

#include "../../types/SprQword.h"

extern u8 *g_scene_work;
extern u8 *g_screen_capture_buf;
extern u64 g_GsEnvInitPacket[];

void mind_blast_calc_camera_front_pose(void *a0, float *a1);
int sceGsSyncPath(int a0, int a1);
int sceGsSetDefLoadImage(void *a0, short a1, short a2, short a3, short a4, short a5, short a6, short a7);
void FlushCache(int a0);
int sceGsExecLoadImage(void *a0, void *a1);
void effect_task_free(void *a0);

void mind_blast_upload_capture_cb(u8 *a0)
{
    u8 buf[0x60];
    DmaChannel *ch;
    SprQword *p;

    mind_blast_calc_camera_front_pose(a0 + 0x80, (float *)(a0 + 0xD0));
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(buf, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecLoadImage(buf, g_screen_capture_buf);
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (SprQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0x0EULL;
    p++;
    p->d[0] = 0;
    p->d[1] = GS_REG_TEXFLUSH;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}

void mind_blast_white_fade_task(void *a0)
{
    u8 *w = g_scene_work;
    DmaChannel *ch;
    SprQword *p;
    int a;

    if (*(int *)(w + 0xC04) <= 0) {
        if (*(int *)(w + 0xC08) <= 0) {
            effect_task_free(a0);
            return;
        }
        *(int *)(w + 0xC08) -= 1;
    } else {
        *(int *)(w + 0xC04) -= 1;
    }

    ch = sceDmaGetChan(2);
    p = (SprQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x7000000D;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008003ULL;
    p->d[1] = 0x0EULL;
    p++;
    p->d[0] = 0x0005000DULL;
    p->d[1] = GS_REG_TEST_1;
    p++;
    p->d[0] = 0x31000108ULL;
    p->d[1] = GS_REG_ZBUF_1;
    p++;
    p->d[0] = 0x0000008000000048ULL;
    p->d[1] = GS_REG_ALPHA_1;
    p++;
    p->q = 0;
    p->d[0] = 0x5022400000008001ULL;
    p->d[1] = 0x00055551ULL;
    p++;
    {
        int c = 0xFF;
        a = (*(int *)(w + 0xC08) * c) / 0x3C;
        p->w[0] = c;
        p->w[1] = c;
        p->w[2] = c;
        p->w[3] = a;
    }
    p++;
    p->w[0] = 0x6FF8; p->w[1] = 0x72F8; p->w[2] = 0x300000; p->w[3] = 0;
    p++;
    p->w[0] = 0x8FF8; p->w[1] = 0x72F8; p->w[2] = 0x300000; p->w[3] = 0;
    p++;
    p->w[0] = 0x6FF8; p->w[1] = 0x8CF8; p->w[2] = 0x300000; p->w[3] = 0;
    p++;
    p->w[0] = 0x8FF8; p->w[1] = 0x8CF8; p->w[2] = 0x300000; p->w[3] = 0;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 0x0EULL;
    p++;
    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = GS_REG_TEST_1;
    p++;
    p->d[0] = g_GsEnvInitPacket[6];
    p->d[1] = GS_REG_ZBUF_1;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
