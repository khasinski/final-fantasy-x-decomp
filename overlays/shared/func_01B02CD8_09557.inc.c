/* One function shared by containers 09557, 09557: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(TaskArg *a)
{
    Obj9557 *o = a->o;
retry:
    switch (o->state) {
    case 0:
        if (o->flags & 4) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): state-machine redispatch; fallthrough or loop likely original */
        }
        break;
    case 10000:
        {
            struct { u8 pad[0x10]; void *t; } s;
            s.t = a->p0;
            EgoListItm_unlink(&s.t);
            o->state = 20000;
        }
        break;
    }
    o->timer--;
}
