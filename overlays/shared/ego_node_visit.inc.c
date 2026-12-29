/* One function shared by containers 09047, 09125: the includer defines SHARED_FN and declares the types and externs. */
#ifdef FFX_EFFECT_JP_060
void SHARED_FN(EgoIter *it)
#else
void SHARED_FN(register EgoIter *it)
#endif
{
    EgoNode *root = it->cur;
    EgoNode *n;

    if (root->mark == it->mark) {
        it->done = 0;
        return;
    }
    n = root->last;
    while (n != root) {
        it->cur = n;
        n = n->prev;
        it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
    }
    it->cur = root;
    root->mark = it->mark;
    it->done = 1;
}
