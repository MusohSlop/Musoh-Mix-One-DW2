typedef unsigned long long u64;
extern int opedl_rgb[16][3];
struct Packet77 {unsigned char prefix[0x28];u64 color0;unsigned char pad0[8];u64 color1;unsigned char pad1[8];u64 color2;unsigned char pad2[8];u64 color3;unsigned char pad3[8];u64 color4;unsigned char tail[16];};
extern struct {unsigned char prefix[0x35180];struct Packet77 packet[2][24];} *ocp;
static __inline__ u64 PackColor(u64 red,u64 green,u64 blue,u64 alpha,u64 q) {
 return red|(green<<8)|(blue<<16)|(alpha<<24)|(q<<32);
}
void Ls5MakeRGB(int frame,unsigned int index,int color) {
 if(index<24) {
  int red=opedl_rgb[color][0],green=opedl_rgb[color][1],blue=opedl_rgb[color][2];
  ocp->packet[frame][index].color4=ocp->packet[frame][index].color0=ocp->packet[frame][index].color1=ocp->packet[frame][index].color2=ocp->packet[frame][index].color3=PackColor(red,green,blue,128,1);
 }
}
