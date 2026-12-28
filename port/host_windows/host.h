/* port/host_windows/host.h: shared declarations of the Windows game host. */
#ifndef DW2_HOST_WINDOWS_HOST_H
#define DW2_HOST_WINDOWS_HOST_H

#include <windows.h>
#include "dw2_host.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
/* an address as an integer: 4 bytes in the 32-bit program, 8 in the 64-bit one (pc_link.py --m64) */
typedef UINT_PTR haddr;

/* Windows process and thread counters use 100 ns units. */
static inline ULONGLONG host_time_count(FILETIME time)
{
    return ((ULONGLONG)time.dwHighDateTime << 32) | time.dwLowDateTime;
}

/* ---------------------------------------------------------------- the program (host_main.c) */

extern haddr img_lo, img_hi;          /* the program's image where Windows put it */
extern haddr img_text_lo, img_text_hi; /* its code */
void *img_symbol(const char *name);  /* a function or global of the program by name (its symbol table), or 0 */
const char *img_symbol_at(haddr addr, u32 *offset);   /* the function or object containing addr, or 0 */
void host_log(const char *fmt, ...);
void host_log_write(const char *s, unsigned int n);
void host_fatal(const char *fmt, ...) __attribute__((noreturn));
extern char host_dir[MAX_PATH];     /* the program's folder, with a trailing backslash */
extern HMODULE host_module;         /* the program: the module for windows and resources */
void host_exit(int code) __attribute__((noreturn));
/* the crash log (host_main.c): a note on what happened for it; the file itself, once (its name, or 0) */
void host_crash_note(const char *fmt, ...);
const char *host_crash_log(const char *what, int box);
long long host_now_us(void);        /* a monotonic clock, in microseconds (posix.c) */

/* ---------------------------------------------------------------- window, pad (video.c, input.c) */

void video_init(void);
void video_run(void) __attribute__((noreturn));   /* the window's message loop, on the first thread */
void video_present(const unsigned char *rgb, int w, int h);
void video_screenshot(void);        /* save the newest frame (screenshots, any thread) */
extern volatile int video_focused;
int input_pad(int port, unsigned int *buttons, unsigned char sticks[4]);
void input_rumble(int port, int small, int large);
void input_rumble_off(void);
void audio_init(void);
void audio_start(int rate, void (*render)(short *out, int frames));
void input_init(void);

#endif
