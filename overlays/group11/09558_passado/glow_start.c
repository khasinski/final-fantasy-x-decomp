#include "attack_objects.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

void passado_chr_glow_start(CharacterEffect *s, EgoChr *source, EgoStdMat *transform, MdcHdr *buffer, s32 size)
{
    ego_task_init(&s->task, passado_chr_glow_task, s);
    ego_task_push_back(&g_task_tag, &s->task);

    ego_rt_pos2_init(&s->light, &g_scene_root, transform);
    s->light.translation[0] = (1.0f / transform->scaleNode->v.w) * 0.0f;
    s->light.translation[1] = (1.0f / transform->scaleNode->v.w) * -4.5f;
    s->light.translation[2] = (1.0f / transform->scaleNode->v.w) * -3.2f;
    ego_chr_ovr_init(&s->draw, &g_scene_root, source, transform, &s->light.node, op_oef2_a_get(g_effect_oef2, 2, 0xD));
    ego_chr_ovr_build_mdc(&s->draw, buffer, size, 0xF0000, 0xBB800, 2, g_SgPacketPtr, 1);
    s->source = source;
    s->state = 0;
}
