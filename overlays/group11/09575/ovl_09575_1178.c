/* Twin callbacks for 09575 and 09574 (compiled with ee-gcc2.96). */
extern void *g_PppCurrentHeapMgr;
extern unsigned char D_01B00878[];
void _pppAllFreePObject(void *);

int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = D_01B00878;
    _pppAllFreePObject(p);
    return 1;
}
