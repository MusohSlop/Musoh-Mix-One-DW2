#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cobj{unsigned char pad[0]; void *dw2_p0[5]; unsigned char dw2_pad_14[12]; char dw2_a20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_20[32];float minx,pad1,minz,pad2,maxx,pad3,maxz;}Cobj;
#else
typedef struct Cobj{unsigned char pad[0x40];float minx,pad1,minz,pad2,maxx,pad3,maxz;}Cobj;
#endif
typedef struct Node{struct Node*next;Cobj*object;}Node;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cell{void *pad;Node*head[4];void *pad2[3];}Cell;
#else
typedef struct Cell{unsigned int pad;Node*head[4];unsigned char pad2[12];}Cell;
#endif
extern Cell fieldObj[16][16];extern int SetCobjListInField(Cobj*,int,int,int);
int SetCobjList(Cobj*c,int x,int z){int i,result=0;float pos[4];for(i=0;i<4;i++){Node*n=fieldObj[z][x].head[i];for(;n;n=n->next)if(c==n->object)return 1;}pos[0]=(float)x*5000.0f+2500.0f;pos[2]=(float)z*5000.0f+2500.0f;if(c->minx-50.0f<=pos[0]){if(c->minz-50.0f<=pos[2])result|=SetCobjListInField(c,x,z,0);if(c->maxz+50.0f>=pos[2])result|=SetCobjListInField(c,x,z,2);}if(c->maxx+50.0f>=pos[0]){if(c->minz-50.0f<=pos[2])result|=SetCobjListInField(c,x,z,1);if(c->maxz+50.0f>=pos[2])result|=SetCobjListInField(c,x,z,3);}return result;}
