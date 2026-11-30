/* settings.c: "DW2 Launcher.exe", the window to set the game up before it starts.

   It shows where the game files are looked for and which releases it finds there, lets the picture, sound,
   language and control settings be chosen, writes them to dw2.ini beside the program (the file the game itself
   reads, changes from its option screen, and writes back) and starts dw2.exe.

   It knows a disc the way the host does (disc_id.h) and looks in the same places (host_main.c find_game_files):
   the folder gamefiles= of dw2.ini names, else "game files" beside the program (or "gamefiles"), and the folders
   inside it. It never changes a line of dw2.ini it does not know (the key and button bindings), and it holds no
   game data. */
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "disc_id.h"

/* ---------------------------------------------------------------- dw2.ini */

#define MAX_LINES 200
static char *line[MAX_LINES];
static int nline;
static char dir[MAX_PATH];               /* the program's folder, with its backslash */

static void ini_load(void)
{
    char path[MAX_PATH + 16], *text, *p;
    HANDLE f;
    DWORD size, n = 0;
    snprintf(path, sizeof path, "%sdw2.ini", dir);
    f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (f == INVALID_HANDLE_VALUE)
        return;
    size = GetFileSize(f, 0);
    text = (char *)malloc(size + 2);
    ReadFile(f, text, size, &n, 0);
    CloseHandle(f);
    text[n] = 0;
    for (p = text; *p && nline < MAX_LINES;) {
        char *e = p;
        while (*e && *e != '\r' && *e != '\n') e++;
        line[nline] = (char *)malloc((size_t)(e - p) + 1);
        memcpy(line[nline], p, (size_t)(e - p));
        line[nline++][e - p] = 0;
        if (*e == '\r') e++;
        if (*e == '\n') e++;
        p = e;
    }
    free(text);
}

static const char *ini_get(const char *key, const char *otherwise)
{
    size_t k = strlen(key);
    int i;
    for (i = 0; i < nline; i++)
        if (!strncmp(line[i], key, k) && line[i][k] == '=')
            return line[i] + k + 1;
    return otherwise;
}

static void ini_set(const char *key, const char *value)
{
    size_t k = strlen(key);
    char *s = (char *)malloc(k + strlen(value) + 2);
    int i;
    sprintf(s, "%s=%s", key, value);
    for (i = 0; i < nline; i++)
        if (!strncmp(line[i], key, k) && line[i][k] == '=') {
            free(line[i]);
            line[i] = s;
            return;
        }
    if (nline < MAX_LINES)
        line[nline++] = s;
}

static int ini_save(void)
{
    char path[MAX_PATH + 16];
    HANDLE f;
    DWORD w;
    int i;
    snprintf(path, sizeof path, "%sdw2.ini", dir);
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    for (i = 0; i < nline; i++) {
        WriteFile(f, line[i], (DWORD)strlen(line[i]), &w, 0);
        WriteFile(f, "\r\n", 2, &w, 0);
    }
    CloseHandle(f);
    return 1;
}

/* ---------------------------------------------------------------- the game files */

static char files_pref[MAX_PATH];        /* gamefiles= ("" for the folder beside the program) */
static char files_dir[MAX_PATH + 8];     /* where that is, with its backslash */
static char disc[DW2_REGIONS][MAX_PATH + 64], undub[MAX_PATH + 64];
static int image_there[DW2_REGIONS];     /* dw2-<key>.elf is beside the program */

static int is_dir(const char *p)
{
    DWORD a = GetFileAttributesA(p);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

static void files_where(void)
{
    int n;
    if (files_pref[0]) {
        if (files_pref[1] == ':' || (files_pref[0] == '\\' && files_pref[1] == '\\'))
            snprintf(files_dir, sizeof files_dir, "%s", files_pref);
        else
            snprintf(files_dir, sizeof files_dir, "%s%s", dir, files_pref);
    } else {
        char old[MAX_PATH + 16];
        snprintf(files_dir, sizeof files_dir, "%sgame files", dir);
        snprintf(old, sizeof old, "%sgamefiles", dir);
        if (!is_dir(files_dir) && is_dir(old))
            lstrcpynA(files_dir, old, sizeof files_dir);
    }
    n = lstrlenA(files_dir);
    while (n > 0 && (files_dir[n - 1] == '\\' || files_dir[n - 1] == '/'))
        n--;
    files_dir[n] = '\\';
    files_dir[n + 1] = 0;
}

static void scan_folder(const char *folder)
{
    static const char *pat[2] = { "*.bin", "*.iso" };
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int k, r;
    for (k = 0; k < 2; k++) {
        snprintf(path, sizeof path, "%s%s", folder, pat[k]);
        h = FindFirstFileA(path, &fd);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            snprintf(path, sizeof path, "%s%s", folder, fd.cFileName);
            if (!_strnicmp(fd.cFileName, "undub", 5)) {
                if (!undub[0])
                    lstrcpynA(undub, path, sizeof undub);
                continue;
            }
            r = image_region(path);
            if (r >= 0 && !disc[r][0])
                lstrcpynA(disc[r], path, sizeof disc[r]);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

static int files_scan(void)
{
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int r, n = 0;
    memset(disc, 0, sizeof disc);
    undub[0] = 0;
    files_where();
    scan_folder(files_dir);
    snprintf(path, sizeof path, "%s*", files_dir);
    h = FindFirstFileA(path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.') {
                snprintf(path, sizeof path, "%s%s\\", files_dir, fd.cFileName);
                scan_folder(path);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    for (r = 0; r < DW2_REGIONS; r++) {
        snprintf(path, sizeof path, "%sdw2-%s.elf", dir, dw2_regions[r].key);
        image_there[r] = GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
        n += disc[r][0] && image_there[r];
    }
    return n;
}

/* ---------------------------------------------------------------- the window */

enum { ID_FOLDER = 100, ID_BROWSE, ID_DEFAULT, ID_LIST, ID_STATUS, ID_RENDERER, ID_RES, ID_FPS, ID_MODE, ID_ASPECT, ID_AA,
       ID_VSYNC, ID_TEXT, ID_VOICE, ID_MOVIES, ID_VOLUME, ID_VOLTEXT, ID_CAM, ID_CAMX, ID_CAMY, ID_PLAY, ID_SAVE, ID_CLOSE };
static HWND win;
static HFONT font, bold;
static int dpi = 96;
static int text_region[DW2_REGIONS + 1]; /* the TEXT list's entries: -1 auto, else a release */
#define S(v) MulDiv((v), dpi, 96)
#define C(id) GetDlgItem(win, (id))

static HWND make(const char *cls, const char *text, DWORD style, int x, int y, int w, int h, int id)
{
    HWND c = CreateWindowExA(!strcmp(cls, "EDIT") || !strcmp(cls, "LISTBOX") ? WS_EX_CLIENTEDGE : 0, cls, text,
                             WS_CHILD | WS_VISIBLE | style, S(x), S(y), S(w), S(h), win, (HMENU)(INT_PTR)id,
                             GetModuleHandleA(0), 0);
    SendMessageA(c, WM_SETFONT, (WPARAM)font, 0);
    return c;
}

static void label(const char *text, int x, int y, int w) { make("STATIC", text, 0, x, y + 3, w, 18, -1); }
static void group(const char *text, int x, int y, int w, int h) { make("BUTTON", text, BS_GROUPBOX, x, y, w, h, -1); }

static HWND combo(int id, int x, int y, int w, const char *const *items, int n)
{
    HWND c = make("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, x, y, w, 240, id);
    int i;
    for (i = 0; i < n; i++)
        SendMessageA(c, CB_ADDSTRING, 0, (LPARAM)items[i]);
    return c;
}

static void pick(int id, int k) { SendMessageA(C(id), CB_SETCURSEL, (WPARAM)k, 0); }
static int picked(int id) { int k = (int)SendMessageA(C(id), CB_GETCURSEL, 0, 0); return k < 0 ? 0 : k; }

/* the list of what is looked for, what it is for, and what was found; the choices that depend on it */
static void files_show(void)
{
    static const char *const what[DW2_REGIONS] = {
        "Japanese release: its own menus and voices", "English text and voices", "English text and voices",
        "French text (English voices with a USA or Europe disc beside it)",
        "German text (English voices with a USA or Europe disc beside it)" };
    static const int order[DW2_REGIONS] = { 1, 2, 3, 4, 0 };
    static const char *const lang[DW2_REGIONS] = { "Japanese", "English (USA)", "English (Europe)", "French", "German" };
    char row[600], status[300];
    const char *want = ini_get("game", "auto");
    HWND list = C(ID_LIST), text = C(ID_TEXT);
    int k, r, n = files_scan(), sel = 0, count = 1, family = 0;
    SetWindowTextA(C(ID_FOLDER), files_dir);
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        snprintf(row, sizeof row, "%s\t%s\t%s", !disc[r][0] ? "not found" : image_there[r] ? "FOUND" : "no program",
                 dw2_regions[r].title, !disc[r][0] || image_there[r] ? what[r] : "its disc is here, but the port's file for it is missing beside the launcher");
        SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)row);
        family |= r != 0 && disc[r][0] && image_there[r];
    }
    snprintf(row, sizeof row, "%s\tUNDUB disc (optional)\tJapanese voices and subtitled movies; a file named undub*.iso",
             undub[0] ? "FOUND" : "not found");
    SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)row);
    if (n)
        snprintf(status, sizeof status, "Ready to play: %d of the 5 releases found. One is enough; each one adds its language.", n);
    else
        snprintf(status, sizeof status, "No game disc found in this folder. Put your own disc image there (the data track "
                 "as a .bin, or an .iso), or choose the folder that holds it.");
    SetWindowTextA(C(ID_STATUS), status);
    EnableWindow(C(ID_PLAY), n > 0);
    /* TEXT: the releases that can run */
    SendMessageA(text, CB_RESETCONTENT, 0, 0);
    SendMessageA(text, CB_ADDSTRING, 0, (LPARAM)"Automatic (the first disc found)");
    text_region[0] = -1;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (!disc[r][0] || !image_there[r])
            continue;
        SendMessageA(text, CB_ADDSTRING, 0, (LPARAM)lang[r]);
        if (!lstrcmpiA(want, dw2_regions[r].key))
            sel = count;
        text_region[count++] = r;
    }
    pick(ID_TEXT, sel);
    /* Japanese voices and the subtitled movies need the UNDUB disc and one of the four games it serves */
    EnableWindow(C(ID_VOICE), undub[0] && family);
    EnableWindow(C(ID_MOVIES), undub[0] && family);
    if (!(undub[0] && family)) {
        pick(ID_VOICE, 0);
        pick(ID_MOVIES, 0);
    }
}

static void volume_show(void)
{
    char t[16];
    snprintf(t, sizeof t, "%d%%", (int)SendMessageA(C(ID_VOLUME), TBM_GETPOS, 0, 0));
    SetWindowTextA(C(ID_VOLTEXT), t);
}

static void controls_make(void)
{
    static const char *const renderer[2] = { "Vulkan (the graphics card draws)", "Software (the PS2's own 640x448)" };
    static const char *const res[7] = { "Automatic (fits the screen)", "1x  (640 x 448)", "2x  (1280 x 896)", "3x  (1920 x 1344)",
                                        "4x  (2560 x 1792)", "5x  (3200 x 2240)", "6x  (3840 x 2688)" };
    static const char *const fps[4] = { "30", "60", "120 (adds in-between pictures)", "Unlocked (up to 240)" };
    static const char *const mode[3] = { "Window", "Full screen", "Borderless window" };
    static const char *const aspect[4] = { "4:3 (original)", "16:10 (Steam Deck)", "16:9 (widescreen)", "21:9 (ultrawide)" };
    static const char *const aa[3] = { "Off", "2x", "4x (smoothest, heaviest)" };
    static const char *const voice[2] = { "English", "Japanese (UNDUB)" };
    static const char *const movies[2] = { "Original", "Subtitled (UNDUB)" };
    static const char *const speed[16] = { "0 (slowest)", "1", "2", "3", "4", "5", "6", "7 (default)", "8", "9", "10", "11",
                                           "12", "13", "14", "15 (fastest)" };
    static const int tabs[2] = { 46, 150 };
    const char *v;
    HWND c;
    int y;

    group("Game files", 10, 8, 640, 226);
    label("Folder:", 24, 30, 46);
    make("EDIT", "", ES_READONLY | ES_AUTOHSCROLL, 72, 30, 380, 22, ID_FOLDER);
    make("BUTTON", "Browse...", WS_TABSTOP, 460, 29, 86, 24, ID_BROWSE);
    make("BUTTON", "Default", WS_TABSTOP, 552, 29, 84, 24, ID_DEFAULT);
    c = make("LISTBOX", "", LBS_USETABSTOPS | LBS_NOINTEGRALHEIGHT | LBS_NOSEL | WS_VSCROLL, 24, 60, 612, 112, ID_LIST);
    SendMessageA(c, LB_SETTABSTOPS, 2, (LPARAM)tabs);
    make("STATIC", "", 0, 24, 180, 612, 46, ID_STATUS);

    group("Graphics", 10, 240, 316, 222);
    y = 262;
    label("Renderer", 24, y, 90);      combo(ID_RENDERER, 118, y, 196, renderer, 2); y += 28;
    label("Resolution", 24, y, 90);    combo(ID_RES, 118, y, 196, res, 7);           y += 28;
    label("Frame rate", 24, y, 90);    combo(ID_FPS, 118, y, 196, fps, 4);           y += 28;
    label("Screen mode", 24, y, 90);   combo(ID_MODE, 118, y, 196, mode, 3);         y += 28;
    label("Aspect ratio", 24, y, 90);  combo(ID_ASPECT, 118, y, 196, aspect, 4);     y += 28;
    label("Anti-aliasing", 24, y, 90); combo(ID_AA, 118, y, 196, aa, 3);             y += 28;
    make("BUTTON", "V-Sync (wait for the display's refresh)", BS_AUTOCHECKBOX | WS_TABSTOP, 24, y, 290, 20, ID_VSYNC);

    group("Sound and language", 334, 240, 316, 138);
    y = 262;
    label("Text", 348, y, 70);     combo(ID_TEXT, 422, y, 216, 0, 0);       y += 28;
    label("Voices", 348, y, 70);   combo(ID_VOICE, 422, y, 216, voice, 2);  y += 28;
    label("Movies", 348, y, 70);   combo(ID_MOVIES, 422, y, 216, movies, 2); y += 28;
    label("Volume", 348, y, 70);
    c = make(TRACKBAR_CLASSA, "", TBS_HORZ | TBS_AUTOTICKS | WS_TABSTOP, 416, y - 2, 180, 26, ID_VOLUME);
    SendMessageA(c, TBM_SETRANGE, TRUE, MAKELONG(0, 100));
    SendMessageA(c, TBM_SETTICFREQ, 10, 0);
    SendMessageA(c, TBM_SETPAGESIZE, 0, 10);
    make("STATIC", "", 0, 600, y + 3, 40, 18, ID_VOLTEXT);

    group("Controls", 334, 382, 316, 80);
    make("BUTTON", "Right stick turns the camera", BS_AUTOCHECKBOX | WS_TABSTOP, 348, 402, 290, 20, ID_CAM);
    label("Speed  X", 348, 428, 56);  combo(ID_CAMX, 406, 428, 92, speed, 16);
    label("Y", 510, 428, 14);         combo(ID_CAMY, 526, 428, 112, speed, 16);

    make("STATIC", "The game's own option screen changes these too (Options > GRAPHICS, SOUND, CONTROLLER).", 0, 14, 472, 636, 18, -1);
    {   /* where the game keeps its saves (host_main.c find_saves) */
        char at[MAX_PATH + 32], old[MAX_PATH + 32], say[64];
        snprintf(at, sizeof at, "%ssave folder", dir);
        snprintf(old, sizeof old, "%ssaves\\card1", dir);
        snprintf(say, sizeof say, "Saves are kept in \"%s\" here.", !is_dir(at) && is_dir(old) ? "saves\\card1" : "save folder");
        make("STATIC", say, 0, 14, 504, 316, 18, -1);
    }
    c = make("BUTTON", "Play", BS_DEFPUSHBUTTON | WS_TABSTOP, 446, 498, 100, 30, ID_PLAY);
    SendMessageA(c, WM_SETFONT, (WPARAM)bold, 0);
    make("BUTTON", "Save", WS_TABSTOP, 338, 498, 100, 30, ID_SAVE);
    make("BUTTON", "Close", WS_TABSTOP, 554, 498, 96, 30, ID_CLOSE);

    /* the settings as dw2.ini has them (the game's defaults where it says nothing) */
    v = ini_get("renderer", "vulkan");    pick(ID_RENDERER, (v[0] | 32) == 's');
    v = ini_get("resolution", "auto");    pick(ID_RES, (v[0] | 32) == 'a' ? 0 : atoi(v) < 1 ? 1 : atoi(v) > 6 ? 6 : atoi(v));
    v = ini_get("fps", "60");             pick(ID_FPS, (v[0] | 32) == 'u' ? 3 : atoi(v) >= 120 ? 2 : atoi(v) >= 60 || atoi(v) <= 0 ? 1 : 0);
    v = ini_get("window", "window");      pick(ID_MODE, (v[0] | 32) == 'f' ? 1 : (v[0] | 32) == 'b' ? 2 : 0);
    v = ini_get("aspect", "4:3");         pick(ID_ASPECT, !strncmp(v, "16:10", 5) ? 1 : !strncmp(v, "16", 2) ? 2 : !strncmp(v, "21", 2) ? 3 : 0);
    v = ini_get("antialiasing", "off");   pick(ID_AA, v[0] == '4' ? 2 : v[0] == '2' ? 1 : 0);
    CheckDlgButton(win, ID_VSYNC, atoi(ini_get("vsync", "0")) != 0);
    v = ini_get("voice", "disc");         pick(ID_VOICE, !_strnicmp(v, "undub", 5) || !_strnicmp(v, "jap", 3));
    v = ini_get("movies", "original");    pick(ID_MOVIES, (v[0] | 32) == 's');
    v = ini_get("volume", "100");
    SendMessageA(C(ID_VOLUME), TBM_SETPOS, TRUE, atoi(v) < 0 ? 0 : atoi(v) > 100 ? 100 : atoi(v));
    volume_show();
    CheckDlgButton(win, ID_CAM, atoi(ini_get("camera_stick", "1")) != 0);
    v = ini_get("camera_speed_x", "7");   pick(ID_CAMX, atoi(v) < 0 ? 0 : atoi(v) > 15 ? 15 : atoi(v));
    v = ini_get("camera_speed_y", "7");   pick(ID_CAMY, atoi(v) < 0 ? 0 : atoi(v) > 15 ? 15 : atoi(v));
    lstrcpynA(files_pref, ini_get("gamefiles", ""), sizeof files_pref);
    files_show();
}

/* what the window shows, into dw2.ini */
static int settings_store(void)
{
    static const char *const mode[3] = { "window", "fullscreen", "borderless" };
    static const char *const aspect[4] = { "4:3", "16:10", "16:9", "21:9" };
    static const char *const aa[3] = { "off", "2x", "4x" };
    static const char *const fps[4] = { "30", "60", "120", "unlocked" };
    char t[16];
    int k;
    ini_set("renderer", picked(ID_RENDERER) ? "software" : "vulkan");
    k = picked(ID_RES);
    snprintf(t, sizeof t, "%d", k);
    ini_set("resolution", k ? t : "auto");
    ini_set("fps", fps[picked(ID_FPS) % 4]);
    ini_set("vsync", IsDlgButtonChecked(win, ID_VSYNC) ? "1" : "0");
    ini_set("antialiasing", aa[picked(ID_AA) % 3]);
    ini_set("window", mode[picked(ID_MODE) % 3]);
    ini_set("aspect", aspect[picked(ID_ASPECT) % 4]);
    ini_set("camera_stick", IsDlgButtonChecked(win, ID_CAM) ? "1" : "0");
    snprintf(t, sizeof t, "%d", picked(ID_CAMX));
    ini_set("camera_speed_x", t);
    snprintf(t, sizeof t, "%d", picked(ID_CAMY));
    ini_set("camera_speed_y", t);
    ini_set("voice", picked(ID_VOICE) ? "undub" : "disc");
    ini_set("movies", picked(ID_MOVIES) ? "subtitled" : "original");
    snprintf(t, sizeof t, "%d", (int)SendMessageA(C(ID_VOLUME), TBM_GETPOS, 0, 0));
    ini_set("volume", t);
    ini_set("gamefiles", files_pref);
    k = text_region[picked(ID_TEXT) % (DW2_REGIONS + 1)];
    ini_set("game", k < 0 ? "auto" : dw2_regions[k].key);
    if (!ini_save()) {
        MessageBoxA(win, "The settings could not be written to dw2.ini beside the launcher.\n\nIs the folder read-only?",
                    "Dynasty Warriors 2", MB_ICONWARNING);
        return 0;
    }
    return 1;
}

static int CALLBACK browse_start(HWND h, UINT msg, LPARAM lp, LPARAM data)
{
    (void)lp;
    if (msg == BFFM_INITIALIZED)
        SendMessageA(h, BFFM_SETSELECTIONA, TRUE, data);
    return 0;
}

static void browse(void)
{
    char path[MAX_PATH], start[MAX_PATH + 8], def[MAX_PATH + 16];
    BROWSEINFOA bi;
    LPITEMIDLIST id;
    int n;
    lstrcpynA(start, files_dir, sizeof start);
    n = lstrlenA(start);
    if (n > 3) start[n - 1] = 0;
    memset(&bi, 0, sizeof bi);
    bi.hwndOwner = win;
    bi.lpszTitle = "The folder with your disc images of the game (the data track as a .bin, or an .iso). Folders inside it are looked in too.";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    bi.lpfn = browse_start;
    bi.lParam = (LPARAM)start;
    id = SHBrowseForFolderA(&bi);
    if (!id)
        return;
    if (SHGetPathFromIDListA(id, path)) {
        snprintf(def, sizeof def, "%sgame files", dir);
        lstrcpynA(files_pref, lstrcmpiA(path, def) ? path : "", sizeof files_pref);
        files_show();
    }
    CoTaskMemFree(id);
}

static void play(void)
{
    char exe[MAX_PATH + 16];
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    if (!settings_store())
        return;
    snprintf(exe, sizeof exe, "%sdw2.exe", dir);
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessA(exe, 0, 0, 0, FALSE, 0, 0, dir, &si, &pi)) {
        MessageBoxA(win, "dw2.exe could not be started.\n\nIt belongs beside this launcher, with dw2host.dll and the dw2-*.elf files.",
                    "Dynasty Warriors 2", MB_ICONWARNING);
        return;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    DestroyWindow(win);
}

static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_BROWSE: browse(); return 0;
        case ID_DEFAULT: files_pref[0] = 0; files_show(); return 0;
        case ID_SAVE: if (settings_store()) SetWindowTextA(C(ID_SAVE), "Saved"); return 0;
        case ID_PLAY: case IDOK: if (IsWindowEnabled(C(ID_PLAY))) play(); return 0;
        case ID_CLOSE: case IDCANCEL: DestroyWindow(h); return 0;
        }
        if (HIWORD(wp) == CBN_SELCHANGE || HIWORD(wp) == BN_CLICKED)
            SetWindowTextA(C(ID_SAVE), "Save");
        break;
    case WM_HSCROLL:
        if ((HWND)lp == C(ID_VOLUME)) {
            volume_show();
            SetWindowTextA(C(ID_SAVE), "Save");
        }
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(h, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    INITCOMMONCONTROLSEX icc = { sizeof icc, ICC_BAR_CLASSES | ICC_STANDARD_CLASSES };
    NONCLIENTMETRICSA ncm;
    WNDCLASSA wc;
    RECT r;
    MSG m;
    HDC dc;
    char *slash;
    (void)prev; (void)cmd;
    InitCommonControlsEx(&icc);
    CoInitialize(0);
    GetModuleFileNameA(0, dir, sizeof dir);
    slash = strrchr(dir, '\\');
    if (slash) slash[1] = 0; else dir[0] = 0;
    dc = GetDC(0);
    dpi = GetDeviceCaps(dc, LOGPIXELSY);
    ReleaseDC(0, dc);
    ncm.cbSize = sizeof ncm;
    SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof ncm, &ncm, 0);
    font = CreateFontIndirectA(&ncm.lfMessageFont);
    ncm.lfMessageFont.lfWeight = FW_BOLD;
    bold = CreateFontIndirectA(&ncm.lfMessageFont);
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    wc.hIcon = LoadIconA(0, (LPCSTR)IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "dw2settings";
    RegisterClassA(&wc);
    r.left = 0; r.top = 0; r.right = S(660); r.bottom = S(540);
    AdjustWindowRect(&r, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
    win = CreateWindowExA(0, "dw2settings", "Dynasty Warriors 2", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                          CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, 0, 0, inst, 0);
    if (!win)
        return 1;
    ini_load();
    controls_make();
    ShowWindow(win, show);
    while (GetMessageA(&m, 0, 0, 0) > 0) {
        if (IsDialogMessageA(win, &m))
            continue;
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    return 0;
}
