/* Minimal newlib (PS2 SDK, ~2000) declarations shared by the src/library/3xx newlib units. */
#ifndef NEWLIB_H
#define NEWLIB_H

#define _CONST const
#define _PTR void *
#define _VOID void
#define _AND ,
#define _DEFUN(name, arglist, args) name(args)
#define _EXFUN(name, proto) name proto
#define NULL ((void *)0)

typedef unsigned int size_t;
typedef int ssize_t;
typedef long _fpos_t;
typedef long off_t;
typedef int _off_t;

struct __sbuf {
  unsigned char *_base;
  int _size;
};

struct _reent;

typedef struct __sFILE {
  unsigned char *_p;	/* 0 */
  int _r;		/* 4 */
  int _w;		/* 8 */
  short _flags;		/* 12 */
  short _file;		/* 14 */
  struct __sbuf _bf;	/* 16 */
  int _lbfsize;		/* 24 */
  void *_cookie;	/* 28 */
  int (*_read)(void *, char *, int);		/* 32 */
  int (*_write)(void *, const char *, int);	/* 36 */
  _fpos_t (*_seek)(void *, _fpos_t, int);	/* 40 */
  int (*_close)(void *);			/* 44 */
  struct __sbuf _ub;	/* 48 */
  unsigned char *_up;	/* 56 */
  int _ur;		/* 60 */
  unsigned char _ubuf[3];	/* 64 */
  unsigned char _nbuf[1];	/* 67 */
  struct __sbuf _lb;	/* 68 */
  int _blksize;		/* 76 */
  int _offset;		/* 80 */
  struct _reent *_data;	/* 84 */
} FILE;

struct _glue {
  struct _glue *_next;
  int _niobs;
  FILE *_iobs;
};

struct _Bigint {
  struct _Bigint *_next;
  int _k, _maxwds, _sign, _wds;
  unsigned int _x[1];
};

#define _ATEXIT_SIZE 32
struct _atexit {
  struct _atexit *_next;
  int _ind;
  void (*_fns[_ATEXIT_SIZE])(void);
};

struct __tm {
  int __tm_sec, __tm_min, __tm_hour, __tm_mday, __tm_mon, __tm_year, __tm_wday, __tm_yday, __tm_isdst;
};

#define _REENT_EMERGENCY_SIZE 25
#define _REENT_ASCTIME_SIZE 26
#define _N_LISTS 30

struct _reent {
  int _errno;			/* 0 */
  FILE *_stdin, *_stdout, *_stderr;	/* 4 */
  int _inc;			/* 16 */
  char _emergency[_REENT_EMERGENCY_SIZE];	/* 20 */
  int _current_category;	/* 48 */
  const char *_current_locale;	/* 52 */
  int __sdidinit;		/* 56 */
  void (*__cleanup)(struct _reent *);	/* 60 */
  struct _Bigint *_result;	/* 64 */
  int _result_k;		/* 68 */
  struct _Bigint *_p5s;		/* 72 */
  struct _Bigint **_freelist;	/* 76 */
  int _cvtlen;			/* 80 */
  char *_cvtbuf;		/* 84 */
  union {
    struct {
      unsigned int _rand_next;	/* 88 */
      char *_strtok_last;
      char _asctime_buf[_REENT_ASCTIME_SIZE];
      struct __tm _localtime_buf;
      int _gamma_signgam;
    } _reent;
    struct {
      unsigned char *_nextf[_N_LISTS];
      unsigned int _nmalloc[_N_LISTS];
    } _unused;
  } _new;
  struct _atexit *_atexit;
  struct _atexit _atexit0;
  void (**_sig_func)(int);
  struct _glue __sglue;
  FILE __sf[3];
};

extern struct _reent *_impure_ptr;
#define _REENT _impure_ptr


#define __SLBF	0x0001
#define __SNBF	0x0002
#define __SRD	0x0004
#define __SWR	0x0008
#define __SRW	0x0010
#define __SEOF	0x0020
#define __SERR	0x0040
#define __SMBF	0x0080
#define __SAPP	0x0100
#define __SSTR	0x0200
#define __SOPT	0x0400
#define __SNPT	0x0800
#define __SOFF	0x1000
#define __SMOD	0x2000

#define ENOMEM 12
#define EINVAL 22

void *_malloc_r(struct _reent *, size_t);
void _free_r(struct _reent *, void *);
void *_realloc_r(struct _reent *, void *, size_t);
void *memset(void *, int, size_t);
void *memcpy(void *, const void *, size_t);
int fflush(FILE *);
int _fwalk(struct _reent *, int (*)());
void __sinit(struct _reent *);
int __sread(void *, char *, int);
int __swrite(void *, const char *, int);
_fpos_t __sseek(void *, _fpos_t, int);
int __sclose(void *);


typedef char *va_list;
#define va_start(ap,last) ((ap)=(char*)__builtin_next_arg(last)-(__builtin_args_info(2)>=8?0:(8-__builtin_args_info(2))*8))
#define va_arg(ap,T) (*(T*)((ap+=8)-8))
#define va_end(ap)

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

long _read_r(struct _reent *, int, void *, size_t);
long _write_r(struct _reent *, int, const void *, size_t);
off_t _lseek_r(struct _reent *, int, off_t, int);
int _close_r(struct _reent *, int);
int _vfprintf_r(struct _reent *, FILE *, const char *, va_list);
int vfprintf(FILE *, const char *, va_list);

struct __siov {
  const void *iov_base;
  size_t iov_len;
};
struct __suio {
  struct __siov *uio_iov;
  int uio_iovcnt;
  int uio_resid;
};
int __sfvwrite(FILE *, struct __suio *);
#define BUFSIZ 1024
#define EOF (-1)
typedef int wchar_t;

/* stdio local.h */
#define CHECK_INIT(fp) \
  do { if ((fp)->_data == 0) (fp)->_data = _REENT; \
       if (!(fp)->_data->__sdidinit) __sinit ((fp)->_data); } while (0)

#define HASUB(fp) ((fp)->_ub._base != NULL)
#define FREEUB(fp) { \
	if ((fp)->_ub._base != (fp)->_ubuf) \
		_free_r(fp->_data, (char *)(fp)->_ub._base); \
	(fp)->_ub._base = NULL; \
}
#define HASLB(fp) ((fp)->_lb._base != NULL)
#define FREELB(fp) { _free_r(fp->_data,(char *)(fp)->_lb._base); (fp)->_lb._base = NULL; }

void __smakebuf(FILE *);
int __swsetup(FILE *);
void _cleanup_r(struct _reent *);

/* sys/stat.h */
struct stat
{
  short st_dev;
  unsigned short st_ino;
  unsigned int st_mode;
  unsigned short st_nlink;
  unsigned short st_uid;
  unsigned short st_gid;
  short st_rdev;
  long st_size;
  long st_atime;
  long st_spare1;
  long st_mtime;
  long st_spare2;
  long st_ctime;
  long st_spare3;
  long st_blksize;
  long st_blocks;
  long st_spare4[2];
};
#define S_IFMT  0170000
#define S_IFCHR 0020000
#define S_IFREG 0100000
int _fstat_r(struct _reent *, int, struct stat *);
int isatty(int);

#endif
