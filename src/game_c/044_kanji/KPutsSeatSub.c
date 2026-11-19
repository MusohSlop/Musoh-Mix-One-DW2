typedef unsigned long long u64;

typedef struct {
    int active, mode;
    int from_alpha, to_alpha;
    int clear_on_finish;
    int reserved[3];
    int time, counter;
} SeatFade;

typedef struct SeatContext {
    char pad0[0x12e10]; unsigned int back_color;
    char pad1[0x12e40-0x12e14];
    struct {int used,unk4,unk8,color;} seat[4];
    char pad2[0x17620 - 0x12e80];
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
static inline void SetSeatTopBand(SeatPacket *packet,int left,int top,int right,int bottom)
{
    unsigned int right_gs = (unsigned int)right << 4;
    unsigned int left_gs = (unsigned int)left << 4;
    unsigned int bottom_gs = (unsigned int)bottom << 4;
    unsigned int top_gs = (unsigned int)top << 4;
    packet->vertex[1].y=top_gs;
    packet->vertex[1].x=right_gs;
    packet->vertex[0].x=left_gs;
    packet->vertex[0].z=0xffff;
    packet->vertex[1].z=0xffff;
    packet->vertex[2].y=bottom_gs;
    packet->vertex[2].z=0xffff;
    packet->vertex[0].y=top_gs;
    packet->vertex[3].y=bottom_gs;
    packet->vertex[3].z=0xffff;
    packet->vertex[2].x=left_gs;
    packet->vertex[3].x=right_gs;
}

static inline void SetSeatRectangle(SeatPacket *packet,int left,int top,int right,int bottom)
{
    unsigned int top_gs = (unsigned int)top << 4;
    unsigned int right_gs = (unsigned int)right << 4;
    unsigned int bottom_gs = (unsigned int)bottom << 4;
    unsigned int left_gs = (unsigned int)left << 4;
    packet->vertex[0].y=top_gs;
    packet->vertex[0].z=0xffff;
    packet->vertex[1].x=right_gs;
    packet->vertex[2].x=left_gs;
    packet->vertex[1].z=0xffff;
    packet->vertex[3].y=bottom_gs;
    packet->vertex[1].y=top_gs;
    packet->vertex[3].x=right_gs;
    packet->vertex[2].z=0xffff;
    packet->vertex[2].y=bottom_gs;
    packet->vertex[0].x=left_gs;
    packet->vertex[3].z=0xffff;
}
static inline void SetSeatFadeIn(SeatFade *p, int time, int active)
{
    p->active = active;
    p->mode = 0;
    p->from_alpha = 0;
    p->clear_on_finish = 0;
    p->to_alpha = 48;
    p->time = time;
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
    inner_height=height-6;
    kc.seat[id].used=1;
    upper_width = width;
    lower_start = inner_height;
    for (i = 0; i < 3; i++, band++) {
        SeatPacket *packet = &band->body;
        SeatHeader *header = &band->header;
        int left,top,upper,lower,right;
        header->tag[0]=KGR_TAG[0];
        header->tag[1]=KGR_TAG[1];
        header->dma[0]=0x11000000;
        header->dma[1]=0;
        left=gScreenX+x;
        top=gScreenY+y;
        header->dma[2]=0;
        header->dma[3]=0x50000006;
        packet->prim=0x34c;
        switch (i) {
        case 0:
            right = left + upper_width;
            SetSeatTopBand(packet, left, top, right, top + 6);
            break;
        case 1:
            right = left + width;
            upper = top + 6;
            lower = top + inner_height;
            goto lower_band;
        case 2:
            right = left + width;
            upper = top + lower_start;
            lower = top + height;
        lower_band:
            SetSeatRectangle(packet, left, upper, right, lower);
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
