/* Shared P6 -O0 helper: 2-arg forwarder (hash 483eef, 84B). */

extern void EgoChr_get_point_thunk(void *);

void ego_chr_get_point(register void *a0, register void *a1)
{
    void *msg[2];

    msg[0] = a0;
    msg[1] = a1;
    EgoChr_get_point_thunk(msg);
}
