#include "shared/ego/node/short_visit.h"

extern void ego_component_visit_thunk(EgoShortVisit *);

void ego_component_visit(register void *arg0, register u8 arg1) {
    EgoShortVisit tmp;

    tmp.cur = arg0;
    tmp.mark = arg1;
    ego_component_visit_thunk(&tmp);
}
