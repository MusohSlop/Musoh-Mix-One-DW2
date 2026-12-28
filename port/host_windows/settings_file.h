/* Write dw2.ini beside the game. The launcher and game must leave the last
   usable settings in place if a save fails partway through a language change. */
#ifndef DW2_SETTINGS_FILE_H
#define DW2_SETTINGS_FILE_H

#include <windows.h>
#include <stdio.h>

typedef struct {
    HANDLE file;
    char path[MAX_PATH + 16];
    char temporary[MAX_PATH];
} SettingsFile;

static int settings_begin(SettingsFile *out, const char *folder)
{
    snprintf(out->path, sizeof out->path, "%sdw2.ini", folder);
    if (!GetTempFileNameA(folder, "dw2", 0, out->temporary))
        return 0;
    out->file = CreateFileA(out->temporary, GENERIC_WRITE, 0, 0, TRUNCATE_EXISTING,
                            FILE_ATTRIBUTE_NORMAL, 0);
    if (out->file == INVALID_HANDLE_VALUE) {
        DeleteFileA(out->temporary);
        return 0;
    }
    return 1;
}

static int settings_write(SettingsFile *out, const char *text, DWORD size)
{
    DWORD written;
    return WriteFile(out->file, text, size, &written, 0) && written == size;
}

static int settings_finish(SettingsFile *out, int complete)
{
    if (CloseHandle(out->file) && complete &&
        MoveFileExA(out->temporary, out->path, MOVEFILE_REPLACE_EXISTING))
        return 1;
    DeleteFileA(out->temporary);
    return 0;
}

#endif
