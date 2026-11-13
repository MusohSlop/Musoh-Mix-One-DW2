/* /tmp/ccoai8hO.c: the constructor/destructor table file that collect2 (gcc 2.9x,
 * write_c_file_glob) generates at link time and compiles with the plain driver (no -O):
 * reg_frame/dereg_frame are -O0 code (frame pointer $s8, sp restored from $s8); the call
 * delay slots are filled by the assembler (reorder mode), not by the compiler.
 *
 * The layout below is collect2's own text: externs bound by asm label to each object's
 * symbol (collect2 writes "x<seq> __asm__ (\"name\")" because the names contain '$' and '.'),
 * frame_table[] (&_GLOBAL_$F$... of every object with EH frames, 0-terminated),
 * then reg_frame/dereg_frame. Every frame_table entry is an original global symbol.
 *
 * collect2 then writes __CTOR_LIST__ = { 13, the 12 _GLOBAL_$I$ constructors, reg_frame, 0 }
 * and __DTOR_LIST__ = { 6, the 5 _GLOBAL_$D$ destructors, dereg_frame, 0 } (0x32d4a8,
 * 0x32d4e8). They are left out of this unit: tools/data_verify.py compares every owned .data
 * section in full and cannot place pointers to this file's own static functions.
 */
typedef void entry_pt();

extern void *x13 __asm__ ("_GLOBAL_$F$terminate__Fv");
extern void *x14 __asm__ ("_GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N");
extern void *x15 __asm__ ("_GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT");
extern void *x16 __asm__ ("_GLOBAL_$F$__builtin_vec_delete.._.._src_gcc_cp_new2.ccHSajKi");
extern void *x17 __asm__ ("_GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang");
extern void *x18 __asm__ ("_GLOBAL_$F$_$_9type_info");
extern void *x19 __asm__ ("_GLOBAL_$F$before__C9type_infoRC9type_info");
extern void *x20 __asm__ ("_GLOBAL_$F$__default_terminate");
extern void *x21 __asm__ ("_GLOBAL_$F$nothrow");
	static void *frame_table[] = {
		&x13,
		&x14,
		&x15,
		&x16,
		&x17,
		&x18,
		&x19,
		&x20,
		&x21,
	0
};
/* This must match what's in frame.h.  */
struct object {
  void *pc_begin;
  void *pc_end;
  void *fde_begin;
  void *fde_array;
  unsigned int count;	/* __SIZE_TYPE__ */
  struct object *next;
};
extern void __register_frame_info_table (void *, struct object *);
extern void *__deregister_frame_info (void *);
static void reg_frame () {
	static struct object ob;
	__register_frame_info_table (frame_table, &ob);
	}
static void dereg_frame () {
	__deregister_frame_info (frame_table);
	}

