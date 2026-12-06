#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
typedef struct Animation92 {int enabled,type,x0,y0,x1,y1,half,pad,duration,time;} Animation92;
typedef struct Message92 {int pad[2],packet;Animation92 fade,move;struct Message92 *next;} Message92;
typedef struct Packet92 {char pad[8];u64 alpha;char gap[16];unsigned short x,y;} Packet92;
typedef struct FullPacket92 {char pad[0x20];Packet92 data;char tail[0x48];} FullPacket92;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC, 64-bit: a list entry is {int flags; message *head} at 16 bytes (047_option.h); this view's entries, which
   start one word in ({head, the next entry's flags}), are taken whole */
typedef struct Option92 {char header[0x140];FullPacket92 packet[2][OC_PACKETS];char gap[0x3d6c + OC_GROW];struct {int other;Message92 *head;} message[OC_LISTS];} Option92;
#else
typedef struct Option92 {char header[0x140];FullPacket92 packet[2][OC_PACKETS];char gap[0x3d70 + OC_GROW];struct {Message92 *head;int other;} message[OC_LISTS];} Option92;
#endif
extern Option92 *ocp;
extern unsigned int OFontSize[3];
extern int gScreenX,gScreenY,gResV_div;
void OCommandMsgSetAnime(int frame,int id,int type,int x0,int y0,int x1,int y1)
{
 Message92 *message;
 Animation92 *anime;
 int count,offset0,offset1,small;
 Option92 *base;
 if(id>=OC_LISTS)return;
 message=ocp->message[id].head;
 base=ocp;
#if DW2_REGION >= DW2_REGION_EU
 count=0;offset1=0;offset0=0;small=0;   /* Europe: no half-size glyph run in message 102 */
#else
 count=0;offset1=0;small=id==102;offset0=0;
#endif
 while(message) {
  Packet92 *packet=&base->packet[frame][message->packet].data;
  int start_y,end_y;
  switch(type) {
  case 1:case 2: {
   if(id==x0)return;
   anime=&message->fade;
   anime->enabled=1;
   anime->x0=type==1?128:0;
   anime->y0=type==1?0:128;
   anime->x1=packet->alpha&2047;
   anime->duration=OC_FR(16);anime->type=type;anime->time=0;
   break;}
  case 3:case 4: {
   message->fade.enabled=0;
   anime=&message->move;
#if DW2_REGION >= DW2_REGION_FR
   anime->half=small&&count>=13;
#else
   anime->half=small&&count>=11;
#endif
   if(anime->half) {start_y=y0+(type==3?16:10);end_y=y1+(type==3?10:16);}
   else {start_y=y0;end_y=y1;}
   anime->enabled=1;
   anime->x0=x0+offset0;anime->y0=start_y;
   anime->x1=x1+offset1;anime->y1=end_y;
   anime->duration=OC_FR(16);anime->type=type;anime->time=0;
#if DW2_REGION >= DW2_REGION_FR
   /* FR/DE: the glyphs advance at 24/32 of the font size */
   if(anime->half) {offset0+=OFontSize[type==3?2:1]*24>>6;offset1+=OFontSize[type==3?1:2]*24>>6;}
   else {offset0+=OFontSize[type==3?2:1]*24>>5;offset1+=OFontSize[type==3?1:2]*24>>5;}
#else
   if(anime->half) {offset0+=OFontSize[type==3?2:1]>>1;offset1+=OFontSize[type==3?1:2]>>1;}
   else {offset0+=OFontSize[type==3?2:1];offset1+=OFontSize[type==3?1:2];}
#endif
   count++;break;}
  case 5: {
   anime=&message->move;
   anime->enabled=1;anime->type=type;
   anime->x0=x0==65535?(packet->x>>4)-gScreenX:x0;
   anime->y0=y0==65535?((packet->y>>4)-gScreenY)*gResV_div:y0;
   anime->x1=x0==65535?anime->x0+x1:x1;
   anime->y1=y0==65535?anime->y0+y1:y1;
   anime->duration=OC_FR(16);anime->time=0;break;}
  }
  message=message->next;
 }
}
