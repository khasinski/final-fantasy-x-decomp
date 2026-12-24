    EgoStdMat *target = args->target;
    EgoNode *n = &target->node;
    EgoNode *p = args->parent;

    n->klass = &g_ego_fix_mat_class;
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
    sceVu0CopyMatrix(target->m60, args->source->m60);
    sceVu0CopyMatrix(target->mA0, args->source->mA0);
    sceVu0CopyMatrix(target->mE0, args->source->mE0);
    sceVu0CopyVector(&target->scale, &args->source->scale);
    __asm__ volatile(""); /* DEBT(ORDER): keep the normal call and shared epilogue. */
