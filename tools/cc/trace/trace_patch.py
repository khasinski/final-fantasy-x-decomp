#!/usr/bin/env python3
"""Make ee-gcc 2.9-991111-01 record why it chose registers and instruction order. See docs/COMPILER_TRACE.md.

Run once in the gcc directory of the patched compiler source:  python3 .../tools/cc/trace/trace_patch.py
The inserted C code is under the licence of the file it goes into (GNU GPL version 2 or later).
"""
import re
def sub(p,pairs):
    t=open(p,encoding='latin1').read()
    for a,b in pairs:
        assert t.count(a)==1,(p,t.count(a),a[:70]); t=t.replace(a,b)
    open(p,'w',encoding='latin1').write(t)
# ---- helpers
t=open('toplev.c',encoding='latin1').read()
t+=r'''
/* EE_TRACE: with this environment variable set to a file name, the compiler appends its reasons for register and
   scheduling choices to that file. It never changes the code. */
FILE *ee_trace;
static int *ee_line; static int ee_nline;

static char *
ee_find_name (block, regno)
     tree block; int regno;
{
  for (; block; block = BLOCK_CHAIN (block))
    {
      tree v; char *s;
      for (v = BLOCK_VARS (block); v; v = TREE_CHAIN (v))
	if (TREE_CODE (v) == VAR_DECL && DECL_NAME (v) && DECL_RTL (v) && GET_CODE (DECL_RTL (v)) == REG
	    && REGNO (DECL_RTL (v)) == regno)
	  return IDENTIFIER_POINTER (DECL_NAME (v));
      if ((s = ee_find_name (BLOCK_SUBBLOCKS (block), regno)) != 0)
	return s;
    }
  return 0;
}

/* "p85 'work' line 12": the pseudo, the variable that lives in it, and the line that first sets it */
char *
ee_name (regno)
     int regno;
{
  static char buf[8][120]; static int n;
  char *b = buf[n = (n + 1) & 7], *s = 0; tree a;
  for (a = DECL_ARGUMENTS (current_function_decl); a && !s; a = TREE_CHAIN (a))
    if (DECL_NAME (a) && DECL_RTL (a) && GET_CODE (DECL_RTL (a)) == REG && REGNO (DECL_RTL (a)) == regno)
      s = IDENTIFIER_POINTER (DECL_NAME (a));
  if (!s)
    s = ee_find_name (DECL_INITIAL (current_function_decl), regno);
  sprintf (b, "p%d%s%.60s%s", regno, s ? " '" : "", s ? s : "", s ? "'" : "");
  if (regno < ee_nline && ee_line[regno])
    sprintf (b + strlen (b), " line %d", ee_line[regno]);
  return b;
}

void
ee_trace_function (pass)
     char *pass;
{
  char *f = getenv ("EE_TRACE"); rtx i, s; int line = 0;
  if (!f) return;
  if (!ee_trace && !(ee_trace = fopen (f, "a"))) return;
  fprintf (ee_trace, "\n== %s %s\n", IDENTIFIER_POINTER (DECL_NAME (current_function_decl)), pass);
  ee_nline = max_reg_num (); ee_line = (int *) xrealloc (ee_line, ee_nline * sizeof (int));
  bzero ((char *) ee_line, ee_nline * sizeof (int));
  for (i = get_insns (); i; i = NEXT_INSN (i))
    if (GET_CODE (i) == NOTE && NOTE_LINE_NUMBER (i) > 0)
      line = NOTE_LINE_NUMBER (i);
    else if (GET_RTX_CLASS (GET_CODE (i)) == 'i' && (s = single_set (i)) != 0 && GET_CODE (SET_DEST (s)) == REG
	     && REGNO (SET_DEST (s)) < ee_nline && !ee_line[REGNO (SET_DEST (s))])
      ee_line[REGNO (SET_DEST (s))] = line;
}
'''
open('toplev.c','w',encoding='latin1').write(t)
DECL='\nextern FILE *ee_trace;\nextern char *ee_name ();\nextern void ee_trace_function ();\n'
# ---- local allocation
sub('local-alloc.c',[
('static void block_alloc\t\tPROTO((int));',DECL+'static void block_alloc\t\tPROTO((int));'),
('''      if (qty_phys_num_sugg[q] != 0 || qty_phys_num_copy_sugg[q] != 0)
	qty_phys_reg[q] = find_free_reg (qty_min_class[q], qty_mode[q], q,
					 0, 1, qty_birth[q], qty_death[q]);
''','''      if (qty_phys_num_sugg[q] != 0 || qty_phys_num_copy_sugg[q] != 0)
	{
	qty_phys_reg[q] = find_free_reg (qty_min_class[q], qty_mode[q], q,
					 0, 1, qty_birth[q], qty_death[q]);
	if (ee_trace) ee_local (b, q, "suggested by a copy or operation with a hard register");
	}
'''),
('''  /* Now propagate the register assignments
     to the pseudo regs belonging to the qtys.  */
''','''  if (ee_trace)
    for (i = 0; i < next_qty; i++)
      ee_local (b, qty_order[i], (char *) 0);

  /* Now propagate the register assignments
     to the pseudo regs belonging to the qtys.  */
'''),
])
t=open('local-alloc.c',encoding='latin1').read()
# definition before block_alloc
i=t.index('/* Allocate hard regs to the pseudo regs used only within block number B.')
t=t[:i]+r'''/* Trace: the choice for quantity Q of block B, and who holds the registers that come before it */
#define EE_PRI(q) ((int) (((double) (floor_log2 (qty_n_refs[q]) * qty_n_refs[q] * qty_size[q]) \
	  / (qty_death[q] - qty_birth[q])) * 10000))
static void
ee_local (b, q, why)
     int b, q; char *why;
{
  int i, k, r = qty_phys_reg[q];
  if (why && r < 0) return;
  fprintf (ee_trace, "local b%d %s -> %s  priority %d (refs %d, life %d..%d, calls %d)%s%s\n", b, ee_name (qty_first_reg[q]),
	   r < 0 ? "none, left to global" : reg_names[r], EE_PRI (q), qty_n_refs[q], qty_birth[q], qty_death[q],
	   qty_n_calls_crossed[q], why ? "  " : "", why ? why : "");
  for (i = reg_next_in_qty[qty_first_reg[q]]; i >= 0; i = reg_next_in_qty[i])
    fprintf (ee_trace, "    shares with %s\n", ee_name (i));
  if (why) return;
  for (i = 0; i < FIRST_PSEUDO_REGISTER; i++)
    {
#ifdef REG_ALLOC_ORDER
      int regno = reg_alloc_order[i];
#else
      int regno = i;
#endif
      if (regno == r) break;
      if (fixed_regs[regno] || !TEST_HARD_REG_BIT (reg_class_contents[(int) qty_min_class[q]], regno)) continue;
      if (qty_n_calls_crossed[q] && call_used_regs[regno]) continue;
      for (k = 0; k < next_qty; k++)
	if (k != q && qty_phys_reg[k] == regno && qty_birth[k] < qty_death[q] + 2 && qty_death[k] + 2 > qty_birth[q])
	  break;
      if (k < next_qty)
	fprintf (ee_trace, "    not %s: %s, life %d..%d%s\n", reg_names[regno], ee_name (qty_first_reg[k]), qty_birth[k], qty_death[k],
		 qty_birth[k] < qty_death[q] && qty_death[k] > qty_birth[q] ? "" : " (only next to it)");
      else
	fprintf (ee_trace, "    not %s: a hard register or a parameter is live\n", reg_names[regno]);
    }
}

'''+t[i:]
open('local-alloc.c','w',encoding='latin1').write(t)
# ---- global allocation
sub('global.c',[
('static int allocno_compare\tPROTO((const GENERIC_PTR, const GENERIC_PTR));',DECL+'static int allocno_compare\tPROTO((const GENERIC_PTR, const GENERIC_PTR));'),
('''  /* Set up the memory pool we will use here.  */
''','''  if (ee_trace) fprintf (ee_trace, "-- global, in the order of allocation\\n");
  /* Set up the memory pool we will use here.  */
'''),
('''  /* Did we find a register?  */

  if (best_reg >= 0)
    {
      register int lim, j;
''','''  if (ee_trace)
    {
      int a, k;
      fprintf (ee_trace, "global%s %s -> %s  priority %d (refs %d, life %d, calls %d)\\n", retrying ? " (again, in reload)" : "",
	       ee_name (pseudo), best_reg < 0 ? "MEMORY" : reg_names[best_reg],
	       (int) (((double) (floor_log2 (allocno_n_refs[allocno]) * allocno_n_refs[allocno]) / allocno_live_length[allocno])
		      * 10000 * allocno_size[allocno]),
	       allocno_n_refs[allocno], allocno_live_length[allocno], allocno_calls_crossed[allocno]);
      if (best_reg >= 0 && TEST_HARD_REG_BIT (hard_reg_copy_preferences[allocno], best_reg))
	fprintf (ee_trace, "    preferred: copied to or from it\\n");
      else if (best_reg >= 0 && TEST_HARD_REG_BIT (hard_reg_preferences[allocno], best_reg))
	fprintf (ee_trace, "    preferred: used together with it\\n");
      else for (a = 0; a < FIRST_PSEUDO_REGISTER; a++)
	{
#ifdef REG_ALLOC_ORDER
	  int regno = reg_alloc_order[a];
#else
	  int regno = a;
#endif
	  if (regno == best_reg) break;
	  if (TEST_HARD_REG_BIT (used2, regno)) continue;
	  if (!TEST_HARD_REG_BIT (used1, regno))
	    fprintf (ee_trace, "    not %s: %s\\n", reg_names[regno], TEST_HARD_REG_BIT (regs_someone_prefers[allocno], regno)
		     ? "free, but another variable prefers it" : !TEST_HARD_REG_BIT (regs_used_so_far, regno)
		     ? "free, but not used so far" : "free, but its mode does not fit");
	  else
	    {
	      for (k = 0; k < max_allocno; k++)
		if (k != allocno && reg_renumber[allocno_reg[k]] == regno && (CONFLICTP (allocno, k) || CONFLICTP (k, allocno)))
		  break;
	      fprintf (ee_trace, "    not %s: %s\\n", reg_names[regno],
		       k < max_allocno ? ee_name (allocno_reg[k]) : "a local variable or a hard register lives there");
	    }
	}
    }

  /* Did we find a register?  */

  if (best_reg >= 0)
    {
      register int lim, j;
'''),
])
# ---- scheduler
t=open('haifa-sched.c',encoding='latin1').read()
a='/* Resort the array A in which only element at index N may be out of order.  */'
assert t.count(a)==1
t=t.replace(a,r'''/* Trace: why rank_for_schedule prefers TMP to TMP2; the same tests in the same order */
extern FILE *ee_trace;
static void print_insn PROTO ((char *, rtx, int));
static char *
ee_rank_reason (tmp, tmp2)
     rtx tmp, tmp2;
{
  static char buf[160]; rtx link; int c[2], n[2], i; rtx x[2];
  x[0] = tmp; x[1] = tmp2;
  if (INSN_PRIORITY (tmp) != INSN_PRIORITY (tmp2))
    { sprintf (buf, "longer path to the end: %d > %d", INSN_PRIORITY (tmp), INSN_PRIORITY (tmp2)); return buf; }
  if (!reload_completed && INSN_REG_WEIGHT (tmp) != INSN_REG_WEIGHT (tmp2))
    { sprintf (buf, "fewer new registers: %d < %d", INSN_REG_WEIGHT (tmp), INSN_REG_WEIGHT (tmp2)); return buf; }
  if (INSN_BB (tmp) != INSN_BB (tmp2))
    return "from the block itself, or less speculative";
  for (i = 0; i < 2; i++)
    {
      c[i] = 3;
      if (last_scheduled_insn && (link = find_insn_list (x[i], INSN_DEPEND (last_scheduled_insn))) != 0
	  && insn_cost (last_scheduled_insn, link, x[i]) != 1)
	c[i] = REG_NOTE_KIND (link) == 0 ? 1 : 2;
      for (n[i] = 0, link = INSN_DEPEND (x[i]); link; link = XEXP (link, 1))
	n[i]++;
    }
  if (c[0] != c[1])
    return "the other one waits for the result of the last instruction";
  if (n[0] != n[1])
    { sprintf (buf, "more instructions depend on it: %d > %d", n[0], n[1]); return buf; }
  return "order in the source";
}

'''+a)
a='''      /* Issue insns from ready list.
         It is important to count down from n_ready, because n_ready may change
         as insns are issued.  */
'''
assert t.count(a)==1
t=t.replace(a,'''      if (ee_trace && n_ready > 1)
	{
	  char s[4096], s2[4096];
	  rtx one = ready[n_ready - 1], two = ready[n_ready - 2];
	  print_insn (s, one, 0); print_insn (s2, two, 0);
	  fprintf (ee_trace, "sched%d b%d t%d  %d {%.90s} before %d {%.90s}: %s\\n", reload_completed ? 2 : 1, target_bb, clock_var,
		   INSN_UID (one), s, INSN_UID (two), s2, ee_rank_reason (one, two));
	}

'''+a)
open('haifa-sched.c','w',encoding='latin1').write(t)
sub('toplev.c',[
('      TIMEVAR (sched_time, schedule_insns (rtl_dump_file));','      ee_trace_function ("before register allocation");\n      TIMEVAR (sched_time, schedule_insns (rtl_dump_file));'),
('	       local_alloc ();','	       ee_trace_function ("registers");\n	       local_alloc ();'),
('      TIMEVAR (sched2_time, schedule_insns (rtl_dump_file));','      ee_trace_function ("after register allocation");\n      TIMEVAR (sched2_time, schedule_insns (rtl_dump_file));'),
])
t=open('toplev.c',encoding='latin1').read();i=t.index('extern void dump_local_alloc ();');open('toplev.c','w',encoding='latin1').write(t[:i]+'extern void ee_trace_function ();\n'+t[i:])
