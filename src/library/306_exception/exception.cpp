// Functions for Exception Support for -*- C++ -*- (gcc/cp/exception.cc).
// The original says #pragma implementation "exception" and includes "typeinfo"; see
// include/cp_runtime.h.
#define CP_RT_IMPL_EXCEPTION
#define CP_RT_TYPEINFO
#include "cp_runtime.h"

/* eh-common.h */
typedef void * (*__eh_matcher) (void *, void *, void *);

typedef struct __eh_info
{
  __eh_matcher match_function;
  short language;
  short version;
} __eh_info;

typedef struct exception_lang_info
{
  short language;
  short version;
} exception_lang_info;

typedef struct exception_descriptor
{
  void *runtime_id_field;
  exception_lang_info lang;
} exception_descriptor;

#define EH_LANG_C_PLUS_PLUS 4
#define CATCH_ALL_TYPE ((void *) -1)
#define NULL 0

/* Define terminate, unexpected, set_terminate, set_unexpected as
   well as the default terminate func and default unexpected func.  */

extern terminate_handler __terminate_func __attribute__((__noreturn__));

void
terminate ()
{
  __terminate_func ();
}

void
__default_unexpected ()
{
  terminate ();
}

static unexpected_handler __unexpected_func __attribute__((__noreturn__))
  = __default_unexpected;

terminate_handler
set_terminate (terminate_handler func)
{
  terminate_handler old = __terminate_func;

  __terminate_func = func;
  return old;
}

unexpected_handler
set_unexpected (unexpected_handler func)
{
  unexpected_handler old = __unexpected_func;

  __unexpected_func = func;
  return old;
}

void
unexpected ()
{
  __unexpected_func ();
}

/* C++-specific state about the current exception.
   This must match init_exception_processing().

   Note that handlers and caught are not redundant; when rethrown, an
   exception can have multiple active handlers and still be considered
   uncaught.  */

struct cp_eh_info
{
  __eh_info eh_info;
  void *value;
  void *type;
  void (*cleanup)(void *, int);
  bool caught;
  cp_eh_info *next;
  long handlers;
  void *original_value;
};

/* Language-specific EH info pointer, defined in libgcc2.  */

extern "C" cp_eh_info **__get_eh_info ();	// actually void **

/* Is P the type_info node for a pointer of some kind?  */

extern bool __is_pointer (void *);


/* OLD Compiler hook to return a pointer to the info for the current exception.
   Used by get_eh_info ().  This function is going away, but has to be
   here so that old code can still link, and still work.  */

extern "C" void *
__cp_exception_info (void)
{
  return &((*__get_eh_info ())->value);
}

/* Compiler hook to return a pointer to the info for the current exception.
   Used by get_eh_info ().  */

extern "C" cp_eh_info *
__cp_eh_info (void)
{
  cp_eh_info *p = (cp_eh_info *) *__get_eh_info ();
  return p;
}

/* Compiler hook to return a pointer to the info for the current exception,
   Set the caught bit, and push into the handler chain.  */

extern "C" cp_eh_info *
__start_cp_handler (void)
{
  cp_eh_info *p = (cp_eh_info *) *__get_eh_info ();
  p->caught = 1;
  p->handlers++;
  return p;
}

/* Allocate a buffer for a cp_eh_info and an exception object of size SIZE,
   and return a pointer to the beginning of the object's space.  */

extern "C" void * malloc (size_t);
extern "C" void *
__eh_alloc (size_t size)
{
  void *p = malloc (size);
  if (p == 0)
    terminate ();
  return p;
}

/* Free the memory for an cp_eh_info and associated exception, given
   a pointer to the cp_eh_info.  */

extern "C" void free (void *);
extern "C" void
__eh_free (void *p)
{
  free (p);
}

extern "C" void *__throw_type_match_rtti (const void *, const void *, void *);

/* Compiler hook to compare a caught type with the thrown type.  */

extern "C" void *
__cplus_type_matcher (__eh_info *info_, void *match_info,
		      exception_descriptor *exception_table)
{
  cp_eh_info *info = (cp_eh_info *)info_;

  /* No exception table implies the old style mechanism, so don't check. */
  if (exception_table != NULL
      && exception_table->lang.language != EH_LANG_C_PLUS_PLUS)
    return NULL;

  if (match_info == CATCH_ALL_TYPE)
    return info->value;

  /* we don't worry about version info yet, there is only one version! */
  
  void *match_type = ((void *(*)())match_info) ();
  void *new_ptr = __throw_type_match_rtti (match_type, info->type,
					   info->original_value);
  if (new_ptr)
    info->value = new_ptr;

  return new_ptr;
}

/* Compiler hook to push a new exception onto the stack.
   Used by expand_throw().  */

extern "C" void
__cp_push_exception (void *value, void *type, void (*cleanup)(void *, int))
{
  cp_eh_info *p = (cp_eh_info *) __eh_alloc (sizeof (cp_eh_info));

  p->value = value;
  p->type = type;
  p->cleanup = cleanup;
  p->handlers = 0;
  p->caught = false;
  p->original_value = value;

  p->eh_info.match_function = __cplus_type_matcher;
  p->eh_info.language = EH_LANG_C_PLUS_PLUS;
  p->eh_info.version = 1;

  cp_eh_info **q = __get_eh_info ();

  p->next = *q;
  *q = p;
}

/* Compiler hook to pop an exception that has been finalized.  Used by
   push_eh_cleanup().  P is the info for the exception caught by the
   current catch block.  */

extern "C" void
__cp_pop_exception (cp_eh_info *p)
{
  cp_eh_info **q = __get_eh_info ();

  --p->handlers;

  /* Don't really pop if there are still active handlers for our exception,
     or if our exception is being rethrown (i.e. if the active exception is
     our exception and it is uncaught).  */
  if (p->handlers != 0
      || (p == *q && !p->caught))
    return;

  for (; *q; q = &((*q)->next))
    if (*q == p)
      break;

  if (! *q)
    terminate ();

  *q = p->next;

  if (p->cleanup)
    /* 2 is a magic value for destructors; see build_delete().  */
    p->cleanup (p->value, 2);

  if (! __is_pointer (p->type))
    __eh_free (p->original_value);

  __eh_free (p);
}

extern "C" void
__uncatch_exception (void)
{
  cp_eh_info *p = (cp_eh_info *) *__get_eh_info ();
  if (p == 0)
    terminate ();
  p->caught = false;
}

/* As __unexpected, but with the exception specification checking done here.  */

extern "C" void
__check_eh_spec (int n, const void **spec)
{
  cp_eh_info *p = (cp_eh_info *) *__get_eh_info ();

  for (int i = 0; i < n; ++i)
    {
      if (__throw_type_match_rtti (spec[i], p->type, p->value))
	throw;
    }

  try
    {
      unexpected ();
    }
  catch (...)
    {
      // __exception_info is an artificial var pushed into each catch block.
      if (p != __exception_info)
	{
	  p = __exception_info;
	  for (int i = 0; i < n; ++i)
	    {
	      if (__throw_type_match_rtti (spec[i], p->type, p->value))
		throw;
	    }
	}

      const type_info &bad_exc = typeid (bad_exception);
      for (int i = 0; i < n; ++i)
	{
	  if (__throw_type_match_rtti (spec[i], &bad_exc, p->value))
	    throw bad_exception ();
	}

      terminate ();
    }
}

extern "C" void
__throw_bad_cast (void)
{
  throw bad_cast ();
}

extern "C" void
__throw_bad_typeid (void)
{
  throw bad_typeid ();
}

bool
uncaught_exception ()
{
  cp_eh_info *p = (cp_eh_info *) *__get_eh_info ();
  return p && ! p->caught;
}

/* typeid (*this) as the original compiler expanded it: gcc 2.95 build_typeid guards a
   dereferenced polymorphic pointer with a null test that calls __throw_bad_typeid.  The
   preserved 2.9-ee frontends predate that guard, so it is written out here.  */

const char * exception::
what () const
{
  return (this ? typeid (*this) : (__throw_bad_typeid (), *(const type_info *) 0)).name ();
}
