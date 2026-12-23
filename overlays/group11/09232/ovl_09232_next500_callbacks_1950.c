/* Overlay 09232: optional callbacks and particle cleanup. */
extern void *g_PppCurrentHeapMgr;
extern unsigned char D_01B00808[];
void _pppAllFreePObject(void *);
int particle_free_pobject_done(void *p)
{
    g_PppCurrentHeapMgr = D_01B00808;
    _pppAllFreePObject(p);
    return 1;
}
