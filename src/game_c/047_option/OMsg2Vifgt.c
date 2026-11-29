#define OC_REGION_ONLY
#include "047_option.h"
typedef struct Message96 {int active,style,packet;int fade[10],move[10];struct Message96 *next;} Message96;
typedef struct Packet96 {char bytes[0x90];} Packet96;
typedef struct List96 {int flags;Message96 *head;} List96;
typedef struct Option96 {char header[0x140];Packet96 packet[2][OC_PACKETS];char gap[0x3d6c + OC_GROW];List96 list[OC_LISTS];Message96 pool[OC_PACKETS];} Option96;
extern Option96 *ocp;
extern unsigned int OFontSize[3];
extern unsigned char ToUpper(unsigned char);
#if DW2_REGION >= DW2_REGION_EU
/* EU: the glyph builder is OMakeMsgVifgt2 (EU-only, new row 0x277a98) with a separate glyph height */
extern int OMakeMsgVifgt2(int,Packet96*,unsigned int,unsigned int,int,int,int);
#else
extern int OMakeMsgVifgt(int,Packet96*,unsigned int,int,int,int);
#endif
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
 if(id>=OC_LISTS||!text)return;
 list=&ocp->list[id];
 message=GetMessage(preset);last=message;curx=x;created=0;
 while(*text) {
  unsigned int size;
#if DW2_REGION >= DW2_REGION_EU
  unsigned int height;
#endif
  int draw_font,draw_y;
  int character=ToUpper((unsigned char)*text);
  draw_font=font;draw_y=y;
#if DW2_REGION >= DW2_REGION_FR
  size=OFontSize[font_size]*24>>5;   /* FR/DE: glyphs 24/32 of the font size wide */
  height=OFontSize[font_size];
#else
  size=OFontSize[font_size];
#endif
#if DW2_REGION >= DW2_REGION_EU
#if DW2_REGION < DW2_REGION_FR
  height=size;
#endif
  if(draw_font==2)switch(character) {
   case 0x28:height>>=1;character=0x21;size>>=1;draw_font=0;draw_y=y+height;break;
   case 0x23:height>>=1;character=0x50;size>>=1;draw_font=0;draw_y=y+height;break;
   case 0x24:height>>=1;character=0x53;size>>=1;draw_font=0;draw_y=y+height;break;
   case 0x26:height>>=1;character=0x32;size>>=1;draw_font=0;draw_y=y+height;break;
   case 0x29:height>>=1;character=0x3f;size>>=1;draw_font=0;draw_y=y+height;break;
  }
  if(OMakeMsgVifgt2(character,&ocp->packet[frame][message->packet],size,height,draw_font,curx,draw_y)) {
#else
  if(draw_font==2)switch(character) {
   case 0x28:size>>=1;character=0x21;draw_font=0;draw_y=y+size;break;
   case 0x23:size>>=1;character=0x50;draw_font=0;draw_y=y+size;break;
   case 0x24:size>>=1;character=0x53;draw_font=0;draw_y=y+size;break;
   case 0x26:size>>=1;character=0x32;draw_font=0;draw_y=y+size;break;
   case 0x29:size>>=1;character=0x3f;draw_font=0;draw_y=y+size;break;
  }
  if(OMakeMsgVifgt(character,&ocp->packet[frame][message->packet],size,draw_font,curx,draw_y)) {
#endif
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
