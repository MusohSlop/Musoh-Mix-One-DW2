/* host_linux.c: the Linux host: the window, the pad, the sound, the settings and the game files for the natively
   linked game (tools/pc_port/pc_link.py's DIR/dw2 with this and port/host_windows/vk.c linked in:
   port/host_linux/build.sh).

   On Linux the game image is an ordinary program, so the host is part of it and no loader: a constructor here runs
   before the game's main, finds the disc, opens the window and the renderer, and hands the game its services
   (dw2_host, port/include/dw2_host.h), as port/host_windows/host_main.c does in each Windows executable. What the
   two hosts share is the renderer (vk.c, through linux_shim.h) and the file dw2.ini, with the same keys.

   The window, the controllers and the sound device are SDL2's (libSDL2-2.0.so.0, loaded when the program starts:
   the 32-bit program loads the 32-bit library, the 64-bit program the 64-bit one). SDL knows an Xbox pad, a
   PlayStation pad and a Steam Deck's own controls as the same "game controller", A at the bottom: A is cross, B
   circle, X square, Y triangle.

   A Steam Deck: its screen is 1280x800, 16:10. With no aspect= in dw2.ini the picture takes the shape of the
   screen it starts on (4:3, 16:10, 16:9 or 21:9, the nearest), and on a screen no taller than 800 lines the game
   starts full screen. The Deck's controls reach it as a game controller through Steam.

   One program for each release: dw2-us, dw2-eu, dw2-fr, dw2-de, dw2-jp. Any of them looks at the discs, and when
   the release to run is another's it becomes that program (exec) before anything else. Another text language
   chosen in the game's option screen is the same step, with the settings and the game in hand carried over in a
   file as on Windows (the window closes and opens again: there is no handing a window on between programs
   here). */
#define _GNU_SOURCE
#include "linux_shim.h"
#include "dw2_regions.h"
#include "pc_aa.h"
#include <stdarg.h>
#include <unistd.h>
#include <dirent.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <strings.h>
#include <execinfo.h>
#include <ucontext.h>
#include <time.h>
#include "dw2_prompts.h"

/* the libraries the program needs are of its own width (the messages a missing one gives) */
#ifdef __x86_64__
#define HOST_WIDTH "64-bit"
#define HOST_SDL_PACKAGES "libsdl2-2.0-0 (Debian, Ubuntu), sdl2 (Arch), SDL2 (Fedora)"
#else
#define HOST_WIDTH "32-bit"
#define HOST_SDL_PACKAGES "libsdl2-2.0-0:i386 (Debian, Ubuntu), lib32-sdl2 (Arch), SDL2.i686 (Fedora)"
#endif

/* ---------------------------------------------------------------- SDL2, by name */

typedef struct { int freq; uint16_t format; uint8_t channels, silence; uint16_t samples, padding; uint32_t size;
                 void (*callback)(void *user, uint8_t *stream, int len); void *user; } sdl_audio_spec;
typedef struct { uint32_t format; int w, h, refresh_rate; void *driverdata; } sdl_display_mode;
typedef union {
    uint32_t type;
    struct { uint32_t type, timestamp, window; uint8_t event, p1, p2, p3; int32_t data1, data2; } window;
    struct { uint32_t type, timestamp, window; uint8_t state, repeat, p2, p3; int32_t scancode, sym; uint16_t mod; } key;
    struct { uint32_t type, timestamp; int32_t which; } cdevice;
    uint8_t room[128];
} sdl_event;
enum { SDL_INIT_AUDIO_ = 0x10, SDL_INIT_VIDEO_ = 0x20, SDL_INIT_GAMECONTROLLER_ = 0x2000, SDL_INIT_EVENTS_ = 0x4000,
       SDL_WINDOW_FULLSCREEN_DESKTOP_ = 0x1001, SDL_WINDOW_RESIZABLE_ = 0x20, SDL_WINDOW_VULKAN_ = 0x10000000,
       SDL_WINDOW_INPUT_FOCUS_ = 0x200,
       SDL_QUIT_ = 0x100, SDL_WINDOWEVENT_ = 0x200, SDL_KEYDOWN_ = 0x300, SDL_CONTROLLERDEVICEADDED_ = 0x653,
       SDL_CONTROLLERDEVICEREMOVED_ = 0x654,
       SDL_WINDOWEVENT_SIZE_CHANGED_ = 6, SDL_WINDOWEVENT_FOCUS_GAINED_ = 12, SDL_WINDOWEVENT_FOCUS_LOST_ = 13,
       SDL_WINDOWEVENT_CLOSE_ = 14 };
/* scancodes (USB usage numbers) and controller buttons and axes, as SDL numbers them */
enum { SC_A = 4, SC_1 = 30, SC_3 = 32, SC_RETURN = 40, SC_BACKSPACE = 42, SC_F11 = 68, SC_F12 = 69, SC_RIGHT = 79, SC_LEFT = 80,
       SC_DOWN = 81, SC_UP = 82, SC_LALT = 226, SC_RALT = 230 };
#define SC(letter) (SC_A + (letter) - 'A')
enum { CB_A, CB_B, CB_X, CB_Y, CB_BACK, CB_GUIDE, CB_START, CB_LSTICK, CB_RSTICK, CB_LSHOULDER, CB_RSHOULDER, CB_UP, CB_DOWN,
       CB_LEFT, CB_RIGHT };
enum { CA_LX, CA_LY, CA_RX, CA_RY, CA_LT, CA_RT };

#define SDL_FUNCS(X) \
    X(int, SDL_Init, (uint32_t)) X(const char *, SDL_GetError, (void)) \
    X(void *, SDL_CreateWindow, (const char *, int, int, int, int, uint32_t)) \
    X(int, SDL_SetWindowFullscreen, (void *, uint32_t)) X(uint32_t, SDL_GetWindowFlags, (void *)) \
    X(void, SDL_Vulkan_GetDrawableSize, (void *, int *, int *)) \
    X(int, SDL_Vulkan_GetInstanceExtensions, (void *, unsigned int *, const char **)) \
    X(int, SDL_Vulkan_CreateSurface, (void *, void *, void *)) \
    X(int, SDL_WaitEventTimeout, (sdl_event *, int)) X(const uint8_t *, SDL_GetKeyboardState, (int *)) \
    X(int, SDL_NumJoysticks, (void)) X(int, SDL_IsGameController, (int)) X(void *, SDL_GameControllerOpen, (int)) \
    X(void, SDL_GameControllerClose, (void *)) X(uint8_t, SDL_GameControllerGetButton, (void *, int)) \
    X(int16_t, SDL_GameControllerGetAxis, (void *, int)) X(int, SDL_GameControllerGetAttached, (void *)) \
    X(const char *, SDL_GameControllerName, (void *)) \
    X(uint32_t, SDL_OpenAudioDevice, (const char *, int, const sdl_audio_spec *, sdl_audio_spec *, int)) \
    X(void, SDL_PauseAudioDevice, (uint32_t, int)) X(int, SDL_GetDesktopDisplayMode, (int, sdl_display_mode *)) \
    X(int, SDL_ShowCursor, (int)) X(int, SDL_SetHint, (const char *, const char *)) \
    X(int, SDL_ShowSimpleMessageBox, (uint32_t, const char *, const char *, void *)) X(void, SDL_Quit, (void))
#define X(ret, name, args) static ret (*name) args;
SDL_FUNCS(X)
#undef X

/* ---------------------------------------------------------------- the renderer (vk.c) */

int vk_init(HWND wnd, int scale, int vsync, int sharp);
void vk_present_rgb(const unsigned char *rgb, int w, int h);
void vk_resized(void);
void vk_screenshot(void);
void vk_set_scale(int s);
int vk_aa_modes(void);
int vk_aa_mode(void);
void vk_set_aa(int mode);
void vk_set_vsync(int on);
void vk_set_pad(int p);
int vk_pad(void);
const dw2_gpu_api *vk_gpu_api(void);
void vk_shot_write(void *job);
volatile LONG video_frames;
void video_gpu_shown(void) { }
void video_post_shot(void *job) { vk_shot_write(job); }

/* ---------------------------------------------------------------- log, clock, folder */

char host_dir[MAX_PATH];
static FILE *log_file;
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;
static void *window;
static volatile int win_w = 640, win_h = 480, focused = 1;

void host_log(const char *fmt, ...)
{
    va_list ap;
    pthread_mutex_lock(&log_lock);
    fputs("[host] ", log_file ? log_file : stderr);
    va_start(ap, fmt);
    vfprintf(log_file ? log_file : stderr, fmt, ap);
    va_end(ap);
    fputc('\n', log_file ? log_file : stderr);
    fflush(log_file ? log_file : stderr);
    pthread_mutex_unlock(&log_lock);
}

/* The crash log: when the game stops because of an error, a file "crash log <date> <time>.txt" beside the program
   with what happened, the settings and this run's dw2.log (which holds the details by then). Written once; plain
   system calls, because it is also called from the fault handler. */
static volatile int host_started;        /* the game runs: an error from here on is a crash, not a start-up problem */
static void crash_copy(int out, const char *name, long most)
{
    char path[MAX_PATH + 32];
    static char buf[65536];
    int in;
    long size, n;
    snprintf(path, sizeof path, "%s%s", host_dir, name);
    in = open(path, O_RDONLY);
    if (in < 0) {
        dprintf(out, "(no such file)\n");
        return;
    }
    size = lseek(in, 0, SEEK_END);
    if (size > most) {
        dprintf(out, "(the first %ld bytes are left out)\n", size - most);
        lseek(in, size - most, SEEK_SET);
    } else
        lseek(in, 0, SEEK_SET);
    while ((n = read(in, buf, sizeof buf)) > 0)
        if (write(out, buf, (size_t)n) < 0)
            break;
    close(in);
}

void dw2_crash_file(const char *what)
{
    static volatile int once;
    char path[MAX_PATH + 96];
    time_t now = time(0);
    struct tm t;
    int out;
    if (__sync_lock_test_and_set(&once, 1) || !host_dir[0])
        return;
    localtime_r(&now, &t);
    snprintf(path, sizeof path, "%scrash log %04d-%02d-%02d %02d.%02d.%02d.txt", host_dir, t.tm_year + 1900, t.tm_mon + 1,
             t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
    out = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0)
        return;
    dprintf(2, "[host] crash log: %s\n", path);
    if (log_file)
        fflush(log_file);
    dprintf(out, "Dynasty Warriors 2 (PC, Linux): crash log\n\nWhen:     %04d-%02d-%02d %02d:%02d:%02d\nWhat:     %s\n"
                 "Program:  built %s %s\n", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec,
            what && what[0] ? what : "the game stopped itself after an error", __DATE__, __TIME__);
    dprintf(out, "\nThe log below says where it happened. Nothing in this file is sent anywhere; it holds no\n"
                 "game data, only settings, folder names and what the program reported.\n");
    dprintf(out, "\n---- settings (dw2.ini)\n");
    crash_copy(out, "dw2.ini", 64 << 10);
    dprintf(out, "\n---- this run's log (dw2.log)\n");
    crash_copy(out, "dw2.log", 512 << 10);
    close(out);
}

void host_fatal(const char *fmt, ...)
{
    char buf[1500];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    host_log("fatal: %s", buf);
    if (host_started)
        dw2_crash_file(buf);
    fprintf(stderr, "Dynasty Warriors 2: %s\n", buf);
    if (SDL_ShowSimpleMessageBox)
        SDL_ShowSimpleMessageBox(0x10, "Dynasty Warriors 2", buf, window);
    _exit(1);
}

long long host_now_us(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

void linux_drawable_size(int *w, int *h) { *w = win_w; *h = win_h; }
int linux_window_is_front(void) { return focused; }

int linux_vk_extensions(const char **names, int max)
{
    unsigned int n = (unsigned int)max;
    if (!window || !SDL_Vulkan_GetInstanceExtensions(window, &n, names))
        return 0;
    return (int)n;
}

int linux_vk_surface(void *instance, void *surface)
{
    return window && SDL_Vulkan_CreateSurface(window, instance, surface);
}

/* ---------------------------------------------------------------- dw2.ini: the same file and keys as on Windows */

#define MAX_LINES 200
static char *line[MAX_LINES];
static int nline;

static void ini_load(void)
{
    char path[MAX_PATH + 16], buf[1200];
    FILE *f;
    snprintf(path, sizeof path, "%sdw2.ini", host_dir);
    f = fopen(path, "r");
    if (!f)
        return;
    while (nline < MAX_LINES && fgets(buf, sizeof buf, f)) {
        size_t n = strlen(buf);
        while (n && (buf[n - 1] == '\n' || buf[n - 1] == '\r'))
            buf[--n] = 0;
        line[nline++] = strdup(buf);
    }
    fclose(f);
}

static const char *ini_get(const char *key, const char *otherwise)
{
    size_t k = strlen(key);
    const char *env = 0;
    char name[64];
    int i;
    /* DW2_<KEY> overrides the file, as on Windows (the keys whose variable is named otherwise are few) */
    snprintf(name, sizeof name, "DW2_%s", !strcmp(key, "antialiasing") ? "AA" : key);
    for (i = 4; name[i]; i++)
        name[i] = (char)(name[i] >= 'a' && name[i] <= 'z' ? name[i] - 32 : name[i]);
    if (strcmp(key, "gamefiles") && (env = getenv(name)) != 0)
        return env;
    for (i = 0; i < nline; i++)
        if (!strncmp(line[i], key, k) && line[i][k] == '=')
            return line[i] + k + 1;
    return otherwise;
}

static void ini_set(const char *key, const char *value)
{
    size_t k = strlen(key);
    char *s = malloc(k + strlen(value) + 2);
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

/* written beside the file and put in its place (rename), as the Windows host does: written in place, a full disk or
   a quit in the middle left dw2.ini cut short (gamefiles= and the rest lost) */
static void ini_save(void)
{
    char path[MAX_PATH + 16], tmp[MAX_PATH + 24];
    FILE *f;
    int i, bad = 0;
    snprintf(path, sizeof path, "%sdw2.ini", host_dir);
    snprintf(tmp, sizeof tmp, "%sdw2.ini.tmp", host_dir);
    f = fopen(tmp, "w");
    if (!f)
        return;
    for (i = 0; i < nline; i++)
        if (fprintf(f, "%s\n", line[i]) < 0) bad = 1;
    if (fflush(f) != 0) bad = 1;
    if (fclose(f) != 0) bad = 1;
    if (bad || rename(tmp, path) != 0)
        unlink(tmp);
}

/* ---------------------------------------------------------------- the settings */

/* aspect: 0 4:3, 1 16:9, 2 21:9, 3 16:10 (as the Windows host numbers them); -1: the shape of the screen */
static struct { int scale, auto_scale, fps, vsync, window, aspect, camstick, cam_x, cam_y, aa, volume, voice, movies, prompts; } set =
    { 1, 1, 60, 0, 0, -1, 1, 7, 7, 0, 100, 0, 0, 0 };
static const int wide_pad[4] = { 0, 107, 240, 64 };
static const char *const aspect_name[4] = { "4:3", "16:9", "21:9", "16:10" };
#define FPS_UNLOCKED 1000
static int screen_w = 1920, screen_h = 1080, screen_hz = 60;
static int host_region = -1, host_pal;
static volatile int apply_window;        /* the window thread is to take up set.window */
static char voice_pref[8] = "disc", game_pref[8] = "auto";
static int mod_present;

static int auto_scale(void)
{
    int s, lines = host_region >= 2 ? 512 : 448;
    for (s = 1; s < 6 && lines * s < screen_h; s++)
        ;
    return s;
}


/* the picture's shape: the setting, or the nearest of the four to the screen's */
static int aspect_now(void)
{
    static const int w[4] = { 640, 854, 1120, 768 };
    int best = 0, k;
    long err = 1L << 30;
    if (set.aspect >= 0)
        return set.aspect;
    for (k = 0; k < 4; k++) {
        long e = labs((long)screen_w * 480 - (long)screen_h * w[k]);
        if (e < err) { err = e; best = k; }
    }
    return best;
}

static void settings_read(void)
{
    const char *v;
    v = ini_get("resolution", "auto");
    set.auto_scale = (v[0] | 32) == 'a';
    if (!set.auto_scale) set.scale = atoi(v) < 1 ? 1 : atoi(v) > 6 ? 6 : atoi(v);
    v = ini_get("fps", "60");
    set.fps = (v[0] | 32) == 'u' ? FPS_UNLOCKED : sizeof(void *) == 8 && atoi(v) == 240 ? 240 : atoi(v) >= 120 ? 120 : atoi(v) >= 60 ? 60 : atoi(v) > 0 ? 30 : 60;
    set.vsync = atoi(ini_get("vsync", "0")) != 0;
    v = ini_get("antialiasing", "off");
    set.aa = dw2_aa_parse(v);
    v = ini_get("window", screen_h <= 800 ? "fullscreen" : "window");
    set.window = (v[0] | 32) == 'f' ? 1 : (v[0] | 32) == 'b' ? 2 : 0;
    v = ini_get("aspect", "auto");
    set.aspect = !strncmp(v, "16:10", 5) ? 3 : !strncmp(v, "16", 2) ? 1 : !strncmp(v, "21", 2) ? 2 : !strncmp(v, "4", 1) ? 0 : -1;
    set.camstick = atoi(ini_get("camera_stick", "1")) != 0;
    set.cam_x = atoi(ini_get("camera_speed_x", "7"));
    set.cam_y = atoi(ini_get("camera_speed_y", "7"));
    set.cam_x = set.cam_x < 0 ? 0 : set.cam_x > 15 ? 15 : set.cam_x;
    set.cam_y = set.cam_y < 0 ? 0 : set.cam_y > 15 ? 15 : set.cam_y;
    set.volume = atoi(ini_get("volume", "100"));
    set.volume = set.volume < 0 ? 0 : set.volume > 100 ? 100 : set.volume;
    v = ini_get("movies", "original");
    set.movies = (v[0] | 32) == 's';
    snprintf(voice_pref, sizeof voice_pref, "%.7s", ini_get("voice", "disc"));
    set.prompts = dw2_prompts_parse(ini_get("prompts", "auto"));
    if (set.prompts < 0) set.prompts = 0;
    if (set.auto_scale)
        set.scale = auto_scale();
}

/* (the game thread (option screen) and the window thread (F11, Alt+Enter, quitting) both save: one at a time) */
static pthread_mutex_t settings_lock = PTHREAD_MUTEX_INITIALIZER;
static void settings_save(void)
{
    char t[16];
    pthread_mutex_lock(&settings_lock);
    if (!nline)
        line[nline++] = strdup("; Dynasty Warriors 2: settings (the game's option screen changes them: Options > GRAPHICS, SOUND, CONTROLLER)");
    snprintf(t, sizeof t, "%d", set.scale);
    ini_set("resolution", set.auto_scale ? "auto" : t);
    ini_set("fps", set.fps >= FPS_UNLOCKED ? "unlocked" : set.fps == 240 ? "240" : set.fps >= 120 ? "120" : set.fps >= 60 ? "60" : "30");
    ini_set("vsync", set.vsync ? "1" : "0");
    ini_set("antialiasing", dw2_aa_name(set.aa));
    ini_set("window", set.window == 1 ? "fullscreen" : set.window == 2 ? "borderless" : "window");
    ini_set("aspect", set.aspect < 0 ? "auto" : aspect_name[set.aspect]);
    ini_set("camera_stick", set.camstick ? "1" : "0");
    snprintf(t, sizeof t, "%d", set.cam_x); ini_set("camera_speed_x", t);
    snprintf(t, sizeof t, "%d", set.cam_y); ini_set("camera_speed_y", t);
    ini_set("prompts", dw2_prompts_name(set.prompts));
    ini_set("voice", voice_pref);
    ini_set("movies", set.movies ? "subtitled" : "original");
    snprintf(t, sizeof t, "%d", set.volume); ini_set("volume", t);
    ini_set("game", game_pref);
    ini_save();
    pthread_mutex_unlock(&settings_lock);
}

/* ---------------------------------------------------------------- the game files */

static char files_dir[MAX_PATH + 8];
static int files_fixed;                  /* DW2_GAMEFILES named the one disc: no other release to go on as */
static char region_disc[DW2_REGIONS][MAX_PATH + 64], mod_disc[MAX_PATH + 64];

static int is_dir(const char *p)
{
    struct stat st;
    return !stat(p, &st) && S_ISDIR(st.st_mode);
}

/* which release a disc image is (index into dw2_regions), -1: not a disc of the game: as disc_id.h on Windows */
static int image_region(const char *path)
{
    unsigned char sec[2048];
    struct stat st;
    int fd = open(path, O_RDONLY), raw, found = -1, r;
    unsigned int lsn, len, s;
    if (fd < 0)
        return -1;
#define SECTOR(n) (pread(fd, sec, 2048, raw ? (off_t)(n) * 2352 + 24 : (off_t)(n) * 2048) == 2048)
    if (!fstat(fd, &st) && st.st_size >= 20 * 2352) {
        raw = st.st_size % 2352 == 0;
        if (SECTOR(16) && !memcmp(sec + 1, "CD001", 5)) {
            lsn = sec[158] | sec[159] << 8 | sec[160] << 16 | (unsigned int)sec[161] << 24;
            len = sec[166] | sec[167] << 8 | sec[168] << 16 | (unsigned int)sec[169] << 24;
            for (s = 0; s < (len + 2047) / 2048 && s < 16 && found < 0; s++) {
                unsigned int p = 0;
                if (!SECTOR(lsn + s))
                    break;
                while (p < 2048 && sec[p] && p + sec[p] <= 2048) {
                    for (r = 0; r < DW2_REGIONS; r++)
                        if (sec[p + 32] >= 11 && !strncasecmp((const char *)sec + p + 33, dw2_regions[r].exe, 11))
                            found = r;
                    p += sec[p];
                }
            }
        }
    }
#undef SECTOR
    close(fd);
    return found;
}

static void scan_folder(const char *dir)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    char path[MAX_PATH + 64];
    if (!d)
        return;
    while ((e = readdir(d)) != 0) {
        const char *dot = strrchr(e->d_name, '.');
        int r;
        if (!dot || (strcasecmp(dot, ".bin") && strcasecmp(dot, ".iso")))
            continue;
        snprintf(path, sizeof path, "%s%s", dir, e->d_name);
        if (is_dir(path))
            continue;
        if (!strncasecmp(e->d_name, "undub", 5)) {
            if (!mod_disc[0])
                snprintf(mod_disc, sizeof mod_disc, "%s", path);
            continue;
        }
        r = image_region(path);
        if (r >= 0 && !region_disc[r][0]) {
            snprintf(region_disc[r], sizeof region_disc[r], "%s", path);
            host_log("found %s: %s", dw2_regions[r].title, path);
        }
    }
    closedir(d);
}

static void find_game_files(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 0, 3, 4 };
    const char *pref = ini_get("gamefiles", "");
    char path[MAX_PATH + 300];
    struct dirent *e;
    DIR *d;
    int k, n;
    snprintf(game_pref, sizeof game_pref, "%.7s", ini_get("game", "auto"));
    if (*pref)
        snprintf(files_dir, sizeof files_dir - 2, pref[0] == '/' ? "%s" : "%s%s", pref[0] == '/' ? pref : host_dir, pref);
    else {
        snprintf(files_dir, sizeof files_dir - 2, "%sgame files", host_dir);
        snprintf(path, sizeof path, "%sgamefiles", host_dir);
        if (!is_dir(files_dir) && is_dir(path))
            snprintf(files_dir, sizeof files_dir - 2, "%s", path);
    }
    n = (int)strlen(files_dir);
    while (n > 1 && files_dir[n - 1] == '/')
        n--;
    files_dir[n] = '/';
    files_dir[n + 1] = 0;
    if (getenv("DW2_GAMEFILES")) {
        files_fixed = 1;
        host_region = image_region(getenv("DW2_GAMEFILES"));
        if (host_region < 0)
            host_fatal("%s\nis not a disc image of Dynasty Warriors 2 (the data track as a .bin, or an .iso).", getenv("DW2_GAMEFILES"));
        snprintf(region_disc[host_region], sizeof region_disc[0], "%s", getenv("DW2_GAMEFILES"));
        return;
    }
    host_log("game files folder: %s", files_dir);
    scan_folder(files_dir);
    d = opendir(files_dir);
    while (d && (e = readdir(d)) != 0) {
        if (e->d_name[0] == '.')
            continue;
        snprintf(path, sizeof path, "%s%s/", files_dir, e->d_name);
        if (is_dir(path))
            scan_folder(path);
    }
    if (d)
        closedir(d);
    for (k = 0; k < DW2_REGIONS; k++) {
        int r = order[k];
        if (region_disc[r][0] && (host_region < 0 || !strcasecmp(game_pref, dw2_regions[r].key)))
            host_region = r;
    }
    if (host_region < 0)
        host_fatal("No game files found.\n\nPut your own copy of the game in\n%s\n(or in a folder inside it) as a disc image: "
                   "the data track .bin (2352-byte sectors) or an .iso. Any one release is enough.\n\n"
                   "Another folder can be named in dw2.ini: gamefiles=/path/to/folder", files_dir);
    setenv("DW2_GAMEFILES", region_disc[host_region], 1);
    if (mod_disc[0] && !getenv("DW2_MODFILES"))
        setenv("DW2_MODFILES", mod_disc, 1);
}

/* the voices (as host_main.c find_languages): the game's own disc; an English disc for a French or German game;
   the UNDUB's Japanese. English or Japanese is the choice. */
typedef struct { char key[8]; int lang; char path[MAX_PATH + 64]; } voice_disc;
static voice_disc voice[6];
static int voice_count, voice_default;
static unsigned int text_have;
static int text_choice;

static int lang_of(int region) { return region == 2 ? 1 : region; }

static void find_languages(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 3, 4, 0 };
    char name[32], val[MAX_PATH + 80];
    int k, r, i, family = host_region != 0;
    text_choice = host_region;
    text_have = 1u << host_region;
    snprintf(voice[0].key, sizeof voice[0].key, "disc");
    voice[0].lang = lang_of(host_region);
    voice_count = 1;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (r == host_region || !region_disc[r][0])
            continue;
        snprintf(val, sizeof val, "%sdw2-%s", host_dir, dw2_regions[r].key);
        if (!access(val, X_OK))
            text_have |= 1u << r;
        if ((r != 0) != family || lang_of(r) >= 3)
            continue;
        for (i = 0; i < voice_count && voice[i].lang != lang_of(r); i++)
            ;
        if (i < voice_count)
            continue;
        snprintf(voice[voice_count].key, sizeof voice[0].key, "%s", dw2_regions[r].key);
        voice[voice_count].lang = lang_of(r);
        snprintf(voice[voice_count].path, sizeof voice[0].path, "%s", region_disc[r]);
        voice_count++;
    }
    if (family && getenv("DW2_MODFILES")) {
        snprintf(voice[voice_count].key, sizeof voice[0].key, "undub");
        voice[voice_count].lang = 0;
        snprintf(voice[voice_count].path, sizeof voice[0].path, "%s", getenv("DW2_MODFILES"));
        voice_count++;
        mod_present = 1;
    }
    voice_default = 0;
    if (voice[0].lang >= 3)
        for (i = voice_count - 1; i >= 1; i--)
            if (voice[i].lang == 1)
                voice_default = i;
    snprintf(val, sizeof val, "%d", voice_count);
    setenv("DW2_VOICE_COUNT", val, 1);
    for (i = 1; i < voice_count; i++) {
        snprintf(name, sizeof name, "DW2_VOICE_%d", i);
        snprintf(val, sizeof val, "%d|%s", voice[i].lang, voice[i].path);
        setenv(name, val, 1);
        host_log("voices: %s from %s", voice[i].lang == 0 ? "Japanese" : "English", voice[i].path);
    }
}

static int voice_index(const char *key)
{
    int i, k;
    if (!strcasecmp(key, "japanese")) key = "undub";
    for (i = 1; i < voice_count; i++)
        if (!strcasecmp(key, voice[i].key))
            return i;
    for (i = 0; i < DW2_REGIONS; i++)
        if (!strcasecmp(key, dw2_regions[i].key))
            for (k = voice_default ? 1 : 0; k < voice_count; k++)
                if (voice[k].lang == lang_of(i))
                    return k;
    return voice_default;
}

/* ---------------------------------------------------------------- another release in this one's place */

#define CARRY_SLOTS 4
static struct { int size; unsigned char *data; } carry[CARRY_SLOTS];
static unsigned char carry_mem[200000];
static int carry_used, host_resume;

static int host_carry(int op, int slot, void *data, int size)
{
    if (slot < 0 || slot >= CARRY_SLOTS || size <= 0)
        return 0;
    if (op == 0) {
        if (slot == 0) { carry_used = 0; memset(carry, 0, sizeof carry); }
        if (carry_used + size > (int)sizeof carry_mem)
            return 0;
        carry[slot].data = carry_mem + carry_used;
        carry[slot].size = size;
        memcpy(carry[slot].data, data, (size_t)size);
        carry_used += size;
        return size;
    }
    if (!carry[slot].data || carry[slot].size != size)
        return 0;
    memcpy(data, carry[slot].data, (size_t)size);
    return size;
}

static void resume_begin(void)
{
    char path[MAX_PATH + 32];
    int head[2 + CARRY_SLOTS], i, at = 0;
    FILE *f;
    size_t n;
    if (!getenv("DW2_RESUME"))
        return;
    unsetenv("DW2_RESUME");
    host_resume = 1;
    snprintf(path, sizeof path, "%sdw2-resume.tmp", host_dir);
    f = fopen(path, "rb");
    if (!f)
        return;
    if (fread(head, 1, sizeof head, f) == sizeof head && head[0] == 0x52325744 && head[1] == (host_region != 0)) {
        n = fread(carry_mem, 1, sizeof carry_mem, f);
        for (i = 0; i < CARRY_SLOTS; i++) {
            if (head[2 + i] <= 0 || at + head[2 + i] > (int)n)
                break;
            carry[i].data = carry_mem + at;
            carry[i].size = head[2 + i];
            at += head[2 + i];
        }
    }
    fclose(f);
    unlink(path);
}

/* become the program of release r (its text language): the same folder, the same settings */
static void become(int r, int resume)
{
    char exe[MAX_PATH + 32], name[32];
    char *argv[2];
    int i;
    snprintf(exe, sizeof exe, "%sdw2-%s", host_dir, dw2_regions[r].key);
    if (access(exe, X_OK))
        host_fatal("%s is not here: the program of %s.", exe, dw2_regions[r].title);
    host_log("going on as %s", dw2_regions[r].title);
    if (resume) {
        char path[MAX_PATH + 32];
        int head[2 + CARRY_SLOTS];
        FILE *f;
        snprintf(path, sizeof path, "%sdw2-resume.tmp", host_dir);
        f = fopen(path, "wb");
        if (f) {
            head[0] = 0x52325744;
            head[1] = host_region != 0;
            for (i = 0; i < CARRY_SLOTS; i++)
                head[2 + i] = carry[i].size;
            fwrite(head, 1, sizeof head, f);
            fwrite(carry_mem, 1, (size_t)carry_used, f);
            fclose(f);
        }
        setenv("DW2_RESUME", "1", 1);
        unsetenv("DW2_PAD");
        unsetenv("DW2_STICKS");
    }
    if (!files_fixed)
        unsetenv("DW2_GAMEFILES");      /* (a disc the player named stays the one the next program runs) */
    unsetenv("DW2_VOICE_COUNT");
    for (i = 1; i < 6; i++) {
        snprintf(name, sizeof name, "DW2_VOICE_%d", i);
        unsetenv(name);
    }
    if (SDL_Quit && window)
        SDL_Quit();
    if (log_file)
        fflush(log_file);
    argv[0] = exe;
    argv[1] = 0;
    execv(exe, argv);
    host_fatal("%s could not be started (%s).", exe, strerror(errno));
}

/* ---------------------------------------------------------------- the host's services */

static int fps_now(void)
{
    /* with vsync, no more of the game's pictures a tick than the display shows (a 119 Hz display counts as 120):
       a picture more waits in the swapchain's queue, and the game's thread and the presses with it */
    int room = (screen_hz + 2) / 60;
    room = room < 1 ? 1 : room > 4 ? 4 : room;
    if (set.fps == 240)
        return !set.vsync || room >= 4 ? 240 : 60;
    if (set.fps < FPS_UNLOCKED)
        return set.vsync && set.fps > 60 * room ? 60 * room : set.fps;
    return 60 * (set.vsync ? room : 4);
}

int video_option(int which)
{
    return which == DW2_OPT_FPS ? fps_now() : which == DW2_OPT_SCALE ? set.scale :
           which == DW2_OPT_WIDE ? vk_pad() : 0;
}

static int host_setting(int which)
{
    switch (which) {
    case DW2_OPT_MOD: return mod_present;
    case DW2_OPT_VOICE: return set.voice;
    case DW2_OPT_VOICE_HAVE: return voice_count;
    case DW2_OPT_TEXT: return text_choice;
    case DW2_OPT_TEXT_HAVE: return (int)text_have;
    case DW2_OPT_MOVIES: return mod_present && set.movies;
    case DW2_OPT_CAMSTICK: return set.camstick;
    case DW2_OPT_CAMSPEED_X: return set.cam_x;
    case DW2_OPT_CAMSPEED_Y: return set.cam_y;
    case DW2_OPT_PROMPTS: return set.prompts;
    case DW2_OPT_AA: return vk_aa_mode();
    case DW2_OPT_AA_HAVE: return vk_aa_modes();
    case DW2_OPT_RESUME: return host_resume;
    case DW2_OPT_QUIT: return 1;
    case DW2_OPT_ASPECT: return aspect_now();
    case DW2_OPT_ASPECT_MAX: return 3;
    case DW2_OPT_FPS: return set.fps;
    case DW2_OPT_WINDOW: return set.window;
    case DW2_OPT_VSYNC: return set.vsync;
    case DW2_OPT_SCALE_MAX: return 6;
    case DW2_OPT_FPS_MAX: return FPS_UNLOCKED;
    }
    return video_option(which);
}

static void host_set_setting(int which, int value)
{
    switch (which) {
    case DW2_OPT_SCALE:
        set.auto_scale = value <= 0;
        set.scale = value <= 0 ? auto_scale() : value > 6 ? 6 : value;
        break;
    case DW2_OPT_FPS: set.fps = value >= FPS_UNLOCKED ? FPS_UNLOCKED : value == 240 && sizeof(void *) == 8 ? 240 : value >= 120 ? 120 : value >= 60 ? 60 : 30; break;
    case DW2_OPT_WINDOW: set.window = value == 1 ? 1 : value == 2 ? 2 : 0; apply_window = 1; break;
    case DW2_OPT_VSYNC: set.vsync = value != 0; break;
    case DW2_OPT_AA: set.aa = dw2_aa_mode(value); vk_set_aa(set.aa); break;
    case DW2_OPT_ASPECT: set.aspect = value >= 1 && value <= 3 ? value : 0; break;
    case DW2_OPT_CAMSPEED_X: set.cam_x = value < 0 ? 0 : value > 15 ? 15 : value; break;
    case DW2_OPT_CAMSPEED_Y: set.cam_y = value < 0 ? 0 : value > 15 ? 15 : value; break;
    case DW2_OPT_CAMSTICK: set.camstick = value != 0; break;
    case DW2_OPT_MOVIES: set.movies = value != 0; break;
    case DW2_OPT_PROMPTS: set.prompts = value > 0 && value <= DW2_PROMPTS_MAX ? value : 0; break;
    case DW2_OPT_VOICE:
        set.voice = value > 0 && value < voice_count ? value : voice_default;
        snprintf(voice_pref, sizeof voice_pref, "%s", voice[set.voice].key);
        break;
    case DW2_OPT_TEXT:
        if (value < 0 || value > 4 || !(text_have >> value & 1))
            return;
        text_choice = value;
        snprintf(game_pref, sizeof game_pref, "%s", dw2_regions[value].key);
        break;
    case DW2_OPT_RESTART:
        if (value && text_choice != host_region && !files_fixed) {
            if (set.voice == 0)                 /* the voices stay in the language they are in */
                snprintf(voice_pref, sizeof voice_pref, "%s", dw2_regions[host_region].key);
            settings_save();
            become(text_choice, 1);
        }
        return;
    case DW2_OPT_RESUME:
        if (!value)
            host_resume = 0;
        return;
    case DW2_OPT_QUIT:                  /* the title menu's QUIT: as closing the window (SDL_QUIT, below) */
        if (value) {
            settings_save();
            host_log("closed");
            _exit(0);
        }
        return;
    default:
        return;
    }
    vk_set_scale(set.scale);
    vk_set_vsync(set.vsync);
    vk_set_pad(wide_pad[aspect_now()]);
    settings_save();
}

static void host_present(const unsigned char *rgb, int w, int h) { vk_present_rgb(rgb, w, h); }

/* ---- the pad: the first two game controllers, and the keyboard with the first. The controller that is being used
   comes first (pads_choose), so one that lies idle, or a Steam Deck's own controls, does not keep player one. */
static void *pads[4];
/* pads_scan runs on the window thread and closes controllers there; host_pad and rumble_send use them on the game
   thread: both hold this lock */
static pthread_mutex_t pads_lock = PTHREAD_MUTEX_INITIALIZER;

static void pads_scan(void)
{
    int i, k, j, n;
    pthread_mutex_lock(&pads_lock);
    n = SDL_NumJoysticks();
    for (k = 0, j = 0; k < 4; k++) {            /* the ones that stay keep their order, from port 1 up */
        if (pads[k] && !SDL_GameControllerGetAttached(pads[k])) {
            SDL_GameControllerClose(pads[k]);
            pads[k] = 0;
            host_log("controllers: one is gone");
        }
        if (pads[k]) {
            void *p = pads[k];
            pads[k] = 0;
            pads[j++] = p;
        }
    }
    /* then any not open yet (SDL gives a controller that is already open the same handle, counted once more):
       before 2026-12-20 nothing new was opened while one stayed, so a pad that was unplugged and plugged in again
       beside a Steam Deck's own controls was never seen, and the one left could sit on the second port */
    for (i = 0; i < n && j < 4; i++) {
        void *p;
        if (!SDL_IsGameController(i) || (p = SDL_GameControllerOpen(i)) == 0)
            continue;
        for (k = 0; k < j && pads[k] != p; k++)
            ;
        if (k < j) {
            SDL_GameControllerClose(p);         /* (already in its place) */
            continue;
        }
        pads[j++] = p;
        host_log("controllers: %s", SDL_GameControllerName(p) ? SDL_GameControllerName(p) : "a game controller");
    }
    pthread_mutex_unlock(&pads_lock);
}

static unsigned char stick(int v) { v = (v + 32768) >> 8; return (unsigned char)(v < 0 ? 0 : v > 255 ? 255 : v); }

/* vibration (dw2_host_api.rumble): SDL's two motors, set for a while and renewed while the game keeps them on
   (SDL stops a rumble when its time is up; host_pad renews it) */
static int (*sdl_rumble)(void *, uint16_t, uint16_t, uint32_t);
static int rumble_set[2][2];
static uint32_t rumble_at[2];
static uint32_t (*sdl_ticks)(void);
static void rumble_send(int port)      /* (pads_lock held) */
{
    void *p = port >= 0 && port < 2 ? pads[port] : 0;
    if (p && sdl_rumble)
        sdl_rumble(p, (uint16_t)(rumble_set[port][1] * 257), (uint16_t)(rumble_set[port][0] ? 0xb000 : 0),
                   rumble_set[port][0] || rumble_set[port][1] ? 1000 : 0);
    if (sdl_ticks)
        rumble_at[port] = sdl_ticks();
}
static void host_rumble(int port, int small, int large)
{
    if (port < 0 || port > 1)
        return;
    small = small != 0;
    large = large < 0 ? 0 : large > 255 ? 255 : large;
    if (rumble_set[port][0] == small && rumble_set[port][1] == large)
        return;
    rumble_set[port][0] = small; rumble_set[port][1] = large;
    pthread_mutex_lock(&pads_lock);
    rumble_send(port);
    pthread_mutex_unlock(&pads_lock);
}

/* What kind of controller it is, for the prompts: SDL's type (which sees through Steam's virtual controllers where it
   can), then the maker's number. The calls are of SDL 2.0.12 and later and may be missing. */
static int (*sdl_type)(void *);
static uint16_t (*sdl_vendor)(void *), (*sdl_product)(void *);
static int steam_deck(void)
{
    const char *deck = getenv("SteamDeck");
    return deck && *deck == '1';
}

static int pad_kind(void *p, int *form)
{
    int t = sdl_type ? sdl_type(p) : 0;
    unsigned int v = sdl_vendor ? sdl_vendor(p) : 0;
    *form = t == 7 || t == 11 ? 1 : t == 12 ? 2 : 0;        /* DualSense, left or right Joy-Con */
    if (t == 3 || t == 4 || t == 7) return DW2_PROMPT_PS;
    if (t == 5 || t == 11 || t == 12 || t == 13) return DW2_PROMPT_SWITCH;
    unsigned int product = sdl_product && (v == 0x054c || v == 0x057e || v == 0x28de) ? sdl_product(p) : 0;
    *form = dw2_vendor_form(v, product);
    if (v == 0x28de && product == 0x11ff) {   /* Steam's virtual pad, and SDL cannot say of what */
        return steam_deck() ? DW2_PROMPT_STEAM : DW2_PROMPT_XBOX;
    }
    return dw2_vendor_kind(v);
}

/* the buttons as the prompts' codes (dw2_prompts.h), and the sticks */
static unsigned int pad_read(void *p, int axis[4])
{
    static const struct { signed char button; unsigned char code; } map[] = {
        { CB_UP, 0 }, { CB_DOWN, 1 }, { CB_LEFT, 2 }, { CB_RIGHT, 3 }, { CB_START, 4 }, { CB_BACK, 5 }, { CB_LSTICK, 6 },
        { CB_RSTICK, 7 }, { CB_LSHOULDER, 8 }, { CB_RSHOULDER, 9 }, { CB_A, 12 }, { CB_B, 13 }, { CB_X, 14 }, { CB_Y, 15 } };
    unsigned int w = 0, i;
    for (i = 0; i < sizeof map / sizeof map[0]; i++)
        if (SDL_GameControllerGetButton(p, map[i].button)) w |= 1u << map[i].code;
    if (SDL_GameControllerGetAxis(p, CA_LT) > 4000) w |= 1u << 16;
    if (SDL_GameControllerGetAxis(p, CA_RT) > 4000) w |= 1u << 17;
    axis[0] = SDL_GameControllerGetAxis(p, CA_LX); axis[1] = SDL_GameControllerGetAxis(p, CA_LY);
    axis[2] = SDL_GameControllerGetAxis(p, CA_RX); axis[3] = SDL_GameControllerGetAxis(p, CA_RY);
    return w;
}

/* Read each controller once. Use the selected sample for both the game
   and the prompts, even if SDL receives another event before the next poll.
   The caller holds pads_lock. */
static unsigned int pads_choose(int axis[4])
{
    static struct { void *p; int on; } was[4];
    unsigned int word[4] = {0};
    int axes[4][4] = {{0}};
    int i, k, on[4], take = 0;
    for (i = 0; i < 4; i++) {
        int a = 0, before = 1;
        if (pads[i]) {
            word[i] = pad_read(pads[i], axes[i]);
            a = word[i] != 0;
            /* Count a button in the first report. A stick resting off
               centre must return to neutral before it can take over. */
            before = !a;
            for (k = 0; k < 4; k++) a |= axes[i][k] > 16000 || axes[i][k] < -16000;
            for (k = 0; k < 4; k++)
                if (was[k].p == pads[i]) before = was[k].on;
        }
        on[i] = a;
        if (i && a && !before && !on[0] && !take) take = i;
    }
    for (i = 0; i < 4; i++) { was[i].p = pads[i]; was[i].on = on[i]; }
    if (take) {
        void *p = pads[take];
        if (sdl_rumble) sdl_rumble(pads[0], 0, 0, 0);
        for (i = take; i > 0; i--) pads[i] = pads[i - 1];
        pads[0] = p;
        host_log("controllers: player 1 takes up %s", SDL_GameControllerName(p) ? SDL_GameControllerName(p) : "another controller");
    }
    memcpy(axis, axes[take], sizeof axes[take]);
    return word[take];
}

/* ---- the prompts (dw2_host_api.prompt): here the bindings are fixed, so only the kind changes */
static dw2_last_used used;
static int first_kind, first_form;       /* the first controller's; 0: none */
/* Game button index to pad_read bit, shared by gameplay and prompt labels. */
static const unsigned char pad_binding[16] = { 5, 6, 7, 4, 0, 3, 1, 2, 16, 17, 8, 9, 15, 13, 12, 14 };

static int host_prompt(int button, char *text, int size)
{
    static const char *const key[16] = { "BACKSPACE", "Z", "C", "ENTER", "^", ">", "v", "<", "1", "3", "Q", "E", "I", "L", "K", "J" };
    static int shown, changes;
    int kind = dw2_prompt_kind(&used, set.prompts, first_kind), form = kind == first_kind ? first_form : 0, c;
    if (button < 0) {
        if (shown != (kind | form << 8)) { shown = kind | form << 8; changes = (changes + 1) & 0xffff; }
        return kind | changes << 8;
    }
    if (button > 15 || !text || size < 1) return -1;
    if (kind == DW2_PROMPT_KEYS) {
        snprintf(text, (size_t)size, "%s", key[button]);
        return 256 + button;
    }
    c = pad_binding[button];
    if (kind == DW2_PROMPT_SWITCH && c >= 12 && c <= 15) {
        /* (the player's own SDL_GAMECONTROLLER_USE_BUTTON_LABELS=1 has A and B, X and Y the other way round) */
        const char *labels = getenv("SDL_GAMECONTROLLER_USE_BUTTON_LABELS");
        if (labels && *labels == '1') c ^= 1;
    }
    snprintf(text, (size_t)size, "%s", dw2_pad_label(kind, form, c));
    return c;
}

static int host_pad(int port, unsigned int *buttons, unsigned char sticks[4])
{
    /* by the pad's bit: select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square */
    static const unsigned char key[16] = { SC_BACKSPACE, SC_A + 25, SC_A + 2, SC_RETURN, SC_UP, SC_RIGHT, SC_DOWN, SC_LEFT, SC_1, SC_3,
                                           SC_A + 16, SC_A + 4, SC_A + 8, SC_A + 11, SC_A + 10, SC_A + 9 };
    unsigned int b = 0;
    void *p;
    int present = 0, i, axis[4] = { 0, 0, 0, 0 };
    unsigned int word = 0, keys = 0;
    sticks[0] = sticks[1] = sticks[2] = sticks[3] = 0x80;
    pthread_mutex_lock(&pads_lock);
    if (port == 0) {
        word = pads_choose(axis);
        first_kind = pads[0] ? pad_kind(pads[0], &first_form) : 0;
    }
    p = port >= 0 && port < 2 ? pads[port] : 0;
    if (p && port < 2 && (rumble_set[port][0] || rumble_set[port][1]) && sdl_ticks && sdl_ticks() - rumble_at[port] > 500)
        rumble_send(port);                  /* still on: before SDL's second runs out */
    if (p) {
        present = 1;
        if (port) word = pad_read(p, axis);
        for (i = 0; i < 16; i++)
            if (word & (1u << pad_binding[i])) b |= 1u << i;
        sticks[0] = stick(axis[2]);
        sticks[1] = stick(axis[3]);
        sticks[2] = stick(axis[0]);
        sticks[3] = stick(axis[1]);
    }
    pthread_mutex_unlock(&pads_lock);
    if (port == 0) {
        const uint8_t *k = SDL_GetKeyboardState(0);
        present = 1;
        if (focused && k) {
            for (i = 0; i < 16; i++)
                if (k[key[i]]) { b |= 1u << i; keys |= 1u << i; }
            if (k[SC('A')]) { sticks[2] = 0x00; keys |= 1u << 16; }
            if (k[SC('D')]) { sticks[2] = 0xff; keys |= 1u << 17; }
            if (k[SC('W')]) { sticks[3] = 0x00; keys |= 1u << 18; }
            if (k[SC('S')]) { sticks[3] = 0xff; keys |= 1u << 19; }
        }
        {   /* (a pad's number: how many times the first one changed) */
            static void *last;
            static int number;
            if (p != last) { last = p; number = (number & 0xffff) + 1; }
            dw2_prompt_watch(&used, p ? number : 0, word, axis[0], axis[1], axis[2], axis[3], keys);
        }
    }
    *buttons |= b;
    return present;
}

static int host_bind(int op, int button, char *text, int size)
{
    (void)op; (void)button;
    if (text && size > 0)
        text[0] = 0;
    return -1;
}

/* ---- the sound: the game's mixer fills each buffer SDL asks for */
static void (*render_fn)(short *out, int frames);

static void audio_fill(void *user, uint8_t *stream, int len)
{
    short *out = (short *)stream;
    int n = len / 2, i, v = set.volume;
    (void)user;
    render_fn(out, len / 4);
    if (v < 100)
        for (i = 0; i < n; i++)
            out[i] = (short)(out[i] * v / 100);
}

/* no sound device: the mixer is still run at its pace, so the game's sound commands are taken up */
static void *audio_silent(void *arg)
{
    static short buf[2 * 800];
    (void)arg;
    for (;;) {
        render_fn(buf, 800);
        usleep(16667);
    }
    return 0;
}

static void host_audio_start(int rate, void (*render)(short *out, int frames))
{
    sdl_audio_spec want, have;
    sigset_t all, old;
    uint32_t dev;
    render_fn = render;
    memset(&want, 0, sizeof want);
    want.freq = rate;
    want.format = 0x8010;                /* signed 16 bits, little-endian */
    want.channels = 2;
    want.samples = 1024;
    want.callback = audio_fill;
    /* the game's interrupts are signals for its own thread: the threads made here take none */
    sigfillset(&all);
    sigdelset(&all, SIGSEGV); sigdelset(&all, SIGBUS); sigdelset(&all, SIGILL); sigdelset(&all, SIGFPE);
    pthread_sigmask(SIG_BLOCK, &all, &old);
    dev = SDL_OpenAudioDevice(0, 0, &want, &have, 0);
    if (dev) {
        SDL_PauseAudioDevice(dev, 0);
        host_log("sound: %d Hz, %d channels", have.freq, have.channels);
    } else {
        pthread_t t;
        host_log("sound: no output device (%s); the game runs silent", SDL_GetError());
        pthread_create(&t, 0, audio_silent, 0);
    }
    pthread_sigmask(SIG_SETMASK, &old, 0);
}

/* ---------------------------------------------------------------- the window's thread */

static pthread_mutex_t ready_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ready_cond = PTHREAD_COND_INITIALIZER;
static int ready;                        /* 1: the window and the renderer are up, -1: they are not */

static void fullscreen(int on)
{
    SDL_SetWindowFullscreen(window, on ? SDL_WINDOW_FULLSCREEN_DESKTOP_ : 0);
    SDL_ShowCursor(!on);
}

/* DW2_SHOTS=SEC,SEC,...: screenshots at those seconds after the start (tests) */
static void *shot_thread(void *arg)
{
    const char *p = arg;
    long long t0 = host_now_us();
    while (*p) {
        double sec = atof(p);
        while (*p && *p != ',') p++;
        if (*p) p++;
        while (host_now_us() - t0 < (long long)(sec * 1e6))
            usleep(20000);
        vk_screenshot();
    }
    return 0;
}

static void sdl_hints(void)              /* before SDL_Init */
{
    SDL_SetHint("SDL_HINT_NO_SIGNAL_HANDLERS", "1");
    SDL_SetHint("SDL_NO_SIGNAL_HANDLERS", "1");
    /* the face buttons by their place: SDL 2 otherwise takes a Nintendo pad's by their letters, and its right-hand A
       would be cross (a value set in the environment still wins) */
    SDL_SetHint("SDL_GAMECONTROLLER_USE_BUTTON_LABELS", "0");
}

static void *window_thread(void *arg)
{
    sdl_display_mode dm;
    sdl_event ev;
    int w, h, scale;
    (void)arg;
    sdl_hints();
    if (SDL_Init(SDL_INIT_VIDEO_ | SDL_INIT_AUDIO_ | SDL_INIT_GAMECONTROLLER_ | SDL_INIT_EVENTS_) < 0) {
        host_log("SDL: %s", SDL_GetError());
        goto fail;
    }
    if (!SDL_GetDesktopDisplayMode(0, &dm) && dm.w > 0 && dm.h > 0) {
        screen_w = dm.w; screen_h = dm.h;
        if (dm.refresh_rate >= 30) screen_hz = dm.refresh_rate;
    }
    host_log("screen: %dx%d, %d Hz", screen_w, screen_h, screen_hz);
    settings_read();
    set.voice = voice_index(voice_pref);
    /* the largest whole multiple of 640x480 (or the wide picture's width) in 85% of the screen's height */
    for (scale = 4; scale > 1 && 480 * scale > screen_h * 85 / 100; scale--)
        ;
    w = (640 + 2 * wide_pad[aspect_now()]) * scale;
    h = 480 * scale;
    if (w > screen_w) { h = h * screen_w / w; w = screen_w; }
    /* A compositor can keep the initial surface size even with the
       desktop fullscreen flag. Start at the Deck's reported resolution
       so Vulkan never needs to upscale a window-sized 768x480 surface. */
    if (set.window && steam_deck()) {
        w = screen_w;
        h = screen_h;
    }
    window = SDL_CreateWindow("Dynasty Warriors 2", 0x2FFF0000, 0x2FFF0000, w, h,
                              SDL_WINDOW_VULKAN_ | SDL_WINDOW_RESIZABLE_ | (set.window ? SDL_WINDOW_FULLSCREEN_DESKTOP_ : 0));
    if (!window) {
        host_log("SDL: no window (%s)", SDL_GetError());
        goto fail;
    }
    if (set.window)
        SDL_ShowCursor(0);
    SDL_Vulkan_GetDrawableSize(window, &w, &h);
    win_w = w; win_h = h;
    if (!vk_init(window, set.scale, set.vsync, getenv("DW2_SHARP") != 0)) {
        host_log("the Vulkan renderer could not start: a graphics driver with Vulkan 1.3 is needed (" HOST_WIDTH ")");
        goto fail;
    }
    vk_set_aa(set.aa);
    vk_set_pad(wide_pad[aspect_now()]);
    pads_scan();
    if (getenv("DW2_SHOTS")) {
        pthread_t t;
        pthread_create(&t, 0, shot_thread, getenv("DW2_SHOTS"));
    }
    pthread_mutex_lock(&ready_lock);
    ready = 1;
    host_started = 1;
    pthread_cond_signal(&ready_cond);
    pthread_mutex_unlock(&ready_lock);
    for (;;) {
        if (apply_window) {
            apply_window = 0;
            fullscreen(set.window != 0);
        }
        if (!SDL_WaitEventTimeout(&ev, 20))
            continue;
        switch (ev.type) {
        case SDL_QUIT_:
            settings_save();
            host_log("closed");
            _exit(0);
        case SDL_WINDOWEVENT_:
            if (ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED_) {
                SDL_Vulkan_GetDrawableSize(window, &w, &h);
                win_w = w; win_h = h;
                vk_resized();
            } else if (ev.window.event == SDL_WINDOWEVENT_FOCUS_GAINED_) {
                focused = 1;
            } else if (ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST_) {
                focused = 0;
                host_rumble(0, 0, 0);       /* (nothing shakes on while another program is in front) */
                host_rumble(1, 0, 0);
            } else if (ev.window.event == SDL_WINDOWEVENT_CLOSE_) {
                settings_save();
                _exit(0);
            }
            break;
        case SDL_KEYDOWN_:
            if (ev.key.repeat)
                break;
            if (ev.key.scancode == SC_F12) {
                vk_screenshot();
            } else if (ev.key.scancode == SC_F11 || (ev.key.scancode == SC_RETURN && (ev.key.mod & 0x300))) {
                set.window = set.window ? 0 : 1;
                fullscreen(set.window);
                settings_save();
            }
            break;
        case SDL_CONTROLLERDEVICEADDED_:
        case SDL_CONTROLLERDEVICEREMOVED_:
            pads_scan();
            break;
        }
    }
fail:
    pthread_mutex_lock(&ready_lock);
    ready = -1;
    pthread_cond_signal(&ready_cond);
    pthread_mutex_unlock(&ready_lock);
    return 0;
}

/* ---------------------------------------------------------------- the start, before the game's main */

/* The game's C++ code frees with operator delete what it allocated with its own allocator (port/src/heap.c, an arena
   of the PS2's heap size). The C++ library's operator delete would hand that to the C library's free, which this program keeps
   apart from the game's (build.sh): so the two are the game's here. */
extern void dw2_game_free(void *p) __asm__("free");
void dw2_operator_delete(void *p) __asm__("_ZdlPv");
void dw2_operator_delete_array(void *p) __asm__("_ZdaPv");
void dw2_operator_delete(void *p) { dw2_game_free(p); }
void dw2_operator_delete_array(void *p) { dw2_game_free(p); }

/* a crash: where, and the calls that led there, into dw2.log */
#ifdef __x86_64__
#define HOST_REG_PC REG_RIP
#else
#define HOST_REG_PC REG_EIP
#endif
static void crashed(int sig, siginfo_t *si, void *ctx)
{
    ucontext_t *u = ctx;
    void *bt[48];
    int n;
    dprintf(2, "[host] crash: signal %d at %p, address %p\n", sig, (void *)u->uc_mcontext.gregs[HOST_REG_PC], si->si_addr);
    bt[0] = (void *)u->uc_mcontext.gregs[HOST_REG_PC];
    n = backtrace(bt + 1, 47);
    backtrace_symbols_fd(bt, n + 1, 2);
    dw2_crash_file("a fault (see the log below for where)");
    _exit(139);
}

extern dw2_host_api *dw2_host;           /* port/src/services.c */
extern int dw2_image_region, dw2_image_pal;    /* port/src/cdvd.c: the release this program is */
static dw2_host_api api;

/* The standalone input test supplies SDL virtual devices, with no game
   executable, disc or window. It needs neither startup constructor. */
#ifndef DW2_TEST_LINUX_INPUT
/* First of all, before the port's own start-up (port/src: its constructors have the numbers 101 and up, and one
   of them, cdvd.c's 110, reads the game's VU programs from the disc): the folder, the log, the settings file, the
   disc and with it the release, which may be another program's. */
__attribute__((constructor(100))) static void host_first(void)
{
    char path[MAX_PATH + 32], old[MAX_PATH + 32], *slash;
    ssize_t n;
    if (getenv("DW2_NOHOST"))            /* the bare game, as before there was a host: no window, no sound */
        return;
    n = readlink("/proc/self/exe", host_dir, sizeof host_dir - 2);
    host_dir[n > 0 ? n : 0] = 0;
    slash = strrchr(host_dir, '/');
    if (slash) slash[1] = 0; else strcpy(host_dir, "./");
    if (chdir(host_dir)) { }
    if (!getenv("DW2_CONSOLE")) {
        snprintf(path, sizeof path, "%sdw2.log", host_dir);
        log_file = fopen(path, "w");
        if (log_file && !getenv("DW2_RESUME")) {      /* what the game itself reports goes there too */
            fflush(stderr);
            dup2(fileno(log_file), 2);
        }
    }
    {
        static char crash_stack[65536];      /* (the game's own stack may be what broke) */
        struct sigaction sa;
        stack_t ss;
        ss.ss_sp = crash_stack;
        ss.ss_size = sizeof crash_stack;
        ss.ss_flags = 0;
        sigaltstack(&ss, 0);
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = crashed;
        sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
        sigaction(SIGSEGV, &sa, 0);
        sigaction(SIGBUS, &sa, 0);
        sigaction(SIGILL, &sa, 0);
        sigaction(SIGFPE, &sa, 0);
    }
    ini_load();
    find_game_files();
    if (dw2_image_region != host_region)
        become(host_region, 0);
    host_pal = dw2_image_pal;
    host_log("release: %s, %s ticks a second", dw2_regions[host_region].title, host_pal ? "50" : "60");
    if (!getenv("DW2_SAVES")) {          /* the memory card: "save folder" beside the program */
        snprintf(path, sizeof path, "%ssave folder", host_dir);
        snprintf(old, sizeof old, "%ssaves/card1", host_dir);
        if (is_dir(path) || !is_dir(old)) {
            mkdir(path, 0755);
            setenv("DW2_SAVES", "save folder", 1);
        }
    }
    find_languages();
    resume_begin();
}

/* ... and after it: the window, the renderer, and the services for the game */
__attribute__((constructor)) static void host_start(void)
{
    static const char *const sdl_names[3] = { "libSDL2-2.0.so.0", "libSDL2-2.0.so", "libSDL2.so" };
    void *sdl = 0;
    sigset_t all, was;
    pthread_t t;
    int i;
    if (getenv("DW2_NOHOST"))
        return;
    {   /* a copy beside the program first (lib/), then the system's, then Steam's own runtime (a Steam Deck in
           desktop mode has SDL2 nowhere else) */
#ifdef __x86_64__
        static const char *const steam[2] = { "%s/.local/share/Steam/ubuntu12_32/steam-runtime/usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0",
                                              "%s/.steam/root/ubuntu12_32/steam-runtime/usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0" };
#else
        static const char *const steam[2] = { "%s/.local/share/Steam/ubuntu12_32/steam-runtime/usr/lib/i386-linux-gnu/libSDL2-2.0.so.0",
                                              "%s/.steam/root/ubuntu12_32/steam-runtime/usr/lib/i386-linux-gnu/libSDL2-2.0.so.0" };
#endif
        char path[MAX_PATH + 160];
        snprintf(path, sizeof path, "%slib/libSDL2-2.0.so.0", host_dir);
        sdl = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
        for (i = 0; i < 3 && !sdl; i++)
            sdl = dlopen(sdl_names[i], RTLD_NOW | RTLD_GLOBAL);
        for (i = 0; i < 2 && !sdl && getenv("HOME"); i++) {
            snprintf(path, sizeof path, steam[i], getenv("HOME"));
            sdl = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
        }
    }
    if (!sdl)
        host_fatal("The SDL2 library was not found (libSDL2-2.0.so.0, the " HOST_WIDTH " one).\n\nOn a Steam Deck start the game "
                   "from Steam (add it as a non-Steam game). On other systems install the " HOST_WIDTH " SDL2 package: "
                   HOST_SDL_PACKAGES ".");
#define X(ret, name, args) name = dlsym(sdl, #name); if (!name) host_fatal("The SDL2 library has no %s: it is too old.", #name);
    SDL_FUNCS(X)
#undef X
    sdl_rumble = dlsym(sdl, "SDL_GameControllerRumble");     /* (SDL 2.0.9; without it, no vibration) */
    sdl_ticks = dlsym(sdl, "SDL_GetTicks");
    sdl_type = dlsym(sdl, "SDL_GameControllerGetType");
    sdl_vendor = dlsym(sdl, "SDL_GameControllerGetVendor");
    sdl_product = dlsym(sdl, "SDL_GameControllerGetProduct");
    /* the game's interrupts are signals for its own thread: the host's threads take none */
    sigfillset(&all);
    sigdelset(&all, SIGSEGV); sigdelset(&all, SIGBUS); sigdelset(&all, SIGILL); sigdelset(&all, SIGFPE);
    pthread_sigmask(SIG_BLOCK, &all, &was);
    pthread_create(&t, 0, window_thread, 0);
    pthread_sigmask(SIG_SETMASK, &was, 0);
    pthread_mutex_lock(&ready_lock);
    while (!ready)
        pthread_cond_wait(&ready_cond, &ready_lock);
    pthread_mutex_unlock(&ready_lock);
    if (ready < 0)
        host_fatal("The window or the Vulkan renderer could not be started.\n\nThe game needs a graphics driver with Vulkan 1.3 "
                   "for " HOST_WIDTH " programs. See dw2.log beside the program.");
    api.version = DW2_HOST_API_VERSION;
    api.present = host_present;
    api.pad = host_pad;
    api.audio_start = host_audio_start;
    api.gpu = vk_gpu_api();
    api.setting = host_setting;
    api.set_setting = host_set_setting;
    api.bind = host_bind;
    api.carry = host_carry;
    api.rumble = host_rumble;
    api.prompt = host_prompt;
    dw2_host = &api;
    host_log("the host is up: window %dx%d, the game starts", win_w, win_h);
}
#endif /* DW2_TEST_LINUX_INPUT */
