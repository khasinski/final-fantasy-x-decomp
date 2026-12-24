/* tu_286 0x266ee8-0x266f10: low; unk_266A48; the callback list is one module with particle_266A48 and _266EB8; the split at 0x266ee8 was made for scheduler flags that the code does not need (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

/* unlink n from the list headed by tbl */
void pppCallbackListRemove(ObjTable *tbl, ListNode *n)
{
    n->next->prev = n->prev;
    n->prev->next = n->next;
    tbl->count--;
}
