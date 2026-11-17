typedef unsigned long long u64;
typedef struct SpAnim {int active,mode,from_x,to_x,from_y,to_y,pad18,step,time,counter;} SpAnim;
typedef struct SeatContext {
    char pad0[0x12e10]; unsigned int back_color;
    char pad1[0x12e40-0x12e14];
    struct {int used,unk4,unk8,color;} seat[4];
    char pad2[0x17620-0x12e80]; unsigned int seat_count; SpAnim seat_animation[4];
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
typedef struct Packet { u64 data[42]; } Packet;
extern Packet *SeatspSelect(unsigned int, unsigned int);
extern u64 KGR_TAG[2];
extern void KPutsSeatColor(unsigned int, int);
static inline void SetSeatRectangle(SeatPacket *packet,int left,int top,int right,int bottom)
{
    packet->vertex[0].x=left<<4;
    packet->vertex[0].y=top<<4;
    packet->vertex[0].z=0xffff;
    packet->vertex[1].x=right<<4;
    packet->vertex[1].y=top<<4;
    packet->vertex[1].z=0xffff;
    packet->vertex[2].x=left<<4;
    packet->vertex[2].y=bottom<<4;
    packet->vertex[2].z=0xffff;
    packet->vertex[3].x=right<<4;
    packet->vertex[3].y=bottom<<4;
    packet->vertex[3].z=0xffff;
}
int KPutsSeatSub(int id,int x,int y,int width,int height,int time)
{
    int is_new,i,used;
    int inner_height;
    SeatBand *band;
    if((unsigned int)id>=4) return 0;
    used=kc.seat[id].used;
    is_new=used==0;
    if(used==0 && kc.seat_count>=4) return 0;
    band = (SeatBand *)SeatspSelect(!is_new, id);
    inner_height=height-6;
    kc.seat[id].used=1;
    for (i = 0; i < 3; i++, band++) {
        SeatHeader *header = &band->header;
        SeatPacket *packet = &band->body;
        int left,top,upper,lower;
        header->tag[0]=KGR_TAG[0];
        left=gScreenX+x; top=gScreenY+y;
        header->tag[1]=KGR_TAG[1];
        header->dma[0]=0x11000000;
        header->dma[1]=0;
        header->dma[2]=0;
        header->dma[3]=0x50000006;
        packet->prim=0x34c;
        switch(i) {
        case 0:SetSeatRectangle(packet,left,top,left+width,top+6);break;
        case 1: upper=top+6; lower=top+inner_height; goto lower_band;
        case 2: upper=top+inner_height; lower=top+height;
        lower_band: SetSeatRectangle(packet,left,upper,left+width,lower);break;
        }
    }
    KPutsSeatColor(id,kc.back_color);
    if(is_new==1 && time) {
        SpAnim *p=&kc.seat_animation[kc.seat_count];
        p->to_x=48;
        p->time=time;
        p->counter=0;
        p->active=is_new;
        p->mode=0;
        p->from_x=0;
        p->from_y=0;
    }
    if(!is_new) kc.seat_animation[id].active=0;
    kc.seat_count+=is_new;
    return id;
}
