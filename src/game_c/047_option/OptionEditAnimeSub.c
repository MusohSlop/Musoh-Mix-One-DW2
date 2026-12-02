#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
struct Packet617{u64 word[16];};
struct Frame617{unsigned char prefix[0x800];struct Packet617 packet[8];};
struct Message617{int value,previous,handle;};
struct Option617{unsigned char pad[OC_OFS(0x35180)];struct Frame617 frame[2];unsigned char gap[0x23f4];unsigned tick;unsigned char gap2[0xac + OC_GROW];struct Message617 message[8];};
extern struct Option617 *ocp;
extern int Kajyuu(int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void KPutsPlRGBSet(unsigned int,unsigned long long,unsigned long long,unsigned long long);   /* as defined */
#else
extern int KPutsPlRGBSet(int,int,int,int);
#endif
static __inline__ u64 rgba(int r, int g, int b, int a, int q)
{
    return (u64)r | ((u64)g << 8) | ((u64)b << 16) |
           ((u64)a << 24) | ((u64)q << 32);
}
void OptionEditAnimeSub(int frame,unsigned index){
if(index<8){
struct Packet617 *packet=&ocp->frame[frame].packet[index];
int phase=ocp->tick%160;
int alpha;
int complement;
int red,green;
u64 color;
struct Message617*message;
if(phase>80)alpha=160-phase;
else alpha=phase;
complement=80-alpha;
red=Kajyuu(0,complement,255,alpha);
green=Kajyuu(255,complement,0,alpha);
color=rgba(red,green,0,128,1);
packet->word[5]=color;
packet->word[7]=color;
packet->word[9]=color;
packet->word[11]=color;
packet->word[13]=color;
KPutsPlRGBSet(ocp->message[index].handle,red,green,0);
}}
