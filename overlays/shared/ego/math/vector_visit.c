extern void ego_component_visit_thunk(void *);
void ego_component_visit(register void *node, register unsigned char mark) {
    struct { void *cur; unsigned char done; unsigned char mark; } visit;
    visit.cur = node;
    visit.mark = mark;
    ego_component_visit_thunk(&visit);
}
