#ifndef OVL_09470_CHR_OVR_H
#define OVL_09470_CHR_OVR_H

#include "ego_init.h"
#include "ffx/mdc_model.h"

/* Second drawing of a character: the model again, with a texture that covers it from a height on. */
typedef struct EgoChrOvr {
    EgoNode node;
    u8 pad1C[0x64];
    u32 tex0[2];                /* 0x80 GS TEX0 of the texture */
    EgoChr *source;             /* 0x88 */
    EgoStdMat *transform;       /* 0x8C */
    MdcHdr *model;              /* 0x90 */
    float height;               /* 0x94 where the texture starts, in units of the model */
    float blend;                /* 0x98 height over which it fades in */
    u8 pad9C[0x18];
    u16 flags;                  /* 0xB4 */
    u16 mode;                   /* 0xB6 */
    u16 hB8;
    s16 delay;                  /* 0xBA frames before it is drawn */
    u8 padBC[4];
} EgoChrOvr;

enum {
    CHR_OVR_ENABLED = 1,
    CHR_OVR_LOAD_TEXTURE = 2,   /* the texture of the character goes to video memory first */
    CHR_OVR_DONE = 0x10         /* detach and free after the next drawing */
};

/* Matrix with the scale of the character. */
typedef struct EgoChrMat {
    EgoStdMat base;
} EgoChrMat;

typedef struct {
    EgoChrOvr *ovr;
    EgoNode *parent;
    EgoChr *source;
    EgoStdMat *transform;
} EgoChrOvrInit;

typedef struct {
    EgoChrOvr *ovr;
    MdcHdr *buffer;
    s32 size;                   /* of the buffer; receives the size of the model */
    u32 imageBase, clutBase;    /* bytes in video memory */
    s32 mode;
    s32 i18;                    /* EgoChrOvr_build_mdc does not read it */
    s32 deleteHidden;
} EgoChrOvrBuild;

extern void EgoChr_set_draw_en_effect(void *);
extern void EgoChrOvr_init(EgoChrOvrInit *);
extern void EgoChrOvr_build_mdc(EgoChrOvrBuild *);
extern void EgoChrOvr_enable(EgoChrOvr **);
extern void EgoChrOvr_restore_chr(EgoChrOvr **);
extern void EgoChrOvr_cleanup(EgoChrOvr **);
extern void EgoChrMat_init(void *);

/*
 * The model itself stays hidden while the effect draws it. DEBT(TYPE): the type of the first member is not known,
 * but it is not EgoChr *: the original orders the store of ovr->source freely against it.
 */
static __inline__ void ego_chr_set_draw_en_effect(EgoChr *chr, int enable)
{
    struct { void *chr; int enable; } m;
    m.chr = chr;
    m.enable = enable;
    EgoChr_set_draw_en_effect(&m);
}

static __inline__ void ego_chr_ovr_init(EgoChrOvr *ovr, EgoNode *parent, EgoChr *source, EgoStdMat *transform)
{
    EgoChrOvrInit m;
    m.ovr = ovr;
    m.parent = parent;
    m.source = source;
    m.transform = transform;
    EgoChrOvr_init(&m);
}

static __inline__ void ego_chr_ovr_build_mdc(EgoChrOvr *ovr, MdcHdr *buffer, s32 size, u32 imageBase, u32 clutBase,
                                             s32 mode, s32 i18, s32 deleteHidden)
{
    EgoChrOvrBuild m;
    m.ovr = ovr;
    m.buffer = buffer;
    m.size = size;
    m.imageBase = imageBase;
    m.clutBase = clutBase;
    m.mode = mode;
    m.i18 = i18;
    m.deleteHidden = deleteHidden;
    EgoChrOvr_build_mdc(&m);
}

static __inline__ void ego_chr_ovr_enable(EgoChrOvr *ovr)
{
    EgoChrOvr *m = ovr;
    EgoChrOvr_enable(&m);
}

static __inline__ void ego_chr_ovr_restore_chr(EgoChrOvr *ovr)
{
    EgoChrOvr *m = ovr;
    EgoChrOvr_restore_chr(&m);
}

static __inline__ void ego_chr_ovr_cleanup(EgoChrOvr *ovr)
{
    EgoChrOvr *m = ovr;
    EgoChrOvr_cleanup(&m);
}

static __inline__ void ego_chr_mat_init(EgoChrMat *mat, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                        EgoIVec *rotation, EgoVec *scale)
{
    struct {
        EgoChrMat *mat;
        EgoNode *parent;
        EgoStdMat *parentMat;
        EgoVec *position;
        EgoIVec *rotation;
        EgoVec *scale;
    } m;
    m.mat = mat;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    EgoChrMat_init(&m);
}

#endif
