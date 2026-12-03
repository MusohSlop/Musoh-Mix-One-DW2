typedef unsigned long long u64;

typedef struct {
    int active, mode;
    int from_alpha, to_alpha;
    int clear_on_finish;
    int reserved[3];
    int time, counter;
} SeatFade;

#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
#define SC_BACK_COLOR KCO(0x2720c)   /* kc.back_color */
#define SC_SEAT       KCO(0x27228)   /* kc.seat */
#define SC_SEAT_COUNT KCO(0x2caf8)
#else
#define SC_BACK_COLOR 0x12e10
#define SC_SEAT       0x12e40
#define SC_SEAT_COUNT 0x17620
#endif
typedef struct SeatContext {
    char pad0[SC_BACK_COLOR]; unsigned int back_color;
    char pad1[SC_SEAT-(SC_BACK_COLOR+4)];
    struct {int used,unk4,unk8,color;} seat[4];
    char pad2[SC_SEAT_COUNT - (SC_SEAT+0x40)];
    unsigned int seat_count;
    SeatFade seat_fade[4];
} SeatContext;
extern SeatContext kc;
extern volatile int gScreenX,gScreenY;
typedef struct SeatVertex { u64 color; unsigned short x,y; unsigned int z; } SeatVertex;
typedef struct SeatPacket { u64 prim; SeatVertex vertex[4]; u64 tail; } SeatPacket;
typedef struct SeatHeader {unsigned int dma[4];u64 tag[2];} SeatHeader;
typedef struct SeatBand {
    SeatHeader header;
    SeatPacket body;
} SeatBand;
/* SeatspSelect returns one packet containing three 112-byte bands. */
typedef struct Packet { SeatBand band[3]; } Packet;
extern Packet *SeatspSelect(unsigned int, unsigned int);
extern u64 KGR_TAG[2];
extern void KPutsSeatColor(unsigned int, int);
/* Four GS subpixel corners of one band. Each switch arm expands its own copy. */
#define SEAT_RECT(packet, left, top, right, bottom) \
{ \
    unsigned int left_gs = (left) << 4, top_gs = (top) << 4; \
    unsigned int right_gs = (right) << 4, bottom_gs = (bottom) << 4; \
    (packet)->vertex[0].x = left_gs; \
    (packet)->vertex[0].y = top_gs; \
    (packet)->vertex[0].z = 0xffff; \
    (packet)->vertex[1].x = right_gs; \
    (packet)->vertex[1].y = top_gs; \
    (packet)->vertex[1].z = 0xffff; \
    (packet)->vertex[2].x = left_gs; \
    (packet)->vertex[2].y = bottom_gs; \
    (packet)->vertex[2].z = 0xffff; \
    (packet)->vertex[3].x = right_gs; \
    (packet)->vertex[3].y = bottom_gs; \
    (packet)->vertex[3].z = 0xffff; \
}

static inline void SetSeatFadeIn(SeatFade *p, int time, int active)
{
    p->active = active;
    p->mode = 0;
    p->from_alpha = 0;
    p->to_alpha = 48;
    p->time = time;
    p->clear_on_finish = 0;
    p->counter = 0;
}

int KPutsSeatSub(int id,int x,int y,int width,int height,int time)
{
    int is_new,i,used;
    int inner_height;
    int upper_width, lower_start;
    SeatBand *band;
    if((unsigned int)id>=4) return 0;
    used=kc.seat[id].used;
    is_new=used==0;
    if(used==0 && kc.seat_count>=4) return 0;
    band = SeatspSelect(!is_new, id)->band;
    upper_width = width;
    inner_height=height-6;
    kc.seat[id].used=1;
    lower_start = inner_height;
    for (i = 0; i < 3; i++, band++) {
        SeatHeader *header = &band->header;
        SeatPacket *packet = &band->body;
        int left,top;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (KPutsVifTrans's recorder reads the band's PRIM and vertices) */
        left=gScreenX+x;
        top=gScreenY+y;
#else
        header->dma[0]=0x11000000;
        left=gScreenX+x;
        header->tag[0]=KGR_TAG[0];
        header->dma[1]=0;
        header->tag[1]=KGR_TAG[1];
        header->dma[2]=0;
        top=gScreenY+y;
        header->dma[3]=0x50000006;
#endif
        packet->prim=0x34c;
        switch (i) {
        case 0:
            SEAT_RECT(packet, left, top, left + upper_width, top + 6);
            break;
        case 1:
            SEAT_RECT(packet, left, top + 6, left + width, top + inner_height);
            break;
        case 2:
            SEAT_RECT(packet, left, top + lower_start, left + width, top + height);
            break;
        }
    }
    KPutsSeatColor(id,kc.back_color);
    if (is_new == 1 && time) {
        SeatFade *fade = &kc.seat_fade[kc.seat_count];

        SetSeatFadeIn(fade, time, is_new);
    }
    if (!is_new)
        kc.seat_fade[id].active = 0;
    kc.seat_count += is_new;
    return id;
}
