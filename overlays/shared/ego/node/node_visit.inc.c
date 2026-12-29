/* One function shared by containers 09047, 09125; the includer declares the types and externs. */
#ifdef FFX_EFFECT_JP_060
void EgoNode_visit(EgoIter *it)
#else
void EgoNode_visit(register EgoIter *it)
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
