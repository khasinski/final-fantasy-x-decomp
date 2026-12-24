/* One function shared by containers 09237, 09460: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[t->frame[t->sp].count], 6);
    rcefObjSetMode(o, 0x10);
    o->scale[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, SHARED_S1);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}
