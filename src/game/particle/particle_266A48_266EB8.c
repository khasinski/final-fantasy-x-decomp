/* tu_286 0x266eb8-0x266ee8: low; unk_266A48; the callback list is one module with particle_266A48 and _266EE8; the split at 0x266eb8 and 0x266ee8 was made for scheduler flags that the code does not need (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

void pppCallbackListAdd(ObjTable *tbl, ListNode *node, ListCallback cb, void *context)
{
    ListNode *next = tbl->next;

    node->callback = cb;
    node->context = context;
    node->prev = (ListNode *)tbl;
    next->prev = node;
    node->next = next;
    tbl->next = node;
    tbl->count++;
}
