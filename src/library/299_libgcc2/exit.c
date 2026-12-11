/* libgcc2.c, L_exit */
extern void __do_global_dtors (void);
extern void _cleanup (void);
extern void _exit (int);

void
exit (int status)
{
  __do_global_dtors ();
  _cleanup ();
  _exit (status);
}
