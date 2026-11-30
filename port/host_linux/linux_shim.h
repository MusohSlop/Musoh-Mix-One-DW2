/* linux_shim.h: what port/host_windows/vk.c takes from Windows, for the Linux host (vk.c is built with
   -D DW2_HOST_LINUX and includes this in place of host.h).

   The renderer is Vulkan and nearly all of it is the same on both systems. It asks its system for memory, a lock,
   the time, the log, a file to write a screenshot to, the window's size, the Vulkan library and a surface for the
   window. Those few calls are given here under the names vk.c uses, on the C library, pthreads and the host's own
   functions (host_linux.c: the window is SDL's). Exclusive full screen is a Windows extension; its types stand
   here only so the code compiles, and its paths are never taken (the device has no such extension). */
#ifndef DW2_LINUX_SHIM_H
#define DW2_LINUX_SHIM_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dlfcn.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/time.h>
#include "dw2_host.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef void *HWND;
typedef void *HMODULE;
typedef FILE *HANDLE;
typedef unsigned int DWORD;
typedef size_t SIZE_T;
typedef int LONG;
typedef struct { int left, top, right, bottom; } RECT;
typedef struct { int wYear, wMonth, wDay, wHour, wMinute, wSecond, wMilliseconds; } SYSTEMTIME;
#define MAX_PATH 1024
#define INVALID_HANDLE_VALUE ((HANDLE)0)

/* ---- the host (host_linux.c) */
void host_log(const char *fmt, ...);
void host_fatal(const char *fmt, ...) __attribute__((noreturn));
long long host_now_us(void);
extern char host_dir[MAX_PATH];          /* the program's folder, with its slash */
void linux_drawable_size(int *w, int *h);
int linux_vk_extensions(const char **names, int max);
int linux_vk_surface(void *instance, void *surface);
int linux_window_is_front(void);
#define host_module 0

/* atoi of our own: the C library's is, with today's headers, a call that only a C library of 2023 on has
   (__isoc23_strtol), and the program is to start on older systems too */
static inline int dw2_atoi(const char *s)
{
    int n = 0, neg = 0;
    while (*s == ' ' || *s == '	') s++;
    if (*s == '-') { neg = 1; s++; } else if (*s == '+') s++;
    while (*s >= '0' && *s <= '9') n = n * 10 + (*s++ - '0');
    return neg ? -n : n;
}
#define atoi dw2_atoi

/* ---- memory, lock, counters */
#define VirtualAlloc(at, n, how, prot) calloc(1, (n))
#define VirtualFree(p, n, how) free(p)
typedef pthread_mutex_t CRITICAL_SECTION;
static inline void InitializeCriticalSection(CRITICAL_SECTION *c)
{
    pthread_mutexattr_t a;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(c, &a);
}
#define EnterCriticalSection(c) pthread_mutex_lock(c)
#define LeaveCriticalSection(c) pthread_mutex_unlock(c)
#define InterlockedIncrement(p) __sync_add_and_fetch((p), 1)

/* ---- the environment, files, the clock */
static inline DWORD GetEnvironmentVariableA(const char *name, char *out, DWORD size)
{
    const char *v = getenv(name);
    if (!v)
        return 0;
    if (out && size) {
        strncpy(out, v, size - 1);
        out[size - 1] = 0;
    }
    return (DWORD)strlen(v) + !*v;       /* (set, even to nothing, counts as there) */
}
#define GENERIC_WRITE 0
#define CREATE_ALWAYS 0
#define FILE_ATTRIBUTE_NORMAL 0
#define CreateFileA(path, access, share, sec, how, attr, tmpl) fopen((path), "wb")
#define WriteFile(f, data, n, done, ov) (*(done) = (DWORD)fwrite((data), 1, (n), (f)))
#define CloseHandle(f) fclose(f)
#define CreateDirectoryA(path, sec) mkdir((path), 0755)
static inline void GetLocalTime(SYSTEMTIME *st)
{
    struct timeval tv;
    struct tm tm;
    time_t t;
    gettimeofday(&tv, 0);
    t = tv.tv_sec;
    localtime_r(&t, &tm);
    st->wYear = tm.tm_year + 1900; st->wMonth = tm.tm_mon + 1; st->wDay = tm.tm_mday;
    st->wHour = tm.tm_hour; st->wMinute = tm.tm_min; st->wSecond = tm.tm_sec; st->wMilliseconds = (int)(tv.tv_usec / 1000);
}

/* ---- the window */
static inline void GetClientRect(HWND w, RECT *rc)
{
    (void)w;
    rc->left = rc->top = 0;
    linux_drawable_size(&rc->right, &rc->bottom);
}
#define GetForegroundWindow() ((HWND)0)
#define MonitorFromWindow(w, how) ((void *)0)
#define MONITOR_DEFAULTTONEAREST 0

/* ---- the Vulkan library */
#define LoadLibraryA(name) dlopen("libvulkan.so.1", RTLD_NOW | RTLD_GLOBAL)
#define GetProcAddress(lib, name) dlsym((lib), (name))

/* ---- VK_EXT_full_screen_exclusive and the Win32 surface: Windows' own (vulkan_win32.h); never used here */
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
typedef struct { VkStructureType sType; void *pNext; int fullScreenExclusive; } VkSurfaceFullScreenExclusiveInfoEXT;
typedef struct { VkStructureType sType; void *pNext; void *hmonitor; } VkSurfaceFullScreenExclusiveWin32InfoEXT;
typedef struct { VkStructureType sType; void *pNext; VkBool32 fullScreenExclusiveSupported; } VkSurfaceCapabilitiesFullScreenExclusiveEXT;
enum { VK_FULL_SCREEN_EXCLUSIVE_ALLOWED_EXT = 1, VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT = 2,
       VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT = 3 };
typedef VkResult (*PFN_vkAcquireFullScreenExclusiveModeEXT)(VkDevice, VkSwapchainKHR);
typedef VkResult (*PFN_vkReleaseFullScreenExclusiveModeEXT)(VkDevice, VkSwapchainKHR);

#endif
