#include "ffx/model_work.h"
#include "shared/draw/overlay/smoke_character_overlay.h"
#include "shared/battle/resident_api.h"

static __inline__ void *make_mdc_delhide(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make_delhide(buf, chr, mode, work);
    return buf;
}

static __inline__ void *make_mdc(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make(buf, chr, mode, work);
    return buf;
}

void EgoChrOvr_build_mdc(EgoChrOvrBuildUnchecked *s0)
{
    EgoChrOvr *v1 = s0->overlay;
    void *a0 = s0->buffer;
    EgoChr *v0 = v1->chr;
    struct Chr *s1;

    v1->mdc = a0;
    s1 = (struct Chr *)v0->chr;
    s0->size = op_mdc_size_get(s1, s0->mode, s0->hide);
    Ch_TextureSetImageBase(s1, -1, s0->texBase >> 6);
    Ch_TextureSetClutBase(s1, -1, s0->clutBase >> 6);
    if (s0->hide != 0) {
        make_mdc_delhide(s0->buffer, s1, s0->mode, 0);
    } else {
        make_mdc(s0->buffer, s1, s0->mode, 0);
    }
}

void EgoChrOvr_set_tex_mode(EgoChrOvrTexMode *a)
{
    EgoChrOvr *a1 = a->overlay;

    a1->flags &= ~EGO_CHR_OVR_LOAD_TEXTURE;
    switch (a->mode) {
    case 2:
        a1->flags |= EGO_CHR_OVR_LOAD_TEXTURE;
    case 1:
        ((u32 *)&a1->tex0)[0] = a->tex0[0];
        ((u32 *)&a1->tex0)[1] = a->tex0[1];
        break;
    }
    a1->texMode = a->mode;
}
