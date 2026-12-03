#ifndef DW2_053_ENDING_H
#define DW2_053_ENDING_H
/* ending.c: staff roll stills and the Koei logo. Layouts only as far as this file's functions use them. */

#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* SLES_500.57: the US layout; the logo and still files sit at other disc sectors again. */
#define ENDING_GAP_A40_SIZE         0xc8
#define ENDING_BUFFER_SIZE          0x17a8
#define ENDING_STILL_SECTOR         DW2_SECTOR(0xea12)
#define ENDING_LOGO_SECTOR_LEFT     DW2_SECTOR(0xe5d6)
#define ENDING_LOGO_SECTOR_RIGHT    DW2_SECTOR(0xe6a9)
#elif DW2_REGION >= DW2_REGION_US
/* SLUS_200.79: the still slots start 4 bytes earlier, the message buffer holds 6056 bytes of
   English text (word wrapped), and the logo and still files sit at other disc sectors. */
#define ENDING_GAP_A40_SIZE         0xc8
#define ENDING_BUFFER_SIZE          0x17a8
#define ENDING_STILL_SECTOR         0xf1c9
#define ENDING_LOGO_SECTOR_LEFT     0xed6d
#define ENDING_LOGO_SECTOR_RIGHT    0xee40
#else
#define ENDING_GAP_A40_SIZE         0xcc
#define ENDING_BUFFER_SIZE          0x1d8
#define ENDING_STILL_SECTOR         0xf26a
#define ENDING_LOGO_SECTOR_LEFT     0xee4f
#define ENDING_LOGO_SECTOR_RIGHT    0xef22
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct sceVif1Packet { unsigned int *pBase; unsigned int *pCur; unsigned int pad[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } sceVif1Packet;
#else
typedef struct sceVif1Packet { unsigned int *pBase; unsigned int *pCur; unsigned int pad[6]; } sceVif1Packet;
#endif
typedef unsigned int u_long128 __attribute__((mode(TI)));

/* Koei logo packets, double buffered by frame. */
typedef struct KLPacket {
    u_long128 logo[2][10];
    u_long128 back[2][10];
    u_long128 tile[2][2][9];
} KLPacket;

extern sceVif1Packet gVif1Packet[];
extern KLPacket *klp;
void sceVif1PkRef(sceVif1Packet *packet, void *address, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag);


typedef unsigned long long u64;

/* GS sprite vertex (RGBAQ, UV, XYZ2). */
typedef struct StillVertex {
    u64 color;
    unsigned short u, v;
    int uvpad;
    unsigned short x, y;
    unsigned int z;
} StillVertex;

/* One textured strip packet (0x90 bytes). */
typedef struct StillBody {
    u64 texture, primitive;
    StillVertex vertex[4];
} StillBody;

typedef struct StillPacket {
    unsigned int header[4];
    u64 tag[2];
    StillBody body;         /* 0x20 */
} StillPacket;

/* Still picture fade/move animation (0x28 bytes). */
typedef struct StillAnim {
    int active;
    int pad4;
    int x0, y0, x1, y1;     /* 0x08 */
    int pad18[2];
    int duration;           /* 0x20 */
    int time;               /* 0x24 */
} StillAnim;

/* Ending work area. */
typedef struct EndingWork {
    char prefix[0x140];
    StillPacket packet[2][8];       /* 0x140 */
    char gapa40[ENDING_GAP_A40_SIZE];
    void *still_data[8];            /* 0xb0c, US 0xb08 */
#if DW2_REGION < DW2_REGION_US
    int padb2c;
#endif
    u64 texture[8];                 /* 0xb30, US 0xb28 */
    StillAnim anim[8];              /* 0xb70, US 0xb68 */
    char *text, *cursor;            /* 0xcb0, US 0xca8 */
    char buffer[ENDING_BUFFER_SIZE];    /* 0xcb8, US 0xcb0 */
    int character, leader;          /* 0xe90, US 0x2458 */
    unsigned kingdom, kills;        /* 0xe98, US 0x2460 */
    int officer_score[5];           /* 0xea0, US 0x2468 */
    int flag[7];                    /* 0xeb4, US 0x247c */
    int score;                      /* 0xed0, US 0x2498 */
} EndingWork;

extern EndingWork *ecp;
extern int still_wxy[][2];
extern u64 VGT_TAG[2];
extern volatile int gScreenX, gScreenY, gResV_div;
extern int Kajyuu(int from, int rest, int to, int done);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: no VIF quadword or GIF tag (the stills' recorder reads the sprite's words) */
static __inline__ void still_init_packet(StillPacket *packet)
{
    (void)packet;
}
#else
static __inline__ void still_init_packet(StillPacket *packet)
{
    packet->header[0] = 0x11000000;
    packet->header[1] = 0;
    packet->header[2] = 0;
    packet->header[3] = 0x50000008;
    packet->tag[0] = VGT_TAG[0];
    packet->tag[1] = VGT_TAG[1];
}
#endif

static __inline__ void still_uv(StillBody *p, int width, int height)
{
    int u = width << 4, v = height << 4;

    p->vertex[0].u = 0;
    p->vertex[0].v = 0;
    p->vertex[1].u = u;
    p->vertex[1].v = 0;
    p->vertex[2].u = 0;
    p->vertex[2].v = v;
    p->vertex[3].u = u;
    p->vertex[3].v = v;
}

static __inline__ void still_color(StillBody *p, u64 color)
{
    p->vertex[0].color = color;
    p->vertex[1].color = color;
    p->vertex[2].color = color;
    p->vertex[3].color = color;
}

static __inline__ void still_coordinates(StillBody *p, int x, int y, int width, int height)
{
    int x1 = (x + width) << 4, y1 = (y + height) << 4;

    x <<= 4;
    y <<= 4;
    p->vertex[0].x = x;
    p->vertex[0].y = y;
    p->vertex[0].z = 65535;
    p->vertex[1].x = x1;
    p->vertex[1].y = y;
    p->vertex[1].z = 65535;
    p->vertex[2].x = x;
    p->vertex[2].y = y1;
    p->vertex[2].z = 65535;
    p->vertex[3].x = x1;
    p->vertex[3].y = y1;
    p->vertex[3].z = 65535;
}

extern char *strcat(char *, const char *);
extern char *strcpy(char *, const char *);
extern unsigned pline[3][16];

/* Append a full-width message, wrapping at 20 columns; returns the number of lines started. */
static __inline__ unsigned append_message(char *dest, const char *source)
{
    unsigned col, lines, i;
    char *end = dest;

    while (*end)
        end++;
    dest = end;
    col = 0;
    lines = 0;
    for (i = 0; i < 462; i++) {
        if (col >= 20) {
            *dest = '\n';
            col = 0;
            dest++;
            if (*source == '\n')
                source++;
        } else {
            if (col == 0)
                lines++;
            if (!*source)
                break;
            if (*source == '\n') {
                col = 0;
                *dest = *source++;
            } else {
                *dest++ = *source++;
                *dest = *source++;
                col++;
            }
            dest++;
        }
    }
    *dest = 0;
    return lines;
}

#define ending_minimum(a, b) ((a) < (b) ? (a) : (b))

#if DW2_REGION >= DW2_REGION_US
extern int tango_tani_kaigyou(int x, int width, const char *text);
extern int mojidumewx(int c);

/* US: append an English message, word wrapping at 520 pixels (leading spaces of a line dropped);
   returns the number of lines started. */
static __inline__ unsigned append_message_us(char *dest, const char *source)
{
    unsigned lines, i;
    int col;

    while (*dest)
        dest++;
    col = 0;
    lines = 0;
    for (i = 0; i < 6050; i++) {
        if (col == 0 && *source == ' ')
            source++;
        if (tango_tani_kaigyou(col, 520, source)) {
            *dest = '\n';
            col = 0;
            dest++;
            if (*source == '\n')
                source++;
        } else {
            if (col == 0)
                lines++;
            if (!*source)
                break;
            if (*source == '\n') {
                *dest = *source;
                col = 0;
                source++;
            } else {
                col += mojidumewx(*source);
                *dest = *source++;
            }
            dest++;
        }
    }
    *dest = 0;
    return lines;
}

#define ending_clamp(a, b) ((a) > (b) ? (b) : (a))
#endif

static __inline__ void pad_lines(char *dest, unsigned count)
{
    unsigned i;

    for (i = 0; i < count; i++)
        strcat(dest, "\n");
}

#endif
