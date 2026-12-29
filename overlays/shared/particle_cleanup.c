/* Twin callbacks for 09575 and 09574 (compiled with ee-gcc2.96). */
extern void *g_PppCurrentHeapMgr;
extern unsigned char g_particle_heap_mgr[];
void _pppAllFreePObject(void *);

int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
