typedef struct Packet{unsigned long long q[18];}Packet;
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][256];unsigned char pad2[0x140];Entry entry[256];Part part[256];}State;
extern State kc;
extern int gScreenX,gScreenY,gResV_div;
void KPutsPlconXYGet(unsigned int id,unsigned int offset,int*x,int*y){if(id<256&&kc.entry[id].active){unsigned int i=kc.entry[id].start+offset;if(i<=kc.entry[id].end){unsigned short*p=(unsigned short*)((unsigned char*)&kc.packet[kc.part[i].bank][kc.part[i].index]+0x20);*x=(p[16]>>4)-gScreenX;*y=((p[17]>>4)-gScreenY)*gResV_div;}}}
