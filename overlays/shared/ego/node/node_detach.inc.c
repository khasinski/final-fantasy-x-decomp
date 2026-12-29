/* One function shared by containers 09047, 09125; the includer declares the types and externs. */
#ifdef FFX_EFFECT_JP_060
void EgoNode_detach(EgoAttachArg *arg)
#else
void EgoNode_detach(register EgoAttachArg *arg)
#endif
{
    EgoNode *node = arg->node;
    EgoNode *parent = node->parent;

    if (parent == 0) {
        return;
    }
    parent->count--;
    if (node->next == parent) {
        parent->last = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    if (node->prev == parent) {
        parent->first = node->next;
    } else {
        node->prev->next = node->next;
    }
    node->next = node->prev = node;
    node->parent = 0;
}
