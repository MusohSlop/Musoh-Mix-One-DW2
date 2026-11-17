/* Option background DMA packets. Screen dimensions/resolution are volatile in
   the shared system declarations; each indexed switch owns a complete 96-entry table. */
typedef unsigned long long u64;
typedef unsigned short u16;
typedef struct Vertex{u64 color;u16 u,v;unsigned pad;u16 x,y;unsigned z;} Vertex;
typedef struct Quad{u64 texture,primitive;Vertex v[4];} Quad;
typedef struct Packet{unsigned header[4];u64 tag[2];Quad quad;} Packet;
typedef struct OptionAnimation {
    int active, type, data[8];
} OptionAnimation;

typedef struct OptionMessage {
    int active, style, packet;
    OptionAnimation animation[2];
    struct OptionMessage *next;
} OptionMessage;

typedef struct OptionMessageList {
    int flags;
    OptionMessage *head;
} OptionMessageList;

typedef struct Option {
    char prefix[0x140];
    Packet packet[2][754];
    char gap[0x3d6c];
    OptionMessageList list[173];
    OptionMessage pool[754];
} Option;

typedef struct Image {int prim0, prim1, value[9];} Image;

extern Option *ocp;
extern Image oid[96];
extern u64 VGT_TAG[2];
extern volatile int gScreenX, gScreenY, gResV_div;
extern struct {char prefix[0x1e34]; int edit[24];} gstatus;
extern int oped_char2modelno[28];
extern u64 OTexGet(int id, int font);

static inline void InitDesc(int id, int flags, int style)
{
    OptionMessage *message = &ocp->pool[id];

    ocp->list[id].flags = flags;
    ocp->list[id].head = message;
    message->style = style;
    message->next = 0;
    message->active = 1;
}

static inline void RGB(Vertex *v,int r,int g,int b){v->color=(u64)r|((u64)g<<8)|((u64)b<<16)|((u64)128<<24)|((u64)1<<32);}
static inline void SetColors(Quad*q,int r,int g,int b){RGB(&q->v[0],r,g,b);RGB(&q->v[1],r,g,b);RGB(&q->v[2],r,g,b);RGB(&q->v[3],r,g,b);}
static inline void XY(Vertex*v,int y,int x){v->z=0;v->x=x<<4;v->y=y<<4;}
static inline void UV(Quad*q,int x,int y,int w,int h){q->v[0].u=x<<4;q->v[0].v=y<<4;q->v[1].u=(x+w)<<4;q->v[1].v=y<<4;q->v[2].u=x<<4;q->v[2].v=(y+h)<<4;q->v[3].u=(x+w)<<4;q->v[3].v=(y+h)<<4;}
static inline Packet *GetPacket(int frame,int index){return (Packet*)((char*)ocp+(frame*0x1a820+0x140))+index;}
void OBackMake(int id){
 Packet*p;Quad*q;Image*im;
 if(id<15){if(id<3){if(id>=0){if(id<2)InitDesc(id,1,1);else InitDesc(id,0,2);}}else InitDesc(id,0,1);}
 else if(id<96)InitDesc(id,0,2);
 p=GetPacket(0,ocp->list[id].head->packet);q=&p->quad;
 p->tag[0]=VGT_TAG[0];p->header[1]=0;p->header[2]=0;p->header[0]=0x11000000;p->header[3]=0x50000008;p->tag[1]=VGT_TAG[1];
 q->texture=OTexGet(id,2);im=&oid[id];q->primitive=(((u64)im->prim0<<4)|512)|(((u64)im->prim1<<6)|12)|256;
 switch(id){
case 0:case 1:case 2:case 6:case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 39:case 40:case 41:case 42:case 43:case 44:case 45:case 46:case 47:case 48:case 49:case 50:case 51:case 52:case 53:case 54:case 55:case 56:case 57:case 58:case 59:case 60:case 61:case 62:case 63:case 64:case 65:case 66:case 67:case 68:case 69:case 70:case 71:case 72:case 73:case 74:case 75:case 76:case 77:case 78:case 79:case 80:case 81:case 82:case 83:case 84:case 85:case 86:case 87:case 88:case 89:case 90:case 91:case 92:case 93:case 94:case 95:SetColors(q,im->value[0],im->value[0],im->value[0]);break;
default:SetColors(q,im->value[0],im->value[0],im->value[0]);break;
case 3:case 4:case 5:SetColors(q,im->value[0],im->value[1],im->value[2]);break;
case 14:case 15:case 16:case 17:case 18:case 19:case 20:case 21:case 22:case 23:case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 31:case 32:case 33:case 34:case 35:case 36:case 37:case 38:SetColors(q,im->value[5],im->value[6],im->value[7]);break;
}
 if(id>=3&&id<6){
  XY(&q->v[0],gScreenY+im->value[4]/gResV_div,gScreenX+im->value[3]);
  XY(&q->v[1],gScreenY+im->value[6]/gResV_div,gScreenX+im->value[5]);
  XY(&q->v[2],gScreenY+im->value[6]/gResV_div,gScreenX+im->value[3]);
  XY(&q->v[3],gScreenY+im->value[8]/gResV_div,gScreenX+im->value[5]);
 }else{int x=gScreenX+im->value[1],y=gScreenY+im->value[2]/gResV_div,w=im->value[3],h=im->value[4]/gResV_div;
  q->v[0].z=0;q->v[1].z=0;q->v[2].z=0;
  q->v[3].x=q->v[1].x=(x+w)<<4;q->v[3].z=0;q->v[2].x=q->v[0].x=x<<4;q->v[1].y=q->v[0].y=y<<4;q->v[3].y=q->v[2].y=(y+h)<<4;
 }
 switch(id){
case 0:case 1:case 2:case 6:case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 39:case 43:case 44:case 45:case 46:case 47:case 48:case 49:case 50:case 51:case 52:case 53:case 54:case 55:case 56:case 57:case 58:case 59:case 60:case 61:case 62:case 63:case 64:case 65:case 66:case 67:case 68:case 69:case 70:case 71:UV(q,im->value[5],im->value[6],im->value[7],im->value[8]);break;
default:UV(q,im->value[5],im->value[6],im->value[7],im->value[8]);break;
case 3:case 4:case 5:case 14:case 15:case 16:case 17:case 18:case 19:case 20:case 21:case 22:case 23:case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 31:case 32:case 33:case 34:case 35:case 36:case 37:case 38:UV(q,0,0,16,16);break;
case 40:UV(q,im->value[5]+im->value[7],im->value[6],-im->value[7],im->value[8]);break;
case 41:UV(q,im->value[5],im->value[6]+im->value[8],im->value[7],-im->value[8]);break;
case 42:UV(q,im->value[5]+im->value[7],im->value[6]+im->value[8],-im->value[7],-im->value[8]);break;
case 72:case 73:case 74:case 75:case 76:case 77:case 78:case 79:
case 80:case 81:case 82:case 83:case 84:case 85:case 86:case 87:
case 88:case 89:case 90:case 91:case 92:case 93:case 94:case 95: {
    int model = gstatus.edit[id - 72];
    int portrait;

    for (portrait = 0; portrait < 28; portrait++) {
        if (model == oped_char2modelno[portrait])
            break;
    }
    if (portrait == 28)
        portrait = 0;
    im = &oid[portrait + 44];
    UV(q, im->value[5], im->value[6], im->value[7], im->value[8]);
    break;
}
}
}
