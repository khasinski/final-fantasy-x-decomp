/* Shared P6 -O0 helper: 3-arg forwarder (hash 21db7c, 100B). */

extern void EgoChr_get_optpos_thunk(void *);

void ego_chr_get_optpos(register void *a0, register int a1, register void *a2)
{
    struct {
        void *a0;
        int a1;
        void *a2;
    } msg;

    msg.a0 = a0;
    msg.a1 = a1;
    msg.a2 = a2;
    EgoChr_get_optpos_thunk(&msg);
}
