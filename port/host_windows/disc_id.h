/* disc_id.h: which release of the game a disc image is (the host, and the settings launcher).

   A disc image is the data track as a .bin with 2352-byte sectors, or an .iso with 2048-byte ones. The release is
   known by the boot executable's name in the root directory (dw2_regions.h). Nothing of the disc is kept. */
#ifndef DW2_DISC_ID_H
#define DW2_DISC_ID_H
#include <windows.h>
#include <string.h>
#include "dw2_regions.h"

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
        raw = size.QuadPart % 2352 == 0;                    /* as port/src/cdvd.c decides it */
        if (image_sector(f, raw, 16, sec) && !memcmp(sec + 1, "CD001", 5)) {
            lsn = sec[158] | sec[159] << 8 | sec[160] << 16 | (unsigned int)sec[161] << 24;     /* the root directory */
            len = sec[166] | sec[167] << 8 | sec[168] << 16 | (unsigned int)sec[169] << 24;
            for (s = 0; s < (len + 2047) / 2048 && s < 16 && found < 0; s++) {
                unsigned int p = 0;
                if (!image_sector(f, raw, lsn + s, sec))
                    break;
                while (p < 2048 && sec[p] && p + sec[p] <= 2048) {
                    for (r = 0; r < DW2_REGIONS; r++)
                        if (sec[p + 32] >= 11 && !_strnicmp((const char *)sec + p + 33, dw2_regions[r].exe, 11))
                            found = r;
                    p += sec[p];
                }
            }
        }
    }
    CloseHandle(f);
    return found;
}

#endif
