/* Group 11 effect 09629: starts the glow over Auron. */
#include "ffx/oef2.h"
#include "shared/ego/character/model_fade.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoTaskTag g_task_tag;
extern EgoNode g_effect_root;
extern void *g_SgPacketPtr;

extern void draws_sword_chr_glow_task(EgoTaskCall *);

void draws_sword_chr_glow_start(EgoFadeModel *work, EgoChr *caster, EgoStdMat *transform, void *buffer, int size)
{
    ego_task_init((EgoTask *)work, draws_sword_chr_glow_task, work);
    ego_task_push_back(&g_task_tag, (EgoTask *)work);
    ego_chr_ovr_init(&work->draw, &g_effect_root, caster, transform, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 10));
    ego_chr_ovr_build_mdc(&work->draw, buffer, size, 0xF0000, 0xBB800, 2, g_SgPacketPtr, 1);

    work->target = caster;
    work->draw.red = 0x40;
    work->draw.green = 0x20;
    work->draw.blue = 0x8C;
    work->draw.alpha = 0;
    work->speed0 = 0;
    work->state = 0;
}
