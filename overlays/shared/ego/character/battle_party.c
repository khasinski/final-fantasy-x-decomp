/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B03200..0x01B03380)
 * Shared across open battle-effect containers (2 functions, 384 bytes)
 */
#include "chrs.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chrs_class; /* EgoChrs */

void EgoChrs_init(EgoChrsInit *msg)
{
    EgoChrs *group = msg->group;
    u8 *list;
    int i;

    EgoAttachNode(&group->node, msg->parent, &g_ego_chrs_class);
    group->casterId = msg->casterId;
    group->listMode = msg->listMode;
    list = MsGetBattleList(msg->listMode, &group->count);
    for (i = 0; i < group->count; i++) {
        ego_chr_init(&group->chrs[i], msg->parent, list[i], 0);
    }
}

void EgoChrs_cleanup(EgoChrs **msg)
{
    EgoChrs *group = *msg;
    EgoChr *chr = group->chrs;
    int i;

    for (i = 0; i < group->count; i++, chr++) {
        ego_chr_detach(chr);
        ego_chr_restore(chr);
    }
}
