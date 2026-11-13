// Methods for type_info for -*- C++ -*- Run Time Type Identification (gcc/cp/tinfo.cc),
// first part: type_info itself. The original says #pragma implementation "typeinfo";
// the __user/__si/__class_type_info parts of tinfo.h and tinfo.cc are not reproduced yet.
#pragma implementation
#pragma interface

typedef unsigned int size_t;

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
  bool operator!= (const type_info& arg) const
    { return !operator== (arg); }
};

} // extern "C++"

// This file contains the minimal working set necessary to link with code
// that uses virtual functions and -frtti but does not actually use RTTI
// functionality.

type_info::
~type_info ()
{ }

bool type_info::
operator== (const type_info& arg) const
{
  return (&arg == this) || (__builtin_strcmp (name (), arg.name ()) == 0);
}
