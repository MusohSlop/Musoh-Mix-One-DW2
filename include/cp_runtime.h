/* gcc 2.9-ee-991111 C++ runtime headers (gcc/cp/inc/exception, new, typeinfo), shared by
 * the libgcc C++ objects exception.cc, new*.cc, tinfo*.cc.  std is not honoured
 * (-fno-honor-std): everything lives in the global namespace, as the mangled names show.
 * Sections are selected with CP_RT_NEW / CP_RT_TYPEINFO (typeinfo after exception, as
 * the original typeinfo header includes <exception>).
 *
 * The originals are separate headers with `#pragma interface "<header>"`, and each .cc that
 * implements one says `#pragma implementation "<header>"` (inline members, vtables and type
 * info functions are emitted there). tools/cc.py preprocesses with -P, so the header text
 * reaches cc1plus as part of the main file; the same effect is had by switching the main file
 * between interface (#pragma interface) and implementation (#pragma implementation followed
 * by #pragma interface) at each header boundary, selected by CP_RT_IMPL_<HEADER>. */
#ifndef CP_RUNTIME_H
#define CP_RUNTIME_H

typedef unsigned int size_t;

/* ---- exception ---- */
#ifdef CP_RT_IMPL_EXCEPTION
#pragma implementation
#endif
#ifndef CP_RT_NO_INTERFACE
#pragma interface
#endif
extern "C++" {

class exception {
public:
  exception () { }
  virtual ~exception () { }
  virtual const char* what () const;
};

class bad_exception : public exception {
public:
  bad_exception () { }
  virtual ~bad_exception () { }
};

typedef void (*terminate_handler) ();
typedef void (*unexpected_handler) ();

terminate_handler set_terminate (terminate_handler);
void terminate () __attribute__ ((__noreturn__));
unexpected_handler set_unexpected (unexpected_handler);
void unexpected () __attribute__ ((__noreturn__));
bool uncaught_exception ();

} // extern "C++"

#ifdef CP_RT_NEW
/* ---- new ---- */
#ifdef CP_RT_IMPL_NEW
#pragma implementation
#endif
#pragma interface
extern "C++" {

  class bad_alloc : public exception {
  public:
    virtual const char* what() const throw() { return "bad_alloc"; }
  };

  struct nothrow_t {};
  extern const nothrow_t nothrow;
  typedef void (*new_handler)();
  new_handler set_new_handler (new_handler);

// replaceable signatures
void *operator new (size_t) throw (bad_alloc);
void *operator new[] (size_t) throw (bad_alloc);
void operator delete (void *) throw();
void operator delete[] (void *) throw();
void *operator new (size_t, const nothrow_t&) throw();
void *operator new[] (size_t, const nothrow_t&) throw();
void operator delete (void *, const nothrow_t&) throw();
void operator delete[] (void *, const nothrow_t&) throw();

// default placement versions of operator new
inline void *operator new(size_t, void *place) throw() { return place; }
inline void *operator new[](size_t, void *place) throw() { return place; }
} // extern "C++"
#endif

#ifdef CP_RT_TYPEINFO
/* ---- typeinfo ---- */
/* Named pragmas: an earlier bare #pragma implementation (exception) must not make this
   header implemented too. */
#ifdef CP_RT_IMPL_TYPEINFO
#pragma implementation "typeinfo"
#endif
#ifndef CP_RT_NO_INTERFACE
#pragma interface "typeinfo"
#endif
extern "C++" {

class type_info {
private:
  // assigning type_info is not supported.  made private.
  type_info& operator= (const type_info&);
  type_info (const type_info&);

protected:
  explicit type_info (const char *n): _name (n) { }

  const char *_name;

public:
  // destructor
  virtual ~type_info ();
    
  bool before (const type_info& arg) const;
  const char* name () const
    { return _name; }
  bool operator== (const type_info& arg) const;
  bool operator!= (const type_info& arg) const;
};

inline bool type_info::
operator!= (const type_info& arg) const
{
  return !operator== (arg);
}

class bad_cast : public exception {
public:
  bad_cast() { }
  virtual ~bad_cast() { }
};

class bad_typeid : public exception {
 public:
  bad_typeid () { }
  virtual ~bad_typeid () { }
};

} // extern "C++"
#endif

#endif
