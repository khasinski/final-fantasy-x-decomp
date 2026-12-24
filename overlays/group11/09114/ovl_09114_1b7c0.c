extern void ego_component_visit_thunk(void *);
void ego_component_visit(register void *a0, register unsigned char a1) {
    struct { void *p; unsigned char f4; unsigned char f5; } m;
    m.p = a0;
    m.f5 = a1;
    ego_component_visit_thunk(&m);
}
