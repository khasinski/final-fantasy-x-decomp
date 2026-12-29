/* One function shared by containers 09047, 09125: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(register EgoAttachArg *arg)
{
    EgoNode *node = arg->node;
    EgoNode *parent = arg->parent;

    node->mark = 255;
    node->first = node->last = node;
    node->parent = parent;
#ifndef FFX_EFFECT_JP_060
    node->b1B = 0;
#endif
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->last;
#ifdef FFX_EFFECT_JP_060
        parent->last->next = node;
#else
        if (parent->last == parent) {
            parent->first = node;
        } else {
            parent->last->next = node;
        }
#endif
        parent->last = node;
        parent->count++;
    }
}
