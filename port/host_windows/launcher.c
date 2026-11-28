/* port/host_windows/launcher.c: dw2.exe, the program the user starts (Windows host).

   The game image uses PS2 addresses as host addresses: main RAM at 0x00100000..0x02000000 and its mirrors
   (port/src/ps2mem.c). In a 32-bit Windows process the kernel puts the PEB, the TEBs, the first stacks, the
   process parameters and the first heaps at the lowest free addresses before any of the program's code runs,
   which is inside that range. This executable's own image covers the range (a 31 MB uninitialised array), so
   all of that lands above 0x02000000 instead. WinMain hands over to the host DLL, which unmaps this image and
   maps the PS2 address space in its place (host_main.c). Control never comes back here, and build.sh removes
   the C runtime's thread-local-storage callback from the image so that no later thread start calls into it. */
#include <windows.h>

__declspec(dllimport) void __stdcall dw2host_run(void *launcher_base);

/* with the image base 0x00100000 (build.sh) this array spans the rest of the PS2 RAM range */
__attribute__((used)) char dw2_window_reserve[0x01f00000];

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show)
{
    (void)previous; (void)command_line; (void)show;
    if ((unsigned int)instance != 0x00100000u) {
        MessageBoxA(0, "dw2.exe was not loaded at its fixed address.", "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
        return 1;
    }
    dw2host_run(instance);
    return 0;
}
