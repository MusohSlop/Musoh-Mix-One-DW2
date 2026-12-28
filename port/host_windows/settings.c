/* settings.c: "DW2 Launcher.exe", the window to set the game up before it starts.

   It shows which discs it finds in the game files folder, lets the picture, sound, language and camera settings
   be chosen, writes them to dw2.ini beside the program (the file the game itself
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
#include "settings_file.h"
#include "pc_aa.h"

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
    SettingsFile out;
    int i;
    if (!settings_begin(&out, dir))
        return 0;
    for (i = 0; i < nline; ++i) {
        if (!settings_write(&out, line[i], (DWORD)strlen(line[i])) || !settings_write(&out, "\r\n", 2))
            break;
    }
    return settings_finish(&out, i == nline);
}

/* ---------------------------------------------------------------- the game files */

static char files_pref[MAX_PATH];        /* gamefiles= ("" for the folder beside the program) */
static char files_dir[MAX_PATH + 8];     /* where that is, with its backslash */
static DiscFiles discs;
static int image_there[DW2_REGIONS];

static int game_program_exists(const char *name)
{
    char path[MAX_PATH + 64];
    DWORD attrs;
    if (snprintf(path, sizeof path, "%s%s", dir, name) >= (int)sizeof path)
        return 0;
    attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static int files_scan(void)
{
    int r, n = 0;
    int installed = game_program_exists("dw2.exe");
    disc_folder(files_dir, sizeof files_dir, dir, files_pref);
    scan_discs(&discs, files_dir);
    for (r = 0; r < DW2_REGIONS; ++r) {
#ifdef DW2_UNIFIED
        image_there[r] = installed;
#else
        char name[32];
        snprintf(name, sizeof name, "dw2-%s.exe", dw2_regions[r].key);
        image_there[r] = installed && game_program_exists(name);
#endif
        n += discs.game[r][0] && image_there[r];
    }
    return n;
}

/* ---------------------------------------------------------------- the window */

enum { ID_FOLDER = 100, ID_BROWSE, ID_DEFAULT, ID_STATUS, ID_DISCS, ID_RES, ID_FPS, ID_MODE, ID_ASPECT, ID_AA, ID_VSYNC,
       ID_TEXT, ID_VOICE, ID_MOVIES, ID_UNDUB, ID_VOLUME, ID_VOLTEXT, ID_CAM, ID_CAMX, ID_CAMY, ID_PLAY, ID_SAVE };
static HWND win;
static HFONT font, bold;
static int dpi = 96;
static int text_region[DW2_REGIONS + 1]; /* the TEXT list's entries: -1 auto, else a release */
static int text_first;                   /* the entry it opened with */
#define S(v) MulDiv((v), dpi, 96)
#define C(id) GetDlgItem(win, (id))

static HWND make(const char *cls, const char *text, DWORD style, int x, int y, int w, int h, int id)
{
    HWND c = CreateWindowExA(0, cls, text,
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

/* The lists that each set one line of dw2.ini: what they show and what they write. */
typedef struct {
    int id;
    const char *name, *key, *normal;     /* the label, the line, its value when dw2.ini has none */
    int n;
    const char *const *shown, *const *value;
} Choice;
#define COUNT(a) (int)(sizeof (a) / sizeof *(a))
#define CHOICE(id, name, key, normal, shown, value) { id, name, key, normal, COUNT(value), shown, value }

static const char *const res_shown[] = { "Automatic (fits the screen)", "1x  (640 x 448)", "2x  (1280 x 896)",
    "3x  (1920 x 1344)", "4x  (2560 x 1792)", "5x  (3200 x 2240)", "6x  (3840 x 2688)" };
static const char *const res_value[] = { "auto", "1", "2", "3", "4", "5", "6" };
static const char *const fps_shown[] = { "30", "60 (default)", "120", "Unlocked (up to 240)", "240 (battles only, beta)" };
static const char *const fps_value[] = { "30", "60", "120", "unlocked", "240" };
static const char *const mode_shown[] = { "Window", "Full screen", "Borderless window" };
static const char *const mode_value[] = { "window", "fullscreen", "borderless" };
static const char *const aspect_shown[] = { "4:3 (original)", "16:10 (Steam Deck)", "16:9 (widescreen)", "21:9 (ultrawide)" };
static const char *const aspect_value[] = { "4:3", "16:10", "16:9", "21:9" };
static const char *const aa_shown[DW2_AA_COUNT] = { "Off", "FXAA (fastest)", "MSAA 2x (cleaner)", "MSAA 4x (cleanest)" };
static const char *const aa_value[DW2_AA_COUNT] = { "off", "fxaa", "msaa2x", "msaa4x" };
static const char *const voice_shown[] = { "Original", "Japanese (UNDUB)" };
static const char *const voice_value[] = { "disc", "undub" };
static const char *const movies_shown[] = { "Original", "Subtitled (UNDUB)" };
static const char *const movies_value[] = { "original", "subtitled" };
static const char *const speed_shown[] = { "0 (slowest)", "1", "2", "3", "4", "5", "6", "7 (default)", "8", "9", "10",
    "11", "12", "13", "14", "15 (fastest)" };
static const char *const speed_value[] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13",
    "14", "15" };

static const Choice choices[] = {
    CHOICE(ID_RES, "Resolution", "resolution", "auto", res_shown, res_value),
    CHOICE(ID_FPS, "Frame rate", "fps", "60", fps_shown, fps_value),
    CHOICE(ID_MODE, "Screen mode", "window", "window", mode_shown, mode_value),
    CHOICE(ID_ASPECT, "Aspect ratio", "aspect", "4:3", aspect_shown, aspect_value),
    CHOICE(ID_AA, "Anti-aliasing", "antialiasing", "off", aa_shown, aa_value),
    CHOICE(ID_VOICE, "Voices", "voice", "disc", voice_shown, voice_value),
    CHOICE(ID_MOVIES, "Movies", "movies", "original", movies_shown, movies_value),
    CHOICE(ID_CAMX, "Left/right speed", "camera_speed_x", "7", speed_shown, speed_value),
    CHOICE(ID_CAMY, "Up/down speed", "camera_speed_y", "7", speed_shown, speed_value),
};

static int within(int v, int low, int high) { return v < low ? low : v > high ? high : v; }

/* the entry of a list that a line of dw2.ini means, read as leniently as the game reads it (video.c) */
static int choice_entry(const Choice *c)
{
    const char *v = ini_get(c->key, c->normal);
    int first = v[0] | 32, n = atoi(v);
    switch (c->id) {
    case ID_RES:    return first == 'a' ? 0 : within(n, 1, 6);
    case ID_FPS:    return first == 'u' ? 3 : sizeof(void *) == 8 && n == 240 ? 4 : n >= 120 ? 2 : n >= 60 || n <= 0 ? 1 : 0;
    case ID_MODE:   return first == 'f' ? 1 : first == 'b' ? 2 : 0;
    case ID_ASPECT: return !strncmp(v, "16:10", 5) ? 1 : !strncmp(v, "16", 2) ? 2 : !strncmp(v, "21", 2) ? 3 : 0;
    case ID_AA:     return dw2_aa_parse(v);
    case ID_VOICE:  return !_strnicmp(v, "undub", 5) || !_strnicmp(v, "jap", 3);
    case ID_MOVIES: return first == 's';
    default:        return within(n, 0, 15);
    }
}

static const Choice *choice(int id)
{
    int i;
    for (i = 0; choices[i].id != id; i++)
        ;
    return &choices[i];
}

static void choice_make(int id, int x, int y, int names, int w)
{
    const Choice *c = choice(id);
    label(c->name, x, y, names);
    combo(id, x + names, y, w, c->shown, id == ID_FPS && sizeof(void *) != 8 ? c->n - 1 : c->n);
    pick(id, choice_entry(c));
}

/* what the folder holds, and the choices that depend on it */
static void files_show(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 3, 4, 0 };
    static const char *const country[DW2_REGIONS] = { "Japan", "USA", "Europe", "France", "Germany" };
    static const char *const lang[DW2_REGIONS] = { "Japanese", "English (USA)", "English (Europe)", "French", "German" };
    static const int undub[2] = { ID_VOICE, ID_MOVIES };
    const char *want = ini_get("game", "auto"), *title;
    char found[400];
    HWND text = C(ID_TEXT);
    int k, r, n = files_scan(), count = 1, english = 0, no_program = 0, at = 0, extras;
    SendMessageA(text, CB_RESETCONTENT, 0, 0);
    SendMessageA(text, CB_ADDSTRING, 0, (LPARAM)"Automatic (first disc found)");
    text_region[0] = -1;
    text_first = 0;
    found[0] = 0;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (!discs.game[r][0])
            continue;
        if (!image_there[r]) {
            no_program = 1;
            continue;
        }
        at += snprintf(found + at, sizeof found - at, "%s%s", at ? ", " : "Discs found: ", country[r]);
        SendMessageA(text, CB_ADDSTRING, 0, (LPARAM)lang[r]);
        if (!lstrcmpiA(want, dw2_regions[r].key))
            text_first = count;
        text_region[count++] = r;
        english |= r != 0;                  /* (the UNDUB serves these four) */
    }
    pick(ID_TEXT, text_first);
    if (n) {
        title = "Ready to play";
        if (discs.undub[0])
            snprintf(found + at, sizeof found - at, " and the UNDUB");
    } else if (no_program) {
        title = "The game program is missing";
        snprintf(found, sizeof found, "A disc was found, but dw2.exe is not beside this launcher.");
    } else if (!files_dir[0]) {
        title = "The folder's path is too long";
        snprintf(found, sizeof found, "Choose a folder with a shorter path.");
    } else {
        title = "No game disc found";
        snprintf(found, sizeof found, "Put your disc image in this folder (the data track as a .bin, or an .iso), or choose "
                 "the folder that holds it. One disc is enough.");
    }
    SetWindowTextA(C(ID_STATUS), title);
    SetWindowTextA(C(ID_DISCS), found);
    SetWindowTextA(C(ID_FOLDER), files_dir);
    ShowWindow(C(ID_DEFAULT), files_pref[0] ? SW_SHOW : SW_HIDE);
    EnableWindow(C(ID_PLAY), n > 0);
    extras = discs.undub[0] && english;
    for (k = 0; k < 2; k++) {
        if (extras && !IsWindowEnabled(C(undub[k])))
            pick(undub[k], choice_entry(choice(undub[k])));
        else if (!extras)
            pick(undub[k], 0);
        EnableWindow(C(undub[k]), extras);
    }
    ShowWindow(C(ID_UNDUB), extras ? SW_HIDE : SW_SHOW);
}

static void volume_show(void)
{
    char t[16];
    snprintf(t, sizeof t, "%d%%", (int)SendMessageA(C(ID_VOLUME), TBM_GETPOS, 0, 0));
    SetWindowTextA(C(ID_VOLTEXT), t);
}

static void camera_show(void)
{
    int on = IsDlgButtonChecked(win, ID_CAM) != 0;
    EnableWindow(C(ID_CAMX), on);
    EnableWindow(C(ID_CAMY), on);
}

#define WIDE 640
#define HIGH 486
static void controls_make(void)
{
    HWND c;
    int k;

    group("Game", 12, 8, 616, 112);
    c = make("STATIC", "", 0, 28, 30, 440, 18, ID_STATUS);
    SendMessageA(c, WM_SETFONT, (WPARAM)bold, 0);
    make("STATIC", "", 0, 28, 50, 440, 34, ID_DISCS);
    make("STATIC", "", SS_PATHELLIPSIS | SS_NOPREFIX, 28, 92, 440, 18, ID_FOLDER);
    make("BUTTON", "Change folder...", WS_TABSTOP, 488, 28, 126, 28, ID_BROWSE);
    make("BUTTON", "Use default folder", WS_TABSTOP, 488, 62, 126, 28, ID_DEFAULT);

    group("Graphics", 12, 128, 302, 206);
    for (k = 0; k < 5; k++)
        choice_make(ID_RES + k, 28, 152 + 30 * k, 88, 184);
    make("BUTTON", "V-Sync (stops the picture tearing)", BS_AUTOCHECKBOX | WS_TABSTOP, 28, 304, 272, 20, ID_VSYNC);

    group("Sound and language", 326, 128, 302, 206);
    label("Text", 342, 152, 66);
    combo(ID_TEXT, 408, 152, 206, 0, 0);
    choice_make(ID_VOICE, 342, 182, 66, 206);
    choice_make(ID_MOVIES, 342, 212, 66, 206);
    label("Volume", 342, 242, 66);
    c = make(TRACKBAR_CLASSA, "", TBS_HORZ | TBS_NOTICKS | WS_TABSTOP, 402, 240, 172, 26, ID_VOLUME);
    SendMessageA(c, TBM_SETRANGE, TRUE, MAKELONG(0, 100));
    SendMessageA(c, TBM_SETPAGESIZE, 0, 10);
    make("STATIC", "", SS_RIGHT, 574, 245, 40, 18, ID_VOLTEXT);
    make("STATIC", "Japanese voices and subtitled movies need the optional UNDUB disc.", 0, 342, 284, 272, 36, ID_UNDUB);

    group("Camera", 12, 342, 616, 88);
    make("BUTTON", "Right stick turns the camera in battle", BS_AUTOCHECKBOX | WS_TABSTOP, 28, 366, 280, 20, ID_CAM);
    choice_make(ID_CAMX, 342, 364, 106, 166);
    choice_make(ID_CAMY, 342, 394, 106, 166);

    make("STATIC", "You can also change these settings in the game's Options.", 0, 14, 450, 360, 18, -1);
    make("BUTTON", "Save", WS_TABSTOP, 392, 442, 100, 32, ID_SAVE);
    c = make("BUTTON", "Play", BS_DEFPUSHBUTTON | WS_TABSTOP, 502, 442, 126, 32, ID_PLAY);
    SendMessageA(c, WM_SETFONT, (WPARAM)bold, 0);

    CheckDlgButton(win, ID_VSYNC, atoi(ini_get("vsync", "0")) != 0);
    CheckDlgButton(win, ID_CAM, atoi(ini_get("camera_stick", "1")) != 0);
    camera_show();
    SendMessageA(C(ID_VOLUME), TBM_SETPOS, TRUE, within(atoi(ini_get("volume", "100")), 0, 100));
    volume_show();
    lstrcpynA(files_pref, ini_get("gamefiles", ""), sizeof files_pref);
    files_show();
}

/* what the window shows, into dw2.ini. A line whose list still shows what the line meant stays as it is: voice=eu
   has no entry of its own here, and a disc that is away for now takes nothing with it. */
static int settings_store(void)
{
    char t[16];
    int k;
    for (k = 0; k < COUNT(choices); k++) {
        const Choice *c = &choices[k];
        int now = picked(c->id), away = (c->id == ID_VOICE || c->id == ID_MOVIES) && !IsWindowEnabled(C(c->id));
        if (!ini_get(c->key, 0) || (!away && now != choice_entry(c)))
            ini_set(c->key, c->value[now]);
    }
    k = picked(ID_TEXT);
    if (!ini_get("game", 0) || k != text_first)
        ini_set("game", text_region[k] < 0 ? "auto" : dw2_regions[text_region[k]].key);
    text_first = k;
    ini_set("vsync", IsDlgButtonChecked(win, ID_VSYNC) ? "1" : "0");
    ini_set("camera_stick", IsDlgButtonChecked(win, ID_CAM) ? "1" : "0");
    snprintf(t, sizeof t, "%d", (int)SendMessageA(C(ID_VOLUME), TBM_GETPOS, 0, 0));
    ini_set("volume", t);
    ini_set("gamefiles", files_pref);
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
    bi.lpszTitle = "Choose the folder with your disc images. Folders inside it are searched too.";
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
        MessageBoxA(win, "dw2.exe could not be started.\n\nIt belongs beside this launcher.",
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
        case IDCANCEL: DestroyWindow(h); return 0;
        case ID_CAM: camera_show(); break;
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
    wc.hIcon = LoadIconA(inst, MAKEINTRESOURCEA(1));   /* the program's icon (build.sh), if it has one */
    if (!wc.hIcon)
        wc.hIcon = LoadIconA(0, (LPCSTR)IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "dw2settings";
    RegisterClassA(&wc);
    r.left = 0; r.top = 0; r.right = S(WIDE); r.bottom = S(HIGH);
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
