/* tu_286 0x266ee8-0x266f10: low; unk_266A48; split at 0x266ee8: flag split: func_00266EE8 does not build with the flags of func_00266EB8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

/* unlink n from the list headed by t */
void pppCallbackListRemove(ObjTable *t, ListNode *n)
{
    u16 *count = &t->u.head.count;

    n->next->prev = n->prev;
    (*count)--;
    n->prev->next = n->next;
}
