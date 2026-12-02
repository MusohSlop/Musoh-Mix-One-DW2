/* dw2_host.h: what a host program offers the game image (PC build only).

   The Linux build is a complete program: it has no window and reads its pad from a script (DW2_PAD). On
   Windows the same image is loaded by a host program (port/host_windows) that owns the window, the
   controller and the sound device. The host fills this table and stores its address in dw2_host before the
   image's initialisers run; the port calls through it when it is set. A null entry means "not offered".

   Thread-local data: an image built for the Windows host (-DDW2_HOST_WINDOWS) cannot use ELF thread-local
   storage (the %gs segment belongs to Windows there). The host gives every thread it creates for the image a
   zeroed block of DW2_HOST_TLS_BYTES at %fs:0x14 (the TEB's ArbitraryUserPointer); DW2_THREAD_BLOCK() is that
   block. On Linux it is an ordinary __thread object. */
#ifndef DW2_HOST_H
#define DW2_HOST_H

#define DW2_HOST_TLS_BYTES 4096
#define DW2_HOST_API_VERSION 10

/* (version 3) The host's GPU renderer, for the port's GS (port/src/gs.c draws through it instead of rasterising
   itself; port/host_windows/vk.c is the Vulkan implementation). The GS keeps its memory as the reference: the
   host only holds render targets (the game's frame and depth buffers at a multiple of their size, the internal
   resolution, which the GS never needs to know), decoded textures, and draws triangles with the GS's state.
   Coordinates are the GS's window pixels; a target of ymul 2 holds a whole picture for a buffer the game uses as
   one field (each row of the buffer is two rows of the picture). All calls come from the GS thread. */
typedef struct dw2_gpu_vertex {
    float x, y, z;                  /* window pixels (after XYOFFSET); depth as a fraction of the format's range */
    unsigned int rgba;              /* R in the low byte */
    float s, t, q;                  /* S x width, T x height, Q; or U, V, 1 (DW2_GPU_FST) */
    float f;                        /* fog, 0..255 */
} dw2_gpu_vertex;

enum { DW2_GPU_TME = 1, DW2_GPU_FST = 2, DW2_GPU_TFX_SHIFT = 2, DW2_GPU_TCC = 16, DW2_GPU_FGE = 32, DW2_GPU_LINEAR = 64,
       DW2_GPU_WMS_SHIFT = 7, DW2_GPU_WMT_SHIFT = 9, DW2_GPU_ATE = 2048, DW2_GPU_ATST_SHIFT = 12,
       DW2_GPU_FAILED = 1 << 15,    /* draw the pixels that fail the alpha test instead of those that pass */
       DW2_GPU_FBA = 1 << 17, DW2_GPU_A16 = 1 << 18 /* the buffer keeps one alpha bit */,
       DW2_GPU_WIDE = 1 << 28 /* (version 5) in a wide picture: a scissor at the target's edge is the picture's edge */,
       /* (version 10) the texel's red and blue go toward its green as the game's loop moves them (CGrayOut::GrayOut,
          the opening's picture that turns grey): `aref`'s low byte times, by the step in its second byte, on the
          bytes (they overshoot and wrap) */
       DW2_GPU_GRAY = 1 << 29 };

typedef struct dw2_gpu_draw {
    int target, ztarget, texture;   /* target ids; ztarget -1: no depth buffer; texture handle or -1 */
    unsigned int flags;             /* DW2_GPU_* */
    unsigned int blend;             /* the ALPHA register's A B C D in bits 0-7, FIX in 8-15, bit 16: blending on */
    unsigned int depth;             /* bits 0-1 ZTST, bit 2 test on, bit 3 write */
    unsigned int wmask;             /* channels written: 1 R, 2 G, 4 B, 8 A */
    int sc[4];                      /* scissor x0 y0 x1 y1, inclusive */
    int aref;
    unsigned int fogcol;
    int clamp[4];                   /* MINU MAXU MINV MAXV */
    int tw, th;
    const dw2_gpu_vertex *v;        /* triangles, three vertices each */
    int nv;
} dw2_gpu_draw;

enum { DW2_OPT_RENDERER = 0 /* 1: the GPU renderer */, DW2_OPT_FPS = 1 /* pictures per second: 30, 60, 120 */,
       DW2_OPT_SCALE = 2 /* the internal resolution, times the GS's */,
       /* (version 4, dw2_host_api.setting) */
       DW2_OPT_WINDOW = 3 /* 0 a window, 1 full screen, 2 a borderless window over the screen */,
       DW2_OPT_VSYNC = 4 /* 1: pictures wait for the display's refresh */,
       DW2_OPT_SCALE_MAX = 5, DW2_OPT_FPS_MAX = 6 /* read only: the most the host can do now */,
       DW2_OPT_ASPECT = 7 /* the picture's shape: 0 4:3, 1 16:9, 2 21:9 */,
       DW2_OPT_WIDE = 8 /* read only: columns of the GS's pixels the GPU renderer's pictures have on each side of
                           the game's 640 now (0: 4:3) */,
       DW2_OPT_ASPECT_MAX = 9 /* read only */,
       DW2_OPT_CAMSTICK = 10 /* 1: the right stick turns the battle camera (port/src/camera.c) */,
       /* the voices' disc (port/src/cdvd.c): 0 the game's own, k the disc DW2_VOICE_k names (below) */
       DW2_OPT_VOICE = 11,
       DW2_OPT_MOVIES = 12 /* 1: the mod disc's movies */,
       DW2_OPT_MOD = 13 /* read only: 1 when a mod disc is there (DW2_MODFILES) */,
       /* (version 7) languages. The text is the release that runs: each release has its own game image, so
          another text language is another start of the program. The voices are a disc's sound banks, and any disc
          whose banks have the running game's shape can lend them: the host lists those discs in the environment,
          DW2_VOICE_COUNT (the game's own disc counted, as 0) and DW2_VOICE_1 .. as "<language>|<path>", language
          0 Japanese, 1 English, 3 French, 4 German (a release's number in include/region.h, Europe as 1). */
       DW2_OPT_TEXT = 14 /* the release chosen (DW2_REGION numbering): the one that runs, until another is set */,
       DW2_OPT_TEXT_HAVE = 15 /* read only: bit r is set when release r can run (its disc and image are there) */,
       DW2_OPT_VOICE_HAVE = 16 /* read only: DW2_VOICE_COUNT */,
       DW2_OPT_RESTART = 17 /* set to 1: start the program again if another release than the running is chosen */,
       /* (version 8) how fast the right stick turns the camera sideways and tilts it: 0 to 15, 7 as it comes */
       DW2_OPT_CAMSPEED_X = 18, DW2_OPT_CAMSPEED_Y = 19,
       /* (version 9) anti-aliasing: 0 off, 1 and 2 draw at 1.5 and 2 times the resolution each way and scale the
          picture down (about 2 and 4 samples for a pixel) */
       DW2_OPT_AA = 20,
       /* (version 9) 1: this run was started by the run before (DW2_OPT_RESTART) to carry on in the option
          screen, on the TEXT row. Set to 0 once that screen is up: the host then shows this run's window in
          the place of the other's, and the run before ends. */
       DW2_OPT_RESUME = 21 };

typedef struct dw2_gpu_api {
    /* define target `id` (0..31), or change it (a colour target keeps its picture): w x h of the GS's pixels */
    void (*target)(int id, int w, int h, int ymul, int depth);
    /* decoded pixels (R in the low byte, the GS's alpha) into a texture: `handle`, or a free one when negative */
    int (*texture)(int handle, int w, int h, const unsigned int *rgba);
    void (*texture_part)(int handle, int x, int y, int w, int h, const unsigned int *rgba);
    void (*texture_free)(int handle);
    void (*draw)(const dw2_gpu_draw *d);
    /* a colour target's rectangle at the GS's resolution: out of it (alpha 255 = the GS's 0x80), and into it */
    void (*read)(int target, int x, int y, int w, int h, unsigned int *rgba);
    void (*write)(int target, int x, int y, int w, int h, const unsigned int *rgba);
    void (*show)(int target, int x, int y, int w, int h);   /* that rectangle of a target into the window */
    void (*flush)(void);
    int (*option)(int which);       /* DW2_OPT_* (the user's settings; they can change while the game runs) */
    /* (version 5) a colour target's rectangle (sx, sy, w x h of the GS's pixels) into the texels (x, y) on of a
       texture, kept at the internal resolution from then on (until `texture` gives it pixels again): the GS's
       copy of a piece of the screen into a texture. `alpha` says how the target's alpha becomes the texture's:
       bits 0-7 the texture's format (0: 32 bits, 1: 24 bits, 2: 16 bits), 8-15 TA0, 16-23 TA1, 24 AEM. */
    void (*texture_copy)(int handle, int x, int y, int w, int h, int target, int sx, int sy, unsigned int alpha);
} dw2_gpu_api;

typedef struct dw2_host_api {
    unsigned int version;
    /* a finished frame: w x h pixels, 3 bytes each (R, G, B), rows top to bottom. Called on the GS thread. */
    void (*present)(const unsigned char *rgb, int w, int h);
    /* pad `port` (0 or 1): PS2 button bits (bit set = pressed; select l3 r3 start up right down left l2 r2 l1 r1
       triangle circle cross square from bit 0), and the two sticks as right x, right y, left x, left y
       (0x80 = centre). Returns 0 if no controller or keyboard is there. Called on the game thread. */
    int (*pad)(int port, unsigned int *buttons, unsigned char sticks[4]);
    /* (version 2) sound: the host calls render from its audio thread for each buffer it plays, `frames` stereo
       frames of 16-bit samples at `rate` Hz (left, right). The host's audio thread has a thread block and the
       port's floating-point modes. Called once, by the port, when the game's sound starts. */
    void (*audio_start)(int rate, void (*render)(short *out, int frames));
    /* (version 3) the GPU renderer, or null when the host has none */
    const dw2_gpu_api *gpu;
    /* (version 4) the picture settings, for the game's own option screen (port/include/pc_option_rows.h): read
       one (DW2_OPT_*), and change one. The host clamps a change to what it can do, applies it and saves it, and
       `setting` returns the new value at once. DW2_OPT_SCALE 0 chooses the resolution for the screen. Called on
       the game thread. */
    int (*setting)(int which);
    void (*set_setting)(int which, int value);
    /* (version 6) the keys and controller buttons the pad's buttons are bound to, for the option screen's BUTTON
       REMAP. `button` is the pad's bit (0 select ... 15 square, as in `pad`). op 0: the names of its key and its
       controller button into text ("J / X"). 1: take the next key or controller button pressed as its new
       binding; the pad reports nothing while that waits. 2: how that goes: 0 waiting, 1 bound, -1 given up
       (Escape). 3: all bindings as they were at first. */
    int (*bind)(int op, int button, char *text, int size);
    /* (version 9) what a run hands to the one DW2_OPT_RESTART starts in its place (the settings and the game in
       hand, as the game image holds them). op 0: keep `size` bytes as slot `slot` (0 to 3; slot 0 first). op 1:
       the bytes the run before kept as that slot, if it kept exactly `size` and was a release of the same
       family (Japan's game is laid out otherwise). Returns the count, 0 for none. */
    int (*carry)(int op, int slot, void *data, int size);
    /* (version 10) the controller's two motors, as the DualShock 2 has them: `small` 0 or 1 (the light, fast
       one, which only runs or stops) and `large` 0 to 255 (the heavy one's speed). They stay as set until the next
       call; the host stops them when the program ends or its window is left. Called on the game thread. */
    void (*rumble)(int port, int small, int large);
} dw2_host_api;

extern dw2_host_api *dw2_host;

#ifdef DW2_HOST_WINDOWS
static __inline__ void *dw2_thread_block(void) __attribute__((const, always_inline));
static __inline__ void *dw2_thread_block(void)
{
    void *p;
    __asm__("movl %%fs:0x14, %0" : "=r"(p));
    return p;
}
#define DW2_THREAD_BLOCK() dw2_thread_block()
#else
extern __thread unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __attribute__((aligned(16)));
#define DW2_THREAD_BLOCK() ((void *)dw2_thread_block_storage)
#endif

#endif
