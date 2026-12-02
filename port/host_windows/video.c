/* port/host_windows/video.c: the game window and the picture settings (dw2host.dll).

   With Vulkan (vk.c) the window shows what the GPU renderer draws at the chosen internal resolution, and the
   finished RGB frames of the software GS and the movie player scaled to fit. Without it (no Vulkan 1.3 device, or
   DW2_GDI set) this file keeps the newest RGB frame and draws it with GDI. Either way the picture has the PS2's
   4:3 shape with black bars around it. Alt+Enter or F11 switches between a window and the screen; closing the
   window ends the program.

   Settings: dw2.ini beside the program (written with the defaults when missing), each overridden by an
   environment variable, and changed while the game runs with the function keys:
     renderer=vulkan            the GPU draws (the software GS and the GDI picture are gone: native plan, step 6)
     resolution=auto|1..6       DW2_RESOLUTION  F5 lower, F6 higher: the internal resolution, x 640x448
                                                (auto: the smallest that covers the screen's height; 5 covers 4K)
     fps=30|60|120              DW2_FPS         F7   pictures per second; the game always runs its 60 ticks
     vsync=0|1                  DW2_VSYNC       wait for the display's refresh (off: newest picture, no tearing)
     antialiasing=off|2x|4x     DW2_AA          draw 1.5 or 2 times as large each way and scale down (draw_scale)
     window=window|fullscreen|borderless  DW2_WINDOW  F11 or Alt+Enter: a window, or the whole screen (fullscreen
                                                takes the screen for the game alone when the GPU driver can,
                                                borderless is a window without a frame over it)

   The game's own option screen shows and changes resolution, fps, window and vsync through video_setting and
   video_set_setting (dw2_host_api.setting / set_setting; port/include/pc_option_rows.h). */
#include "host.h"
#include <stdio.h>
#include <stdlib.h>

static HWND wnd;
static CRITICAL_SECTION frame_lock;
static u8 *frame;                        /* RGB pixels of the newest frame (converted when painted, on the window thread) */
static u32 *bgrx;                        /* the window thread's copy for GDI */
static int bgrx_cap;
static int frame_w, frame_h, frame_cap;
volatile LONG video_frames;
static int shown_mode;                   /* how the window is now: 0 a window, 1 full screen, 2 borderless */
static WINDOWPLACEMENT windowed_place = { sizeof(WINDOWPLACEMENT) };
volatile int video_focused;
static int sharp = -1;                   /* DW2_SHARP=1: nearest-neighbour scaling (hard pixels) */

int vk_init(HWND wnd, int scale, int vsync, int sharp);
void vk_present_rgb(const unsigned char *rgb, int w, int h);
void vk_resized(void);
void vk_screenshot(void);
void vk_set_scale(int s);
void vk_set_vsync(int on);
void vk_set_window(int mode);
void vk_set_pad(int p);
int vk_pad(void);
void vk_focus(void);
const dw2_gpu_api *vk_gpu_api(void);
static int vk_on;                        /* Vulkan shows the pictures */
/* window: 0 a window, 1 full screen, 2 borderless; full: which of the two F11 and Alt+Enter go to */
/* aspect: 0 the PS2's 4:3, 1 16:9, 2 21:9 (the GPU renderer's pictures get columns on each side) */
/* aa: anti-aliasing by drawing larger: 0 off, 1 at 1.5 times the resolution each way, 2 at twice */
/* volume: everything the host plays, 0 to 100 percent (the game's own BGM and SE volumes are in its option screen) */
static struct { int renderer, scale, fps, vsync, auto_scale, window, full, aspect, camstick, voice, movies, cam_x, cam_y, aa,
                volume; } set =
    { 1, 0, 60, 0, 1, 0, 2, 0, 1, 0, 0, 7, 7, 0, 100 };
extern char host_gamefiles_pref[MAX_PATH];           /* host_main.c: gamefiles= (where the discs are looked for) */
void audio_volume(int percent);

/* The scale the renderer draws at: the resolution setting, times the anti-aliasing's. The picture is scaled to
   the window with a linear filter whatever its size (vk.c show), so a picture drawn at twice the window's size
   comes out as the average of four samples for each of the window's pixels. */
static int draw_scale(void)
{
    int s = set.aa == 2 ? set.scale * 2 : set.aa == 1 ? (set.scale * 3 + 1) / 2 : set.scale;
    return s > 12 ? 12 : s;
}
int host_mod_present;                    /* host_main.c: a mod disc is there (an undub.iso under gamefiles) */
extern char host_game_pref[8];           /* host_main.c: game= (which release runs when several discs are there) */
/* host_main.c: the voice discs (set.voice is a place in this list, 0 the game's own) and the releases that can run */
typedef struct { char key[8]; int lang; char path[MAX_PATH + 64]; } voice_disc;
extern voice_disc host_voice[6];
extern int host_voice_count, host_voice_default, host_text_choice, host_region;
extern unsigned int host_text_have;
int host_voice_index(const char *key);
void host_restart(void);
static char voice_pref[8] = "disc";      /* voice= as dw2.ini has it, until the list is known */
/* 640 + 2 x pad columns: 854 (16:9), 1120 (21:9) and 768 (16:10: a Steam Deck's screen) at 448 rows of 4:3 */
static const int wide_pad[4] = { 0, 107, 240, 64 };
static const char *const aspect_name[4] = { "4:3", "16:9", "21:9", "16:10" };

/* fps = 1000 is "unlocked". The game makes a tick 60 times a second whatever is shown; more pictures are
   in-between ones (port/src/render_gpu.c), up to three a tick: 240 pictures a second, which is what unlocked gives
   without vsync. With vsync a picture more than the display shows would hold the game back, so there it is as
   many whole pictures a tick as the display's rate has room for (60 at 60 Hz, 120 at 144, 240 at 240). */
#define FPS_UNLOCKED 1000
static int display_hz(void)
{
    static int hz = 60;
    static DWORD at;
    DWORD now = GetTickCount();
    if (wnd && (!at || now - at > 2000)) {
        MONITORINFOEXA mi;
        DEVMODEA dm;
        at = now;
        memset(&mi, 0, sizeof mi);
        mi.cbSize = sizeof mi;
        memset(&dm, 0, sizeof dm);
        dm.dmSize = sizeof dm;
        if (GetMonitorInfoA(MonitorFromWindow(wnd, MONITOR_DEFAULTTONEAREST), (MONITORINFO *)&mi) &&
            EnumDisplaySettingsA(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency >= 30)
            hz = (int)dm.dmDisplayFrequency;
    }
    return hz;
}
#define WM_DW2_APPLY (WM_APP + 3)          /* the settings changed on another thread: the window takes them up */
#define WM_DW2_SHOW (WM_APP + 4)           /* a run that carries on for another: its window, now (video_show_window) */
extern int host_resume;                    /* host_main.c: this run carries on for the run before */
extern HWND host_resume_window;
void host_resume_done(void);
static int resume_show = SW_SHOW;

HWND video_window(void) { return wnd; }
void video_show_window(void) { if (wnd) PostMessageA(wnd, WM_DW2_SHOW, 0, 0); }

static int auto_scale(void)
{
    extern int host_region;                /* host_main.c: a PAL release's picture has 512 lines */
    int s, sh = GetSystemMetrics(SM_CYSCREEN), lines = host_region >= 2 ? 512 : 448;
    for (s = 1; s < 6 && lines * s < sh; s++)
        ;
    return s;
}

int input_settings_text(char *out, int size);
int input_setting(const char *key, const char *val);

static char native_pref[128] = "all";

static void settings_save(void)
{
    char path[MAX_PATH + 16], text[6000], res[8];
    HANDLE f;
    DWORD wr;
    int n;
    snprintf(path, sizeof path, "%sdw2.ini", host_dir);
    if (set.auto_scale) snprintf(res, sizeof res, "auto");
    else snprintf(res, sizeof res, "%d", set.scale);
    n = snprintf(text, sizeof text,
                 "; Dynasty Warriors 2: picture settings (F5/F6 resolution, F7 frame rate change them too)\r\n"
                 "; renderer: vulkan (the GPU draws, at the internal resolution below; the only renderer now)\r\n"
                 "renderer=%s\r\n"
                 "; resolution: 1 to 6 times 640x448, or auto (the smallest that covers the screen; 5 = 3200x2240 for 4K)\r\n"
                 "resolution=%s\r\n"
                 "; fps: 30, 60 or 120 pictures per second, or unlocked (240; with vsync what the display shows); over 60\r\n"
                 ";      the pictures between two of the game's are made up; the game's speed never changes\r\n"
                 "fps=%s\r\n"
                 "; vsync: 1 waits for the display's refresh\r\n"
                 "vsync=%d\r\n"
                 "; antialiasing: off, 2x or 4x (the picture is drawn 1.5 or 2 times as large each way and scaled\r\n"
                 ";               down, which smooths the edges; 4x asks four times the work of the GPU)\r\n"
                 "antialiasing=%s\r\n"
                 "; window: window, fullscreen (the screen for the game alone) or borderless (a frameless window over it)\r\n"
                 "window=%s\r\n"
                 "; aspect: 4:3 (the PS2's), 16:10, 16:9 or 21:9 (more of the scene at the sides; vulkan renderer)\r\n"
                 "aspect=%s\r\n"
                 "; camera_stick: 1 lets the right stick turn the battle camera; camera_speed_x and _y: how fast it\r\n"
                 ";               turns sideways and tilts, 0 (slow) to 15 (fast), 7 as it comes\r\n"
                 "camera_stick=%d\r\n"
                 "camera_speed_x=%d\r\n"
                 "camera_speed_y=%d\r\n"
                 "; voice: the disc the voices come from: disc (English: the game's own, or in a French or German game\r\n"
                 ";        an English disc under gamefiles when there is one), us or eu (that disc's), or undub (the\r\n"
                 ";        Japanese of an undub.iso there); the option screen's SOUND page has ENGLISH and JAPANESE\r\n"
                 "voice=%s\r\n"
                 "; movies: subtitled takes the character movies from the undub.iso\r\n"
                 "movies=%s\r\n"
                 "; volume: everything the game plays, 0 to 100 percent\r\n"
                 "volume=%d\r\n"
                 "; gamefiles: the folder your disc images are looked for in (and the folders inside it): a full path,\r\n"
                 ";            or empty for the folder \"game files\" beside the program\r\n"
                 "gamefiles=%s\r\n"
                 "; game: the release to run when that folder holds several discs: auto, us, eu, jp, fr or de\r\n"
                 ";       (its text language; TEXT on the option screen's SOUND page sets it)\r\n"
                 "game=%s\r\n",
                 set.renderer ? "vulkan" : "software", res,
                 set.fps >= FPS_UNLOCKED ? "unlocked" : set.fps >= 120 ? "120" : set.fps >= 60 ? "60" : "30", set.vsync,
                 set.aa == 2 ? "4x" : set.aa == 1 ? "2x" : "off",
                 set.window == 1 ? "fullscreen" : set.window == 2 ? "borderless" : "window", aspect_name[set.aspect],
                 set.camstick, set.cam_x, set.cam_y,
                 set.voice > 0 && set.voice < host_voice_count ? host_voice[set.voice].key : voice_pref,
                 set.movies ? "subtitled" : "original", set.volume, host_gamefiles_pref, host_game_pref);
    n += snprintf(text + n, sizeof text - (unsigned int)n,
                  "; native: what the PC does itself instead of the PS2's way: all (default), none, or a list of models,\r\n"
                  ";         stage, clipped, effects, vu0, render, 2d (for tests; the pictures are the same)\r\n"
                  "native=%s\r\n", native_pref);
    n += input_settings_text(text + n, (int)sizeof text - n);
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) {
        WriteFile(f, text, (DWORD)n, &wr, 0);
        CloseHandle(f);
    }
}

static void setting(const char *key, const char *val)
{
    if (!strcmp(key, "native")) {             /* DW2_NATIVE for the game (port/src/native_model.c, dw2_native_on) */
        snprintf(native_pref, sizeof native_pref, "%s", val);
        if (!GetEnvironmentVariableA("DW2_NATIVE", 0, 0) && val[0])
            SetEnvironmentVariableA("DW2_NATIVE", val);
        return;
    }
    if (!strcmp(key, "renderer")) set.renderer = 1;    /* (only the GPU renderer is left: native plan, step 6) */
    else if (!strcmp(key, "resolution")) {
        set.auto_scale = (val[0] | 32) == 'a';
        if (!set.auto_scale) set.scale = atoi(val) < 1 ? 1 : atoi(val) > 6 ? 6 : atoi(val);
    } else if (!strcmp(key, "fps")) set.fps = (val[0] | 32) == 'u' ? FPS_UNLOCKED : atoi(val) >= 120 ? 120 : atoi(val) >= 60 ? 60 :
                                              atoi(val) > 0 ? 30 : 60;
    else if (!strcmp(key, "vsync")) set.vsync = atoi(val) != 0;
    else if (!strcmp(key, "antialiasing")) set.aa = val[0] == '4' ? 2 : val[0] == '2' ? 1 : 0;
    else if (!strcmp(key, "volume")) set.volume = atoi(val) < 0 ? 0 : atoi(val) > 100 ? 100 : atoi(val);
    else if (!strcmp(key, "window")) {
        set.window = (val[0] | 32) == 'f' ? 1 : (val[0] | 32) == 'b' ? 2 : 0;
        if (set.window) set.full = set.window;
    } else if (!strcmp(key, "aspect")) set.aspect = !strncmp(val, "16:10", 5) ? 3 : !strncmp(val, "16", 2) ? 1 : !strncmp(val, "21", 2) ? 2 : 0;
    else if (!strcmp(key, "camera_stick")) set.camstick = atoi(val) != 0;
    else if (!strcmp(key, "camera_speed_x")) set.cam_x = atoi(val) < 0 ? 0 : atoi(val) > 15 ? 15 : atoi(val);
    else if (!strcmp(key, "camera_speed_y")) set.cam_y = atoi(val) < 0 ? 0 : atoi(val) > 15 ? 15 : atoi(val);
    else if (!strcmp(key, "voice")) {
        int n = 0;
        while (n < 7 && val[n] > ' ') { voice_pref[n] = val[n] | 32; n++; }
        voice_pref[n] = 0;
        if (!strcmp(voice_pref, "english")) strcpy(voice_pref, "disc");      /* (the setting's first form) */
        set.voice = host_voice_index(voice_pref);
    }
    else if (!strcmp(key, "movies")) set.movies = (val[0] | 32) == 's';
    else if (!strcmp(key, "game")) ;        /* host_main.c read it before the disc was chosen */
    else input_setting(key, val);
}

static void settings_load(void)
{
    static const char *keys[13] = { "renderer", "resolution", "fps", "vsync", "window", "aspect", "camera_stick", "voice",
                                    "movies", "camera_speed_x", "camera_speed_y", "antialiasing", "volume" };
    static const char *envs[13] = { "DW2_RENDERER", "DW2_RESOLUTION", "DW2_FPS", "DW2_VSYNC", "DW2_WINDOW", "DW2_ASPECT",
                                    "DW2_CAMERA_STICK", "DW2_VOICE", "DW2_MOVIES", "DW2_CAMERA_SPEED_X", "DW2_CAMERA_SPEED_Y",
                                    "DW2_AA", "DW2_VOLUME" };
    char path[MAX_PATH + 16], text[8000], val[64];
    HANDLE f;
    DWORD n = 0;
    int i;
    set.voice = host_voice_default;
    snprintf(path, sizeof path, "%sdw2.ini", host_dir);
    f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (f != INVALID_HANDLE_VALUE) {
        char *p = text;
        ReadFile(f, text, sizeof text - 1, &n, 0);
        CloseHandle(f);
        text[n] = 0;
        while (*p) {
            char *e = p, *eq;
            while (*e && *e != '\n' && *e != '\r') e++;
            if (*e) *e++ = 0;
            eq = strchr(p, '=');
            if (eq && *p != ';' && *p != '#') {
                *eq = 0;
                setting(p, eq + 1);
            }
            p = e;
        }
    } else {
        settings_save();
    }
    for (i = 0; i < 13; i++)
        if (GetEnvironmentVariableA(envs[i], val, sizeof val))
            setting(keys[i], val);
    audio_volume(set.volume);
    if (set.auto_scale)
        set.scale = auto_scale();
}

/* the window's name: the game's, and nothing else (the settings are in the option screen and the launcher) */
static void title(void)
{
    if (wnd)
        SetWindowTextA(wnd, "Dynasty Warriors 2");
}

void settings_changed(void) { settings_save(); }      /* (input.c: a binding changed) */

/* dw2_gpu_api.option: the settings the port's GS reads at every frame */
int video_option(int which)
{
    if (which == DW2_OPT_FPS) {          /* the pictures a second the port's GS is to make */
        int n;
        if (set.fps < FPS_UNLOCKED || !(vk_on && set.renderer))
            return set.fps > 120 ? 60 : set.fps;
        n = set.vsync ? display_hz() / 60 : 4;
        return 60 * (n < 1 ? 1 : n > 4 ? 4 : n);
    }
    return which == DW2_OPT_RENDERER ? (vk_on && set.renderer) :
           which == DW2_OPT_SCALE ? set.scale : which == DW2_OPT_WIDE ? (vk_on && set.renderer ? vk_pad() : 0) : 0;
}
void video_gpu_shown(void) { }

/* dw2_host_api.setting / set_setting: the same settings for the game's option screen (the game thread). A change
   is stored at once, so the screen reads back what it set, and the window thread applies it. */
int video_setting(int which)
{
    return which == DW2_OPT_MOD ? host_mod_present : which == DW2_OPT_VOICE ? set.voice :
           which == DW2_OPT_VOICE_HAVE ? host_voice_count : which == DW2_OPT_TEXT ? host_text_choice :
           which == DW2_OPT_TEXT_HAVE ? (int)host_text_have :
           which == DW2_OPT_MOVIES ? (host_mod_present && set.movies) : which == DW2_OPT_CAMSTICK ? set.camstick :
           which == DW2_OPT_CAMSPEED_X ? set.cam_x : which == DW2_OPT_CAMSPEED_Y ? set.cam_y :
           which == DW2_OPT_AA ? (vk_on ? set.aa : 0) : which == DW2_OPT_RESUME ? host_resume :
           which == DW2_OPT_ASPECT ? (vk_on ? set.aspect : 0) : which == DW2_OPT_ASPECT_MAX ? (vk_on ? 3 : 0) :
           which == DW2_OPT_FPS ? set.fps :
           which == DW2_OPT_WINDOW ? set.window : which == DW2_OPT_VSYNC ? set.vsync :
           which == DW2_OPT_SCALE_MAX ? (vk_on ? 6 : 1) : which == DW2_OPT_FPS_MAX ? (vk_on && set.renderer ? FPS_UNLOCKED : 60) :
           video_option(which);
}

void video_set_setting(int which, int value)
{
    switch (which) {
    case DW2_OPT_SCALE:                  /* 0: auto */
        if (!vk_on) return;
        set.auto_scale = value <= 0;
        set.scale = value <= 0 ? auto_scale() : value > 6 ? 6 : value;
        break;
    case DW2_OPT_FPS:
        set.fps = value >= FPS_UNLOCKED && vk_on && set.renderer ? FPS_UNLOCKED : value >= 120 && vk_on && set.renderer ? 120 :
                  value >= 60 ? 60 : 30;
        break;
    case DW2_OPT_WINDOW:
        set.window = value == 1 ? 1 : value == 2 ? 2 : 0;
        if (set.window) set.full = set.window;
        break;
    case DW2_OPT_VSYNC:
        set.vsync = value != 0;
        break;
    case DW2_OPT_AA:
        if (!vk_on) return;
        set.aa = value < 0 ? 0 : value > 2 ? 2 : value;
        break;
    case DW2_OPT_CAMSPEED_X:
        set.cam_x = value < 0 ? 0 : value > 15 ? 15 : value;
        break;
    case DW2_OPT_CAMSPEED_Y:
        set.cam_y = value < 0 ? 0 : value > 15 ? 15 : value;
        break;
    case DW2_OPT_CAMSTICK:
        set.camstick = value != 0;
        break;
    case DW2_OPT_VOICE:
        set.voice = value > 0 && value < host_voice_count ? value : host_voice_default;
        snprintf(voice_pref, sizeof voice_pref, "%s", host_voice[set.voice].key);
        break;
    case DW2_OPT_TEXT:                   /* another release: for the next start (game=), which DW2_OPT_RESTART makes */
        if (value < 0 || value > 4 || !(host_text_have >> value & 1))
            return;
        host_text_choice = value;
        snprintf(host_game_pref, sizeof host_game_pref, "%s",
                 value == 0 ? "jp" : value == 1 ? "us" : value == 2 ? "eu" : value == 3 ? "fr" : "de");
        break;
    case DW2_OPT_RESTART:
        if (value && host_text_choice != host_region) {
            /* the voices stay in the language they are in: the game's own disc is named, since the next run's
               own is another (host_main.c host_voice_index finds a disc of that language there) */
            if (set.voice == 0 && host_region >= 0 && host_region < 5) {
                static const char *const key[5] = { "jp", "us", "eu", "fr", "de" };
                snprintf(voice_pref, sizeof voice_pref, "%s", key[host_region]);
            }
            settings_save();
            host_restart();
        }
        return;
    case DW2_OPT_RESUME:
        if (!value)
            host_resume_done();
        return;
    case DW2_OPT_MOVIES:
        set.movies = value != 0;
        break;
    case DW2_OPT_ASPECT:
        if (!vk_on) return;
        set.aspect = value >= 1 && value <= 3 ? value : 0;
        break;
    default:
        return;
    }
    if (wnd)
        PostMessageA(wnd, WM_DW2_APPLY, 0, 0);
}

void video_present(const unsigned char *rgb, int w, int h)
{
    int i, n = w * h;
    if (w <= 0 || h <= 0)
        return;
    if (vk_on) {                          /* the game thread (a movie) must not take a signal inside the driver */
        sig_host_enter();
        vk_present_rgb(rgb, w, h);
        sig_host_leave();
        return;
    }
    EnterCriticalSection(&frame_lock);
    if (n > frame_cap) {
        if (frame)
            VirtualFree(frame, 0, MEM_RELEASE);
        frame = (u8 *)VirtualAlloc(0, (SIZE_T)n * 3, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        frame_cap = frame ? n : 0;
        if (!frame) {
            LeaveCriticalSection(&frame_lock);
            return;
        }
    }
    memcpy(frame, rgb, (size_t)n * 3);    /* the GS thread only copies: it is the busiest thread */
    (void)i;
    frame_w = w;
    frame_h = h;
    LeaveCriticalSection(&frame_lock);
    InterlockedIncrement(&video_frames);
    if (wnd)
        InvalidateRect(wnd, 0, FALSE);
}

static void paint(HWND hw)
{
    PAINTSTRUCT ps;
    RECT rc;
    HDC dc;
    int cw, ch, dw, dh, dx, dy;
    if (vk_on) {                          /* the swapchain owns the window's picture */
        ValidateRect(hw, 0);
        return;
    }
    dc = BeginPaint(hw, &ps);
    GetClientRect(hw, &rc);
    cw = rc.right - rc.left;
    ch = rc.bottom - rc.top;
    /* the largest 4:3 rectangle in the client area */
    if (cw * 3 > ch * 4) { dh = ch; dw = ch * 4 / 3; }
    else { dw = cw; dh = cw * 3 / 4; }
    dx = (cw - dw) / 2;
    dy = (ch - dh) / 2;
    {
        HBRUSH black = (HBRUSH)GetStockObject(BLACK_BRUSH);
        RECT r;
        r.left = 0; r.top = 0; r.right = cw; r.bottom = dy; FillRect(dc, &r, black);
        r.top = dy + dh; r.bottom = ch; FillRect(dc, &r, black);
        r.top = dy; r.bottom = dy + dh; r.right = dx; FillRect(dc, &r, black);
        r.left = dx + dw; r.right = cw; FillRect(dc, &r, black);
    }
    EnterCriticalSection(&frame_lock);
    if (frame && frame_w) {
        BITMAPINFO bi;
        int i, n = frame_w * frame_h, fw = frame_w, fh2 = frame_h;
        if (n > bgrx_cap) {
            if (bgrx) VirtualFree(bgrx, 0, MEM_RELEASE);
            bgrx = (u32 *)VirtualAlloc(0, (SIZE_T)n * 4, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            bgrx_cap = bgrx ? n : 0;
        }
        if (bgrx)
            for (i = 0; i < n; i++)
                bgrx[i] = ((u32)frame[i * 3] << 16) | ((u32)frame[i * 3 + 1] << 8) | frame[i * 3 + 2];
        LeaveCriticalSection(&frame_lock);     /* the stretch is slow; the GS thread must not wait for it */
        memset(&bi, 0, sizeof bi);
        bi.bmiHeader.biSize = sizeof bi.bmiHeader;
        bi.bmiHeader.biWidth = fw;
        bi.bmiHeader.biHeight = -fh2;         /* rows top to bottom */
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        SetStretchBltMode(dc, sharp ? COLORONCOLOR : HALFTONE);   /* smooth unless DW2_SHARP: GDI's HALFTONE filters */
        SetBrushOrgEx(dc, 0, 0, 0);
        if (bgrx)
            StretchDIBits(dc, dx, dy, dw, dh, 0, 0, fw, fh2, bgrx, &bi, DIB_RGB_COLORS, SRCCOPY);
    } else {
        RECT r;
        LeaveCriticalSection(&frame_lock);
        r.left = dx; r.top = dy; r.right = dx + dw; r.bottom = dy + dh;
        FillRect(dc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }
    EndPaint(hw, &ps);
}

/* ---------------------------------------------------------------- screenshots

   F12, or both sticks clicked on a controller (input.c), saves the newest frame as the game drew it (640 x 448
   after deinterlacing, before the window's scaling) to screenshots\dw2-DATE-TIME.png beside the program. The PNG
   is uncompressed (stored deflate blocks): about 860 KB, written on the window thread. */
#define WM_DW2_SCREENSHOT (WM_APP + 1)
#define WM_DW2_SHOTFILE (WM_APP + 2)       /* lParam: a Vulkan screenshot's pixels to write (vk.c) */
void vk_shot_write(void *job);
void video_post_shot(void *job) { PostMessageA(wnd, WM_DW2_SHOTFILE, 0, (LPARAM)job); }

static u32 crc_table[256];

static u32 png_crc(u32 c, const u8 *p, u32 n)
{
    u32 i;
    if (!crc_table[1])
        for (i = 0; i < 256; i++) {
            u32 k, r = i;
            for (k = 0; k < 8; k++) r = (r & 1) ? 0xedb88320u ^ (r >> 1) : r >> 1;
            crc_table[i] = r;
        }
    c = ~c;
    for (i = 0; i < n; i++) c = crc_table[(c ^ p[i]) & 255] ^ (c >> 8);
    return ~c;
}

static void be32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }

static void png_chunk(HANDLE f, const char *type, const u8 *data, u32 n)
{
    u8 h[8], t[4];
    DWORD wr;
    u32 c;
    be32(h, n);
    memcpy(h + 4, type, 4);
    WriteFile(f, h, 8, &wr, 0);
    if (n) WriteFile(f, data, n, &wr, 0);
    c = png_crc(png_crc(0, (const u8 *)type, 4), data, n);
    be32(t, c);
    WriteFile(f, t, 4, &wr, 0);
}

static void save_screenshot(void)
{
    char dir[MAX_PATH + 16], path[MAX_PATH + 64];
    SYSTEMTIME st;
    u8 *raw, *z, ihdr[13];
    int w, h, y, i;
    u32 rawn, zn, a1 = 1, a2 = 0, p;
    HANDLE f;
    EnterCriticalSection(&frame_lock);
    w = frame_w;
    h = frame_h;
    if (!frame || !w) {
        LeaveCriticalSection(&frame_lock);
        return;
    }
    rawn = (u32)(w * 3 + 1) * (u32)h;
    raw = (u8 *)VirtualAlloc(0, rawn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!raw) {
        LeaveCriticalSection(&frame_lock);
        return;
    }
    for (y = 0; y < h; y++) {
        raw[y * (w * 3 + 1)] = 0;                          /* filter: none */
        memcpy(raw + y * (w * 3 + 1) + 1, frame + y * w * 3, (size_t)w * 3);
    }
    LeaveCriticalSection(&frame_lock);
    /* zlib: header, stored blocks of up to 65535 bytes, Adler-32 */
    zn = 2 + rawn + 5 * (rawn / 65535 + 1) + 4;
    z = (u8 *)VirtualAlloc(0, zn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!z) {
        VirtualFree(raw, 0, MEM_RELEASE);
        return;
    }
    p = 0;
    z[p++] = 0x78; z[p++] = 0x01;
    for (i = 0; (u32)i < rawn; i += 65535) {
        u32 n = rawn - (u32)i > 65535 ? 65535 : rawn - (u32)i;
        z[p++] = (u8)(i + 65535 >= (int)rawn);
        z[p++] = (u8)n; z[p++] = (u8)(n >> 8); z[p++] = (u8)~n; z[p++] = (u8)(~n >> 8);
        memcpy(z + p, raw + i, n);
        p += n;
    }
    for (i = 0; (u32)i < rawn; i++) {
        a1 = (a1 + raw[i]) % 65521;
        a2 = (a2 + a1) % 65521;
    }
    be32(z + p, (a2 << 16) | a1);
    p += 4;
    snprintf(dir, sizeof dir, "%sscreenshots", host_dir);
    CreateDirectoryA(dir, 0);
    GetLocalTime(&st);
    snprintf(path, sizeof path, "%s\\dw2-%04d%02d%02d-%02d%02d%02d-%03d.png", dir, st.wYear, st.wMonth, st.wDay,
             st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) {
        static const u8 sig[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
        DWORD wr;
        WriteFile(f, sig, 8, &wr, 0);
        be32(ihdr, (u32)w);
        be32(ihdr + 4, (u32)h);
        ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;   /* 8-bit RGB */
        png_chunk(f, "IHDR", ihdr, 13);
        png_chunk(f, "IDAT", z, p);
        png_chunk(f, "IEND", 0, 0);
        CloseHandle(f);
        host_log("screenshot: %s", path);
        MessageBeep(MB_OK);
    }
    VirtualFree(raw, 0, MEM_RELEASE);
    VirtualFree(z, 0, MEM_RELEASE);
}

/* from any thread (the controller combination is seen on the game thread) */
void video_screenshot(void)
{
    if (wnd)
        PostMessageA(wnd, WM_DW2_SCREENSHOT, 0, 0);
}

/* tests: DW2_SHOTS=SEC,SEC,... takes screenshots at those seconds after the start; an entry SEC:KEY (a virtual
   key code in decimal: 116-119 are F5-F8, 122 is F11) sends that key to the window instead */
static DWORD WINAPI shot_thread(void *arg)
{
    const char *p = (const char *)arg;
    DWORD t0 = GetTickCount();
    while (*p) {
        double sec = atof(p);
        int key = 0;
        while (*p && *p != ',' && *p != ':') p++;
        if (*p == ':') {
            key = atoi(p + 1);
            while (*p && *p != ',') p++;
        }
        if (*p) p++;
        while ((GetTickCount() - t0) < (DWORD)(sec * 1000.0))
            Sleep(20);
        if (key)
            PostMessageA(wnd, WM_KEYDOWN, (WPARAM)key, 0);
        else
            video_screenshot();
    }
    return 0;
}

/* the window as set.window says: an ordinary window, or without a frame over the whole monitor. Full screen and
   borderless are the same window; they differ in vk.c (full screen takes the screen for the game alone when the
   driver lets it, borderless always stays a window of the desktop) and in that a full screen game leaves the
   screen when another program comes to the front (WM_ACTIVATE). */
static void window_mode(HWND hw)
{
    DWORD style = (DWORD)GetWindowLongA(hw, GWL_STYLE);
    int want = set.window;
    if ((want != 0) != (shown_mode != 0)) {
        if (want) {
            MONITORINFO mi = { sizeof mi };
            GetWindowPlacement(hw, &windowed_place);
            GetMonitorInfoA(MonitorFromWindow(hw, MONITOR_DEFAULTTONEAREST), &mi);
            SetWindowLongA(hw, GWL_STYLE, (LONG)((style & ~WS_OVERLAPPEDWINDOW) | WS_POPUP));
            SetWindowPos(hw, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                         mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        } else {
            SetWindowLongA(hw, GWL_STYLE, (LONG)((style & ~WS_POPUP) | WS_OVERLAPPEDWINDOW));
            SetWindowPlacement(hw, &windowed_place);
            SetWindowPos(hw, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        }
    }
    shown_mode = want;
    if (vk_on)
        vk_set_window(want);
}

static void title(void);
static void settings_save(void);

/* everything in `set` that the window or the swapchain has to take up */
static void apply(HWND hw)
{
    window_mode(hw);
    if (vk_on) {
        vk_set_scale(draw_scale());
        vk_set_vsync(set.vsync);
        vk_set_pad(wide_pad[set.aspect]);
    }
    settings_save();
    title();
}

static void toggle_fullscreen(HWND hw)
{
    set.window = set.window ? 0 : set.full;
    apply(hw);
}

static LRESULT CALLBACK wndproc(HWND hw, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_PAINT:
        paint(hw);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_ACTIVATE:
        video_focused = LOWORD(wp) != WA_INACTIVE;
        if (!video_focused)
            input_rumble_off();             /* (nothing shakes on while another program is in front) */
        if (shown_mode == 1 && vk_on) {
            /* full screen: the screen goes back to the desktop while another program is in front */
            if (!video_focused && !HIWORD(wp))
                ShowWindow(hw, SW_MINIMIZE);
            vk_focus();
        }
        return 0;
    case WM_SETCURSOR:
        if (shown_mode && LOWORD(lp) == HTCLIENT) {
            SetCursor(0);                  /* no mouse pointer over the picture when it fills the screen */
            return TRUE;
        }
        break;
    case WM_DW2_APPLY:
        apply(hw);
        return 0;
    case WM_DW2_SHOW:
        ShowWindow(hw, resume_show);
        SetForegroundWindow(hw);
        return 0;
    case WM_TIMER:
        if (wp == 7) {                     /* (the option screen never said it was up: the window all the same) */
            KillTimer(hw, 7);
            host_resume_done();
            return 0;
        }
        break;
    case WM_SYSKEYDOWN:
        if (wp == VK_RETURN && (lp & (1 << 29))) {
            toggle_fullscreen(hw);
            return 0;
        }
        if (wp == VK_F10)
            return 0;                      /* F10 would open the window menu */
        break;
    case WM_SIZE:
        if (vk_on)
            vk_resized();
        break;
    case WM_KEYDOWN:
        if (wp == VK_F11) {
            toggle_fullscreen(hw);
            return 0;
        }
        if (lp & (1 << 30))                /* not on key repeat */
            return 0;
        if (wp == VK_F12) {
            if (vk_on) vk_screenshot(); else save_screenshot();
        } else if ((wp == VK_F5 || wp == VK_F6) && vk_on) {
            set.scale += wp == VK_F6 ? 1 : -1;
            set.scale = set.scale < 1 ? 1 : set.scale > 6 ? 6 : set.scale;
            set.auto_scale = 0;
            vk_set_scale(draw_scale());
            settings_save();
            title();
        } else if (wp == VK_F7) {
            set.fps = set.fps == 30 ? 60 : !(vk_on && set.renderer) ? 30 : set.fps == 60 ? 120 : set.fps == 120 ? FPS_UNLOCKED : 30;
            settings_save();
            title();
        }
        return 0;
    case WM_DW2_SCREENSHOT:
        if (vk_on) vk_screenshot(); else save_screenshot();
        return 0;
    case WM_DW2_SHOTFILE:
        vk_shot_write((void *)lp);
        return 0;
    case WM_SYSCHAR:
        if (wp == VK_RETURN)
            return 0;                      /* no beep for Alt+Enter */
        break;
    case WM_CLOSE:
    case WM_DESTROY:
        host_exit(0);
    }
    return DefWindowProcA(hw, msg, wp, lp);
}

void video_init(void)
{
    WNDCLASSA wc;
    RECT r;
    int scale, sh = GetSystemMetrics(SM_CYSCREEN);
    InitializeCriticalSection(&frame_lock);
    sharp = GetEnvironmentVariableA("DW2_SHARP", 0, 0) != 0;
    SetProcessDPIAware();
    sh = GetSystemMetrics(SM_CYSCREEN);
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = wndproc;
    wc.hInstance = host_module;             /* the launcher's image is gone (host_main.c) */
    wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    wc.hIcon = LoadIconA(0, (LPCSTR)IDI_APPLICATION);
    wc.lpszClassName = "dw2port";
    RegisterClassA(&wc);
    /* the largest whole multiple of 640x480 that fits in 85% of the screen height */
    for (scale = 4; scale > 1 && 480 * scale > sh * 85 / 100; scale--)
        ;
    r.left = 0; r.top = 0; r.right = 640 * scale; r.bottom = 480 * scale;
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    /* a run that carries on for another (host_main.c) opens where that one's window is, and hidden until its
       option screen is up, so the one picture gives way to the other */
    wnd = CreateWindowExA(0, "dw2port", "Dynasty Warriors 2", WS_OVERLAPPEDWINDOW | (host_resume ? 0 : WS_VISIBLE),
                          CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, 0, 0, wc.hInstance, 0);
    if (!wnd)
        host_fatal("cannot create the window");
    if (host_resume) {
        WINDOWPLACEMENT place = { sizeof place };
        if (host_resume_window && IsWindow(host_resume_window) && GetWindowPlacement(host_resume_window, &place) &&
            !(GetWindowLongA(host_resume_window, GWL_STYLE) & WS_POPUP)) {
            resume_show = place.showCmd == SW_SHOWMAXIMIZED ? SW_SHOWMAXIMIZED : SW_SHOW;
            place.showCmd = SW_HIDE;
            SetWindowPlacement(wnd, &place);
        }
        SetTimer(wnd, 7, 12000, 0);
    }
    video_focused = GetForegroundWindow() == wnd;
    settings_load();
    vk_on = vk_init(wnd, draw_scale(), set.vsync, sharp);
    if (!vk_on) {                           /* (the software renderer and GDI are gone: native plan, step 6) */
        host_log("video: no Vulkan 1.3 renderer; the game needs one");
        MessageBoxA(wnd, "Dynasty Warriors 2 needs a graphics card and driver with Vulkan 1.3.\n\n"
                         "The log (dw2.log) says what was missing.",
                    "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
        ExitProcess(1);
    }
    title();
    if (vk_on)
        vk_set_pad(wide_pad[set.aspect]);
    if (set.window)
        window_mode(wnd);
    {
        static char shots[512];
        if (GetEnvironmentVariableA("DW2_SHOTS", shots, sizeof shots))
            CreateThread(0, 64 << 10, shot_thread, shots, 0, 0);
    }
}

const dw2_gpu_api *video_gpu(void) { return vk_on ? vk_gpu_api() : 0; }

void video_run(void)
{
    MSG m;
    while (GetMessageA(&m, 0, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    host_exit(0);
}
