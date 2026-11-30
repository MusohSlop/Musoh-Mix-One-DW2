/* port/host_windows/host.h: shared declarations of the Windows host (dw2host.dll). */
#ifndef DW2_HOST_WINDOWS_HOST_H
#define DW2_HOST_WINDOWS_HOST_H

#include <windows.h>
#include "dw2_host.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* ---------------------------------------------------------------- the loaded image (host_main.c) */

extern u32 img_lo, img_hi;          /* the image's loaded range */
extern u32 img_text_lo, img_text_hi; /* its executable segment */
void *img_symbol(const char *name);  /* a defined symbol of the image (.symtab), or 0 */
const char *img_symbol_at(u32 addr, u32 *offset);   /* the function or object containing addr, or 0 */
void host_log(const char *fmt, ...);
void host_fatal(const char *fmt, ...) __attribute__((noreturn));
extern char host_dir[MAX_PATH];     /* the folder of dw2.exe, with a trailing backslash */
extern HMODULE host_module;         /* dw2host.dll: the process's module for windows and resources */

/* call image code with a 16-byte aligned stack, as the i386 System V ABI requires (the image's code keeps
   aligned 16-byte locals on the stack; this DLL's code may be entered with 4-byte alignment) */
u32 call_image4(const void *fn, u32 a, u32 b, u32 c, u32 d);
#define CALL_IMAGE0(fn) call_image4((const void *)(fn), 0, 0, 0, 0)
#define CALL_IMAGE1(fn, a) call_image4((const void *)(fn), (u32)(a), 0, 0, 0)
#define CALL_IMAGE2(fn, a, b) call_image4((const void *)(fn), (u32)(a), (u32)(b), 0, 0)
#define CALL_IMAGE3(fn, a, b, c) call_image4((const void *)(fn), (u32)(a), (u32)(b), (u32)(c), 0)

/* ---------------------------------------------------------------- Linux C library (linux_abi.c) */

void *lx_resolve(const char *name);  /* the host's definition of an imported name, or 0 */
void lx_run_exit_handlers(void);
void lx_thread_setup(void);          /* a fresh thread block at %fs:0x14 for the calling thread */
void lx_thread_pool_init(void);      /* the threads pthread_create hands out (start-up only) */
void host_exit(int code) __attribute__((noreturn));
/* the crash log (host_main.c): a note on what happened for it; the file itself, once (its name, or 0) */
void host_crash_note(const char *fmt, ...);
const char *host_crash_log(const char *what, int box);

/* ---------------------------------------------------------------- signals (signals.c) */

void sig_init(DWORD game_thread_id, HANDLE game_thread);
int lx_sigaction(int sig, const void *act, void *old);
void *lx_signal(int sig, void *handler);
int lx_setitimer(int which, const void *nv, void *old);
int lx_pause(void);
int lx_pthread_sigmask(int how, const void *set, void *old);
void sig_host_enter(void);           /* the game thread enters a host call that may lock or block */
void sig_host_leave(void);           /* ... and leaves it: a signal that arrived meanwhile runs now */
int sig_wait_us(long long us);       /* wait (alertable for the game thread's signals); 1 if a signal ran */
long long host_now_us(void);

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
