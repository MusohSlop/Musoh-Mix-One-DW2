/* Bootstrap for legacy, single-release builds only. The shared x64 game
   starts in host_main.c. Both builds use settings.c for the settings launcher.

   Each release of the game is its own program beside this one, dw2-us.exe, dw2-eu.exe, dw2-jp.exe, dw2-fr.exe,
   dw2-de.exe (native plan Step 14.4). Each looks at the game files itself, and when the disc found is another
   release's it starts that release's program in its place (host_main.c become). So this one only starts the first
   of them that is here, with the same command line, waits for the game to end and ends with its exit code. */
#include <windows.h>
#include <stdio.h>

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show)
{
    static const char *const keys[5] = { "us", "eu", "jp", "fr", "de" };
    char dir[MAX_PATH], exe[MAX_PATH + 16], *slash;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD code = 1;
    int k;
    (void)instance; (void)previous; (void)command_line; (void)show;
    GetModuleFileNameA(0, dir, sizeof dir);
    slash = strrchr(dir, '\\');
    if (slash) slash[1] = 0; else dir[0] = 0;
    for (k = 0; k < 5; k++) {
        snprintf(exe, sizeof exe, "%sdw2-%s.exe", dir, keys[k]);
        if (GetFileAttributesA(exe) != INVALID_FILE_ATTRIBUTES)
            break;
    }
    if (k == 5) {
        MessageBoxA(0, "No game program (dw2-us.exe, dw2-eu.exe, dw2-jp.exe, dw2-fr.exe or dw2-de.exe) is beside dw2.exe.",
                    "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
        return 1;
    }
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessA(exe, GetCommandLineA(), 0, 0, TRUE, 0, 0, dir, &si, &pi)) {
        MessageBoxA(0, "The game program could not be started.", "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
        return 1;
    }
    AllowSetForegroundWindow(pi.dwProcessId);
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    return (int)code;
}
