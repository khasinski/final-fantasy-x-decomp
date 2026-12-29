#ifndef FFX_EGO_SCREEN_BLUR_H
#define FFX_EGO_SCREEN_BLUR_H

#include "shared/ego/effect_scheduler.h"

/* Blur of the whole screen (EgdBlur): every frame the picture is drawn once more over itself, enlarged about its center.
 * Member names are inferred from EgdBlur_visit. For the blur about a point with fades (EgdBlur2) see blur_node.h.
 * 09317 has another version of the class with other members from 0x1C on. */
typedef struct EgdBlur {
    EgoNode node;
    u8 alpha;                   /* 0x1C 0: draws nothing */
    u8 pad1D[3];
    float zoom;                 /* 0x20 */
    int bufferOffset;           /* 0x24 added to the number of the frame buffer that the picture is taken from */
} EgdBlur;

typedef struct EgdBlurInit {
    EgdBlur *blur;
    EgoNode *parent;
} EgdBlurInit;

#if defined(__R5900__)
typedef char EgdBlurLayout[offsetof(EgdBlur, zoom) == 0x20 && sizeof(EgdBlur) == 0x28 ? 1 : -1];
#endif

extern EgoClass g_egd_blur_class;

extern void EgdBlur_init_zero_flag(EgdBlurInit *init);
extern void EgdBlur_detach(void *);     /* name inferred, the same code as EgoNode_detach, one copy per class */

static __inline__ void ego_screen_blur_init(EgdBlur *blur, EgoNode *parent)
{
    EgdBlurInit m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init_zero_flag(&m);
}

static __inline__ void ego_screen_blur_detach(EgdBlur *blur)
{
    EgdBlur *m = blur;
    EgdBlur_detach(&m);
}

#endif
