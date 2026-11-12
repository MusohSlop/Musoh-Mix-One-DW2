typedef struct Packet{unsigned long long q[18];}Packet;
typedef struct Entry{unsigned int active,pad,start,end;}Entry;
typedef struct Part{unsigned int active,bank,index,pad,start,end;}Part;
typedef struct State{unsigned char pad[0xd40];Packet packet[2][256];unsigned char pad2[0x140];Entry entry[256];Part part[256];}State;
extern State kc;extern void*memcpy(void*,const void*,unsigned int);
unsigned int KPutsVIFGTCopy(unsigned int id,unsigned int offset,Packet*out){unsigned int i=kc.entry[id].start+offset;memcpy(out,&kc.packet[kc.part[i].bank][kc.part[i].index],144);return kc.part[i].end;}
