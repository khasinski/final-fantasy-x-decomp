#ifndef FFX_EGO_CHR_POS2_H
#define FFX_EGO_CHR_POS2_H

#include "shared/ego/effect_scheduler.h"
#include "shared/ego/character/effect_character.h"

/* EgoChrPos2_visit samples a character position, then adds a world-space offset. */
typedef struct EgoChrPos2 {
    EgoVec base;
    float offX, offY, offZ;     /* 0x30 */
    EgoChr *chr;                /* 0x3C */
    int bone;                   /* 0x40 used by mode 2 */
    u8 mode;                    /* 0x44 selects ego_chr_get_*_pos */
    u8 pad45[11];
} EgoChrPos2;

typedef struct EgoChrPos2Init {
    EgoChrPos2 *obj;
    EgoNode *parent;
    EgoChr *chr;
} EgoChrPos2Init;

#ifdef __R5900__
typedef char EgoChrPos2Layout[
    sizeof(EgoChrPos2) == 0x50 && offsetof(EgoChrPos2, offX) == 0x30 &&
    offsetof(EgoChrPos2, chr) == 0x3C && offsetof(EgoChrPos2, bone) == 0x40 &&
    offsetof(EgoChrPos2, mode) == 0x44 && sizeof(EgoChrPos2Init) == 0xC ? 1 : -1];
#endif

extern void EgoChrPos2_init(void *);

#endif
