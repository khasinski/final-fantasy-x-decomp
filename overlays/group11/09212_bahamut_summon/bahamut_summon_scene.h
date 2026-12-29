#ifndef OVL_09212_SCENE_H
#define OVL_09212_SCENE_H

#include "shared/battle/effect_types.h"

/* Shared scene work area for Bahamut summon (09212, g_scene_work = work_mem + 0x1C0000). */
typedef struct BahamutSummonWork {
    u8 pad00[0x720];            /* 0x0000 */
    P8PObj descentPartA;        /* 0x0720 */
    P8PObj descentPartB;        /* 0x0850 */
    P8Mtx summonerMtx;          /* 0x0980 */
    P8Mtx casterMtx;            /* 0x09C0 */
    float lightColor[4];        /* 0x0A00: quadratic pulse RGB */
    u8 padA10[0x30];            /* 0x0A10 */
    float lightPos[4];          /* 0x0A40: orbiting light position + radius */
    u8 padA50[0x30];            /* 0x0A50 */
    P8Vec summonerRot;          /* 0x0A80 */
    P8Vec summonerPos;          /* 0x0A90 */
    P8Vec casterRot;            /* 0x0AA0 */
    P8Vec casterPos;            /* 0x0AB0 */
    P8Vec originPos;            /* 0x0AC0 */
    u8 padAD0[0x210];           /* 0x0AD0 */
    u8 grayFadeWork[0x1E0];     /* 0x0CE0: screen gray fade state */
    union {                     /* 0x0EC0: back-color lerp current RGBA */
        struct {
            s32 r;
            s32 g;
            s32 b;
            s32 a;
        } s;
        u_long128 q;
    } backColorCur;
    u_long128 backColorStart;   /* 0x0ED0 */
    u_long128 backColorEnd;     /* 0x0EE0 */
    s32 backColorRemain;        /* 0x0EF0 */
    s32 backColorTotal;         /* 0x0EF4 */
    u8 padEF8[0x22C8];          /* 0x0EF8 */
    s32 w31C0;                  /* 0x31C0 */
    P8Task *auxTask;            /* 0x31C4: aux task freed on stop */
    float baseYaw;              /* 0x31C8 */
    s32 lightCycleFrames;       /* 0x31CC: counts down from 40 */
    s32 fadeModelFrames;        /* 0x31D0 */
    s32 w31D4;                  /* 0x31D4 */
    s32 finished;               /* 0x31D8 */
} BahamutSummonWork;

#if defined(__R5900__)
typedef char BahamutSummonWorkLayout[
    offsetof(BahamutSummonWork, descentPartA) == 0x0720 &&
    offsetof(BahamutSummonWork, descentPartB) == 0x0850 &&
    offsetof(BahamutSummonWork, summonerMtx) == 0x0980 &&
    offsetof(BahamutSummonWork, summonerMtx.r[3]) == 0x09B0 &&
    offsetof(BahamutSummonWork, casterMtx) == 0x09C0 &&
    offsetof(BahamutSummonWork, casterMtx.r[3]) == 0x09F0 &&
    offsetof(BahamutSummonWork, lightColor) == 0x0A00 &&
    offsetof(BahamutSummonWork, lightPos) == 0x0A40 &&
    offsetof(BahamutSummonWork, summonerRot) == 0x0A80 &&
    offsetof(BahamutSummonWork, casterRot) == 0x0AA0 &&
    offsetof(BahamutSummonWork, originPos) == 0x0AC0 &&
    offsetof(BahamutSummonWork, grayFadeWork) == 0x0CE0 &&
    offsetof(BahamutSummonWork, backColorCur) == 0x0EC0 &&
    offsetof(BahamutSummonWork, backColorRemain) == 0x0EF0 &&
    offsetof(BahamutSummonWork, w31C0) == 0x31C0 &&
    offsetof(BahamutSummonWork, auxTask) == 0x31C4 &&
    offsetof(BahamutSummonWork, baseYaw) == 0x31C8 &&
    offsetof(BahamutSummonWork, lightCycleFrames) == 0x31CC &&
    offsetof(BahamutSummonWork, fadeModelFrames) == 0x31D0 &&
    offsetof(BahamutSummonWork, finished) == 0x31D8 ? 1 : -1];
#endif

extern void bahamut_summon_back_color_lerp_start(void *color, int frames);
extern void effect_set_map_draw_group2(int on);
extern void op_et_tex_load_triger(int on);
extern int MsPauseChrEffectAll(int on);

#endif
