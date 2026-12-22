/* One function shared by containers 09047, 09125: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(register P6Iter *it)
{
    P6Node *root = it->cur;
    P6Node *n;

    if (root->mark == it->mark) {
        it->done = 0;
        return;
    }
    n = root->last;
    while (n != root) {
        it->cur = n;
        n = n->prev;
        it->cur->vt->descriptor.methods[EGO_NODE_VISIT].visit(it);
    }
    it->cur = root;
    root->mark = it->mark;
    it->done = 1;
}
