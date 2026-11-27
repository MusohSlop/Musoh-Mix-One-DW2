#define OC_REGION_ONLY
#include "047_option.h"
typedef struct Message96 {int active,style,packet;int fade[10],move[10];struct Message96 *next;} Message96;
typedef struct Packet96 {char bytes[0x90];} Packet96;
typedef struct List96 {int flags;Message96 *head;} List96;
typedef struct Option96 {char header[0x140];Packet96 packet[2][OC_PACKETS];char gap[0x3d6c + OC_GROW];List96 list[173];Message96 pool[OC_PACKETS];} Option96;
extern Option96 *ocp;
extern unsigned int OFontSize[3];
extern unsigned char ToUpper(unsigned char);
extern int OMakeMsgVifgt(int,Packet96*,unsigned int,int,int,int);
static __inline__ Message96 *GetMessage(unsigned int preset)
{
 unsigned int begin=0,end=0,i;
 Message96 *message;
 if(preset<96)return &ocp->pool[preset];
 if(preset-96<OC_POOL_SPLIT-96) {begin=96;end=OC_POOL_SPLIT;}
 else if(preset-OC_POOL_SPLIT<OC_PACKETS-OC_POOL_SPLIT) {begin=OC_POOL_SPLIT;end=OC_PACKETS;}
 message=&ocp->pool[begin];
 for(i=begin;i<end;i++,message++)if(!message->active)return message;
 return &ocp->pool[begin];
}
void OMsg2Vifgt(int frame,char *text,int font_size,int font,int x,int y,int flags,int style,int id,unsigned int preset)
{
 Message96 *message,*last;
 List96 *list;int created,curx;
 if(id>=173||!text)return;
 list=&ocp->list[id];
 message=GetMessage(preset);last=message;curx=x;created=0;
 while(*text) {
  unsigned int size;
  int draw_font,draw_y;
  int character=ToUpper((unsigned char)*text);
  draw_font=font;draw_y=y;
  size=OFontSize[font_size];
  if(draw_font==2)switch(character) {
   case 0x28:size>>=1;character=0x21;draw_font=0;draw_y=y+size;break;
   case 0x23:size>>=1;character=0x50;draw_font=0;draw_y=y+size;break;
   case 0x24:size>>=1;character=0x53;draw_font=0;draw_y=y+size;break;
   case 0x26:size>>=1;character=0x32;draw_font=0;draw_y=y+size;break;
   case 0x29:size>>=1;character=0x3f;draw_font=0;draw_y=y+size;break;
  }
  if(OMakeMsgVifgt(character,&ocp->packet[frame][message->packet],size,draw_font,curx,draw_y)) {
   if(!created) {list->flags=flags;created=1;list->head=message;}
   message->active=1;message->style=style;
   message->next=GetMessage(preset);
   last=message;message=message->next;
   curx+=size;
  }
  text++;
 }
 last->next=0;
}
