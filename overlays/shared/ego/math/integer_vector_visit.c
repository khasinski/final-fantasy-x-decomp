#include "shared/ego/node/short_visit.h"

extern void ego_component_visit_thunk(EgoShortVisit *);

void ego_component_visit(register void *node, register u8 mark) {
    EgoShortVisit visit;

    visit.cur = node;
    visit.mark = mark;
    ego_component_visit_thunk(&visit);
}
