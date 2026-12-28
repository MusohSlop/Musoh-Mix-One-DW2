/* Native test of the same coverage checks as the Linux crowd test. No
   game data, no visible window. Build on the guest via
   DW2_WINDOWS_AA_TEST=1 sh tools/pc_port/check_gpu_crowd.sh OUT
   and run OUT/aa-test.exe on the Windows GPU.
*/
#include <stdarg.h>
#include "../host_windows/vk.c"

volatile LONG video_frames;
char host_dir[MAX_PATH];
HMODULE host_module;
HANDLE host_game_thread;

int video_option(int which) { return 0; }
int video_setting(int which) { return 0; }
void video_post_shot(void *job) { abort(); }
void video_gpu_shown(void) {}
long long host_now_us(void) { return GetTickCount64() * 1000; }

void host_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(2);
}
void host_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    puts("");
}

/* A failed assertion should log on stderr, never put up a modal dialog. */
#undef assert
#define assert(c) do { if (!(c)) host_fatal("line %d: %s", __LINE__, #c); } while (0)
#include "aa_coverage.h"

int main(void)
{
    HWND window;
    host_module = GetModuleHandleA(NULL);
    window = CreateWindowA("STATIC", "AA test", WS_POPUP, 0, 0, 128, 128, NULL, NULL, host_module, NULL);
    assert(window && vk_init(window, 1, 0, 0));
    aa_test();
    submit(1, 0, 0);
    DestroyWindow(window);
    return 0;
}
