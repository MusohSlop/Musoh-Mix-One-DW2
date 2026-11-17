typedef unsigned long long u64;
struct Oid80{int tile;unsigned char pad[40];};
struct Image80{int a,b,index;};
struct Ref80{struct Image80 *image;int extra;};
extern struct Oid80 oid[96];
extern int oe_extinpmap[28];
struct Packet95{unsigned char header[32];u64 words[14];};
struct Option95{unsigned char pad[320];struct Packet95 packets[2][754];};
extern struct Option95 *ocp;
static __inline__ u64 MakePrim(int prim,int iip,int tme,int fge,int abe,int aa1,int fst,int ctxt,int fix) {return (u64)prim|((u64)iip<<3)|((u64)tme<<4)|((u64)fge<<5)|((u64)abe<<6)|((u64)aa1<<7)|((u64)fst<<8)|((u64)ctxt<<9)|((u64)fix<<10);}
void OptionOpEdExtKaoFade(int frame){struct Packet95 *base=ocp->packets[frame];int state=*(int*)((unsigned char*)ocp+0x38eb0);int faded=state==18?32:128;int selected=state==18;struct Ref80 *ref=(struct Ref80*)((unsigned char*)ocp+0x39050);struct Oid80 *info=oid+44;int *map=oe_extinpmap;int i;for(i=27;i>=0;i--,ref++,info++,map++){
u64 *packet=base[ref->image->index].words;
int alpha=*map?128:faded;
u64 blend=*map?0:selected;
u64 prim=MakePrim(4,1,info->tile,0,blend,0,1,1,0);
u64 bits=alpha<<24;
packet[1]=prim;
packet[2]=(packet[2]&0xffffffff00ffffffULL)|bits;
packet[5]=(packet[5]&0xffffffff00ffffffULL)|bits;
packet[8]=(packet[8]&0xffffffff00ffffffULL)|bits;
packet[11]=(packet[11]&0xffffffff00ffffffULL)|bits;
}}
