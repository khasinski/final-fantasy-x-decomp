/* One function shared by containers 09622, 09693: the includer defines SHARED_FN. */
void SHARED_FN(EgoTaskCall *call)
{
    EgoDecayEffect *w = call->context;

loop:
    switch (w->state) {
    case 0:
        w->timer = 30;
        w->state++;
    case 1:
        w->remaining -= 8.0f;
        if (w->remaining <= 0.0f) {
            w->remaining = 0.0f;
            w->state = 20;
            goto loop; /* DEBT(GOTO): state-machine redispatch; fallthrough or loop likely original */
        }
        break;
    case 20:
        ego_part_free(&w->effect);
        ego_part_stop(&w->effect);
        ego_std_mat_detach(&w->transform);
        ego_std_mat_free(&w->transform);
        ego_vec_detach(&w->scale);
        ego_vec_free(&w->scale);
        ego_node_detach(&w->origin.node);
        ego_node_free(&w->origin.node);
        ego_task_unlink(call->task);
        w->state = 20000;
        break;
    }
    w->timer--;
}
