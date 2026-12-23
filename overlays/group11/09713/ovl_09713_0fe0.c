extern int D_CNT;
extern char D_STR[];
extern int func_DBG(char *, ...);

int yu_yevon_stage_log_close(void)
{
    func_DBG(D_STR, D_CNT);
    return 1;
}
