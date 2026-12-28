/* port/host_windows/video.c: the game window and the picture settings (Windows program).

   The window shows what the GPU renderer (vk.c) draws at the chosen internal resolution, and the movie player's
   finished RGB frames scaled to fit; the game needs Vulkan 1.3 (there is no other renderer). The picture has the
   PS2's 4:3 shape with black bars around it, or the wider shapes of the aspect setting. Alt+Enter or F11 switches between a
   window and the screen; closing the window ends the program.

   Settings: dw2.ini beside the program (written with the defaults when missing), each overridden by an
   environment variable, and changed while the game runs with the function keys:
     resolution=auto|1..6       DW2_RESOLUTION  F5 lower, F6 higher: the internal resolution, x 640x448
                                                (auto: the smallest that covers the screen's height; 5 covers 4K)
     fps=30|60|120|240          DW2_FPS         F7   pictures per second; the game always runs its 60 ticks (with vsync
                                                never more than the display shows)
     vsync=0|1                  DW2_VSYNC       wait for the display's refresh (off: newest picture, no tearing)
     antialiasing=off|fxaa|msaa2x|msaa4x  DW2_AA    native-resolution anti-aliasing
     window=window|fullscreen|borderless  DW2_WINDOW  F11 or Alt+Enter: a window, or the whole screen (fullscreen
                                                takes the screen for the game alone when the GPU driver can,
                                                borderless is a window without a frame over it)

   The game's own option screen shows and changes resolution, fps, window and vsync through video_setting and
   video_set_setting (dw2_host_api.setting / set_setting; port/include/pc_option_rows.h). */
#include "host.h"
#include "pc_aa.h"
#include "dw2_regions.h"
#include "settings_file.h"
#include <stdio.h>
#include <stdlib.h>

static HWND wnd;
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
int vk_aa_modes(void);
int vk_aa_mode(void);
void vk_set_aa(int mode);
void vk_set_vsync(int on);
void vk_set_window(int mode);
void vk_set_pad(int p);
int vk_pad(void);
void vk_focus(void);
const dw2_gpu_api *vk_gpu_api(void);
static int vk_on;                        /* Vulkan shows the pictures */
/* window: 0 a window, 1 full screen, 2 borderless; full: which of the two F11 and Alt+Enter go to */
/* aspect: 0 the PS2's 4:3, 1 16:9, 2 21:9 (the GPU renderer's pictures get columns on each side) */
/* aa: dw2_aa_mode (the resolution and the number of coverage samples are independent) */
/* volume: everything the host plays, 0 to 100 percent (the game's own BGM and SE volumes are in its option screen) */
static struct { int scale, fps, vsync, auto_scale, window, full, aspect, camstick, voice, movies, cam_x, cam_y, aa,
                volume; } set =
    { 0, 60, 0, 1, 0, 2, 0, 1, 0, 0, 7, 7, 0, 100 };
extern char host_gamefiles_pref[MAX_PATH];           /* host_main.c: gamefiles= (where the discs are looked for) */
void audio_volume(int percent);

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

/* Numeric 240 selects independent battle samples on x64.
   fps = 1000 is "unlocked". In this mode the extra pictures are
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
        {
            static int reported;
            hz = (int)dm.dmDisplayFrequency;
            if (reported != hz) {
                host_log("video: game window on %s at %d Hz, vsync %d, requested FPS %d",
                         mi.szDevice, hz, set.vsync, set.fps);
                reported = hz;
            }
        }
    }
    return hz;
}
/* the game's pictures a tick the display shows with vsync (a 119 Hz or 59 Hz display counts as 120 or 60) */
static int display_room(void)
{
    int n = (display_hz() + 2) / 60;
    return n < 1 ? 1 : n > 4 ? 4 : n;
}
#define WM_DW2_APPLY (WM_APP + 3)          /* the settings changed on another thread: the window takes them up */
#define WM_DW2_SHOW (WM_APP + 4)           /* a run that carries on for another: its window, now (video_show_window) */
extern volatile LONG host_resume;          /* host_main.c: this run carries on for the run before */
extern HWND host_resume_window;
void host_resume_done(void);
static int resume_show = SW_SHOW;

HWND video_window(void) { return wnd; }
void video_show_window(void) { if (wnd) PostMessageA(wnd, WM_DW2_SHOW, 0, 0); }

static int auto_scale(void)
{
    int s, sh = GetSystemMetrics(SM_CYSCREEN), lines = DW2_LINES_OF(host_region);
    for (s = 1; s < 6 && lines * s < sh; s++)
        ;
    return s;
}

int input_settings_text(char *out, int size);
int input_setting(const char *key, const char *val);
int input_prompt_style(int set);

static int write_settings(void)
{
    char text[7000], res[8];
    SettingsFile out;
    int n;
    if (set.auto_scale) snprintf(res, sizeof res, "auto");
    else snprintf(res, sizeof res, "%d", set.scale);
    n = snprintf(text, sizeof text,
                 "; Dynasty Warriors 2 settings. The game's Options screen changes them too, and so do F5/F6 (resolution)\r\n"
                 "; and F7 (frame rate).\r\n"
                 "; resolution: 1 to 6 (times 640x448), or auto to fit your screen. Higher is sharper but needs a faster\r\n"
                 ";             graphics card. 5 (3200x2240) suits a 4K screen.\r\n"
                 "resolution=%s\r\n"
                 "; fps: 30, 60, 120, 240 (64-bit game) or unlocked. Higher is smoother but needs a faster PC. The game\r\n"
                 ";      speed stays the same. With vsync on, never more than your screen can show.\r\n"
                 "fps=%s\r\n"
                 "; vsync: 1 keeps the picture in step with your screen. 0 can make the controls respond faster.\r\n"
                 "vsync=%d\r\n"
                 "; antialiasing: smooths jagged edges: off, fxaa (fastest), msaa2x or msaa4x (cleaner, needs a faster\r\n"
                 ";               graphics card)\r\n"
                 "antialiasing=%s\r\n"
                 "; window: window, fullscreen, or borderless (also fills the screen; easier to switch to other programs)\r\n"
                 "window=%s\r\n"
                 "; aspect: the shape of the picture: 4:3 (as on the PS2), 16:10, 16:9 or 21:9. Wider shapes show more at\r\n"
                 ";         the sides. Nothing is stretched.\r\n"
                 "aspect=%s\r\n"
                 "; camera_stick: 1 lets the right stick turn the camera during battle\r\n"
                 "; camera_speed_x, camera_speed_y: how fast it turns left and right, and up and down: 0 (slowest) to\r\n"
                 ";               15 (fastest), normally 7\r\n"
                 "camera_stick=%d\r\n"
                 "camera_speed_x=%d\r\n"
                 "camera_speed_y=%d\r\n"
                 "; voice: whose voices you hear: disc (the normal choice: Japanese in the Japanese game, else English;\r\n"
                 ";        a French or German game with no English disc uses its own), us or eu (that disc's), or undub\r\n"
                 ";        (Japanese, needs the UNDUB disc)\r\n"
                 "voice=%s\r\n"
                 "; movies: original, or subtitled for Japanese character movies with English subtitles (needs the UNDUB disc)\r\n"
                 "movies=%s\r\n"
                 "; volume: the loudness of the whole game, 0 to 100\r\n"
                 "volume=%d\r\n"
                 "; gamefiles: the full path of the folder with your disc images. Leave it empty to use the folder\r\n"
                 ";            \"game files\" beside the program.\r\n"
                 "gamefiles=%s\r\n"
                 "; game: the disc to play, which sets the text language: auto (the first one found), us, eu, jp, fr or de\r\n"
                 "game=%s\r\n",
                 res,
                 set.fps >= FPS_UNLOCKED ? "unlocked" : set.fps == 240 ? "240" : set.fps >= 120 ? "120" : set.fps >= 60 ? "60" : "30", set.vsync,
                 dw2_aa_name(set.aa),
                 set.window == 1 ? "fullscreen" : set.window == 2 ? "borderless" : "window", aspect_name[set.aspect],
                 set.camstick, set.cam_x, set.cam_y,
                 set.voice > 0 && set.voice < host_voice_count ? host_voice[set.voice].key : voice_pref,
                 set.movies ? "subtitled" : "original", set.volume, host_gamefiles_pref, host_game_pref);
    /* input_settings_text appends up to 16 keys and 16 buttons with their help. */
    if (n < 0 || n > (int)sizeof text - 1536)
        return 0;
    n += input_settings_text(text + n, (int)sizeof text - n);
    if (n < 0 || n >= (int)sizeof text || !settings_begin(&out, host_dir))
        return 0;
    return settings_finish(&out, settings_write(&out, text, (DWORD)n));
}

/* The window can be applying a video option while the game thread saves
   a language choice. Only one writer may replace dw2.ini at a time. */
static int settings_save(void)
{
    static SRWLOCK writer = SRWLOCK_INIT;
    int ok;
    AcquireSRWLockExclusive(&writer);
    ok = write_settings();
    ReleaseSRWLockExclusive(&writer);
    return ok;
}

static void setting(const char *key, const char *val)
{
    if (!strcmp(key, "resolution")) {
        set.auto_scale = (val[0] | 32) == 'a';
        if (!set.auto_scale) set.scale = atoi(val) < 1 ? 1 : atoi(val) > 6 ? 6 : atoi(val);
    } else if (!strcmp(key, "fps")) set.fps = (val[0] | 32) == 'u' ? FPS_UNLOCKED : sizeof(void *) == 8 && atoi(val) == 240 ? 240 : atoi(val) >= 120 ? 120 : atoi(val) >= 60 ? 60 :
                                              atoi(val) > 0 ? 30 : 60;
    else if (!strcmp(key, "vsync")) set.vsync = atoi(val) != 0;
    else if (!strcmp(key, "antialiasing")) set.aa = dw2_aa_parse(val);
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
    static const char *keys[12] = { "resolution", "fps", "vsync", "window", "aspect", "camera_stick", "voice",
                                    "movies", "camera_speed_x", "camera_speed_y", "antialiasing", "volume" };
    static const char *envs[12] = { "DW2_RESOLUTION", "DW2_FPS", "DW2_VSYNC", "DW2_WINDOW", "DW2_ASPECT",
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
    for (i = 0; i < 12; i++)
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
        if (set.fps == 240)
            return vk_on && (!set.vsync || display_room() >= 4) ? 240 : 60;
        if (set.fps < FPS_UNLOCKED || !(vk_on)) {
            n = set.fps > 120 ? 60 : set.fps;
            /* With vsync, no more pictures than the display shows, as for unlocked: at 120 on a 60 Hz display
               every second picture waited in the swapchain's queue, the game's thread with it, and a press was
               seen that much later (Daniel's report of 2026-12-06: input delay in the menus). */
            if (set.vsync && vk_on && n > 60 * display_room())
                n = 60 * display_room();
            return n;
        }
        return 60 * (set.vsync ? display_room() : 4);
    }
    return which == DW2_OPT_SCALE ? set.scale : which == DW2_OPT_WIDE ? (vk_on ? vk_pad() : 0) : 0;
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
           which == DW2_OPT_AA_HAVE ? (vk_on ? vk_aa_modes() : 1) :
           which == DW2_OPT_AA ? (vk_on ? vk_aa_mode() : 0) : which == DW2_OPT_RESUME ? host_resume :
           which == DW2_OPT_QUIT ? wnd != 0 : which == DW2_OPT_PROMPTS ? input_prompt_style(-1) :
           which == DW2_OPT_ASPECT ? (vk_on ? set.aspect : 0) : which == DW2_OPT_ASPECT_MAX ? (vk_on ? 3 : 0) :
           which == DW2_OPT_FPS ? set.fps :
           which == DW2_OPT_WINDOW ? set.window : which == DW2_OPT_VSYNC ? set.vsync :
           which == DW2_OPT_SCALE_MAX ? (vk_on ? 6 : 1) : which == DW2_OPT_FPS_MAX ? (vk_on ? FPS_UNLOCKED : 60) :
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
        set.fps = value >= FPS_UNLOCKED && vk_on ? FPS_UNLOCKED : value == 240 && sizeof(void *) == 8 && vk_on ? 240 : value >= 120 && vk_on ? 120 :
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
        set.aa = dw2_aa_mode(value);
        vk_set_aa(set.aa);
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
    case DW2_OPT_PROMPTS:
        input_prompt_style(value < 0 ? 0 : value);
        break;
    case DW2_OPT_VOICE:
        set.voice = value > 0 && value < host_voice_count ? value : host_voice_default;
        snprintf(voice_pref, sizeof voice_pref, "%s", host_voice[set.voice].key);
        break;
    case DW2_OPT_TEXT:
        if (value < 0 || value >= DW2_REGIONS || !(host_text_have >> value & 1))
            return;
        /* Moving through the list is a preview. PcOptionFrame waits for
           the choice to settle before requesting a restart. */
        host_text_choice = value;
        return;
    case DW2_OPT_RESTART:
        if (value && host_text_choice != host_region) {
            /* Keep the current voice language even if the next disc has another default. */
            char old_voice[sizeof voice_pref], old_game[sizeof host_game_pref];
            int saved;
            memcpy(old_voice, voice_pref, sizeof old_voice);
            memcpy(old_game, host_game_pref, sizeof old_game);
            snprintf(host_game_pref, sizeof host_game_pref, "%s", dw2_regions[host_text_choice].key);
            if (set.voice == 0)
                snprintf(voice_pref, sizeof voice_pref, "%s", dw2_regions[host_region].key);
            saved = settings_save();
            if (saved)
                host_restart();     /* Returns only if the selected release could not start. */
            else
                host_log("could not save dw2.ini for the language change");
            host_text_choice = host_region;
            memcpy(host_game_pref, old_game, sizeof old_game);
            memcpy(voice_pref, old_voice, sizeof old_voice);
            if (saved && !settings_save())
                host_log("could not put back dw2.ini after the failed language change");
            if (!GetEnvironmentVariableA("DW2_NOCRASHBOX", 0, 0))
                MessageBoxA(wnd, "Could not change the text language. Check the disc and that dw2.ini is writable.",
                            "Dynasty Warriors 2", MB_ICONWARNING);
        }
        return;
    case DW2_OPT_RESUME:
        if (!value)
            host_resume_done();
        return;
    case DW2_OPT_QUIT:                   /* the title menu's QUIT: as the window's close button (wndproc) */
        if (value && wnd)
            PostMessageA(wnd, WM_CLOSE, 0, 0);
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
    if (w <= 0 || h <= 0 || !vk_on)       /* (the game starts after the renderer: video_init) */
        return;
    vk_present_rgb(rgb, w, h);
}

/* The swapchain owns the window's picture; before the renderer is up the window is black. (The software renderer's
   GDI picture went with native plan step 6.) */
static void paint(HWND hw)
{
    PAINTSTRUCT ps;
    RECT rc;
    HDC dc;
    if (vk_on) {
        ValidateRect(hw, 0);
        return;
    }
    dc = BeginPaint(hw, &ps);
    GetClientRect(hw, &rc);
    FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    EndPaint(hw, &ps);
}

/* ---------------------------------------------------------------- screenshots

   F12 or both stick clicks save the next internal-resolution picture to screenshots\dw2-DATE-TIME.png.
   An x64 worker saves ordinary captures. This window thread writes bursts and 32-bit captures. */
#define WM_DW2_SCREENSHOT (WM_APP + 1)
#define WM_DW2_SHOTFILE (WM_APP + 2)       /* lParam: a Vulkan screenshot's pixels to write (vk.c) */
void vk_shot_write(void *job);
void video_post_shot(void *job) { PostMessageA(wnd, WM_DW2_SHOTFILE, 0, (LPARAM)job); }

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

/* everything in `set` that the window or the swapchain has to take up */
static void apply(HWND hw)
{
    window_mode(hw);
    if (vk_on) {
        vk_set_scale(set.scale);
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

/* The game in front goes before background work. On a PC busy with other programs its threads otherwise wait their
   turn for tens of milliseconds, and the game runs slow and answers late. */
static void focus_set(int front)
{
    video_focused = front;
    SetPriorityClass(GetCurrentProcess(), front ? ABOVE_NORMAL_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS);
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
        focus_set(LOWORD(wp) != WA_INACTIVE);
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
    case WM_DPICHANGED: {
        /* moved to a monitor of another scale: a window takes the size Windows suggests; full screen and
           borderless cover the new monitor exactly */
        const RECT *to = (const RECT *)lp;
        if (shown_mode) {
            MONITORINFO mi = { sizeof mi };
            if (GetMonitorInfoA(MonitorFromRect(to, MONITOR_DEFAULTTONEAREST), &mi)) {
                SetWindowPos(hw, 0, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                             mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                return 0;
            }
        }
        SetWindowPos(hw, 0, to->left, to->top, to->right - to->left, to->bottom - to->top,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_F11) {
            toggle_fullscreen(hw);
            return 0;
        }
        if (lp & (1 << 30))                /* not on key repeat */
            return 0;
        if (wp == VK_F12) {
            if (vk_on) vk_screenshot();
        } else if ((wp == VK_F5 || wp == VK_F6) && vk_on) {
            set.scale += wp == VK_F6 ? 1 : -1;
            set.scale = set.scale < 1 ? 1 : set.scale > 6 ? 6 : set.scale;
            set.auto_scale = 0;
            vk_set_scale(set.scale);
            settings_save();
            title();
        } else if (wp == VK_F7) {
            set.fps = set.fps == 30 ? 60 : !(vk_on) ? 30 : set.fps == 60 ? 120 : set.fps == 120 && sizeof(void *) == 8 ? 240 :
                      set.fps == 120 || set.fps == 240 ? FPS_UNLOCKED : 30;
            settings_save();
            title();
        }
        return 0;
    case WM_DW2_SCREENSHOT:
        if (vk_on) vk_screenshot();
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
    sharp = GetEnvironmentVariableA("DW2_SHARP", 0, 0) != 0;
    /* (the manifest, launcher.manifest, makes the program per-monitor DPI aware: on a monitor whose scale is not the
       main one's, a system-aware window was drawn at the main one's scale and resized by Windows, 7680 x 4320 for a
       4K 150% screen beside a 300% one: four times the pixels, a resampled picture, and a full-screen window Windows
       did not take for one, so the taskbar and the Windows key could not come in front of it. WM_DPICHANGED.) */
    sh = GetSystemMetrics(SM_CYSCREEN);
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = wndproc;
    wc.hInstance = host_module;
    wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    wc.hIcon = LoadIconA(host_module, MAKEINTRESOURCEA(1));   /* the program's icon (build.sh), if it has one */
    if (!wc.hIcon)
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
    /* A scripted replay can use the actual swapchain without opening
       over the desktop. Leave interactive launches and handoffs alone. */
    char display[CCHDEVICENAME];
    int x = CW_USEDEFAULT, y = CW_USEDEFAULT;
    DWORD hidden = !host_resume && GetEnvironmentVariableA("DW2_PAD", 0, 0) ?
                   GetEnvironmentVariableA("DW2_REPLAY_HIDDEN", display, sizeof display) : 0;
    if (hidden) {
        DEVMODEA dm = {0};
        dm.dmSize = sizeof dm;
        /* Select the benchmark display before the swapchain is made. */
        if (hidden < sizeof display && EnumDisplaySettingsA(display, ENUM_CURRENT_SETTINGS, &dm)) {
            x = dm.dmPosition.x;
            y = dm.dmPosition.y;
        }
        host_log("video: hidden scripted replay");
    }
    wnd = CreateWindowExA(0, "dw2port", "Dynasty Warriors 2", WS_OVERLAPPEDWINDOW | (host_resume || hidden ? 0 : WS_VISIBLE),
                          x, y, r.right - r.left, r.bottom - r.top, 0, 0, wc.hInstance, 0);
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
    focus_set(GetForegroundWindow() == wnd);
    settings_load();
    vk_on = vk_init(wnd, set.scale, set.vsync, sharp);
    if (!vk_on) {                           /* (the software renderer and GDI are gone: native plan, step 6) */
        host_log("video: no Vulkan 1.3 renderer; the game needs one");
        MessageBoxA(wnd, "Dynasty Warriors 2 needs a graphics card and driver with Vulkan 1.3.\n\n"
                         "The log (dw2.log) says what was missing.",
                    "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
        ExitProcess(1);
    }
    title();
    vk_set_aa(set.aa);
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
