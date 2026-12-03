#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef unsigned long long U64;extern "C" void*memset(void*,int,__SIZE_TYPE__);
#else
typedef unsigned long long U64;extern "C" void*memset(void*,int,unsigned);
#endif
struct Vertex{int u,v,pad[2],color[4],x,y,z,w;};struct Sprite{U64 tag,regs;Vertex v[4];};extern Sprite g_sprite;
extern "C" void Init__13SSpritePacket(Sprite*s){unsigned char c[4];memset(c,0,4);c[3]=127;for(int i=0;i<4;i++){s->v[0].color[i]=c[i];s->v[1].color[i]=c[i];s->v[2].color[i]=c[i];s->v[3].color[i]=c[i];}}
