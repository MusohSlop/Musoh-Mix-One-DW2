/* disc_id.h: which release of the game a disc image is (the host, and the settings launcher).

   A disc image is the data track as a .bin with 2352-byte sectors, or an .iso with 2048-byte ones. The release is
   known by the boot executable's name in the root directory (dw2_regions.h). Nothing of the disc is kept. */
#ifndef DW2_DISC_ID_H
#define DW2_DISC_ID_H
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "dw2_regions.h"
#include "dw2_disc_geometry.h"

/* one 2048-byte sector of a disc image with 2048- or 2352-byte sectors */
static int image_sector(HANDLE f, int raw, unsigned int lsn, unsigned char *out)
{
    LARGE_INTEGER at;
    DWORD n = 0;
    at.QuadPart = raw ? (LONGLONG)lsn * 2352 + 24 : (LONGLONG)lsn * 2048;
    return SetFilePointerEx(f, at, 0, FILE_BEGIN) && ReadFile(f, out, 2048, &n, 0) && n == 2048;
}

/* which release a disc image is (index into dw2_regions), -1: not a disc of the game */
static int image_region(const char *path)
{
    HANDLE f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
    LARGE_INTEGER size;
    unsigned char sec[2048];
    unsigned int lsn, len, s;
    int raw, found = -1, r;
    if (f == INVALID_HANDLE_VALUE)
        return -1;
    if (GetFileSizeEx(f, &size) && size.QuadPart >= 20 * 2352) {
        raw = dw2_disc_geometry(size.QuadPart, f, image_sector, sec);
        if (raw >= 0) {
            lsn = sec[158] | sec[159] << 8 | sec[160] << 16 | (unsigned int)sec[161] << 24;     /* the root directory */
            len = sec[166] | sec[167] << 8 | sec[168] << 16 | (unsigned int)sec[169] << 24;
            for (s = 0; s < (len + 2047) / 2048 && s < 16 && found < 0; s++) {
                unsigned int p = 0;
                if (!image_sector(f, raw, lsn + s, sec))
                    break;
                while (p + 33 <= sizeof sec && sec[p] >= 33 && p + sec[p] <= sizeof sec) {
                    for (r = 0; r < DW2_REGIONS; r++)
                        if (sec[p + 32] >= 11 && sec[p + 32] <= sec[p] - 33 &&
                            !_strnicmp((const char *)sec + p + 33, dw2_regions[r].exe, 11))
                            found = r;
                    p += sec[p];
                }
            }
        }
    }
    CloseHandle(f);
    return found;
}

/* Both entry points must find the same copy of a release, including when a
   user selects a folder by relative path or still has the old folder name. */
typedef struct {
    char game[DW2_REGIONS][MAX_PATH + 64];
    char undub[MAX_PATH + 64];
} DiscFiles;

static int is_dir(const char *path)
{
    DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static int disc_folder(char *out, size_t capacity, const char *dir, const char *pref)
{
    int n;
    if (pref[0]) {
        int absolute = pref[1] == ':' || (pref[0] == '\\' && pref[1] == '\\');
        n = snprintf(out, capacity, "%s%s", absolute ? "" : dir, pref);
    } else {
        char old[MAX_PATH + 16];
        n = snprintf(out, capacity, "%sgame files", dir);
        snprintf(old, sizeof old, "%sgamefiles", dir);
        if (!is_dir(out) && is_dir(old))
            n = snprintf(out, capacity, "%s", old);
    }
    if (n < 0 || (size_t)n + 2 > capacity) {
        out[0] = 0;
        return 0;
    }
    while (n > 0 && (out[n - 1] == '\\' || out[n - 1] == '/'))
        n--;
    out[n] = '\\';
    out[n + 1] = 0;
    return 1;
}

/* Preserve search priority. Try .bin before .iso and keep the first image
   identified by its boot file. An optional UNDUB is never a base game. */
static void scan_disc_folder(DiscFiles *files, const char *folder)
{
    static const char *patterns[] = { "*.bin", "*.iso" };
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    size_t i;
    for (i = 0; i < sizeof patterns / sizeof patterns[0]; ++i) {
        if (snprintf(path, sizeof path, "%s%s", folder, patterns[i]) >= (int)sizeof path)
            continue;
        h = FindFirstFileA(path, &fd);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        do {
            int r;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            if (snprintf(path, sizeof path, "%s%s", folder, fd.cFileName) >= (int)sizeof path)
                continue;
            if (!_strnicmp(fd.cFileName, "undub", 5)) {
                if (!files->undub[0])
                    lstrcpynA(files->undub, path, sizeof files->undub);
                continue;
            }
            r = image_region(path);
            if (r >= 0 && !files->game[r][0])
                lstrcpynA(files->game[r], path, sizeof files->game[r]);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

static void scan_discs(DiscFiles *files, const char *folder)
{
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    memset(files, 0, sizeof *files);
    if (!folder[0])
        return;
    scan_disc_folder(files, folder);
    if (snprintf(path, sizeof path, "%s*", folder) >= (int)sizeof path)
        return;
    h = FindFirstFileA(path, &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.')
            continue;
        if (snprintf(path, sizeof path, "%s%s\\", folder, fd.cFileName) < (int)sizeof path)
            scan_disc_folder(files, path);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

#endif
