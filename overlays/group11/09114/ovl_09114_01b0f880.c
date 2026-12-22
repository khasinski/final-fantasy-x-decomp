#include "ego_children.h"
#include "p6_short_visit.h"
#include "p6_attach.h"

extern EgoClass g_vtbl_f880; /* EgoTbl */
extern void fn_00103788(u32);

void ovl_09114_01b0f880(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        EgoTbl *table = (EgoTbl *)visit->cur;
        fn_00103788(*(u32 *)&table->capacity);
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    }
}

void ovl_09114_01b0f928(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void ovl_09114_01b0f960(EgoNode **node)
{
    EgoDetachChild(*node);
}

void ovl_09114_01b0f9c8(EgoTblInit *arg)
{
    EgoAttachBuffer(arg, &g_vtbl_f880);
}

void ovl_09114_01b0fa48(void) {
}
