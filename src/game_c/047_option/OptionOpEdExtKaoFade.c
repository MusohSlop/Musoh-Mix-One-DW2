typedef unsigned long long u64;
struct Oid80{int tile;unsigned char pad[40];};
struct Image80{int a,b,index;};
struct Ref80{struct Image80 *image;int extra;};
extern struct Oid80 oid[96];
extern int oe_extinpmap[28];
struct Packet95{unsigned char header[32];u64 words[14];};
struct Option95{unsigned char pad[320];struct Packet95 packets[2][754];};
extern struct Option95 *ocp;
void OptionOpEdExtKaoFade(int frame){struct Packet95 *base=ocp->packets[frame];int selected=*(int*)((unsigned char*)ocp+0x38eb0)==18;int faded=selected?32:128;struct Ref80 *ref=(struct Ref80*)((unsigned char*)ocp+0x39050);struct Oid80 *info=oid+44;int *map=oe_extinpmap;int i;for(i=27;i>=0;i--,ref++,info++,map++){u64 *packet=base[ref->image->index].words;int alpha=*map?128:faded;u64 blend=*map?0:selected;u64 prim=((u64)info->tile<<4)|0x200|12|(blend<<6)|0x100;packet[1]=prim;packet[2]=(packet[2]&0xffffffff00ffffffULL)|(alpha<<24);packet[5]=(packet[5]&0xffffffff00ffffffULL)|(alpha<<24);packet[8]=(packet[8]&0xffffffff00ffffffULL)|(alpha<<24);packet[11]=(packet[11]&0xffffffff00ffffffULL)|(alpha<<24);}}
