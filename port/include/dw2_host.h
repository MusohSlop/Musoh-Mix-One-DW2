/* dw2_host.h: what a host program offers the game image (PC build only).

   The game and the port are linked with a host (port/host_linux, port/host_windows) into one program that owns
   the window, the controller and the sound device. The host fills this table and stores its address in dw2_host
   once its window is up; the port calls through it when it is set. A null entry means "not offered".

   Thread-local data: DW2_THREAD_BLOCK() is a zeroed block of DW2_HOST_TLS_BYTES of the calling thread's own. On
   Linux it is an ordinary __thread object; in the Windows program (-DDW2_HOST_WINDOWS) the executable's static
   thread-local data (below). */
#ifndef DW2_HOST_H
#define DW2_HOST_H

#define DW2_HOST_TLS_BYTES 4096
#define DW2_HOST_API_VERSION 20

/* (version 3) The host's GPU renderer: what the port's renderer (port/src/render_gpu.c) draws through, so the image
   never rasterises itself (port/host_windows/vk.c is the Vulkan implementation, also the Linux host's). The host
   holds render targets (the game's frame and depth buffers at a multiple of their size, the internal resolution,
   which the port never needs to know), textures, and draws triangles with a material by name. Coordinates are the
   game's window pixels; a target of ymul 2 holds a whole picture for a buffer the game uses as one field (each of
   its rows is two rows of the picture). All calls come from the renderer's drawing thread.

   (version 11) A draw names its material (it was the PS2 drawing chip's register bits until then). What defines a
   pixel is still the game's arithmetic, kept on purpose (Daniel's pixel-identical decision): the colours are the
   game's integers (0..255, alpha 0x80 = 1.0), the blend is (A - B) x C / 128 + D, the texture function, fog and
   alpha test as the game's data asks for them (the host's shader does that arithmetic: render.frag). */
typedef struct dw2_gpu_vertex {
    float x, y, z;                  /* window pixels (the origin taken off); depth as a fraction of its range */
    unsigned int rgba;              /* R in the low byte */
    float s, t, q;                  /* S x width, T x height, Q; or U, V, 1 (texels) */
    float f;                        /* fog, 0 (all fog) .. 255 (none) */
} dw2_gpu_vertex;

typedef struct dw2_gpu_draw {
    int target, ztarget, texture;   /* target ids; ztarget -1: no depth buffer; texture handle or -1 */
    /* the texture: used, its coordinates in texels (U, V) rather than fractions with Q, how the texel is used
       (r_texfunc: modulate, decal, highlight, highlight 2), its alpha used (else the colour's), filtered when
       magnified, the wrap each way (r_wrap) with its region (MIN/MAX or mask/fix: u0 u1 v0 v1), its size */
    unsigned char textured, texels, texfunc, texture_alpha, linear, wrap_u, wrap_v, pad0;
    int clamp[4];
    int tw, th;
    /* the alpha test (r_test) against aref; `failed`: draw the pixels that fail it instead of those that pass */
    unsigned char atest_on, atest, failed, pad1;
    int aref;
    /* the depth test (r_test: R_NEVER, R_ALWAYS, R_GEQUAL, R_GREATER; larger is nearer) and whether depth is written */
    unsigned char ztest_on, ztest, zwrite, pad2;
    /* colour = (A - B) x C / 128 + D: A, B, D r_blend_term (source, destination, 0), C r_blend_scale (source alpha,
       destination alpha, `blend_fixed`) */
    unsigned char blend_on, blend_a, blend_b, blend_c, blend_d, blend_fixed, pad3[2];
    unsigned char fog;              /* towards fogcol by the vertices' fog */
    unsigned char alpha_bit;        /* every written pixel's alpha has its top bit */
    unsigned char one_bit_alpha;    /* the target keeps one alpha bit (a 16-bit buffer of the game's) */
    unsigned char wide;             /* in a wide picture: a scissor at the target's edge is the picture's edge */
    unsigned char gray, pad4[3];    /* the grey-out: the texel's red and blue go toward its green as the game's loop
                                       moves them (CGrayOut::GrayOut): aref's low byte times by the step in its
                                       second byte, on the bytes (they overshoot and wrap) */
    unsigned int fogcol;            /* R in the low byte */
    unsigned int wmask;             /* channels written: 1 R, 2 G, 4 B, 8 A */
    int sc[4];                      /* scissor x0 y0 x1 y1, inclusive */
    const dw2_gpu_vertex *v;        /* triangles, three vertices each */
    int nv;
} dw2_gpu_draw;

/* (version 12) Skinned batches the host's GPU computes (Daniel, 2026-12-10: "Move it to the GPU", for the crowds of
   EVERY UNIT DRAWN and NO FOG; port/src/native_model.c says when). A batch's quadwords are the model file's, as the
   vector unit's DRAW_POLY (kind 0, two bones a vertex) or DRAW_POLY_NW (kind 1, one bone: the rows from `bone` on)
   reads them (docs/pc_port/native/model_format.md); the host keeps them in the GPU's memory by `mesh` and
   `mesh_bytes` (and a look at their first and last words). Its unit's block is at byte `unit` of the call's `units`:
   the fog, the alpha, the depth ranges and the light colours, then per bone four rows to the screen, then four of
   the normal transform (port/src/native_model.c skin_ready has the layout). The shader (port/host_windows/skin.vert)
   gives each vertex what the vector unit gives it, from the same arithmetic in the GPU's own rounding, and draws the
   batch's triangles of `prim` (3 a list, 4 a strip, 5 a fan). */
typedef struct dw2_gpu_skin_row {
    const void *mesh;
    unsigned int mesh_bytes;
    unsigned int count, kind, prim, bone;   /* count: the batch's vertices (3..256) */
    unsigned int unit;
} dw2_gpu_skin_row;
typedef struct dw2_gpu_skin {               /* what the batches of one call share */
    int ofx, ofy;                   /* the drawing area's origin (sixteenths of a pixel) */
    unsigned int zmax;              /* the depth buffer's largest value; z = min(z, zmax) * zscale */
    float zscale;
    int fst, iip, thalf;            /* texture coordinates in texels; colours interpolated; half a line down */
    /* Version 13. For a multi-texture call each row selects one of ntextures handles.
       The arrays are borrowed until skin_draw returns. One texture uses d->texture as before. */
    const unsigned int *textures;
    const unsigned char *texture_indices;
    unsigned int ntextures;
    /* Version 14. Nonzero only when the model data for this span is immutable
       throughout this generation of the game's model jobs. */
    unsigned int model_frame;
    /* Version 15. Optional pair of packed U,V clamp words per material.
       Bits 0..9 min, 10..19 max, 20..21 wrap mode. Version 18 stage
       tables can set bit 26 in both words and supply the log2 texture
       dimension on that axis in bits 22..25. */
    const unsigned int *wraps;
    /* Version 16. Only sampled stage spans supply a camera. Borrowed
       until skin_draw returns, as with the texture arrays above. */
    const struct dw2_scene_projection *projection;
    /* v17: a nonzero id names immutable rows, indices and (only for
       RAW_STAGE) input vertices across camera samples of one field.
       A nonzero high word groups captures from the same field. */
    unsigned long long capture_id;
} dw2_gpu_skin;

/* (version 11) how texture_copy makes a target's alpha the texture's: the texture's bits a texel (32, 24 or 16)
   and, for 24 and 16 bits, the alpha a texel gets (alpha0; alpha1 for a 16-bit texel with its top bit set), black
   with no alpha when black_clear */
typedef struct dw2_gpu_texalpha { int bits, alpha0, alpha1, black_clear; } dw2_gpu_texalpha;

enum { /* 0: unused (it said which renderer draws; only the GPU one is left) */ DW2_OPT_FPS = 1 /* pictures per second: 30, 60, 120 */,
       DW2_OPT_SCALE = 2 /* the internal resolution, times the game's 640 x 448 */,
       /* (version 4, dw2_host_api.setting) */
       DW2_OPT_WINDOW = 3 /* 0 a window, 1 full screen, 2 a borderless window over the screen */,
       DW2_OPT_VSYNC = 4 /* 1: pictures wait for the display's refresh */,
       DW2_OPT_SCALE_MAX = 5, DW2_OPT_FPS_MAX = 6 /* read only: the most the host can do now */,
       DW2_OPT_ASPECT = 7 /* the picture's shape: 0 4:3, 1 16:9, 2 21:9 */,
       DW2_OPT_WIDE = 8 /* read only: columns of the game's pixels the GPU renderer's pictures have on each side of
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
       /* Anti-aliasing mode from pc_aa.h. DW2_OPT_AA_HAVE is a bit per supported mode. */
       DW2_OPT_AA = 20,
       /* (version 9) 1: this run was started by the run before (DW2_OPT_RESTART) to carry on in the option
          screen, on the TEXT row. Set to 0 once that screen is up: the host then shows this run's window in
          the place of the other's, and the run before ends. */
       DW2_OPT_RESUME = 21,
       /* GPU option only. Accept a compact pose with DW2_RAW_POSE in word 6,
          camera and light matrices at qw 6 and 10, bone rows at qw 14.
          A host that returns zero continues to receive the expanded rows. */
       DW2_OPT_GPU_POSE = 22, DW2_OPT_GPU_WRAP = 23, DW2_OPT_AA_HAVE = 24,
       /* (version 19) the title menu's QUIT (port/src/title_quit.c): reads 1 when the host can end the program
          for the game; set to 1, the program ends as when its window is closed (the settings are already saved) */
       DW2_OPT_QUIT = 25,
       /* (version 20) the button prompts: 0 of the device used last, 1 to 5 always of that kind (dw2_prompts.h
          DW2_PROMPT_*), 6 the game's own signs */
       DW2_OPT_PROMPTS = 26 };
#define DW2_RAW_POSE 0x504f5345u
#define DW2_RAW_STAGE 0x53434750u

typedef struct dw2_gpu_api {
    /* define target `id` (0..31), or change it (a colour target keeps its picture): w x h of the game's pixels */
    void (*target)(int id, int w, int h, int ymul, int depth);
    /* decoded pixels (R in the low byte, the game's alpha: 0x80 opaque) into a texture: `handle`, or a free one when negative */
    int (*texture)(int handle, int w, int h, const unsigned int *rgba);
    void (*texture_part)(int handle, int x, int y, int w, int h, const unsigned int *rgba);
    void (*texture_free)(int handle);
    void (*draw)(const dw2_gpu_draw *d);
    /* a colour target's rectangle at the game's resolution: out of it (alpha 255 = the game's 0x80), and into it */
    void (*read)(int target, int x, int y, int w, int h, unsigned int *rgba);
    void (*write)(int target, int x, int y, int w, int h, const unsigned int *rgba);
    void (*show)(int target, int x, int y, int w, int h);   /* that rectangle of a target into the window */
    void (*flush)(void);
    int (*option)(int which);       /* DW2_OPT_* (the user's settings; they can change while the game runs) */
    /* (version 5) a colour target's rectangle (sx, sy, w x h of the game's pixels) into the texels (x, y) on of a
       texture, kept at the internal resolution from then on (until `texture` gives it pixels again): a piece of the
       picture as a texture (the crystals, the opening's passes, the grey-out). (version 11) `alpha` says how the
       target's alpha becomes the texture's. */
    void (*texture_copy)(int handle, int x, int y, int w, int h, int target, int sx, int sy, const dw2_gpu_texalpha *alpha);
    /* (version 12) n skinned batches with one drawing state, in order: drawn with d, then with `failed` when not 0
       (the pixels that fail the alpha test, as render_gpu.c g_flush's second draw); their units' blocks are the
       unit_bytes at `units` */
    void (*skin_draw)(const dw2_gpu_draw *d, const dw2_gpu_draw *failed, const dw2_gpu_skin *s, const dw2_gpu_skin_row *rows,
                      int n, const void *units, unsigned int unit_bytes);
    /* Version 13. One unless the host can select a texture per row of an ordered draw. */
    int (*skin_texture_limit)(void);
} dw2_gpu_api;

typedef struct dw2_host_api {
    unsigned int version;
    /* a finished frame: w x h pixels, 3 bytes each (R, G, B), rows top to bottom. Called on the renderer's drawing thread. */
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
    /* Version 14, optional pair. Wait only while the aligned word equals
       expected. The caller must recheck its predicate after every return. */
    void (*wait_word)(volatile unsigned int *word, unsigned int expected);
    void (*wake_word)(volatile unsigned int *word);
    /* (version 20) what the game's button prompts are to show (port/src/prompts.c). button -1: the kind of device
       (DW2_PROMPT_*) in the low byte, and above it a number that changes with the kind and with the bindings, so the
       texts need only be asked for then. 0 to 15 (as in `bind`): the control that pad button is bound to, its label
       into text; returns its code (dw2_prompts.h), 256 + the key's number for the keyboard, or -1 for none. Called on
       the game thread. */
    int (*prompt)(int button, char *text, int size);
} dw2_host_api;

extern dw2_host_api *dw2_host;

#ifdef DW2_HOST_WINDOWS
/* The Windows program (native plan Step 14.4): the block is part of the executable's static thread-local data (its
   .tls section, port/src/services.c), which Windows gives every thread of the process: the thread's slot array at
   %fs:0x2c, the executable's slot _tls_index, and the block's place from _tls_start. (MinGW's own __thread is
   emulated: a call to __emutls_get_address for each use.) The names are assembler names, the same for the port
   (compiled without MinGW's leading underscore) and the host. */
extern unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __asm__("dw2_thread_block_storage");
#ifdef _WIN64
/* (the 64-bit program: the slot array at %gs:0x58; MinGW x86-64 names have no leading underscore) */
extern char dw2_tls_start[] __asm__("_tls_start");
extern unsigned int dw2_tls_index __asm__("_tls_index");
#else
extern char dw2_tls_start[] __asm__("__tls_start");
extern unsigned int dw2_tls_index __asm__("__tls_index");
#endif
static __inline__ void *dw2_thread_block(void) __attribute__((always_inline));
static __inline__ void *dw2_thread_block(void)
{
    char **slots;
#ifdef _WIN64
    __asm__("movq %%gs:0x58, %0" : "=r"(slots));
#else
    __asm__("movl %%fs:0x2c, %0" : "=r"(slots));
#endif
    return slots[dw2_tls_index] + (dw2_thread_block_storage - (unsigned char *)dw2_tls_start);
}
#define DW2_THREAD_BLOCK() dw2_thread_block()
#else
extern __thread unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __attribute__((aligned(16)));
#define DW2_THREAD_BLOCK() ((void *)dw2_thread_block_storage)
#endif

#endif
