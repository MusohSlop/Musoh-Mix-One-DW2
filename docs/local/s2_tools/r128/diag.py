import re
NL = chr(92) + 'n'
p = 'src/gcc/global.c'; s = open(p).read()
dump = '''
static FILE *rtl_dump_file_diag;
static void
diag_dump (file, what)
     FILE *file; char *what;
{
  int i;
  if (!file) return;
  fprintf (file, "NL;; DIAG %s:NL", what);
  for (i = FIRST_PSEUDO_REGISTER; i < max_regno; i++)
    if (reg_renumber[i] >= 0)
      fprintf (file, "%d in %d  ", i, reg_renumber[i]);
  fprintf (file, "NL");
}

'''.replace('NL', NL)
a = s.index('\nglobal_alloc (file)')
a = s.rindex('\n\n', 0, a) + 1
s = s[:a] + dump + s[a:]
def rep(a, b):
    global s
    assert s.count(a) == 1, a
    s = s.replace(a, b)
rep('      global_init (file, (pass == 0));\n', '      diag_dump (file, "local-alloc");\n      global_init (file, (pass == 0));\n')
rep('      build_insn_chain (get_insns ());\n', '      diag_dump (file, "global-alloc");\n      build_insn_chain (get_insns ());\n')
rep('''      if (reg_renumber[regno] >= 0)
	{
	  REGNO (regno_reg_rtx[regno]) = reg_renumber[regno];''', '''      if (rtl_dump_file_diag) fprintf (rtl_dump_file_diag, ";; DIAG retry %d -> %dNL", regno, reg_renumber[regno]);
      if (reg_renumber[regno] >= 0)
	{
	  REGNO (regno_reg_rtx[regno]) = reg_renumber[regno];'''.replace('NL', NL))
rep('global_alloc (file)\n     FILE *file;\n{\n', 'global_alloc (file)\n     FILE *file;\n{\n  rtl_dump_file_diag = file;\n')
open(p, 'w').write(s)
print(s.count('DIAG'))
