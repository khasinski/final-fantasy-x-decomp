#include "attack_objects.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

void passado_chr_glow_start(CharacterEffect *s, EgoChr *source, EgoStdMat *transform, MdcHdr *buffer, s32 size)
{
    ego_task_init(&s->task, passado_chr_glow_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    ego_rt_pos2_init(&s->light, &D_01B00B98, transform);
    s->light.translation[0] = (1.0f / transform->scaleNode->v.w) * 0.0f;
    s->light.translation[1] = (1.0f / transform->scaleNode->v.w) * -4.5f;
    s->light.translation[2] = (1.0f / transform->scaleNode->v.w) * -3.2f;
    ego_chr_ovr_init(&s->draw, &D_01B00B98, source, transform, &s->light.node, op_oef2_a_get(D_01B007A8, 2, 0xD));
    ego_chr_ovr_build_mdc(&s->draw, buffer, size, 0xF0000, 0xBB800, 2, g_SgPacketPtr, 1);
    s->source = source;
    s->state = 0;
}
