/* One function shared by containers 09428, 09465, 09579; the includer declares the types and externs. */
void aqua_breath_target_splash_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int chr = g_RcefMainCtx.targets[t->frame[t->sp].count];
    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, chr, 6);
    rcefObjSetMode(o, 0x10);
    o->scale[0] = 0.18f;
    o->scale[1] = 0.18f;
    o->scale[2] = 0.18f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}
