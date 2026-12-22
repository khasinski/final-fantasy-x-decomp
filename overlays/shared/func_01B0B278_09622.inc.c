/* One function shared by containers 09622, 09693: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(EgoDecayTask *arg)
{
    EgoDecayEffect *w = arg->work;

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
        {
            void *m0[1];
            void *m1[1];
            void *m2[1];
            void *m3[1];
            void *m4[1];
            void *m5[1];
            void *m6[1];
            void *m7[1];
            void *m8[1];

            m0[0] = w->effect;
            EgoNdPart_free(m0);
            m1[0] = w->effect;
            func_01B16578(m1);
            m2[0] = &w->transform;
            func_01B13648(m2);
            m3[0] = &w->transform;
            func_01B135A0(m3);
            m4[0] = &w->scale;
            func_01B11E78(m4);
            m5[0] = &w->scale;
            func_01B11D80(m5);
            m6[0] = &w->origin;
            EgoNode_detach(m6);
            m7[0] = &w->origin;
            func_01B0DA98(m7);
            m8[0] = arg->task;
            EgoListItm_unlink(m8);
            w->state = 20000;
        }
        break;
    }
    w->timer--;
}
