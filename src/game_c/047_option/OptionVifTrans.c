#define OC_REGION_ONLY
#include "047_option.h"
typedef struct Message97 {int active,style,packet;int fade[10],move[10];struct Message97 *next;} Message97;
typedef struct Packet97 {char bytes[0x90];} Packet97;
typedef struct Extra97 {char bytes[0x80];} Extra97;
typedef struct List97 {int flags;Message97 *head;} List97;
typedef struct Option97 {char header[2][0xa0];Packet97 packet[2][OC_PACKETS];Extra97 extra[2][24];char gap[0x256c + OC_GROW];List97 list[OC_LISTS];Message97 pool[OC_PACKETS];int visible[24];} Option97;
extern Option97 *ocp;
extern char gVif1Packet[2][32];
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void OptionVifTrans(int frame)
{
 void *first=&ocp->header[0],*second=&ocp->header[1];
 void *packet=gVif1Packet[frame];
 unsigned int style,state=65535,j;
 int i;List97 *list;Message97 *message;
#if DW2_PLATFORM == DW2_PLATFORM_PC
 {extern void PcOptionDraw(void);PcOptionDraw();}       /* port/include/pc_option_rows.h */
#endif
 for(style=1;style<4;style++) {
  list=ocp->list;
  for(i=0;i<OC_LISTS;i++,list++)if(list->flags==1) {
   if(i<6)if(i>=0) {
    if(state!=0){sceVif1PkRef(packet,first,10,0,0,0);state=0;}
    goto draw_messages;
   }
   if(state!=2){sceVif1PkRef(packet,second,10,0,0,0);state=2;}
 draw_messages:
   for(message=list->head;message;message=message->next)
    if(message->style==style)sceVif1PkRef(packet,&ocp->packet[frame][message->packet],9,0,0,0);
  }
 }
 for(j=0;j<24;j++)if(ocp->visible[j]==1)sceVif1PkRef(packet,&ocp->extra[frame][j],8,0,0,0);
}
