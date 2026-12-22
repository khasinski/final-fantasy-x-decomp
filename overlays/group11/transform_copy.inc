    EgoStdMat *target = args->target;
    EgoNode *n = &target->node;
    EgoNode *p = args->parent;

    n->klass = &D_01B023A0;
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count++;
    }
    func_002DD0C0(target->m60, args->source->m60);
    func_002DD0C0(target->mA0, args->source->mA0);
    func_002DD0C0(target->mE0, args->source->mE0);
    func_002DD0B0(&target->scale, &args->source->scale);
    __asm__ volatile(""); /* DEBT(ORDER): keep the normal call and shared epilogue. */
