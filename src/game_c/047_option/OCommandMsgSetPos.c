struct Node83 {unsigned char pad0[8];int index;unsigned char pad1[80];struct Node83 *next;};
struct Vertex83 {unsigned char pad[16];unsigned short x,y;unsigned z;};
struct Sprite83 {unsigned char pad[16];struct Vertex83 vertex[4];};
struct FontPacket83 {unsigned char pad[32];struct Sprite83 sprite;};
struct Frame83 {struct FontPacket83 packet[754];};
struct Entry83 {int active;struct Node83 *head;};
struct Option83 {unsigned char pad[0x140];struct Frame83 frame[2];unsigned char gap[0x38eec-0x140-2*0x1a820];struct Entry83 lists[173];};
extern struct Option83 *ocp;
extern unsigned OFontSize[3];
extern volatile int gScreenX,gScreenY,gResV_div;
static __inline__ void SetSpritePos(struct Sprite83 *s,int x,int y,int width,int height,int z) {
 int x0=gScreenX+x,x1=x0+width,y0=gScreenY+y/gResV_div,y1=y0+height/gResV_div;
 s->vertex[0].x=x0<<4;s->vertex[0].y=y0<<4;s->vertex[0].z=z;
 s->vertex[1].x=x1<<4;s->vertex[1].y=y0<<4;s->vertex[1].z=z;
 s->vertex[2].x=x0<<4;s->vertex[2].y=y1<<4;s->vertex[2].z=z;
 s->vertex[3].x=x1<<4;s->vertex[3].y=y1<<4;s->vertex[3].z=z;
}

void OCommandMsgSetPos(int frame,int index,int startx,int starty,int fontindex)
{
    if (index < 173) {
        struct Node83 *p = ocp->lists[index].head;
        unsigned *font = &OFontSize[fontindex];
        int count = 0;
        int is_special = index == 102;

        if (p) {
            struct Frame83 *base = &ocp->frame[frame];
            do {
                struct Sprite83 *s = &base->packet[p->index].sprite;
                int width, height, y;
                int small = 0;

                if (is_special) {
                    small = 1;
                    if (count < 11)
                        small = 0;
                }
                if (small) {
                    width = *font >> 1;
                    height = width;
                    y = starty + width;
                } else {
                    width = *font;
                    height = width;
                    y = starty;
                }
                SetSpritePos(s, startx, y, width, height, 65535);
                startx += width;
                count++;
                p = p->next;
            } while (p);
        }
    }
}
