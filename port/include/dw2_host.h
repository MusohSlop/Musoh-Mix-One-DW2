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
#define DW2_HOST_API_VERSION 2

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
