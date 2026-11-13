// Methods for type_info for -*- C++ -*- Run Time Type Identification (gcc/cp/tinfo2.cc),
// first part: type_info::before. typeinfo is only an interface here (#pragma interface),
// as in the original, which includes "tinfo.h" without implementing it.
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

bool type_info::
before (const type_info &arg) const
{
  return __builtin_strcmp (name (), arg.name ()) < 0;
}
