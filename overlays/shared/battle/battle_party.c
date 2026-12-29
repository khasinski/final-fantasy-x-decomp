/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B03200..0x01B03380)
 * Shared across open battle-effect containers (2 functions, 384 bytes)
 */
#include "shared/ego/character/chrs.h"
#include "resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chrs_class; /* EgoChrs */

void EgoChrs_init(EgoChrsInit *a0)
{
    EgoChrs *s = a0->group;
    u8 *list;
    int i;

    EgoAttachNode(&s->node, a0->parent, &g_ego_chrs_class);
    s->casterId = a0->casterId;
    s->listMode = a0->listMode;
    list = MsGetBattleList(a0->listMode, &s->count);
    for (i = 0; i < s->count; i++) {
        ego_chr_init(&s->chrs[i], a0->parent, list[i], 0);
    }
}

void EgoChrs_cleanup(EgoChrs **a0)
{
    EgoChrs *s = *a0;
    EgoChr *it = s->chrs;
    int i;

    for (i = 0; i < s->count; i++, it++) {
        ego_chr_detach(it);
        ego_chr_restore(it);
    }
}
